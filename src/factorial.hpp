#pragma once

#include <unordered_map>

using Graph = std::unordered_map<int, std::unordered_map<int, int>>;

int dijkstra(const Graph& graph, int start, int end);
