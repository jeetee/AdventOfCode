#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include <algorithm>
#include <execution>
#include <vector>
#include <unordered_map>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;
using std::vector;
using std::unordered_map;

static void logic(string fileName);

int main()
{
    cout << "Advent of Code 2026: 01\n";
    logic("01-example.txt"s);
    cout << endl;
    logic("01-input.txt"s);
    return 0;
}

static void logic(string fileName)
{
    cout << "Processing " << fileName << " file " << endl;
    std::ifstream input(fileName);

    unordered_map<uint, uint> id_count;
    for (string line; std::getline(input, line);) {
        cout << "." << std::flush; // Progress report
        auto ssline = std::stringstream(line);
        int id;
        ssline >> id;

        id_count[id]++;
    }

    vector<std::pair<uint, uint>> sorted_id_counts(std::begin(id_count), std::end(id_count));
    std::ranges::sort(sorted_id_counts, std::less(), &std::pair<uint, uint>::second);

    auto id_multiplier = [](uint64_t prod, std::pair<uint, uint> id_count){
        return prod * id_count.first;
    };

    auto top_iter = std::crbegin(sorted_id_counts);
    auto low_iter = std::cbegin(sorted_id_counts);
    uint64_t top_three_products = std::accumulate(top_iter, std::next(top_iter, 3), (uint64_t)1, id_multiplier);
    uint64_t low_three_products = std::accumulate(low_iter, std::next(low_iter, 3), (uint64_t)1, id_multiplier);

    cout << "\nTop three IDs score = " << top_three_products
         << "\nLow three IDs score = " << low_three_products << endl;
}
