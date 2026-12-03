#include <fstream>
#include <iostream>
#include <sstream>
#include <stdint.h>
#include <string>

#include <unordered_map>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;
using std::unordered_map;

static void logic(string fileName);
static void logic_part2(string fileName);

int main()
{
    cout << "Advent of Code 2026: 02\n";
    logic("02-example.txt"s);
    cout << endl;
    logic("02-input.txt"s);
    cout << endl;
    logic_part2("02-example-2.txt"s);
    cout << endl;
    logic_part2("02-input.txt"s);
    return 0;
}

static void logic(string fileName)
{
    cout << "Processing " << fileName << " file " << endl;
    std::ifstream input(fileName);

    const string waypoints = "roygbv"s;

    for (string line; std::getline(input, line);) {
        cout << "." << std::flush; // Progress report
        auto ssline = std::stringstream(line);
        uint64_t distance {0};
        int current_waypoint {0};
        int next_waypoint {0};
        char next_destination;
        while (ssline >> next_destination) {
            next_waypoint = waypoints.find(next_destination);
            if (next_destination == waypoints[current_waypoint])
            {
                distance += waypoints.size();
            }
            else
            {
                distance += ((next_waypoint - current_waypoint + 6) % 6);
            }
            current_waypoint = next_waypoint;
        }

        cout << "\nTotal distance travelled = " << distance
             << endl;
    }
}

static void logic_part2(string fileName)
{
    cout << "Processing " << fileName << " file " << endl;
    std::ifstream input(fileName);

    const string waypoints = "roygbv"s;

    for (string line; std::getline(input, line);) {
        cout << "." << std::flush; // Progress report
        auto ssline = std::stringstream(line);
        unordered_map<char, uint> waypoint_count;
        char next_destination;
        while (ssline >> next_destination) {
            waypoint_count[next_destination]++;
        }
        uint64_t distance {0};
        int current_waypoint {0};
        for (int next_waypoint = waypoints.size(); next_waypoint > 0; next_waypoint--) {
            const uint64_t next_waypoint_count = waypoint_count[waypoints[next_waypoint % waypoints.size()]];
            if (next_waypoint_count == 0) {
                continue;
            }
            uint waypoint_distance = ((next_waypoint - current_waypoint + waypoints.size()) % waypoints.size());
            if (waypoint_distance == 0) {
                waypoint_distance = waypoints.size();
            }
            distance += waypoint_distance + ((next_waypoint_count - 1) * waypoints.size());
            current_waypoint = next_waypoint;
        }

        cout << "\nTotal rearranged distance travelled = " << distance
             << endl;
    }
}
