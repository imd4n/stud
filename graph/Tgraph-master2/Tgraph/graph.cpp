#include "graph.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <sstream>

namespace {

// «Бесконечность» для расстояний.
const long long INF = std::numeric_limits<long long>::max() / 4;

// Разбить строку на слова по пробелам.
std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> words;
    std::istringstream in(line);
    std::string word;
    while (in >> word) words.push_back(word);
    return words;
}

// Проверить, что все слова — целые числа (так узнаём строку матрицы).
bool are_numbers(const std::vector<std::string>& words) {
    for (const std::string& word : words) {
        size_t i = (!word.empty() && word[0] == '-') ? 1 : 0;
        if (i == word.size()) return false;
        for (; i < word.size(); ++i) {
            if (!std::isdigit(static_cast<unsigned char>(word[i]))) return false;
        }
    }
    return true;
}

bool is_matrix_line(const std::string& line, int n) {
    std::vector<std::string> words = split(line);
    return static_cast<int>(words.size()) == n && are_numbers(words);
}

// Система непересекающихся множеств для алгоритма Краскала.
class DisjointSet {
public:
    explicit DisjointSet(int n) : parent(n) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // сжатие пути
            x = parent[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false; // уже в одном дереве
        parent[a] = b;
        return true;
    }

private:
    std::vector<int> parent;
};

} // namespace

// ---------------------------------------------------------------------------
// Создание и базовые операции
// ---------------------------------------------------------------------------

Graph::Graph(bool directed) : vertex_count(0), type(directed) {}

Graph::Graph(const char* filename, bool directed) : vertex_count(0), type(directed) {
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "Cannot open file: " << filename << '\n';
        return;
    }

    // Первая строка: "n U" / "n D" в новом формате или просто "n".
    std::string first_line;
    std::getline(in, first_line);
    std::vector<std::string> header = split(first_line);

    int n = 0;
    if (!header.empty()) std::istringstream(header[0]) >> n;
    if (header.size() > 1) {
        char t = header[1][0];
        if (t == 'D' || t == 'd') type = true;
        if (t == 'U' || t == 'u') type = false;
    }
    if (n <= 0) {
        std::cerr << "Invalid first line in file: " << filename << '\n';
        return;
    }

    // Читаем остаток файла и смотрим на его первую строку, чтобы понять формат.
    std::vector<std::string> lines;
    std::string rest;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
        rest += line + '\n';
    }

    std::istringstream data(rest);
    if (!lines.empty() && lines[0].find(':') != std::string::npos) {
        read_adjacency_lists(data, n);   // "2:5 3:1"
    } else if (!lines.empty() && is_matrix_line(lines[0], n)) {
        read_matrix(data, n);            // n чисел в строке
    } else {
        read_edges(data);                // тройки "u v w"
    }
}

int Graph::size() const { return vertex_count; }

bool Graph::directed() const { return type; }

void Graph::add_vertex(int /*number*/) {
    adj.push_back({});
    vertex_count = static_cast<int>(adj.size());
}

void Graph::add_edge(int v1, int v2, int w) {
    if (v1 < 0 || v1 >= vertex_count || v2 < 0 || v2 >= vertex_count) return;

    adj[v1].push_back({v2, w});
    if (!type && v1 != v2) adj[v2].push_back({v1, w}); // ребро в обе стороны
}

void Graph::add_edge_by_number(int v1, int v2, int w) {
    add_edge(v1 - 1, v2 - 1, w);
}

void Graph::remove_vertex(int v) {
    if (v < 0 || v >= vertex_count) return;

    adj.erase(adj.begin() + v);
    --vertex_count;
    for (std::vector<Edge>& list : adj) {
        // Удаляем ссылки на удалённую вершину и сдвигаем остальные индексы.
        list.erase(std::remove_if(list.begin(), list.end(),
                                  [v](const Edge& e) { return e.to == v; }),
                   list.end());
        for (Edge& e : list) {
            if (e.to > v) --e.to;
        }
    }
}

