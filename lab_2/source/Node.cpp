#include <omp.h>
#include "Node.h"

Node::Node(std::int32_t id): id(id), x_pos(0), y_pos(0){
    omp_init_lock(&lck);
}

Node::Node(std::int32_t id, double x_pos, double y_pos): id(id), x_pos(x_pos), y_pos(y_pos){
    omp_init_lock(&lck);
}

Node::~Node(){
    omp_destroy_lock(&lck);
}

std::int32_t Node::get_id(){
    return id;
}

void Node::add_in_edge(Node* source){
    in_edges.push_back(source);
}

void Node::add_out_edge(Node* target){
    out_edges.push_back(target);
}

std::vector<Node*> Node::get_in_edges(){
    return in_edges;
}

std::vector<Node*> Node::get_out_edges(){
    return out_edges;
}