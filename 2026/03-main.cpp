#include <fstream>
#include <iostream>
#include <string>

#include <vector>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;
using std::vector;

static void logic(string fileName);

int main()
{
    cout << "Advent of Code 2026: 03\n";
    logic("03-example-1-1.txt"s);logic("03-example-1-2.txt"s);logic("03-example-1-3.txt"s);logic("03-example-1-4.txt"s);
    logic("03-example-2-1.txt"s);logic("03-example-2-2.txt"s);logic("03-example-2-3.txt"s);logic("03-example-2-4.txt"s);
    logic("03-example-5.txt"s);logic("03-example-30.txt"s);
    cout << endl;
    logic("03-input.txt"s);
    return 0;
}

static void logic(string fileName)
{
    cout << "Processing " << fileName << " file " << endl;
    std::ifstream input(fileName);

    vector<string> forest;
    for (string line; std::getline(input, line);) {
        cout << "." << std::flush; // Progress report
        forest.emplace_back(line);
    }

    size_t squares {0};
    const size_t width = forest.front().size();
    const size_t height = forest.size();

    // Position loop
    for (auto y = height - 1; y --> 0;) {
        for (auto x = width - 1; x --> 0;) {
            if (forest[y][x] == '#') {
                const size_t max_square_height = height - y;
                const size_t max_square_width = width - x;
                const size_t max_square_size = std::min(max_square_height, max_square_width);
                // Scan loop
                for (auto square_size = 2; square_size <= max_square_size; ++square_size) {
                    if (   (forest[y][x + square_size - 1] == '#')
                        && (forest[y + square_size - 1][x] == '#')
                        && (forest[y + square_size - 1][x + square_size - 1] == '#')
                        ) {
                        squares++;
                    }
                }
            }
        }
    }

    cout << "\nNumber of squares in map = " << squares
         << endl;
}
