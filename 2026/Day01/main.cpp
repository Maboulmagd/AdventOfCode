#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include <cassert>

static constexpr std::size_t min_heap_max_capacity = 3;

const std::vector<int32_t> ParseInputFile(const std::filesystem::path& input_file) {
    std::vector<int32_t> ids;
    std::ifstream file(input_file);
    std::string line;
    while (std::getline(file, line)) {
        ids.push_back(std::stoi(line));
    }
    return ids;
}

// priority_queue keeps the element that compares greatest on top.
// Treating a higher count as "less" makes the lowest count the top element.
struct LowestCount {
    bool operator()(const std::pair<int32_t, int32_t>& lhs, const std::pair<int32_t, int32_t>& rhs) const {
        return lhs.second > rhs.second;
    }
};

const int32_t FindMultiplicativeProductOfThreeMostFrequentNumbers(const std::vector<int32_t>& ids) {
    std::unordered_map<int32_t, int32_t> id_count;
    id_count.reserve(ids.size());

    std::priority_queue<std::pair<int32_t, int32_t>, std::vector<std::pair<int32_t, int32_t>>, LowestCount> min_heap;

    // Iterating by copy for 4 byte here is not an issue and actually can be faster than ref/ptr which is also 4 bytes at minimum
    for (const int32_t id : ids) {
        ++id_count[id];
    }

    for (const auto& id_and_count : id_count) {
        if (min_heap.size() < min_heap_max_capacity) {
            min_heap.push(id_and_count);
        }
        else {
            assert(min_heap.size() == min_heap_max_capacity);
    
            const auto& top = min_heap.top();
            if (top.second < id_and_count.second) {
                min_heap.pop();
                min_heap.push(id_and_count);
            }
        }    
    }

    // priority_queue has no iterators; drain it to multiply the three ids.
    int32_t result = 1;
    while (!min_heap.empty()) {
        result *= min_heap.top().first;
        min_heap.pop();
    }
    return result;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {// Need at least program name and input file
        std::cerr << "Usage: " << argv[0] << " <input file>" << std::endl;
        return EXIT_FAILURE;
    }

    // We want to open the file, seek to beginning, read the file line by line and add convert each line from string to int
    // Then we want to push a pair <int, count> into a min queue of size 3 such that the top of the queue is the smallest number
    // and the count is the number of times the number appears in the file

    // We will also need a hashmap to keep track of number and count is appears in the file so far
    // Then as we iterate through the parsed vector of ints, we can update the hashmap (increment count)
    // And check if count is greater than the top of the min heap (smallest number)
    // If it is, we pop the top of the min heap and push the new number and count into the min heap
    // If it is not, we do nothing

    // Goal is read input from file and process it to find the multiplicative product of the three most frequent numbers
    // I think 2 functions needed for this:
    // 1. Function that parses the file and convert each line to an int, push into vector of ints.
    // 2. Function that iterates through the vector of ints and updates our hashmap and the min heap then returns the multiplicative product of the three most frequent numbers

    const std::vector<int32_t> ids = ParseInputFile(argv[1]);
    const int32_t product = FindMultiplicativeProductOfThreeMostFrequentNumbers(ids);
    std::cout << product << std::endl;

    return EXIT_SUCCESS;
}