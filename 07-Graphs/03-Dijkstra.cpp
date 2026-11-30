#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

struct Edge {
  int to;
  std::uint64_t weight;
};

struct ShortestPaths {
  std::vector<std::optional<std::uint64_t>> distances;
  std::vector<std::optional<int>> parents;
};

ShortestPaths dijkstra(const std::vector<std::vector<Edge>> &graph, int start) {
  ShortestPaths paths;
  paths.distances.resize(graph.size());
  paths.parents.resize(graph.size());

  using Entry = std::pair<std::uint64_t, int>;
  std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> queue;
  paths.distances[start] = 0;
  queue.emplace(0, start);

  while (!queue.empty()) {
    const auto [distance, vertex] = queue.top();
    queue.pop();

    if (paths.distances[vertex] != distance)
      continue;

    for (const Edge &edge : graph[vertex]) {
      if (edge.weight > std::numeric_limits<std::uint64_t>::max() - distance)
        continue;

      const auto candidate = distance + edge.weight;
      auto &best = paths.distances[edge.to];
      if (!best || candidate < *best) {
        best = candidate;
        paths.parents[edge.to] = vertex;
        queue.emplace(candidate, edge.to);
      }
    }
  }

  return paths;
}

int main() {
  const std::vector<std::vector<Edge>> graph = {
      {{1, 5}, {2, 1}}, {{3, 0}}, {{1, 2}, {3, 7}}, {}, {}};

  const auto paths = dijkstra(graph, 0);
  for (int vertex = 0; vertex < graph.size(); ++vertex) {
    std::cout << "0 -> " << vertex << ": ";
    
    if (paths.distances[vertex])
      std::cout << *paths.distances[vertex] << '\n';
    else
      std::cout << "INF\n";
  }
}
