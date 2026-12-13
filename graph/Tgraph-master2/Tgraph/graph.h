#ifndef GRAPH_H
#define GRAPH_H

#include <iosfwd>
#include <string>
#include <vector>

// ребро или дуга
struct Edge {
    int to;      // индекс вершины
    int weight;  // вес ребра
};

// остовное дерево
struct MSTEdge {
    int u, v, w; // индексы концов и вес
};

struct MSTResult {
    std::vector<MSTEdge> edges;
    long long total_weight = 0;
    bool connected = false; // удалось ли построить дерево из всех вершин
};

class Graph {
public:
    explicit Graph(bool directed = false);             // пустой граф
    Graph(const char* filename, bool directed = false); // граф из файла

    int size() const;        // число вершин
    bool directed() const;   // true — орграф
    int get_weight(int v1, int v2) const; // вес ребра или -1, если его нет
    bool is_edge(int v1, int v2) const;

    void add_vertex(int number);                    // добавить вершину с номером number
    void add_edge(int v1, int v2, int w);           // добавить ребро по индексам 0..n-1
    void add_edge_by_number(int v1, int v2, int w); // добавить ребро по номерам 1..n
    void remove_vertex(int v);                      // удалить вершину по индексу
    void remove_edge(int v1, int v2);               // удалить ребро по индексам

    void list_of_vertices() const;             // вывести все вершины
    void list_of_edges() const;                // вывести все рёбра
    void list_of_edges(int v) const;           // рёбра вершины v (номер с 1)
    void save_to_file(const char* filename) const;

    void shortest_path(int from, int to) const;       // индексы 0..n-1
    void bellman_ford(int start) const;               // расстояния от вершины start
    void kruskal() const;                             // минимальное остовное дерево
    bool has_negative_cycle() const;
    std::vector<std::vector<int>> strongly_connected_components() const;

    void print_report(std::ostream& out) const; // отчёт в формате ans_bpg_*.txt

private:
    std::vector<std::vector<Edge>> adj; // adj[v] — список рёбер исходящих из v
    int vertex_count;                   // число вершин
    bool type;                          // true — орграф, false — неориентированный

    // чтение трёх поддерживаемых форматов
    void read_matrix(std::istream& in, int n);
    void read_edges(std::istream& in);
    void read_adjacency_lists(std::istream& in, int n);

    // вспомогательные алгоритмы
    std::vector<std::vector<int>> connected_components() const; // слабая связность
    void bellman_ford_distances(int start, std::vector<long long>& d,
                                std::vector<int>& parent) const;
    std::vector<int> backtrack_path(int from, int to,
                                    const std::vector<int>& parent) const;
    MSTResult minimum_spanning_tree() const;

    void dfs_order(int u, const std::vector<std::vector<int>>& g,
                   std::vector<bool>& used, std::vector<int>& order) const;
    void dfs_collect(int u, const std::vector<std::vector<int>>& g,
                     std::vector<bool>& used, std::vector<int>& component) const;

    // печать отдельных частей отчёта
    void print_components(std::ostream& out,
                          const std::vector<std::vector<int>>& components) const;
    void print_distances(std::ostream& out,
                         const std::vector<std::vector<long long>>& distances) const;
    void print_paths(std::ostream& out,
                     const std::vector<std::vector<std::vector<int>>>& paths) const;
    void print_spanning_tree(std::ostream& out) const;
};

#endif
