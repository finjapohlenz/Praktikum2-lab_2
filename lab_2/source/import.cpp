#include <unordered_set>
#include <fstream>
#include <algorithm>
#include "import.h"
#include <omp.h>
#include "graph_maintenance.h"


DiGraph get_graph_from_file(const std::string path){
    DiGraph D;
    auto nodes = get_node_information_from_file(path);
    auto edges = get_edges_from_file(path);
    register_nodes(D, nodes);
    register_edges(D, edges);
    return D;
}

DiGraph get_graph_from_file_parallel(const std::string path){
    DiGraph D;
    auto nodes = get_node_information_from_file(path);
    auto edges = get_edges_from_file(path);
    register_nodes(D, nodes);
    register_edges_parallel(D, edges);
    return D;
}



std::vector<std::pair<std::int32_t, std::int32_t>> get_edges_from_file(const std::string path){
    std::vector<std::pair<int, int>> edges;
    // reading file contents
    std::ifstream ifs(path);
    std::string content((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));
    // split content into lines
    std::vector<std::string> lines;
    size_t pos = 0;
    std::string line;
    std::string delimiter = "\n";
    while ((pos = content.find(delimiter)) != std::string::npos) {
        line = content.substr(0, pos);
        // remove whitespaces
        line.erase(remove_if(line.begin(), line.end(), isspace), line.end());    
        // filter out empty lines
        if(line.size() > 0){
            lines.push_back(line);
        }
        content.erase(0, pos + delimiter.length());
    }
    // remove whitespaces from remaining content
    content.erase(remove_if(content.begin(), content.end(), isspace), content.end());
    // filter out empty lines
    if(content.size() > 0){
        lines.push_back(content);
    }    

    // validate file contents
    if(lines.size() < 2){
        throw std::runtime_error("Invalid contents / formatting!");
    }
    bool contents_invalid = false;
    if(lines[0] != "digraph{"){
        contents_invalid = true;
    }
    if(lines[lines.size()-1] != "}"){
        contents_invalid = true;
    }

    if(! contents_invalid){
        int count_digraph = 0;
        int count_closing_braces = 0;
        for(auto l : lines){
            if( l == "digraph{"){
                count_digraph++;
            }
            else if (l == "}"){
                count_closing_braces++;
            }
        }
        if((count_digraph != 1) or (count_closing_braces != 1)){
            contents_invalid = true;
        }
    }
    if(contents_invalid){
        throw std::runtime_error("Invalid contents / formatting!");
    }

    // parse file contents and construct DiGraph
    DiGraph D;
    auto next_free_node_id_ptr = D.get_next_free_node_id_ptr();
    auto node_map_ptr = D.get_node_map_ptr();
    std::int32_t next_free_node_id = *next_free_node_id_ptr;
    #pragma omp parallel shared(edges) private(pos, delimiter)
    {
     std::vector<std::pair<std::int32_t, std::int32_t>> local_edges;
    #pragma omp for
    for(std::int32_t i = 0; i < lines.size(); ++i){
        auto l = lines[i];
        if((l == "digraph{") or (l == "}")){
            continue;
        }
        // unpack line contents
        delimiter = "->";
        // source
        pos = l.find(delimiter);
        if(pos == l.npos){
            // ignore node description entries
            continue;
        }
        auto source_node_id_str = l.substr(0, pos);
        l = l.substr(pos + delimiter.size(), l.size()-pos);
        // filter out empty entries
        if(source_node_id_str.size() == 0){
            throw std::runtime_error("Invalid contents / formatting!");
        }
        std::int32_t source_node_id = std::stoi(source_node_id_str);
        // target
        delimiter = ";";
        size_t pos_semicolon = l.find(delimiter);
        delimiter = "[";
        size_t pos_parentheses = l.find(delimiter);
        if(pos_semicolon <= pos_parentheses){
            pos = pos_semicolon;
        }
        else{
            pos = pos_parentheses;
        }
        auto target_node_id_str = l.substr(0, pos);
        l = l.substr(pos + delimiter.size(), l.size()-pos);
        // filter out empty entries
        if(target_node_id_str.size() == 0){
            throw std::runtime_error("Invalid contents / formatting!");
        }
        std::int32_t target_node_id = std::stoi(target_node_id_str);
        
        // register edge

        local_edges.push_back(std::make_pair(source_node_id, target_node_id));
    }
    #pragma omp critical
    {
        for(std::int32_t i = 0; i < local_edges.size(); ++i){
            auto entry = local_edges[i];
            edges.push_back(entry);
        }
    }
    }

    return edges;
}


