#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

#include <algorithm>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;
using std::unordered_map;
using std::unordered_set;
using std::vector;

static void logic(string fileName);

int main()
{
    cout << "Advent of Code 2026: 06\n";
    logic("06-example.txt"s); logic("06-example-2.txt"s);
    cout << endl;
    logic("06-input.txt"s);
    return 0;
}

static void logic(string fileName)
{
    cout << "Processing " << fileName << " file " << endl;
    std::ifstream input(fileName);

    unordered_map<uint, unordered_set<uint>> light_links;

    for (string line; (input >> line);) {
        cout << "." << std::flush; // Progress report
        std::stringstream ss { line };
        uint light, link;
        ss >> light;
        ss.ignore(1); // Skip dash separator
        while (ss >> link) {
            light_links[light].insert(link);
            light_links[link].insert(light);
            ss.ignore(1); // Skip eventual comma separator
        }
    }

    // To find the middle piece, we only need to solve a quarter of the puzzle
    const size_t light_count = light_links.size();
    const size_t grid_size = sqrt(light_count);
    const size_t half_grid_idx = grid_size / 2;

    auto corner_filter = [](const std::pair<uint, unordered_set<uint>>& light_with_links){
        return light_with_links.second.size() == 2;
    };
    unordered_map<uint, unordered_set<uint>> corners;
    std::copy_if(std::cbegin(light_links), std::cend(light_links), std::inserter(corners, corners.end()), corner_filter);
    std::erase_if(light_links, corner_filter);

    auto side_filter = [](const std::pair<uint, unordered_set<uint>>& light_with_links){
        return light_with_links.second.size() == 3;
    };
    unordered_map<uint, unordered_set<uint>> sides;
    std::copy_if(std::cbegin(light_links), std::cend(light_links), std::inserter(sides, sides.end()), side_filter);
    std::erase_if(light_links, side_filter);

    std::vector<std::vector<std::pair<const uint, unordered_set<uint>> const*>> light_grid;
    light_grid.resize(half_grid_idx + 1);
    for (auto& row: light_grid) {
        row.resize(half_grid_idx + 1);
    }

    // Start with a corner and work sides
    light_grid[0][0] = &(*corners.cbegin());
    const auto side_id_it = light_grid[0][0]->second.cbegin();
    light_grid[0][1] = &(*sides.find(*side_id_it));
    light_grid[1][0] = &(*sides.find(*std::next(side_id_it)));
    for (size_t i = 2; i <= half_grid_idx; ++i) {
        const auto side_light_id_it = std::find_if(std::cbegin(light_grid[0][i-1]->second), std::cend(light_grid[0][i-1]->second), [&](const uint& next_light) {
            return (next_light != light_grid[0][i-2]->first) && (sides.contains(next_light));
        });
        light_grid[0][i] = &(*sides.find(*side_light_id_it));
        const auto down_light_id_it = std::find_if(std::cbegin(light_grid[i-1][0]->second), std::cend(light_grid[i-1][0]->second), [&](const uint& next_light) {
            return (next_light != light_grid[i-2][0]->first) && (sides.contains(next_light));
        });
        light_grid[i][0] = &(*sides.find(*down_light_id_it));
    }

    // Now we can start filling
    unordered_map<uint, unordered_set<uint>> fills; // Used fills move here, preventing double finding/using them
    for (size_t h = 1; h <= half_grid_idx; ++h) {
        for (size_t w = 1; w <= half_grid_idx; ++w) {
            const auto light_id_it = std::find_if(std::cbegin(light_grid[h][w-1]->second), std::cend(light_grid[h][w-1]->second), [&](const uint& next_light) {
                return (light_links.contains(next_light)
                    && light_links[next_light].contains(light_grid[h-1][w]->first)
                    );
            });
            auto light_with_links_nh = light_links.extract(*light_id_it);
            const auto filled_it = fills.insert(std::move(light_with_links_nh)).position;
            light_grid[h][w] = &(*filled_it);
        }
    }

    const uint middle_id = light_grid[half_grid_idx][half_grid_idx]->first;

    cout << "\nID of middle light = " << middle_id
         << endl;
}

