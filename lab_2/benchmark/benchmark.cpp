#include "benchmark.h"

#include <cstdint>
#include <vector>
#include <iostream>

#include "DiGraph.h"
#include "utils.h"
#include "metrics.h"
#include "import.h"
#include "graph_maintenance.h"
#include "routing.h"

DiGraph get_random_graph(std::int32_t nodes){
	srand ( time(NULL) );
	DiGraph D;
	// create nodes
	for(int32_t i = 0; i < nodes; ++i){
		D.add_node();
	}
	// connect randomly
	// connection probability 20%
	std::int32_t connection_probability = 20;
	for(std::int32_t i = 0; i < nodes; ++i){
		for(std::int32_t j = 0; j < nodes; ++j){
			if(i == j){
				continue;
			}
			if((std::rand() % 100) < connection_probability){
				D.add_edge(i, j);
			}
		}
	}

	D.export_to_dot_file("tmp_rnd_" + std::to_string(nodes) + ".dot");

	return D;

}

static void benchmark_addition(benchmark::State& state) {
	const auto n = state.range(0);
	DiGraph D1 = get_random_graph(n);
	DiGraph D2 = get_random_graph(n);

	auto M1 = D1.get_adjacency_matrix_from_graph();
	auto M2 = D2.get_adjacency_matrix_from_graph();
	
	for (auto _ : state) {
		state.PauseTiming();

		state.ResumeTiming();
		auto addition = M1 + M2;
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void openmp_benchmark_addition(benchmark::State& state) {
	const auto n = state.range(0);
	DiGraph D1 = get_random_graph(n);
	DiGraph D2 = get_random_graph(n);

	auto M1 = D1.get_adjacency_matrix_from_graph();
	auto M2 = D2.get_adjacency_matrix_from_graph();
	
	for (auto _ : state) {
		state.PauseTiming();

		state.ResumeTiming();
		auto addition = M1.openmp_add(M2);
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void benchmark_multiplication(benchmark::State& state) {
	const auto n = state.range(0);
	DiGraph D1 = get_random_graph(n);
	DiGraph D2 = get_random_graph(n);

	auto M1 = D1.get_adjacency_matrix_from_graph();
	auto M2 = D2.get_adjacency_matrix_from_graph();
	
	for (auto _ : state) {
		state.PauseTiming();

		state.ResumeTiming();
		auto addition = M1 * M2;
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void openmp_benchmark_multiplication(benchmark::State& state) {
	const auto n = state.range(0);
	DiGraph D1 = get_random_graph(n);
	DiGraph D2 = get_random_graph(n);

	auto M1 = D1.get_adjacency_matrix_from_graph();
	auto M2 = D2.get_adjacency_matrix_from_graph();
	
	for (auto _ : state) {
		state.PauseTiming();

		state.ResumeTiming();
		auto addition = M1.openmp_multiply(M2);
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void benchmark_reachability(benchmark::State& state) {
	const auto n = state.range(0);
	DiGraph D = get_random_graph(n);
	
	for (auto _ : state) {
		state.PauseTiming();

		state.ResumeTiming();
		auto reachability = get_reachability_matrix(D);
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void openmp_benchmark_reachability(benchmark::State& state) {
	const auto n = state.range(0);
	DiGraph D = get_random_graph(n);
	
	for (auto _ : state) {
		state.PauseTiming();

		state.ResumeTiming();
		auto reachability = openmp_get_reachability_matrix(D);
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void benchmark_total_edge_length(benchmark::State& state) {
	const auto n = state.range(0);
	DiGraph D = get_random_graph(n);
	auto nodes = D.get_nodes();
	
	for (auto _ : state) {
		state.PauseTiming();

		state.ResumeTiming();
		auto edge_length = get_total_edge_length(nodes);
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void openmp_benchmark_total_edge_length(benchmark::State& state) {
	const auto n = state.range(0);
	DiGraph D = get_random_graph(n);
	auto nodes = D.get_nodes();
	
	for (auto _ : state) {
		state.PauseTiming();

		state.ResumeTiming();
		auto edge_length = openmp_get_total_edge_length(nodes);
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void benchmark_graph_import(benchmark::State& state) {
	const auto n = state.range(0);
	std::string input_file = "../input/lab_2_dev_test.creation.grid_graph_" + std::to_string(n) + "x" + std::to_string(n) + ".dot";
	// check if input_file exists
	std::ifstream f(input_file.c_str());
    if(! f.good()){
		// file does not exist
		std::cout << "generating " << input_file << std::endl;
		DiGraph D = create_grid_graph(n, n);
		D.export_to_dot_file(input_file);
		std::cout << "\tDone." << std::endl;
	}
	
    auto nodes = get_node_information_from_file(input_file);
    auto edges = get_edges_from_file(input_file);
	
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D;
		register_nodes(D, nodes);

		state.ResumeTiming();
		register_edges(D, edges);
		state.PauseTiming();
	}	
}

static void openmp_benchmark_graph_import(benchmark::State& state) {
	const auto n = state.range(0);

	std::string input_file = "../input/lab_2_dev_test.creation.grid_graph_" + std::to_string(n) + "x" + std::to_string(n) + ".dot";
	// check if input_file exists
	std::ifstream f(input_file.c_str());
    if(! f.good()){
		// file does not exist
		std::cout << "generating " << input_file << std::endl;
		DiGraph D = create_grid_graph(n, n);
		D.export_to_dot_file(input_file);
		std::cout << "\tDone." << std::endl;
	}
	
	auto nodes = get_node_information_from_file(input_file);
	auto edges = get_edges_from_file(input_file);
	
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D;
		register_nodes(D, nodes);

		state.ResumeTiming();
		register_edges_parallel(D, edges);
		state.PauseTiming();
	}	
}

static void benchmark_delete_nodes_grid(benchmark::State& state) {
	const auto n = state.range(0);
	
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D = create_grid_graph(n,n);
		
		std::vector<std::int32_t> node_ids;
		for(auto pair: D.node_map){
			node_ids.push_back(pair.first);
		}

		state.ResumeTiming();
		delete_nodes(D, node_ids);
		state.PauseTiming();
	}	
}

static void openmp_benchmark_delete_nodes_grid(benchmark::State& state) {
	const auto n = state.range(0);
	
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D = create_grid_graph(n,n);
		
		std::vector<std::int32_t> node_ids;
		for(auto pair: D.node_map){
			node_ids.push_back(pair.first);
		}

		state.ResumeTiming();
		delete_nodes_parallel(D, node_ids);
		state.PauseTiming();
		
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void benchmark_delete_nodes_sparse_grid(benchmark::State& state) {
	const auto n = state.range(0);
	
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D = create_sparse_grid_graph(n,n,20,25);

		std::vector<std::int32_t> node_ids;
		for(auto pair: D.node_map){
			node_ids.push_back(pair.first);
		}

		state.ResumeTiming();
		delete_nodes(D, node_ids);
		state.PauseTiming();
	}	
}

static void openmp_benchmark_delete_nodes_sparse_grid(benchmark::State& state) {
	const auto n = state.range(0);
	
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D = create_sparse_grid_graph(n,n,20,25);

		std::vector<std::int32_t> node_ids;
		for(auto pair: D.node_map){
			node_ids.push_back(pair.first);
		}

		state.ResumeTiming();
		delete_nodes_parallel(D, node_ids);
		state.PauseTiming();
		
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void benchmark_delete_nodes_strongly_connected_sparse(benchmark::State& state) {
	const auto n = state.range(0);
	
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D = create_sparse_grid_graph(n,n,50,75);

		std::vector<std::int32_t> node_ids;
		for(auto pair: D.node_map){
			node_ids.push_back(pair.first);
		}

		state.ResumeTiming();
		delete_nodes(D, node_ids);
		state.PauseTiming();
	}	
}

static void openmp_benchmark_delete_nodes_strongly_connected_sparse(benchmark::State& state) {
	const auto n = state.range(0);
	
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D = create_sparse_grid_graph(n,n,50,75);
		
		std::vector<std::int32_t> node_ids;
		for(auto pair: D.node_map){
			node_ids.push_back(pair.first);
		}

		state.ResumeTiming();
		delete_nodes_parallel(D, node_ids);
		state.PauseTiming();
		
		//benchmark::DoNotOptimize(autStat.print());
	}	
}


static void benchmark_grid_routing(benchmark::State& state) {
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D = create_grid_graph(15,15);
    	std::int32_t source_node_id = 17;
    	std::int32_t target_node_id = 207;
    	
		state.ResumeTiming();
		auto route = sequential_greedy_path_search(D.get_node_by_id(source_node_id), D.get_node_by_id(target_node_id), "orange", std::vector<Node*>());
		state.PauseTiming();
		
		//benchmark::DoNotOptimize(autStat.print());
	}	
}

static void parallel_benchmark_grid_routing(benchmark::State& state) {
	for (auto _ : state) {
		state.PauseTiming();
		DiGraph D = create_grid_graph(15,15);
    	std::int32_t source_node_id = 17;
    	std::int32_t target_node_id = 207;
    	
		state.ResumeTiming();
		auto route = parallel_greedy_path_search(D, D.get_node_by_id(source_node_id), D.get_node_by_id(target_node_id));
		state.PauseTiming();
		
		//benchmark::DoNotOptimize(autStat.print());
	}	
}




int main(int argc, char** argv) {
	::benchmark::Initialize(&argc, argv);
	if (::benchmark::ReportUnrecognizedArguments(argc, argv))
		return 1;
	::benchmark::RunSpecifiedBenchmarks();
	::benchmark::Shutdown();
	return 0;
}

// ADDITION
BENCHMARK(benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(10);
BENCHMARK(benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(1000);
BENCHMARK(benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(2000);
BENCHMARK(benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(3000);
BENCHMARK(openmp_benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(10);
BENCHMARK(openmp_benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(openmp_benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(1000);
BENCHMARK(openmp_benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(2000);
BENCHMARK(openmp_benchmark_addition)->Unit(benchmark::kMillisecond)->Arg(3000);

// MULTIPLICATION
BENCHMARK(benchmark_multiplication)->Unit(benchmark::kMillisecond)->Arg(10);
BENCHMARK(benchmark_multiplication)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(benchmark_multiplication)->Unit(benchmark::kMillisecond)->Arg(1000);
BENCHMARK(benchmark_multiplication)->Unit(benchmark::kMillisecond)->Arg(2000);
BENCHMARK(openmp_benchmark_multiplication)->Unit(benchmark::kMillisecond)->Arg(10);
BENCHMARK(openmp_benchmark_multiplication)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(openmp_benchmark_multiplication)->Unit(benchmark::kMillisecond)->Arg(1000);
BENCHMARK(openmp_benchmark_multiplication)->Unit(benchmark::kMillisecond)->Arg(2000);

// REACHABILITY

BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(10);
BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(20);
BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(30);
BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(40);
BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(60);
BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(70);
BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(80);
BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(90);
BENCHMARK(benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(100);

BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(10);
BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(20);
BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(30);
BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(40);
BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(60);
BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(70);
BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(80);
BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(90);
BENCHMARK(openmp_benchmark_reachability)->Unit(benchmark::kMillisecond)->Arg(100);

// Total edge length
BENCHMARK(benchmark_total_edge_length)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(benchmark_total_edge_length)->Unit(benchmark::kMillisecond)->Arg(10000);
BENCHMARK(openmp_benchmark_total_edge_length)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(openmp_benchmark_total_edge_length)->Unit(benchmark::kMillisecond)->Arg(10000);

// graph import
BENCHMARK(benchmark_graph_import)->Unit(benchmark::kMillisecond)->Arg(30);
BENCHMARK(benchmark_graph_import)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(benchmark_graph_import)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(benchmark_graph_import)->Unit(benchmark::kMillisecond)->Arg(150);

BENCHMARK(openmp_benchmark_graph_import)->Unit(benchmark::kMillisecond)->Arg(30);
BENCHMARK(openmp_benchmark_graph_import)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(openmp_benchmark_graph_import)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(openmp_benchmark_graph_import)->Unit(benchmark::kMillisecond)->Arg(150);

BENCHMARK(benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(150);
BENCHMARK(benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(300);
BENCHMARK(benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(500);

BENCHMARK(openmp_benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(openmp_benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(100);
BENCHMARK(openmp_benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(150);
BENCHMARK(openmp_benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(300);
BENCHMARK(openmp_benchmark_delete_nodes_grid)->Unit(benchmark::kMillisecond)->Arg(500);

BENCHMARK(benchmark_delete_nodes_sparse_grid)->Unit(benchmark::kMillisecond)->Arg(15);
BENCHMARK(benchmark_delete_nodes_sparse_grid)->Unit(benchmark::kMillisecond)->Arg(30);
BENCHMARK(benchmark_delete_nodes_sparse_grid)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(benchmark_delete_nodes_sparse_grid)->Unit(benchmark::kMillisecond)->Arg(100);

BENCHMARK(openmp_benchmark_delete_nodes_sparse_grid)->Unit(benchmark::kMillisecond)->Arg(15);
BENCHMARK(openmp_benchmark_delete_nodes_sparse_grid)->Unit(benchmark::kMillisecond)->Arg(30);
BENCHMARK(openmp_benchmark_delete_nodes_sparse_grid)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(openmp_benchmark_delete_nodes_sparse_grid)->Unit(benchmark::kMillisecond)->Arg(100);


BENCHMARK(benchmark_delete_nodes_strongly_connected_sparse)->Unit(benchmark::kMillisecond)->Arg(15);
BENCHMARK(benchmark_delete_nodes_strongly_connected_sparse)->Unit(benchmark::kMillisecond)->Arg(30);
BENCHMARK(benchmark_delete_nodes_strongly_connected_sparse)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(benchmark_delete_nodes_strongly_connected_sparse)->Unit(benchmark::kMillisecond)->Arg(75);


BENCHMARK(openmp_benchmark_delete_nodes_strongly_connected_sparse)->Unit(benchmark::kMillisecond)->Arg(15);
BENCHMARK(openmp_benchmark_delete_nodes_strongly_connected_sparse)->Unit(benchmark::kMillisecond)->Arg(30);
BENCHMARK(openmp_benchmark_delete_nodes_strongly_connected_sparse)->Unit(benchmark::kMillisecond)->Arg(50);
BENCHMARK(openmp_benchmark_delete_nodes_strongly_connected_sparse)->Unit(benchmark::kMillisecond)->Arg(75);

BENCHMARK(benchmark_grid_routing)->Unit(benchmark::kMillisecond);
BENCHMARK(parallel_benchmark_grid_routing)->Unit(benchmark::kMillisecond);
