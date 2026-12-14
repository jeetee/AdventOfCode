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
};

static uint64_t process_calculation(const vector<Button>& buttons, const vector<size_t>& presses);

int main()
{
    cout << "Advent of Code 2026: 05\n";
    logic("05-example.txt"s);
    cout << endl;
    logic("05-input.txt"s);
    return 0;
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

    const uint64_t sum = std::accumulate(std::cbegin(results), std::cend(results), 0);

    cout << "\nSum of reachable numbers = " << sum
         << endl;
}

static void reset_sstream(std::stringstream& sstream)
{
    sstream.clear();
    sstream.str(""s);
}

static uint64_t process_calculation(const vector<Button>& buttons, const vector<size_t>& presses)
{
    std::stringstream calculator { "0" };
    uint64_t value;
    for (const auto press_idx : presses) {
        switch(buttons[press_idx].operation) {
            case Button::Append: {
                calculator >> value;
                value *= 10;
                value += buttons[press_idx].arg0;
                reset_sstream(calculator);
                calculator << value;
            } break;

            case Button::Multiply: {
                calculator >> value;
                value *= buttons[press_idx].arg0;
                reset_sstream(calculator);
                calculator << value;
            } break;

            case Button::Divide: {
                calculator >> value;
                value /= buttons[press_idx].arg0;
                reset_sstream(calculator);
                calculator << value;
            } break;

            case Button::Replace: {
                string s { calculator.str() };
                std::replace(std::begin(s), std::end(s), '0' + buttons[press_idx].arg0, '0' + buttons[press_idx].arg1);
                calculator.str(s);
            } break;

            case Button::Octal: {
                calculator >> value;
                reset_sstream(calculator);
                calculator << std::oct << value << std::dec;
            } break;

            case Button::Backspace: {
                calculator >> value;
                value /= 10;
                reset_sstream(calculator);
                calculator << value;
            } break;
        }
    }
    calculator >> value;
    return value;
}
