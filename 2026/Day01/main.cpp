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

static constexpr std::size_t heap_max_capacity = 3;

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

struct HighestCount {
    bool operator()(const std::pair<int32_t, int32_t>& lhs, const std::pair<int32_t, int32_t>& rhs) const {
        return lhs.second < rhs.second;
    }
};

template<typename Heap, typename Pred>
void consider(Heap& heap, const std::pair<int32_t, int32_t>& id_and_count, Pred pred) {
    if (heap.size() < heap_max_capacity) {
        heap.push(id_and_count);
    }
    else {
        assert(heap.size() == heap_max_capacity);

        const auto& top = heap.top();
        if (pred(id_and_count, top)) {
            heap.pop();
            heap.push(id_and_count);
        }
    }
}

const std::pair<int32_t, int32_t> FindMultiplicativeProductOfThreeMostAndLeastFrequentNumbers(const std::vector<int32_t>& ids) {
    std::unordered_map<int32_t, int32_t> id_count;
    id_count.reserve(ids.size());

    std::priority_queue<std::pair<int32_t, int32_t>, std::vector<std::pair<int32_t, int32_t>>, LowestCount> min_heap;
    std::priority_queue<std::pair<int32_t, int32_t>, std::vector<std::pair<int32_t, int32_t>>, HighestCount> max_heap; 

    // Iterating by copy for 4 byte here is not an issue and actually can be faster than ref/ptr which is also 4 bytes at minimum
    for (const int32_t id : ids) {
        ++id_count[id];
    }

    for (const auto& id_and_count : id_count) {
        consider(min_heap, id_and_count, LowestCount{});
        consider(max_heap, id_and_count, HighestCount{});
    }

    // priority_queue has no iterators; drain it to multiply the three ids.
    int32_t most_freq_result = 1;
    while (!min_heap.empty()) {
        most_freq_result *= min_heap.top().first;
        min_heap.pop();
    }

    int32_t least_freq_result = 1;
    while (!max_heap.empty()) {
        least_freq_result *= max_heap.top().first;
        max_heap.pop();
    }

    return std::make_pair(most_freq_result, least_freq_result);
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
    // 2. Function that iterates through the vector of ints and updates our hashmap and the min heap then returns the multiplicative product of the three most and least frequent numbers

    // Time: O(N) | Space: O(N)
    const std::vector<int32_t> ids = ParseInputFile(argv[1]);

    // Time: O(N) + O(U log K) where U is number of unique ids and K is 3 in this case.
    // Space: O(U) for the hashmap + O(K) for the heaps
    const auto& res = FindMultiplicativeProductOfThreeMostAndLeastFrequentNumbers(ids);
    std::cout << res.first << " " << res.second << std::endl;

    // We could get rid of vector entirely to reduce space to just O(U) but I like to have clean input, besides we still MUST spend O(N) time reading the file anyways.

    return EXIT_SUCCESS;
}