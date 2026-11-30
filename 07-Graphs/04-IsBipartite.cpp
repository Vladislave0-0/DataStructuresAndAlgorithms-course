#include <iostream>
#include <queue>
#include <vector>

bool isBipartite(const std::vector<std::vector<int>> &graph) {
  const int uncolored = -1;
  std::vector<int> colors(graph.size(), uncolored);
  std::queue<int> vertices;

  for (int start = 0; start < graph.size(); ++start) {
    if (colors[start] != uncolored)
      continue;

    colors[start] = 0;
    vertices.push(start);

    while (!vertices.empty()) {
      const auto vertex = vertices.front();
      vertices.pop();

      for (int neighbor : graph[vertex]) {
        if (colors[neighbor] == uncolored) {
          colors[neighbor] = 1 - colors[vertex];
          vertices.push(neighbor);
        } else if (colors[neighbor] == colors[vertex]) {
          return false;
        }
      }
    }
  }

  return true;
}

int main() {
  std::cout << isBipartite({{1, 3}, {0, 2}, {1, 3}, {0, 2}}) << '\n';
  std::cout << isBipartite({{}, {2, 3}, {1, 3}, {1, 2}}) << '\n';
  std::cout << isBipartite({{0}}) << '\n';
}
