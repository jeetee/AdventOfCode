#include <fstream>
#include <iostream>
#include <sstream>
#include <stdint.h>
#include <string>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;

static void logic(string fileName);

int main()
{
    cout << "Advent of Code 2026: 02\n";
    logic("02-example.txt"s);
    cout << endl;
    logic("02-input.txt"s);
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
