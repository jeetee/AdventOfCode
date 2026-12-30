#include <fstream>
#include <iostream>
#include <string>

#include <array>
#include <memory>
#include <sstream>
#include <unordered_map>

using std::cout;
using std::endl;
using std::string;
using std::string_literals::operator""s;
using std::unordered_map;

static void logic(string fileName);

typedef struct {
    int x;
    int y;
} Point_t;

class Instruction; // Fwd declaration needed for using typedef below

using unsolved_map_t = unordered_map<string, std::unique_ptr<Instruction>>;

class Instruction{
public:
    virtual ~Instruction() {}
    /// @brief Resolves this instruction in a DFS fashion, solving all required substeps as well
    virtual Point_t solve(unordered_map<string, Point_t>& solved, unsolved_map_t& unsolved) = 0;
};

class OffsetInstruction : public Instruction {
public:
    Point_t offset;
    string ref;

    OffsetInstruction(Point_t offset, string ref) : offset(std::move(offset)), ref(std::move(ref)) {}

    virtual Point_t solve(unordered_map<string, Point_t>& solved, unsolved_map_t& unsolved) override
    {
        if (unsolved.contains(ref)) {
            solved[ref] = unsolved[ref]->solve(solved, unsolved);
            unsolved.erase(ref);
        }
        return {
            .x = solved[ref].x + offset.x,
            .y = solved[ref].y + offset.y,
        };
    }
};

class BetweenInstruction : public Instruction {
public:
    std::array<string, 2> refs;

    BetweenInstruction(std::array<string, 2> refs) : refs(std::move(refs)) {}

    virtual Point_t solve(unordered_map<string, Point_t>& solved, unsolved_map_t& unsolved) override
    {
        for (auto& ref : refs)
        {
            if (unsolved.contains(ref)) {
                solved[ref] = unsolved[ref]->solve(solved, unsolved);
                unsolved.erase(ref);
            }
        }

        return {
            .x = (solved[refs[0]].x + solved[refs[1]].x) / 2,
            .y = (solved[refs[0]].y + solved[refs[1]].y) / 2,
        };
    }
};


int main()
{
    cout << "Advent of Code 2026: 07\n";
    logic("07-example.txt"s);
    cout << endl;
    logic("07-input.txt"s);
    return 0;
}

static void logic(string fileName)
{
    cout << "Processing " << fileName << " file " << endl;
    std::ifstream input(fileName);

    unordered_map<string, Point_t> solved;
    unsolved_map_t unsolved;

    for (string line; std::getline(input, line);) {
        cout << "." << std::flush; // Progress report

        std::stringstream ss(line);
        // Parse line into Location or Instruction
        string name;
        ss >> name;
        ss.ignore((" is "s).size());

        switch (ss.peek()) {
        case 'a': { // "at"
            ss.ignore(("at "s).size());
            int x, y;
            ss >> x;
            ss.ignore(1); // Skip ','
            ss >> y;

            solved[name] = {
                .x = x,
                .y = y,
            };
        } break;

        case 'b': { // "between"
            ss.ignore(("between "s).size());
            std::array<string, 2> refs;
            ss >> refs[0];
            ss.ignore((" and "s).size());
            ss >> refs[1];

            unsolved[name] = std::make_unique<BetweenInstruction>(refs);
        } break;

        default: { // Offset
            int x, y;
            ss >> x;
            ss.ignore(1); // Skip ','
            ss >> y;
            ss.ignore((" from "s).size());
            string ref;
            ss >> ref;

            unsolved[name] = std::make_unique<OffsetInstruction>(Point_t{.x = x, .y = y}, ref);
        } break;
        }
    }

    const string SHOVEL { "SHOVEL" };
    if (unsolved.contains(SHOVEL)) {
        solved[SHOVEL] = unsolved[SHOVEL]->solve(solved, unsolved);
        unsolved.erase(SHOVEL);
    }

    cout << "\nShovel is at = " << solved[SHOVEL].x << "," << solved[SHOVEL].y
         << endl;
}