void Graph::remove_edge(int v1, int v2) {
    if (v1 < 0 || v1 >= vertex_count || v2 < 0 || v2 >= vertex_count) return;

    auto erase_to = [](std::vector<Edge>& list, int v) {
        list.erase(std::remove_if(list.begin(), list.end(),
                                  [v](const Edge& e) { return e.to == v; }),
                   list.end());
    };

    erase_to(adj[v1], v2);
    if (!type && v1 != v2) erase_to(adj[v2], v1);
}

int Graph::get_weight(int v1, int v2) const {
    if (v1 < 0 || v1 >= vertex_count || v2 < 0 || v2 >= vertex_count) return -1;
    for (const Edge& e : adj[v1]) {
        if (e.to == v2) return e.weight;
    }
    return -1;
}

bool Graph::is_edge(int v1, int v2) const {
    return get_weight(v1, v2) != -1;
}

void Graph::list_of_vertices() const {
    std::cout << "Vertices (" << vertex_count << "):";
    for (int i = 0; i < vertex_count; ++i) std::cout << ' ' << i + 1;
    std::cout << '\n';
}

void Graph::list_of_edges() const {
    for (int i = 0; i < vertex_count; ++i) {
        std::cout << "Vertex " << i + 1 << ": ";
        for (const Edge& e : adj[i]) {
            std::cout << "(" << e.to + 1 << "," << e.weight << ") ";
        }
        std::cout << '\n';
    }
}

void Graph::list_of_edges(int v) const {
    if (v < 1 || v > vertex_count) return;
    std::cout << "Vertex " << v << ": ";
    for (const Edge& e : adj[v - 1]) {
        std::cout << "(" << e.to + 1 << "," << e.weight << ") ";
    }
    std::cout << '\n';
}

// ---------------------------------------------------------------------------
// Чтение и запись файлов
// ---------------------------------------------------------------------------

void Graph::read_matrix(std::istream& in, int n) {
    // Матрица может быть несимметричной, поэтому сначала читаем её целиком.
    std::vector<std::vector<int>> m(n, std::vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) in >> m[i][j];
    }

    adj.assign(n, {});
    vertex_count = n;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (type) {
                if (m[i][j] != 0) adj[i].push_back({j, m[i][j]}); // дуга i -> j
            } else if (i < j) {
                int w = (m[i][j] != 0) ? m[i][j] : m[j][i];
                if (w != 0) add_edge(i, j, w); // ребро i -- j один раз
            }
        }
    }
}

void Graph::read_edges(std::istream& in) {
    adj.clear();
    vertex_count = 0;

    int u, v, w;
    while (in >> u >> v >> w) {
        int need = std::max(u, v); // вершины в файле пронумерованы с 1
        while (vertex_count < need) add_vertex(vertex_count);
        add_edge_by_number(u, v, w);
    }
}

void Graph::read_adjacency_lists(std::istream& in, int n) {
    adj.assign(n, {});
    vertex_count = n;

    std::string line;
    for (int i = 0; i < n && std::getline(in, line); ++i) {
        for (const std::string& token : split(line)) {
            size_t colon = token.find(':');
            if (colon == std::string::npos || colon == 0) continue;

            int v = std::stoi(token.substr(0, colon)) - 1;
            int w = std::stoi(token.substr(colon + 1));
            if (v < 0 || v >= n) continue;

            if (type) {
                adj[i].push_back({v, w});
            } else if (i < v) {
                add_edge(i, v, w); // чтобы не добавить ребро дважды
            }
        }
    }
}

void Graph::save_to_file(const char* filename) const {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Cannot create file: " << filename << '\n';
        return;
    }

    out << vertex_count << ' ' << (type ? 'D' : 'U') << '\n';

    // Сохраняем матрицу: 0 означает отсутствие ребра.
    std::vector<std::vector<int>> m(vertex_count, std::vector<int>(vertex_count, 0));
    for (int u = 0; u < vertex_count; ++u) {
        for (const Edge& e : adj[u]) m[u][e.to] = e.weight;
    }
    for (int i = 0; i < vertex_count; ++i) {
        for (int j = 0; j < vertex_count; ++j) {
            if (j) out << ' ';
            out << m[i][j];
        }
        out << '\n';
    }
}

