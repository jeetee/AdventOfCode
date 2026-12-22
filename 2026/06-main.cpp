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
    // But for part 2, we might need all of it.
    const size_t light_count = light_links.size();
    const size_t grid_size = sqrt(light_count);
    const size_t half_grid_idx = grid_size / 2;
    const size_t last_grid_idx = grid_size - 1;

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
    light_grid.resize(grid_size);
    for (auto& row: light_grid) {
        row.resize(grid_size);
    }

    // Start with a corner and work sides
    unordered_map<uint, unordered_set<uint>> corners_used; // Used corners move here, prevent double usage for small example grid
    {
        auto corner_nh = corners.extract(std::cbegin(corners));
        const auto used_corner_it = corners_used.insert(std::move(corner_nh)).position;
        light_grid[0][0] = &(*used_corner_it);
    }
    unordered_map<uint, unordered_set<uint>> sides_used; // Used sides move here, prevent double usage around corners
    const auto side_id_it = light_grid[0][0]->second.cbegin();
    light_grid[0][1] = &(*sides_used.insert(std::move(sides.extract(sides.find(*side_id_it)))).position);
    light_grid[1][0] = &(*sides_used.insert(std::move(sides.extract(sides.find(*std::next(side_id_it))))).position);
    for (size_t i = 2; i < last_grid_idx; ++i) {
        const auto side_light_id_it = std::find_if(std::cbegin(light_grid[0][i-1]->second), std::cend(light_grid[0][i-1]->second), [&](const uint& next_light) {
            return (next_light != light_grid[0][i-2]->first) && (sides.contains(next_light));
        });
        light_grid[0][i] = &(*sides_used.insert(std::move(sides.extract(sides.find(*side_light_id_it)))).position);
        const auto down_light_id_it = std::find_if(std::cbegin(light_grid[i-1][0]->second), std::cend(light_grid[i-1][0]->second), [&](const uint& next_light) {
            return (next_light != light_grid[i-2][0]->first) && (sides.contains(next_light));
        });
        light_grid[i][0] = &(*sides_used.insert(std::move(sides.extract(sides.find(*down_light_id_it)))).position);
    }
    // Matching corners
    {
        auto corner_nh = corners.extract(std::find_if(std::cbegin(corners), std::cend(corners), [&](const std::pair<uint, unordered_set<uint>>& corner) {
            return corner.second.contains(light_grid[0][last_grid_idx-1]->first);
        }));
        const auto top_right_it = corners_used.insert(std::move(corner_nh)).position;
        light_grid[0][last_grid_idx] = &(*top_right_it);
        corner_nh = corners.extract(std::find_if(std::cbegin(corners), std::cend(corners), [&](const std::pair<uint, unordered_set<uint>>& corner) {
            return corner.second.contains(light_grid[last_grid_idx-1][0]->first);
        }));
        const auto bottom_left_it = corners_used.insert(std::move(corner_nh)).position;
        light_grid[last_grid_idx][0] = &(*bottom_left_it);
    }

    // Now we can start filling
    unordered_map<uint, unordered_set<uint>> fills; // Used fills move here, preventing double finding/using them
    for (size_t h = 1; h < last_grid_idx; ++h) {
        for (size_t w = 1; w < last_grid_idx; ++w) {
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

    // Last row and column
    for (size_t i = 1; i < last_grid_idx; ++i) {
        const auto side_light_id_it = std::find_if(std::cbegin(light_grid[i-1][last_grid_idx]->second), std::cend(light_grid[i-1][last_grid_idx]->second), [&](const uint& next_light) {
            return (sides.contains(next_light)
                && sides[next_light].contains(light_grid[i][last_grid_idx-1]->first)
                );
        });
        light_grid[i][last_grid_idx] = &(*sides_used.insert(std::move(sides.extract(sides.find(*side_light_id_it)))).position);
        const auto down_light_id_it = std::find_if(std::cbegin(light_grid[last_grid_idx][i-1]->second), std::cend(light_grid[last_grid_idx][i-1]->second), [&](const uint& next_light) {
            return (sides.contains(next_light)
                && sides[next_light].contains(light_grid[last_grid_idx-1][i]->first)
                );
        });
        light_grid[last_grid_idx][i] = &(*sides_used.insert(std::move(sides.extract(sides.find(*down_light_id_it)))).position);
    }
    // Final corner - the only remaining
    light_grid[last_grid_idx][last_grid_idx] = &(*std::cbegin(corners));

    const uint middle_id = light_grid[half_grid_idx][half_grid_idx]->first;

    cout << "\nID of middle light = " << middle_id
         << endl;
}

