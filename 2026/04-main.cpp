#include <fstream>
#include <iostream>
#include <string>

#include <sstream>
#include <unordered_map>
#include <vector>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;
using std::unordered_map;
using std::vector;

static void logic(string fileName);
static size_t barcode_pattern_length(const string barcode);

int main()
{
    cout << "Advent of Code 2026: 04\n";
    logic("04-example.txt"s); logic("04-example-2.txt"s);
    cout << endl;
    logic("04-input.txt"s);
    return 0;
}

static void logic(string fileName)
{
    cout << "Processing " << fileName << " file " << endl;
    std::ifstream input(fileName);
    std::stringstream long_barcode;

    size_t instruction_count_sum {0};

    for (string line; std::getline(input, line);) {
        cout << "." << std::flush; // Progress report

        instruction_count_sum += barcode_pattern_length(line);
        long_barcode << line;
    }

    const size_t instruction_count_long = barcode_pattern_length(long_barcode.str());

    cout << "\nNumber of instructions = " << instruction_count_sum
         << "\nNumber of instructions for one long code = " << instruction_count_long
         << endl;
}

static size_t barcode_pattern_length(const string barcode)
{
    unordered_map<char, vector<size_t>> color_indexes;
    for (size_t idx = barcode.size(); idx --> 0;) {
        if (barcode[idx] == '?') {
            continue;
        }

        color_indexes[barcode[idx]].emplace_back(idx);
    }

    size_t pattern_length = std::max(color_indexes.size(), (size_t)1); // All '?' are solved with 1
    bool pattern_valid = (pattern_length <= 1); // Single character patterns are always valid
    if (!pattern_valid) {
        // The validation loop will increase length by 1, so pre-decrease it here as preparation
        --pattern_length;
    }

    while (!pattern_valid) {
        ++pattern_length;
        auto pattern_test = vector<char>(pattern_length, 0x00);
        // Assume our new pattern will be valid at start of test
        pattern_valid = true;
        for (auto& color_idxs: color_indexes) {
            for (size_t idx: color_idxs.second) {
                idx %= pattern_length;
                if ((pattern_test[idx] != 0x00) && (pattern_test[idx] != color_idxs.first)) {
                    // Pattern place is not free and not a cyclic map to ourselves
                    // -> (cyclic) collision detected
                    pattern_valid = false;
                }
                // Take our cyclic place in the pattern
                pattern_test[idx] = color_idxs.first;
            }
        }
    }

    return pattern_length;
}
