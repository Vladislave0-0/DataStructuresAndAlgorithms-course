#include <iostream>
#include <queue>
#include <utility>
#include <vector>

bool isTree(const std::vector<std::vector<int>> &graph) {
  if (graph.empty())
    return false;

  std::vector<bool> visited(graph.size(), false);
  std::queue<std::pair<int, int>> vertices;
  const int noParent = graph.size();
  int visitedCount = 1;

  visited[0] = true;
  vertices.emplace(0, noParent);

  while (!vertices.empty()) {
    const auto [vertex, parent] = vertices.front();
    vertices.pop();

    for (int neighbor : graph[vertex]) {
      if (neighbor == parent)
        continue;

      if (visited[neighbor])
        return false;

      visited[neighbor] = true;
      ++visitedCount;
      vertices.emplace(neighbor, vertex);
    }
  }

  return visitedCount == graph.size();
}

int main() {
  std::cout << isTree({{1}, {0, 2}, {1}}) << '\n';
  std::cout << isTree({{1, 2}, {0, 2}, {0, 1}}) << '\n';
  std::cout << isTree({{1}, {0}, {}}) << '\n';
  std::cout << isTree({{}}) << '\n';
}
