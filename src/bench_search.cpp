#include <iostream>
#include <vector>

#include "../third-party/hnswlib/hnswlib/hnswlib.h"
#include "../include/sample_data.h"

int main() {
    hnswlib::L2Space space(sample_data::dim);

    // Deserialize index
    hnswlib::HierarchicalNSW<float> index(&space, sample_data::index_path);

    // Query the elements for themselves and measure recall
    const std::vector<float> data = sample_data::generate();
    int correct = 0;
    for (int i = 0; i < sample_data::max_elements; ++i) {
        auto result = index.searchKnn(data.data() + i * sample_data::dim, 1);
        hnswlib::labeltype label = result.top().second;
        if (label == static_cast<hnswlib::labeltype>(i)) ++correct;
    }
    const float recall = static_cast<float>(correct) / sample_data::max_elements;
    std::cout << "Recall: " << recall << "\n";
    return 0;
}
