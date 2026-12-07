#include "factorial.hpp"

#include <unordered_set>
#include <vector>
#include <queue>
#include <limits>
#include <stdexcept>

int dijkstra(const Graph& graph, int start, int end) {
    if (graph.find(start) == graph.end() || graph.find(end) == graph.end()) {
        return -1;
    }
    if (start == end) {
        return 0;
    }

    const int INF = std::numeric_limits<int>::max();
    std::unordered_map<int, int> distances;
    for (const auto& [node, _] : graph) {
        distances[node] = INF;
    }
    distances[start] = 0;

    using State = std::pair<int, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    pq.push({0, start});

    std::unordered_set<int> visited;

    while (!pq.empty()) {
        auto [current_dist, current_node] = pq.top();
        pq.pop();

        if (visited.count(current_node)) {
            continue;
        }
        visited.insert(current_node);

        if (current_node == end) {
            return current_dist;
        }

        auto it = graph.find(current_node);
        if (it == graph.end()) {
            continue;
        }

        for (const auto& [neighbor, weight] : it->second) {
            if (weight < 0) {
                throw std::invalid_argument("Dijkstra's algorithm requires non-negative edge weights.");
            }
            if (!visited.count(neighbor)) {
                int new_dist = current_dist + weight;
                int old_dist = distances.count(neighbor) ? distances[neighbor] : INF;
                if (new_dist < old_dist) {
                    distances[neighbor] = new_dist;
                    pq.push({new_dist, neighbor});
                }
            }
        }
    }

    return -1;
}