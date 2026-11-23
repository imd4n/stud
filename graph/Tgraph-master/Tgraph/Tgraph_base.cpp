// Интерактивный CLI для базовой части (вариант 1c 2a 3b 4a).
// Собирается в отдельный бинарник Tgraph_cli:
//   g++ -std=c++17 -O2 -Wall -Wextra graph.cpp Tgraph_base.cpp -o Tgraph_cli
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

// Разбор необязательного аргумента U/D; по умолчанию — неориентированный.
bool parse_type(std::istringstream& iss) {
    std::string t;
    if (iss >> t) {
        if (t == "D" || t == "d") return true;
    }
    return false;
}

} // namespace

int main() {
    std::unique_ptr<Graph> g;
    std::string line;

    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) break;
        std::istringstream iss(line);
        std::string cmd;
        if (!(iss >> cmd)) continue;

        if (cmd == "quit" || cmd == "exit") break;

        if (cmd == "help") {
            print_help();
            continue;
        }

        if (cmd == "new") {
            g.reset(new Graph(parse_type(iss)));
            std::cout << "Empty " << (g->directed() ? "directed" : "undirected")
                      << " graph created.\n";
            continue;
        }

        if (cmd == "load") {
            std::string file;
            if (!(iss >> file)) {
                std::cout << "Usage: load <file> [U|D]\n";
                continue;
            }
            g.reset(new Graph(file.c_str(), parse_type(iss)));
            std::cout << "Loaded graph with " << g->size() << " vertices.\n";
            continue;
        }

        // Остальные команды требуют графа.
        if (!g) {
            std::cout << "No graph. Use 'new' or 'load' first.\n";
            continue;
        }

        if (cmd == "save") {
            std::string file;
            if (!(iss >> file)) std::cout << "Usage: save <file>\n";
            else g->save_to_file(file.c_str());
        } else if (cmd == "add_vertex") {
            int num;
            if (!(iss >> num)) std::cout << "Usage: add_vertex <num>\n";
            else g->add_vertex(num);
        } else if (cmd == "add_edge") {
            int u, v, w;
            if (!(iss >> u >> v >> w)) std::cout << "Usage: add_edge <u> <v> <w>\n";
            else g->add_edge_by_number(u, v, w);
        } else if (cmd == "remove_vertex") {
            int num;
            if (!(iss >> num)) std::cout << "Usage: remove_vertex <num>\n";
            else g->remove_vertex(num - 1);
        } else if (cmd == "remove_edge") {
            int u, v;
            if (!(iss >> u >> v)) std::cout << "Usage: remove_edge <u> <v>\n";
            else g->remove_edge(u - 1, v - 1);
        } else if (cmd == "vertices") {
            g->list_of_vertices();
        } else if (cmd == "edges") {
            int v;
            if (iss >> v) g->list_of_edges(v);
            else g->list_of_edges();
        } else if (cmd == "connected" || cmd == "components") {
            g->print_report(std::cout);
        } else if (cmd == "scc") {
            std::vector<std::vector<int>> comps = g->strongly_connected_components();
            for (const std::vector<int>& c : comps) {
                std::cout << '[';
                for (size_t i = 0; i < c.size(); ++i) {
                    if (i) std::cout << ", ";
                    std::cout << c[i];
                }
                std::cout << "]\n";
            }
        } else if (cmd == "path") {
            int from, to;
            if (!(iss >> from >> to)) std::cout << "Usage: path <from> <to>\n";
            else g->shortest_path(from - 1, to - 1);
        } else if (cmd == "dist") {
            int from;
            if (!(iss >> from)) std::cout << "Usage: dist <from>\n";
            else g->bellman_ford(from - 1);
        } else if (cmd == "mst") {
            g->kruskal();
        } else if (cmd == "weight") {
            int u, v;
            if (!(iss >> u >> v)) std::cout << "Usage: weight <u> <v>\n";
            else std::cout << g->get_weight(u - 1, v - 1) << '\n';
        } else if (cmd == "is_edge") {
            int u, v;
            if (!(iss >> u >> v)) std::cout << "Usage: is_edge <u> <v>\n";
            else std::cout << (g->is_edge(u - 1, v - 1) ? "true" : "false") << '\n';
        } else {
            std::cout << "Unknown command: " << cmd << " (type 'help')\n";
        }
    }
    return 0;
}