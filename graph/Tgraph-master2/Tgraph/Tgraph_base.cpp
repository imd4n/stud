// Интерактивный CLI для базовой части (вариант 1c 2a 3b 4a).
// Сборка: g++ -std=c++17 -O2 -Wall -Wextra graph.cpp Tgraph_base.cpp -o Tgraph_cli
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "graph.h"

namespace {

void print_help() {
    std::cout <<
        "Commands:\n"
        "  new [U|D]            create empty graph (default U)\n"
        "  load <file> [U|D]    read graph from file\n"
        "  save <file>          save graph to file\n"
        "  add_vertex <num>     add vertex\n"
        "  add_edge <u> <v> <w> add edge/arc with weight w\n"
        "  remove_vertex <num>  remove vertex\n"
        "  remove_edge <u> <v>  remove edge/arc\n"
        "  vertices             list all vertices\n"
        "  edges [<v>]          list all edges / edges incident to vertex v\n"
        "  connected            connectivity report\n"
        "  components           connected components report\n"
        "  scc                  strongly connected components\n"
        "  path <from> <to>     shortest path and its length\n"
        "  dist <from>          distances from vertex (Bellman-Ford)\n"
        "  mst                  minimum spanning tree (Kruskal)\n"
        "  weight <u> <v>       weight of edge/arc (-1 if none)\n"
        "  is_edge <u> <v>      true/false\n"
        "  help                 this list\n"
        "  quit | exit          leave\n"
        "Vertex numbers in commands are 1-based.\n";
}

// Необязательный аргумент U/D; по умолчанию граф неориентированный.
bool is_directed(std::istringstream& in) {
    std::string type;
    return (in >> type) && (type == "D" || type == "d");
}

void print_component_list(const std::vector<std::vector<int>>& components) {
    for (const std::vector<int>& c : components) {
        std::cout << '[';
        for (size_t i = 0; i < c.size(); ++i) {
            if (i) std::cout << ", ";
            std::cout << c[i];
        }
        std::cout << "]\n";
    }
}

} // namespace

int main() {
    std::unique_ptr<Graph> graph;
    std::string line;

    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) break;

        std::istringstream in(line);
        std::string command;
        if (!(in >> command)) continue;

        if (command == "quit" || command == "exit") break;
        if (command == "help") {
            print_help();
            continue;
        }
        if (command == "new") {
            graph = std::make_unique<Graph>(is_directed(in));
            std::cout << "Empty " << (graph->directed() ? "directed" : "undirected")
                      << " graph created.\n";
            continue;
        }
        if (command == "load") {
            std::string file;
            if (!(in >> file)) {
                std::cout << "Usage: load <file> [U|D]\n";
                continue;
            }
            graph = std::make_unique<Graph>(file.c_str(), is_directed(in));
            std::cout << "Loaded graph with " << graph->size() << " vertices.\n";
            continue;
        }

        // Остальные команды работают только с уже созданным графом.
        if (!graph) {
            std::cout << "No graph. Use 'new' or 'load' first.\n";
            continue;
        }

        if (command == "save") {
            std::string file;
            if (!(in >> file)) std::cout << "Usage: save <file>\n";
            else graph->save_to_file(file.c_str());

        } else if (command == "add_vertex") {
            int num;
            if (!(in >> num)) std::cout << "Usage: add_vertex <num>\n";
            else graph->add_vertex(num);

        } else if (command == "add_edge") {
            int u, v, w;
            if (!(in >> u >> v >> w)) std::cout << "Usage: add_edge <u> <v> <w>\n";
            else graph->add_edge_by_number(u, v, w);

        } else if (command == "remove_vertex") {
            int num;
            if (!(in >> num)) std::cout << "Usage: remove_vertex <num>\n";
            else graph->remove_vertex(num - 1);

        } else if (command == "remove_edge") {
            int u, v;
            if (!(in >> u >> v)) std::cout << "Usage: remove_edge <u> <v>\n";
            else graph->remove_edge(u - 1, v - 1);

        } else if (command == "vertices") {
            graph->list_of_vertices();

        } else if (command == "edges") {
            int v;
            if (in >> v) graph->list_of_edges(v);
            else graph->list_of_edges();

        } else if (command == "connected" || command == "components") {
            graph->print_report(std::cout);

        } else if (command == "scc") {
            print_component_list(graph->strongly_connected_components());

        } else if (command == "path") {
            int from, to;
            if (!(in >> from >> to)) std::cout << "Usage: path <from> <to>\n";
            else graph->shortest_path(from - 1, to - 1);

        } else if (command == "dist") {
            int from;
            if (!(in >> from)) std::cout << "Usage: dist <from>\n";
            else graph->bellman_ford(from - 1);

        } else if (command == "mst") {
            graph->kruskal();

        } else if (command == "weight") {
            int u, v;
            if (!(in >> u >> v)) std::cout << "Usage: weight <u> <v>\n";
            else std::cout << graph->get_weight(u - 1, v - 1) << '\n';

        } else if (command == "is_edge") {
            int u, v;
            if (!(in >> u >> v)) std::cout << "Usage: is_edge <u> <v>\n";
            else std::cout << (graph->is_edge(u - 1, v - 1) ? "true" : "false") << '\n';

        } else {
            std::cout << "Unknown command: " << command << " (type 'help')\n";
        }
    }
    return 0;
}