// ---------------------------------------------------------------------------
// Компоненты связности
// ---------------------------------------------------------------------------

std::vector<std::vector<int>> Graph::connected_components() const {
    int n = vertex_count;

    // Список соседей без весов: рёбра в обе стороны, даже у орграфа
    // (слабая связность).
    std::vector<std::vector<int>> neighbours(n);
    for (int u = 0; u < n; ++u) {
        for (int v = u + 1; v < n; ++v) {
            if (is_edge(u, v) || is_edge(v, u)) {
                neighbours[u].push_back(v);
                neighbours[v].push_back(u);
            }
        }
    }

    std::vector<bool> used(n, false);
    std::vector<std::vector<int>> components;
    for (int start = 0; start < n; ++start) {
        if (used[start]) continue;

        std::vector<int> component;
        std::vector<int> stack = {start};
        used[start] = true;
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            component.push_back(u + 1); // номера вершин выводим с 1
            for (int v : neighbours[u]) {
                if (!used[v]) {
                    used[v] = true;
                    stack.push_back(v);
                }
            }
        }
        std::sort(component.begin(), component.end());
        components.push_back(component);
    }
    return components;
}

// ---------------------------------------------------------------------------
// Кратчайшие пути: Беллман–Форд
// ---------------------------------------------------------------------------

void Graph::bellman_ford_distances(int start, std::vector<long long>& d,
                                   std::vector<int>& parent) const {
    int n = vertex_count;
    d.assign(n, INF);
    parent.assign(n, -1);
    d[start] = 0;

    // n-1 проход по всем рёбрам: после каждого прохода длина пути
    // из не более k рёбер известна точно.
    for (int iter = 0; iter < n - 1; ++iter) {
        bool changed = false;
        for (int u = 0; u < n; ++u) {
            if (d[u] == INF) continue;
            for (const Edge& e : adj[u]) {
                if (d[e.to] > d[u] + e.weight) {
                    d[e.to] = d[u] + e.weight;
                    parent[e.to] = u;
                    changed = true;
                }
            }
        }
        if (!changed) break;
    }
}

// Идём от вершины to к start по массиву предков.
// Получаем путь в обратном порядке: to, ..., start.
std::vector<int> Graph::backtrack_path(int from, int to,
                                       const std::vector<int>& parent) const {
    std::vector<int> path;
    int cur = to;
    while (cur != -1 && static_cast<int>(path.size()) <= vertex_count) {
        path.push_back(cur + 1);
        if (cur == from) break;
        cur = parent[cur];
    }
    return path;
}

void Graph::shortest_path(int from, int to) const {
    if (from < 0 || from >= vertex_count || to < 0 || to >= vertex_count) return;

    std::vector<long long> d;
    std::vector<int> parent;
    bellman_ford_distances(from, d, parent);

    if (d[to] == INF) {
        std::cout << "No path from " << from + 1 << " to " << to + 1 << '\n';
        return;
    }

    std::vector<int> path = backtrack_path(from, to, parent);
    std::reverse(path.begin(), path.end());
    std::cout << "Shortest path " << from + 1 << " -> " << to + 1
              << ", length = " << d[to] << ": ";
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) std::cout << " -> ";
        std::cout << path[i];
    }
    std::cout << '\n';
}

void Graph::bellman_ford(int start) const {
    if (start < 0 || start >= vertex_count) return;

    std::vector<long long> d;
    std::vector<int> parent;
    bellman_ford_distances(start, d, parent);

    std::cout << "Bellman-Ford from vertex " << start << ":\n";
    for (int i = 0; i < vertex_count; ++i) {
        std::cout << i << ": "
                  << (d[i] == INF ? std::string("infinity") : std::to_string(d[i]))
                  << '\n';
    }
    if (has_negative_cycle()) {
        std::cout << "Warning: negative-weight cycle detected, "
                     "distances are unreliable.\n";
    }
}

