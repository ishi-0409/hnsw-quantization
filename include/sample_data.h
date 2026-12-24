#pragma once

#include <random>
#include <string>
#include <vector>

// build_index / bench_search で共有するパラメータとデータ生成
namespace sample_data {

constexpr int dim = 16;               // Dimension of the elements
constexpr int max_elements = 10000;   // Maximum number of elements
constexpr int M = 16;                 // Graph degree (affects memory consumption)
constexpr int ef_construction = 200;  // Build speed / quality tradeoff

// リポジトリ直下から実行する前提
inline const std::string index_path = "indexes/hnsw.bin";

// sample_search.cpp と同一のデータ (seed 47, uniform [0,1))
inline std::vector<float> generate() {
    std::mt19937 rng;
    rng.seed(47);
    std::uniform_real_distribution<> distrib_real;
    std::vector<float> data(static_cast<size_t>(dim) * max_elements);
    for (auto& v : data) {
        v = distrib_real(rng);
    }
    return data;
}

}  // namespace sample_data
