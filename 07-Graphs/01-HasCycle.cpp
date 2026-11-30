#include <iostream>
#include <stack>
#include <vector>

bool hasCycle(const std::vector<std::vector<int>> &graph) {
  std::vector<bool> visited(graph.size(), false);
  std::stack<std::pair<int, int>> vertices;
  const int noParent = graph.size();

  for (int start = 0, end = graph.size(); start < end; ++start) {
    if (visited[start])
      continue;

    visited[start] = true;
    vertices.emplace(start, noParent);

    while (!vertices.empty()) {
      const auto [vertex, parent] = vertices.top();
      vertices.pop();

      for (auto neighbor : graph[vertex]) {
        if (neighbor == parent)
          continue;

        if (visited[neighbor])
          return true;

        visited[neighbor] = true;
        vertices.emplace(neighbor, vertex);
      }
    }
  }

  return false;
}

int main() {
  std::cout << hasCycle({{1}, {0, 2}, {1}}) << '\n';
  std::cout << hasCycle({{1, 2}, {0, 2}, {0, 1}}) << '\n';
  std::cout << hasCycle({{}, {2, 3}, {1, 3}, {1, 2}}) << '\n';
}