bool Graph::has_negative_cycle() const {
    int n = vertex_count;

    // Фиктивный источник: все расстояния сразу равны 0, поэтому
    // проверяем ровно n проходов.
    std::vector<long long> d(n, 0);
    for (int iter = 0; iter < n; ++iter) {
        bool changed = false;
        for (int u = 0; u < n; ++u) {
            for (const Edge& e : adj[u]) {
                if (d[e.to] > d[u] + e.weight) {
                    d[e.to] = d[u] + e.weight;
                    changed = true;
                }
            }
        }
        if (!changed) return false;
        if (iter == n - 1) return true; // улучшение на n-м проходе => цикл
    }
    return false;
}

// ---------------------------------------------------------------------------
// Минимальное остовное дерево: Краскал
// ---------------------------------------------------------------------------

MSTResult Graph::minimum_spanning_tree() const {
    int n = vertex_count;
    MSTResult result;

    // Собираем все рёбра без учёта направлений.
    std::vector<MSTEdge> edges;
    for (int u = 0; u < n; ++u) {
        for (int v = u + 1; v < n; ++v) {
            int w1 = get_weight(u, v);
            int w2 = get_weight(v, u);
            int w = -1;
            if (w1 != -1 && w2 != -1) w = std::min(w1, w2);
            else if (w1 != -1) w = w1;
            else if (w2 != -1) w = w2;
            if (w != -1) edges.push_back({u, v, w});
        }
    }
    std::stable_sort(edges.begin(), edges.end(),
                     [](const MSTEdge& a, const MSTEdge& b) { return a.w < b.w; });

    // Берём рёбра по возрастанию веса, если они соединяют разные деревья.
    DisjointSet sets(n);
    for (const MSTEdge& e : edges) {
        if (!sets.unite(e.u, e.v)) continue;
        result.edges.push_back(e);
        result.total_weight += e.w;
        if (static_cast<int>(result.edges.size()) == n - 1) break;
    }
    result.connected = (static_cast<int>(result.edges.size()) == n - 1);
    return result;
}

void Graph::kruskal() const {
    MSTResult tree = minimum_spanning_tree();
    if (tree.edges.empty()) {
        std::cout << "Minimum spanning forest: no edges (graph has "
                  << vertex_count << " isolated vertices)\n";
        return;
    }

    std::cout << (tree.connected ? "Minimum spanning tree:\n"
                                 : "Graph is disconnected, minimum spanning forest:\n");
    for (const MSTEdge& e : tree.edges) {
        std::cout << "  " << e.u + 1 << " - " << e.v + 1 << " : " << e.w << '\n';
    }
    std::cout << "Total weight: " << tree.total_weight << '\n';
}

// ---------------------------------------------------------------------------
// Компоненты сильной связности (Косарайю)
// ---------------------------------------------------------------------------

void Graph::dfs_order(int u, const std::vector<std::vector<int>>& g,
                      std::vector<bool>& used, std::vector<int>& order) const {
    used[u] = true;
    for (int v : g[u]) {
        if (!used[v]) dfs_order(v, g, used, order);
    }
    order.push_back(u); // вершина добавлена после всех потомков
}

void Graph::dfs_collect(int u, const std::vector<std::vector<int>>& g,
                        std::vector<bool>& used, std::vector<int>& component) const {
    used[u] = true;
    component.push_back(u + 1);
    for (int v : g[u]) {
        if (!used[v]) dfs_collect(v, g, used, component);
    }
}

std::vector<std::vector<int>> Graph::strongly_connected_components() const {
    int n = vertex_count;
    std::vector<std::vector<int>> result;
    if (n == 0) return result;

    // Обычный граф и граф с обратными дугами.
    std::vector<std::vector<int>> g(n), reverse_g(n);
    for (int u = 0; u < n; ++u) {
        for (const Edge& e : adj[u]) {
            g[u].push_back(e.to);
            reverse_g[e.to].push_back(u);
        }
    }

    if (!type) {
        // Неориентированный граф: обычные компоненты связности.
        std::vector<bool> used(n, false);
        for (int start = 0; start < n; ++start) {
            if (used[start]) continue;
            std::vector<int> component;
            dfs_collect(start, g, used, component);
            std::sort(component.begin(), component.end());
            result.push_back(component);
        }
        return result;
    }

    // Первый DFS: запоминаем вершины в порядке выхода.
    std::vector<bool> used(n, false);
    std::vector<int> order;
    for (int start = 0; start < n; ++start) {
        if (!used[start]) dfs_order(start, g, used, order);
    }

    // Второй DFS: по обратным дугам, в обратном порядке выхода.
    std::fill(used.begin(), used.end(), false);
    for (int i = n - 1; i >= 0; --i) {
        int start = order[i];
        if (used[start]) continue;
        std::vector<int> component;
        dfs_collect(start, reverse_g, used, component);
        std::sort(component.begin(), component.end());
        result.push_back(component);
    }
    return result;
}

