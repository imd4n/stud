#include <fstream>
#include <iostream>
#include <string>

#include "graph.h"

int main(int argc, char* argv[]) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string input_file;
    std::string output_file;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-o" && i + 1 < argc) {
            output_file = argv[++i];
        } else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "Unknown option: " << arg << '\n';
            return 1;
        } else if (input_file.empty()) {
            input_file = arg;
        }
    }

    if (input_file.empty()) {
        if (argc > 1) {
            std::cerr << "Usage: Tgraph <input_file> [-o output_file]\n";
            return 1;
        }
        std::cout << "Input file: ";
        if (!(std::cin >> input_file)) return 1;
    }

    // тип графа задаётся в файле, по дефолту Unordered
    Graph graph(input_file.c_str(), false);

    if (output_file.empty()) {
        graph.print_report(std::cout);
    } else {
        std::ofstream out(output_file);
        if (!out) {
            std::cerr << "Cannot create output file: " << output_file << '\n';
            return 1;
        }
        graph.print_report(out);
    }
    return 0;
}
