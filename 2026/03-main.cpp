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
    logic("03-example-p2-1-1.txt"s);logic("03-example-p2-1-2.txt"s);logic("03-example-p2-1-3.txt"s);logic("03-example-p2-1-4.txt"s);
    logic("03-example-p2-5-1.txt"s);logic("03-example-p2-6-1.txt"s);logic("03-example-p2-196-1.txt"s);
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
    size_t rotated_squares {0};

    // Position loop
    for (auto y = height - 1; y --> 0;) {
        for (auto x = width - 1; x --> 0;) {
            if (forest[y][x] == '#') {
                const size_t max_square_height = height - y;
                const size_t max_square_width = width - x;
                const size_t max_square_size = std::min(max_square_height, max_square_width);
                // Scan loop
                for (size_t square_size = 2; square_size <= max_square_size; ++square_size) {
                    if (   (forest[y][x + square_size - 1] == '#')
                        && (forest[y + square_size - 1][x] == '#')
                        && (forest[y + square_size - 1][x + square_size - 1] == '#')
                        ) {
                        squares++;
                    }
                }

                // Use Manhattan distance with dx/dy rotation and boundary checks
                for (size_t square_size = std::min(height, width); square_size > 0; --square_size) {
                    for (size_t dx = square_size, dy = 0; dx > 0; --dx, ++dy) {
                        const size_t x_right = x + dx;
                        const size_t x_down = x_right - dy;
                        const size_t x_left = x - dy;
                        const size_t y_right = y + dy;
                        const size_t y_down = y_right + dx;
                        const size_t y_left = y + dx;
                        // Bounds check: size_t is unsigned, so account for wrap around!
                        if (   (x_right < width)
                            && (x_left < width)
                            && (y_down < height)
                            ) {
                            // Tree corner check
                            if (   (forest[y_right][x_right] == '#')
                                && (forest[y_down][x_down] == '#')
                                && (forest[y_left][x_left] == '#')
                                ) {
                                rotated_squares++;
                            }
                        }
                    }
                }
            }
        }
    }

    cout << "\nNumber of squares in map = " << squares
         << "\nNumber of rotated squares in map = " << rotated_squares
         << endl;
}
