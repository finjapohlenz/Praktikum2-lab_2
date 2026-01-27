#include "routing.h"
#include <array>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <functional>
#include <limits>
#include <unordered_set>
#include <omp.h>

[[nodiscard]] double calculate_path_length(std::vector<Node*> const &path){
    if(path.size() <= 1) return 0.0;

    double len = 0.0;
    for(std::size_t i = 1; i < path.size(); ++i){
        len += euclidean_distance(path[i-1], path[i]);
    }
    return len;
}

std::vector<Node*> sequential_greedy_path_search(
    Node* const source_ptr,
    Node* const target_ptr,
    std::string marking_color,
    std::vector<Node*> path_prefix
){
    constexpr double eps = 1e-12;

    if (source_ptr == nullptr || target_ptr == nullptr) {
        return {};
    }

    std::vector<Node*> path = std::move(path_prefix);
    if (path.empty() || path.back() != source_ptr) {
        path.push_back(source_ptr);
    }

    auto visit_node = [&](Node* n) {
        omp_set_lock(&n->lck);
        n->plot_color = marking_color;

        auto &stored = n->tmp_shortest_path_from_source;

        if (stored.empty() || stored.front() != path.front()) {
            stored = path;
        } else {
            const double cur_len = calculate_path_length(path);
            const double stored_len = calculate_path_length(stored);
            if (cur_len + eps < stored_len) {
                stored = path;
            } else if (stored_len + eps < cur_len) {
                path = stored;
            }
        }
        omp_unset_lock(&n->lck);
    };

    if (source_ptr == target_ptr) {
        visit_node(source_ptr);
        return path;
    }

    Node* current = source_ptr;
    visit_node(current);

    while (current != target_ptr) {
        const double current_dist = euclidean_distance(current, target_ptr);

        Node* best_next = nullptr;
        double best_dist = std::numeric_limits<double>::infinity();
        std::int32_t best_id = std::numeric_limits<std::int32_t>::max();

        for (Node* const cand : current->get_out_edges()) {
            if (cand == nullptr) continue;

            const double d = euclidean_distance(cand, target_ptr);

            if (d + eps < current_dist) {
                const std::int32_t cand_id = cand->get_id();
                if (d + eps < best_dist || (std::abs(d - best_dist) <= eps && cand_id < best_id)) {
                    best_next = cand;
                    best_dist = d;
                    best_id = cand_id;
                }
            }
        }

        if (best_next == nullptr) {
            return {};
        }

        path.push_back(best_next);
        current = best_next;
        visit_node(current);
    }

    return path;
}

std::vector<Node*> parallel_greedy_path_search(
    DiGraph const &D,
    Node* const source_ptr,
    Node* const target_ptr
){
    constexpr double eps = 1e-12;
    if (source_ptr == nullptr || target_ptr == nullptr) {
        return {};
    }

    std::vector<Node*> best_path;
    double best_len = std::numeric_limits<double>::infinity();
    omp_lock_t best_lock;
    omp_init_lock(&best_lock);

    std::atomic<bool> found_any{false};

    auto consider_solution = [&](std::vector<Node*> const &candidate) {
        const double len = calculate_path_length(candidate);
        omp_set_lock(&best_lock);
        if (len + eps < best_len) {
            best_len = len;
            best_path = candidate;
        }
        found_any.store(true, std::memory_order_relaxed);
        omp_unset_lock(&best_lock);
    };

    auto visit_and_maybe_shorten = [&](Node* n, std::vector<Node*> &path) -> bool {
        bool shortened = false;
        omp_set_lock(&n->lck);
        n->plot_color = "orange";

        auto &stored = n->tmp_shortest_path_from_source;

        if (stored.empty() || stored.front() != path.front()) {
            stored = path;
        } else {
            const double cur_len = calculate_path_length(path);
            const double stored_len = calculate_path_length(stored);
            if (cur_len + eps < stored_len) {
                stored = path;
            } else if (stored_len + eps < cur_len) {
                path = stored;
                shortened = true;
            }
        }
        omp_unset_lock(&n->lck);
        return shortened;
    };

    std::function<void(Node*, std::vector<Node*>, std::unordered_set<std::int32_t>)> dfs;
    dfs = [&](Node* current, std::vector<Node*> path, std::unordered_set<std::int32_t> in_path) {
        if (current == nullptr) return;

        {
            const bool shortened = visit_and_maybe_shorten(current, path);
            if (shortened) {
                in_path.clear();
                for (Node* n : path) {
                    if (n) in_path.insert(n->get_id());
                }
            }
        }

        if (current == target_ptr) {
            consider_solution(path);
            return;
        }

        const double current_dist = euclidean_distance(current, target_ptr);

        std::vector<Node*> candidates;
        candidates.reserve(current->get_out_edges().size());
        for (Node* const cand : current->get_out_edges()) {
            if (cand == nullptr) continue;
            const double d = euclidean_distance(cand, target_ptr);
            if (d <= current_dist + eps) {
                candidates.push_back(cand);
            }
        }
        if (candidates.empty()) return;

        std::sort(candidates.begin(), candidates.end(), [&](Node* a, Node* b) {
            const double da = euclidean_distance(a, target_ptr);
            const double db = euclidean_distance(b, target_ptr);
            if (std::abs(da - db) > eps) return da < db;
            return a->get_id() < b->get_id();
        });

        Node* top[3] = {nullptr, nullptr, nullptr};
        int picked = 0;
        for (Node* cand : candidates) {
            if (cand == nullptr) continue;
            if (in_path.find(cand->get_id()) != in_path.end()) continue;
            top[picked++] = cand;
            if (picked == 3) break;
        }
        if (top[0] == nullptr) return;

        if (!found_any.load(std::memory_order_relaxed)) {
            for (int i = 1; i < 3; ++i) {
                if (top[i] == nullptr) continue;

                auto next_path = path;
                next_path.push_back(top[i]);
                auto next_set = in_path;
                next_set.insert(top[i]->get_id());

                Node* next_node = top[i];
                #pragma omp task default(none) firstprivate(next_node, next_path, next_set) shared(dfs)
                {
                    dfs(next_node, next_path, next_set);
                }
            }
        }

        path.push_back(top[0]);
        in_path.insert(top[0]->get_id());
        dfs(top[0], path, in_path);
    };

    #pragma omp parallel
    {
        #pragma omp single
        {
            std::vector<Node*> start_path;
            start_path.push_back(source_ptr);
            std::unordered_set<std::int32_t> start_set;
            start_set.insert(source_ptr->get_id());
            dfs(source_ptr, start_path, start_set);
        }
    }

    const std::vector<Node*> nodes = D.get_nodes();
    #pragma omp parallel for
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        Node* n = nodes[i];
        if (n == nullptr) continue;
        omp_set_lock(&n->lck);
        n->tmp_shortest_path_from_source.clear();
        omp_unset_lock(&n->lck);
    }

    omp_destroy_lock(&best_lock);
    return best_path;
}
