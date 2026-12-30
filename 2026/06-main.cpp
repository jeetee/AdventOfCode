#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

#include <algorithm>
#include <execution>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;
using std::unordered_map;
using std::unordered_set;
using std::vector;

struct Point {
    size_t x;
    size_t y;
};

static void logic(string fileName, std::unordered_map<uint, Point>& orientation);

int main()
{
    std::unordered_map<uint, Point> orientation_example_1 {
        std::make_pair(1u, Point{ 11, 20 }),
        std::make_pair(2u, Point{ 10, 22 }),
        std::make_pair(3u, Point{ 12, 20 }),
    };
    std::unordered_map<uint, Point> orientation_example_2 {
        std::make_pair(1u, Point{ 0, 0 }),
        std::make_pair(2u, Point{ 0, 1 }),
        std::make_pair(16u, Point{ 3, 0 }),
    };
    std::unordered_map<uint, Point> orientation_input {
        std::make_pair(1u, Point{ 47, 30 }),
        std::make_pair(2u, Point{ 29, 59 }),
        std::make_pair(3u, Point{ 56, 35 }),
    };

    cout << "Advent of Code 2026: 06\n";
    logic("06-example.txt"s, orientation_example_1); logic("06-example-2.txt"s, orientation_example_2);
    cout << endl;
    logic("06-input.txt"s, orientation_input);
    return 0;
}

static void logic(string fileName, std::unordered_map<uint, Point>& orientation)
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

    // Part 2 - identify point coordinates and compensate for orientation and translation
    std::unordered_set<uint> light_ids_of_interest {7, 2026};
    std::transform(std::cbegin(orientation), std::cend(orientation), std::inserter(light_ids_of_interest, std::end(light_ids_of_interest)), [](const auto& reference){
       return reference.first;
    });
    std::unordered_map<uint, Point> lights_of_interest;
    for (size_t h = grid_size; h --> 0;) {
        for (size_t w = grid_size; w --> 0;) {
            const uint light_id = light_grid[h][w]->first;
            if (light_ids_of_interest.contains(light_id)) {
                lights_of_interest[light_id] = Point { w, h };
            }
        }
    }
    // Compare relative distances in found and orientation coordinate systems
    bool swap_xy {false}, mirror_x {false}, mirror_y {false}, indeterminate_mirror_x {true}, indeterminate_mirror_y {true};
    for (auto ref_p1 = std::cbegin(orientation); (ref_p1 != std::cend(orientation)) && (indeterminate_mirror_x || indeterminate_mirror_y); ++ref_p1) {
        for (auto ref_p2 = std::next(ref_p1); (ref_p2 != std::cend(orientation)) && (indeterminate_mirror_x || indeterminate_mirror_y); ++ref_p2) {
            const auto ref_dx = (int64_t)ref_p2->second.x - (int64_t)ref_p1->second.x;
            const auto ref_dy = (int64_t)ref_p2->second.y - (int64_t)ref_p1->second.y;
            auto found_dx = (int64_t)lights_of_interest[ref_p2->first].x - (int64_t)lights_of_interest[ref_p1->first].x;
            auto found_dy = (int64_t)lights_of_interest[ref_p2->first].y - (int64_t)lights_of_interest[ref_p1->first].y;
            if ((std::abs(ref_dx) != std::abs(found_dx)) && (std::abs(ref_dx) == std::abs(found_dy))) {
                // X & Y are swapped
                std::swap(found_dx, found_dy);
                swap_xy = true;
            }
            if (ref_dx != 0) {
                indeterminate_mirror_x = false;
                if (ref_dx == -found_dx) {
                    mirror_x = true;
                }
            }
            if (ref_dy != 0) {
                indeterminate_mirror_y = false;
                if (ref_dy == -found_dy) {
                    mirror_y = true;
                }
            }
        }
    }
    // Find translation: process transformation chain, compare with reference
    // Let's do the transformation chain for all found lights of interest, as we need it for the solution of interest anyway as well
    std::for_each(std::execution::par, std::begin(lights_of_interest), std::end(lights_of_interest), [&](auto& light){
        if (swap_xy) {
            std::swap(light.second.x, light.second.y);
        }
        if (mirror_x) {
            light.second.x = last_grid_idx - light.second.x;
        }
        if (mirror_y) {
            light.second.y = last_grid_idx - light.second.y;
        }
    });
    // Now for the translation
    const auto ref_p1 = std::cbegin(orientation);
    const auto translate_x = (int64_t)ref_p1->second.x - (int64_t)lights_of_interest[ref_p1->first].x;
    const auto translate_y = (int64_t)ref_p1->second.y - (int64_t)lights_of_interest[ref_p1->first].y;

    cout << "\nID of middle light = " << middle_id
         << endl
         << "Resulting light coordinates (ID: x, y)";
    for (auto& light : lights_of_interest) {
        if (orientation.contains(light.first)) {
            // Skip known points
            continue;
        }
        cout << "\n" << light.first << ": " << (light.second.x + translate_x) << ", " << (light.second.y + translate_y);
    }
    cout << endl;
}

