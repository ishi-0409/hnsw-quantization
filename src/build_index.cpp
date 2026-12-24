#include <iostream>
#include <vector>

#include "../third-party/hnswlib/hnswlib/hnswlib.h"
#include "../include/sample_data.h"

int main() {
    hnswlib::L2Space space(sample_data::dim);
    hnswlib::HierarchicalNSW<float> index(
        &space,
        sample_data::max_elements,
        sample_data::M,
        sample_data::ef_construction);

    const std::vector<float> data = sample_data::generate();
    for (int i = 0; i < sample_data::max_elements; ++i) {
        index.addPoint(data.data() + i * sample_data::dim, i);
    }

    index.saveIndex(sample_data::index_path);
    std::cout << "saved: " << sample_data::index_path << "\n";
    return 0;
}
