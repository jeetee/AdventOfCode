#include <fstream>
#include <iostream>
#include <stdint.h>
#include <string>

#include <algorithm>
#include <numeric>
#include <sstream>
#include <unordered_set>
#include <vector>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;
using std::unordered_set;
using std::vector;

static void logic(string fileName);

class Button {
public:
    enum Operation {
        Append,
        Multiply,
        Divide,
        Replace,
        Octal,
        Backspace,
    };

    enum Operation operation;
    uint arg0 {0};
    uint arg1 {0};

    Button(string raw)
    {
        // Parsing assumes raw string is valid
        switch (raw[1]) {
        case '*': {
            operation = Multiply;
            std::stringstream ss { raw.substr(2) };
            ss >> arg0;
        } break;
        case '/': {
            operation = Divide;
            std::stringstream ss { raw.substr(2) };
            ss >> arg0;
        } break;
        case 'o': {
            // Assume [oct]
            operation = Octal;
        } break;
        case 'b': {
            // Assume [bksp]
            operation = Backspace;
        } break;
        default: {
            // Starts with a number
            std::stringstream ss { raw.substr(1) };
            ss >> arg0;
            const char c = ss.get();
            if (c == '-') {
                // Assume arrow
                operation = Replace;
                // Consume arrowhead
                (void)ss.get();
                ss >> arg1;
            }
            else {
                // Assume (c == ']'), number only
                operation = Append;
            }
        } break;
        }
    }

    uint64_t apply_to(uint64_t value) const
    {
        std::stringstream calculator { ""s };
        switch(operation) {
            case Button::Append: {
                value *= 10;
                value += arg0;
            } break;

            case Button::Multiply: {
                value *= arg0;
            } break;

            case Button::Divide: {
                value /= arg0;
            } break;

            case Button::Replace: {
                calculator << value;
                string s { calculator.str() };
                std::replace(std::begin(s), std::end(s), '0' + arg0, '0' + arg1);
                calculator.str(s);
                calculator >> value;
            } break;

            case Button::Octal: {
                calculator << std::oct << value << std::dec;
                calculator >> value;
            } break;

            case Button::Backspace: {
                value /= 10;
            } break;
        }
        return value;
    }
};

static uint64_t process_calculation(const vector<Button>& buttons, const vector<size_t>& presses);

static uint64_t part2(vector<Button>& buttons);

int main()
{
    cout << "Advent of Code 2026: 05\n";
    logic("05-example.txt"s);
    cout << endl;
    logic("05-input.txt"s);
    return 0;
}

static uint64_t part1(vector<Button>& buttons)
{
    unordered_set<uint64_t> results {0};

    for (int number_of_buttons = 3; number_of_buttons > 0; --number_of_buttons) {
        // Process all combinations for this amount of buttons
        vector<size_t> combination(number_of_buttons, 0);
        // Start with picking the last button
        size_t button_pick_idx = combination.size() - 1;

        for (bool not_done = true; not_done;) {
            // Process combination
            results.insert(process_calculation(buttons, combination));

            // Increase current button reference
            ++combination[button_pick_idx];
            bool pick_idx_changed = false;
            while (combination[button_pick_idx] >= buttons.size()) {
                // Reached end of available buttons for this index, we need to start level lower
                if (button_pick_idx != 0) {
                    // Reset our level to start over again...
                    combination[button_pick_idx] = 0;
                    // ...while the lower level picks the next one
                    --button_pick_idx;
                    ++combination[button_pick_idx];
                    pick_idx_changed = true;
                }
                else {
                    // We've gone out of button range on the lowest level --> done
                    not_done = false;
                    break; // pick_idx loop
                }
            }
            if (pick_idx_changed) {
                // Once a level has changed, restart looping from the top level to reach all combinations
                button_pick_idx = combination.size() - 1;
            }
        }
    }

    return std::accumulate(std::cbegin(results), std::cend(results), (uint64_t)0);
}

static uint64_t part2(vector<Button>& buttons)
{
    unordered_set<uint64_t> results {0};

    // DFS of possible combinations
    // A branch dies if it produces an already known result (meaning whatever follows has already been explored by the previous encounter)
    // or when all options for it result in invalid values.
    // A value is invalid if it >= 10000 (assigned display can only show up to 4 digit numbers).
    vector<size_t> combination { 0 };

    // Start from the beginning
    uint64_t current_value { 0 };

    for (bool not_done = true; not_done;) {
        // Process combination
        const uint64_t new_value = buttons[combination.back()].apply_to(current_value);
        if ((new_value >= 10000) || (results.contains(new_value))) {
            bool popped_values = false;
            // Combination resulted in a known or invalid value -> no need to keep looking on this branch
            while (!combination.empty() && (combination.back() >= buttons.size() - 1)) {
                // Exhausted this depth level choices --> move up
                combination.pop_back();
                popped_values = true;
            }
            if (combination.empty()) {
                // Exhausted all combination paths
                not_done = false;
            }
            else {
                // Pick next value on this level
                ++combination.back();
            }

            if (popped_values) {
                if (combination.size() > 1) {
                    // Restore calculation reference value up to this point in the chain
                    current_value = process_calculation(buttons, vector<size_t>(combination.begin(), combination.end() - 1));
                }
                else {
                    current_value = 0;
                }
            }
        }
        else {
            // New combination result, register and go deeper
            results.insert(new_value);
            combination.emplace_back(0);
            current_value = new_value;
        }
    }

    return std::accumulate(std::cbegin(results), std::cend(results), (uint64_t)0);
}

static void logic(string fileName)
{
    cout << "Processing " << fileName << " file " << endl;
    std::ifstream input(fileName);

    vector<Button> buttons {};

    for (string button; (input >> button);) {
        cout << "." << std::flush; // Progress report

        buttons.emplace_back(button);
    }

    const uint64_t sum = part1(buttons);
    const uint64_t total_sum = part2(buttons);

    cout << "\nSum of reachable numbers up to three button presses = " << sum
         << "\nSum of all reachable numbers <= 10000 = " << total_sum
         << endl;
}

static uint64_t process_calculation(const vector<Button>& buttons, const vector<size_t>& presses)
{
    uint64_t value {0};
    for (const auto press_idx : presses) {
        value = buttons[press_idx].apply_to(value);
    }
    return value;
}
