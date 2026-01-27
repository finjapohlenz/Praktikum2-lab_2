#include "routing.h"
#include <array>
#include <omp.h>

[[nodiscard]] double calculate_path_length(std::vector<Node*> const &path){
    if(path.size() <= 1) return 0.0;

    double len = 0.0;
    for(std::size_t i = 1; i < path.size(); ++i){
        len += euclidean_distance(path[i-1], path[i]);
    }
    return len;}


std::vector<Node*> sequential_greedy_path_search(Node* const source_ptr, Node* const target_ptr, std::string marking_color, std::vector<Node*> path_prefix){
    std::vector<Node*> sequential_greedy_path_search(Node* const source_ptr, Node* const target_ptr, std::string marking_color, std::vector<Node*> path_prefix){
    std::vector<Node*> dummy;
    
    for (int i = 0; i < target_ptr->get_id(); i++) {
        if (source_ptr->get_id() == target_ptr->get_id()) {
            path_prefix.push_back(source_ptr);
            dummy = path_prefix;
        }



        if (euclidean_distance(source_ptr->get_out_edges().at(i)->x_pos, source_ptr->get_out_edges().at(i)->y_pos, target_ptr->x_pos, target_ptr->y_pos)> 
            euclidean_distance(source_ptr->get_out_edges().at(i+1)->x_pos, source_ptr->get_out_edges().at(i+1)->y_pos, target_ptr->x_pos, target_ptr->y_pos)) {
            path_prefix.push_back(source_ptr->get_out_edges().at(i+1));
            target_ptr->tmp_shortest_path_from_source = path_prefix;
            source_ptr->lck = source_ptr->get_out_edges().at(i+1)->lck;
            marking_color = "red";
            source_ptr->get_out_edges().at(i+1)->plot_color = marking_color;
            dummy = path_prefix;
            

        }
        else
        {
            path_prefix.push_back(0);
            dummy = path_prefix;
            return dummy;
        }


       

        path_prefix.push_back(source_ptr->get_out_edges().at(i));
        target_ptr->tmp_shortest_path_from_source = path_prefix;
        source_ptr->lck = source_ptr->get_out_edges().at(i)->lck;
        marking_color = "red";
        source_ptr->get_out_edges().at(i)->plot_color = marking_color;
        dummy = path_prefix;
       
    }

    
    
    return dummy;
}



std::vector<Node*> parallel_greedy_path_search(DiGraph const &D, Node* const source_ptr, Node* const target_ptr){
      std::vector<Node*> path;

  int j = 0;
#pragma omp parallel for
  for (int i = 0; i < target_ptr->get_id(); i++) {

      int j = i + 1;

      if (D.get_node_by_id(i) == D.get_node_by_id(j)) {


          path.push_back(D.get_node_by_id(j));
          source_ptr->lck = D.get_node_by_id(j)->lck;
          source_ptr->get_out_edges().at(j)->plot_color = "orange";
          target_ptr->tmp_shortest_path_from_source = path;

      }

      if (euclidean_distance(source_ptr->get_out_edges().at(i)->x_pos, source_ptr->get_out_edges().at(i)->y_pos, target_ptr->x_pos, target_ptr->y_pos) >
          euclidean_distance(source_ptr->get_out_edges().at(j)->x_pos, source_ptr->get_out_edges().at(j)->y_pos, target_ptr->x_pos, target_ptr->y_pos)) {
      }
      path.push_back(D.get_node_by_id(j));
      source_ptr->lck = D.get_node_by_id(j)->lck;
      source_ptr->get_out_edges().at(j)->plot_color = "orange";
      target_ptr->tmp_shortest_path_from_source = path;


      if (D.get_node_by_id(j - 2)< D.get_node_by_id(j-1))
      {

          path.push_back(D.get_node_by_id(j-2));
          source_ptr->lck = D.get_node_by_id(j-2)->lck;
          source_ptr->get_out_edges().at(j-2)->plot_color = "orange";
          target_ptr->tmp_shortest_path_from_source = path;
          sequential_greedy_path_search(source_ptr, target_ptr, "orange", path);
      }






      path.push_back(D.get_node_by_id(i));
      source_ptr->lck = D.get_node_by_id(i)->lck;
      source_ptr->get_out_edges().at(i)->plot_color = "orange";
      target_ptr->tmp_shortest_path_from_source = path;


  }

  return path;
}