// ---------------------------------------------------------------------------
// Отчёт в формате ans_bpg_*.txt
// ---------------------------------------------------------------------------

void Graph::print_components(std::ostream& out,
                             const std::vector<std::vector<int>>& components) const {
    bool connected = (components.size() == 1);

    out << (type ? "Graph is directed.\n" : "Graph is undirected.\n");
    if (type) {
        out << (connected ? "Digraph is weakly connected\n"
                          : "Digraph is not connected\n");
    } else {
        out << (connected ? "Graph is connected\n" : "Graph is not connected\n");
    }
    out << '\n';

    out << (type ? "Weakly connected components:\n" : "Connected components:\n");
    for (const std::vector<int>& c : components) {
        out << '[';
        for (size_t i = 0; i < c.size(); ++i) {
            if (i) out << ", ";
            out << c[i];
        }
        out << "]\n";
    }
    out << '\n';
}

void Graph::print_distances(std::ostream& out,
                            const std::vector<std::vector<long long>>& distances) const {
    for (int s = 0; s < vertex_count; ++s) {
        out << "Shortest paths lengths from " << s + 1 << ":\n";
        for (int t = 0; t < vertex_count; ++t) {
            out << std::setw(3) << s + 1 << " - " << std::setw(3) << t + 1 << " : ";
            if (distances[s][t] == -1) out << "+Infinity";
            else out << distances[s][t];
            out << '\t';
        }
        out << "\n\n";
    }
}

void Graph::print_paths(std::ostream& out,
                        const std::vector<std::vector<std::vector<int>>>& paths) const {
    for (int s = 0; s < vertex_count; ++s) {
        if (s > 0) out << "\n\n";
        for (const std::vector<int>& path : paths[s]) {
            out << "Path from " << s + 1 << " to " << path.back() << ":\n";
            for (size_t k = 0; k < path.size(); ++k) {
                if (k) out << '-';
                out << path[k];
            }
            out << '\n';
        }
    }
    out << '\n';
}

void Graph::print_spanning_tree(std::ostream& out) const {
    MSTResult tree = minimum_spanning_tree();
    out << "Weight of minimum spanning tree: " << tree.total_weight << '\n';
    out << "Spanning tree:\n";
    for (size_t i = 0; i < tree.edges.size(); ++i) {
        if (i) out << '\n';
        out << tree.edges[i].u + 1 << '-' << tree.edges[i].v + 1
            << " : " << tree.edges[i].w;
    }
}

void Graph::print_report(std::ostream& out) const {
    int n = vertex_count;
    std::vector<std::vector<int>> components = connected_components();
    print_components(out, components);

    // Для каждой вершины один раз считаем расстояния и пути.
    // -1 в таблице означает, что путь не найден.
    std::vector<std::vector<long long>> distances(n, std::vector<long long>(n, -1));
    std::vector<std::vector<std::vector<int>>> paths(n);
    for (int s = 0; s < n; ++s) {
        std::vector<long long> d;
        std::vector<int> parent;
        bellman_ford_distances(s, d, parent);

        for (int t = 0; t < n; ++t) {
            if (d[t] == INF) continue;
            distances[s][t] = d[t];
            if (t == s) continue;

            std::vector<int> path = backtrack_path(s, t, parent);
            if (path.empty() || path.back() != s + 1) continue; // путь не восстановился
            std::reverse(path.begin(), path.end());
            paths[s].push_back(path);
        }
    }

    print_distances(out, distances);
    print_paths(out, paths);
    if (components.size() == 1) print_spanning_tree(out); // как в эталоне
}
