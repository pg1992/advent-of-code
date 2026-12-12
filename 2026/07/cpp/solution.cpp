#include <fstream>
#include <map>
#include <print>
#include <sstream>
#include <string>
#include <vector>

using single_instruction_t = std::vector<std::string>;
using instructions_t = std::map<std::string, single_instruction_t>;

std::pair<int, int> follow_instruction(std::string loc, instructions_t insts)
{
    int x {};
    int y {};

    auto inst = insts[loc];

    if (inst[2] == "at")
    {
        auto coords = inst[3];
        x = std::stoi(coords.substr(0, coords.find(',')));
        y = std::stoi(coords.substr(coords.find(',') + 1));
    }
    else if (inst[2] == "between")
    {
        auto [x1, y1] = follow_instruction(inst[3], insts);
        auto [x2, y2] = follow_instruction(inst[5], insts);
        x = (x1 + x2) / 2;
        y = (y1 + y2) / 2;
    }
    else
    {
        auto tcoords = inst[2];
        auto tx = std::stoi(tcoords.substr(0, tcoords.find(',')));
        auto ty = std::stoi(tcoords.substr(tcoords.find(',') + 1));
        auto [xr, yr] = follow_instruction(inst[4], insts);
        x = xr + tx;
        y = yr + ty;
    }

    return {x, y};
}

int main(int argc, char **argv)
{
    std::fstream fs { "../input" };
    std::string line;
    instructions_t instructions;

    while (std::getline(fs, line)) {
        std::string word;
        single_instruction_t words;
        std::stringstream ss { line };
        while (std::getline(ss, word, ' '))
            words.push_back(word);
        instructions[words[0]] = words;
    }

    std::println("SHOVEL coords = {}", follow_instruction("SHOVEL", instructions));

    return 0;
}
