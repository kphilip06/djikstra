#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include "../src/factorial.hpp"

#include <random>
#include <algorithm>

// Helper to build a directed ring + random edges in O(V + E) time
static Graph generate_ring_graph(int num_nodes, int edges_per_node, std::mt19937& rng) {
    Graph graph;
    graph.reserve(num_nodes + 1);

    std::uniform_int_distribution<int> node_dist(0, num_nodes - 1);
    std::uniform_int_distribution<int> weight_dist(1, 100);

    for (int u = 0; u < num_nodes; ++u) {
        graph[u][(u + 1) % num_nodes] = weight_dist(rng);
    }

    int extra_edges = std::max(0, edges_per_node - 1);
    for (int u = 0; u < num_nodes; ++u) {
        for (int e = 0; e < extra_edges; ++e) {
            int v = node_dist(rng);
            if (u != v) {
                graph[u][v] = weight_dist(rng);
            }
        }
    }
    return graph;
}

// ==========================================
// 1. UNIT TESTS (Correctness)
// ==========================================

TEST_CASE("Dijkstra finds shortest paths on sample directed graph", "[dijkstra][unit]") {
    Graph sample_graph = {
        {1, {{2, 1}, {3, 4}}},
        {2, {{3, 2}, {4, 5}}},
        {3, {{5, 9}}},
        {4, {{5, 6}}},
        {5, {}}
    };

    REQUIRE(dijkstra(sample_graph, 1, 2) == 1);
    REQUIRE(dijkstra(sample_graph, 1, 5) == 12);
    REQUIRE(dijkstra(sample_graph, 3, 5) == 9);
    REQUIRE(dijkstra(sample_graph, 1, -1) == -1);
    REQUIRE(dijkstra(sample_graph, 2, 1) == -1);
}

TEST_CASE("Dijkstra handles edge cases", "[dijkstra][unit]") {
    Graph g = {
        {0, {{1, 5}}},
        {1, {}},
        {2, {}}
    };

    SECTION("Start equals end returns 0") {
        REQUIRE(dijkstra(g, 0, 0) == 0);
    }

    SECTION("Disconnected node returns -1") {
        REQUIRE(dijkstra(g, 0, 2) == -1);
    }

    SECTION("Negative edge weights throw invalid_argument") {
        Graph neg_graph = {
            {0, {{1, -3}}},
            {1, {}}
        };
        REQUIRE_THROWS_AS(dijkstra(neg_graph, 0, 1), std::invalid_argument);
    }
}

// ==========================================
// 2. BENCHMARKS (Performance)
// ==========================================

TEST_CASE("Dijkstra performance benchmarks", "[dijkstra][benchmark]") {
    std::mt19937 rng(42);
    std::vector<int> node_counts = {1000, 10000, 100000, 500000, 1000000};
    std::vector<int> densities = {2, 8};

    for (int deg : densities) {
        for (int n : node_counts) {
            // Setup happens OUTSIDE the BENCHMARK macro so it isn't timed
            Graph g = generate_ring_graph(n, deg, rng);
            int unreachable_target = n;
            g[unreachable_target] = {};

            std::uniform_int_distribution<int> pair_dist(0, n - 1);

            std::string label_worst = "Worst Case | deg=" + std::to_string(deg) + " | V=" + std::to_string(n);
            BENCHMARK(label_worst.c_str()) {
                return dijkstra(g, 0, unreachable_target);
            };

            std::string label_rand = "Random Pair | deg=" + std::to_string(deg) + " | V=" + std::to_string(n);
            BENCHMARK(label_rand.c_str()) {
                return dijkstra(g, pair_dist(rng), pair_dist(rng));
            };
        }
    }
}
