#include <fstream>
#include <iostream>
#include <string>

#include <unordered_map>
#include <vector>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;
using std::unordered_map;
using std::vector;

static void logic(string fileName);

int main()
{
    cout << "Advent of Code 2026: 04\n";
    logic("04-example.txt"s);
    cout << endl;
    logic("04-input.txt"s);
    return 0;
}

static void logic(string fileName)
{
    cout << "Processing " << fileName << " file " << endl;
    std::ifstream input(fileName);

    //const string colors {"roygbv"s};
    size_t instruction_count_sum {0};

    for (string line; std::getline(input, line);) {
        cout << "." << std::flush; // Progress report

        unordered_map<char, vector<size_t>> color_indexes;
        for (size_t idx = line.size(); idx --> 0;) {
            if (line[idx] == '?') {
                continue;
            }

            color_indexes[line[idx]].emplace_back(idx);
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

        instruction_count_sum += pattern_length;
    }

    cout << "\nNumber of instructions = " << instruction_count_sum
         << endl;
}