std::vector<NodeDescription> get_node_information_from_file(const std::string path){
    std::vector<NodeDescription> nodes;
    // reading file contents
    std::ifstream ifs(path);
    std::string content((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));
    // split content into lines
    std::vector<std::string> lines;
    size_t pos = 0;
    std::string line;
    std::string delimiter = "\n";
    while ((pos = content.find(delimiter)) != std::string::npos) {
        line = content.substr(0, pos);
        // remove whitespaces
        line.erase(remove_if(line.begin(), line.end(), isspace), line.end());    
        // filter out empty lines
        if(line.size() > 0){
            lines.push_back(line);
        }
        content.erase(0, pos + delimiter.length());
    }
    // remove whitespaces from remaining content
    content.erase(remove_if(content.begin(), content.end(), isspace), content.end());
    // filter out empty lines
    if(content.size() > 0){
        lines.push_back(content);
    }    

    // validate file contents
    if(lines.size() < 2){
        throw std::runtime_error("Invalid contents / formatting!");
    }
    bool contents_invalid = false;
    if(lines[0] != "digraph{"){
        contents_invalid = true;
    }
    if(lines[lines.size()-1] != "}"){
        contents_invalid = true;
    }

    if(! contents_invalid){
        int count_digraph = 0;
        int count_closing_braces = 0;
        for(auto l : lines){
            if( l == "digraph{"){
                count_digraph++;
            }
            else if (l == "}"){
                count_closing_braces++;
            }
        }
        if((count_digraph != 1) or (count_closing_braces != 1)){
            contents_invalid = true;
        }
    }
    if(contents_invalid){
        throw std::runtime_error("Invalid contents / formatting!");
    }

    // parse file contents and collect node descriptions
    #pragma omp parallel private(delimiter, pos)
    {
    std::vector<NodeDescription> local_nodes;
    #pragma omp for
    for(std::int32_t i = 0; i < lines.size(); ++i){
        auto l = lines[i];
        if((l == "digraph{") or (l == "}")){
            continue;
        }
        
        // unpack line contents
        delimiter = "->";
        // source
        pos = l.find(delimiter);
        if(pos != l.npos){
            // ignore edge entries
            continue;
        }
        delimiter = "[";
        pos = l.find(delimiter);

        auto node_id_str = l.substr(0, pos);
        l = l.substr(pos + delimiter.size(), l.size()-pos);

        // unpack descriptions if present
        double pos_x = 0, pos_y = 0;
        bool position_valid = false;
        
        delimiter = "pos=\"";
        pos = l.find(delimiter);
        if(pos != l.npos){
            l = l.substr(pos + delimiter.size(), l.size()-pos);
            delimiter = "!\"";
            pos = l.find(delimiter);
            auto raw_position_descr = l.substr(0, pos);

            l = raw_position_descr;
            delimiter = ",";
            pos = l.find(delimiter);
            pos_x = std::stod(l.substr(0,pos));
            pos_y = std::stod(l.substr(pos+1, l.npos));

            position_valid = true;
        }

        NodeDescription nd;
        nd.id = std::stoi(node_id_str);
        nd.x_pos = pos_x;
        nd.y_pos = pos_y;
        nd.position_information_valid = position_valid;
        
        local_nodes.push_back(nd);
    }
    #pragma omp critical
    {
        for(std::int32_t i = 0; i < local_nodes.size(); ++i){
            auto elem =local_nodes[i];
            nodes.push_back(elem);
        }
    }
    }

    return nodes;

}