#include <print>
#include <vector>
#include <iostream>
#include <fstream>

void print_grid(std::vector<std::vector<char>> grid)
{
    for (size_t i = 0; i < grid.size(); i++) {
        for (size_t j = 0; j < grid[0].size(); j++)
            std::cout << grid[i][j];
        std::cout << '\n';
    }
}

int main(int argc, char **argv)
{
    std::fstream fs { "../input" };
    std::vector<std::vector<char>> grid;
    std::string sline;
    int count { 0 };

    while (std::getline(fs, sline)) {
        std::vector<char> line;
        for (const char& c : sline)
            line.push_back(c);
        grid.push_back(line);
    }

    for (int l= 1; l < grid[0].size(); l++) {
        for (int i = 0; i < grid.size() - l; i++) {
            for (int j = 0; j < grid[0].size() - l; j++) {
                if (   grid[    i][    j] == '#'
                    && grid[    i][j + l] == '#'
                    && grid[i + l][j + l] == '#'
                    && grid[i + l][    j] == '#')
                    count++;
            }
        }
    }

    std::print("ans = {}\n", count);

    return 0;
}
