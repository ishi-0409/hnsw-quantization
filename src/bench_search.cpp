#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "../third-party/hnswlib/hnswlib/hnswlib.h"
#include "../include/perf_control.h"
#include "../include/sample_data.h"

// 使い方: bench_search [ef]   (ef 省略時は hnswlib のデフォルト 10)
int main(int argc, char** argv) {
    size_t ef = 10;
    if (argc > 2) {
        std::cerr << "usage: " << argv[0] << " [ef]\n";
        return 1;
    }
    if (argc == 2) {
        char* end = nullptr;
        const long v = std::strtol(argv[1], &end, 10);
        if (*argv[1] == '\0' || *end != '\0' || v <= 0) {
            std::cerr << "invalid ef: " << argv[1] << " (正の整数を指定)\n";
            return 1;
        }
        ef = static_cast<size_t>(v);
    }

    perf_control::PerfControl perf;  // perf 無しで実行した場合は何もしない

    hnswlib::L2Space space(sample_data::dim);
    hnswlib::HierarchicalNSW<float> index(&space, sample_data::index_path);
    index.setEf(ef);  // 検索時の候補リストの大きさ (実際は max(ef, k) が使われる)

    // クエリ = 登録データ自身 (sample_search.cpp と同じ)
    const std::vector<float> data = sample_data::generate();

    int correct = 0;
    // ---- 計測区間: 検索ループのみ ----
    perf.enable();
    const auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < sample_data::max_elements; ++i) {
        auto result = index.searchKnn(data.data() + i * sample_data::dim, 1);
        if (result.top().second == static_cast<hnswlib::labeltype>(i)) ++correct;
    }
    const auto end = std::chrono::steady_clock::now();
    perf.disable();
    // ---------------------------------

    const double sec = std::chrono::duration<double>(end - start).count();
    const float recall = static_cast<float>(correct) / sample_data::max_elements;
    std::cout << "perf control: " << (perf.active() ? "on" : "off") << "\n";
    std::cout << "ef: " << ef << "\n";
    std::cout << "Recall: " << recall << "\n";
    std::cout << "Search time: " << sec << " s\n";
    std::cout << "QPS: " << sample_data::max_elements / sec << "\n";
    return 0;
}
