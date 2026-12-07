#include <print>
#include <vector>
#include <cmath>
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

inline bool valid_corners(std::array<std::pair<int, int>, 4> cs, std::vector<std::vector<char>> grid) {
    const size_t sz { grid.size() };

    // check if in range and if tree is present
    for (const auto& c : cs) {
        if (   c.first   < 0
            || c.first  >= sz
            || c.second  < 0
            || c.second >= sz
            || grid[c.first][c.second] != '#')
            return false;
    }

    return true;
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

    for (int l = 1; l < grid[0].size(); l++) {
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

    // count rotated squares
    count = 0;
    int k { 0 };
    const long kmax = std::pow(grid.size(), 4);
    std::array<std::pair<int, int>, 4> corners {};
    for (int f = 1; f < grid.size(); f++) {
        for (int s = 0; s < grid.size(); s++) {
            for (int i = 0; i < grid.size(); i++) {
                for (int j = 0; j < grid.size(); j++) {
                    if (k % 10000 == 0)
                        std::print("{0:>5.2f}%: {1:>10} / {2:>10}; count = {3}\r", static_cast<double>(k) / kmax * 100, k, kmax, count);
                    k++;
                    if (grid[i][j] != '#')
                        continue;

                    corners[0] = {i, j};
                    corners[1] = {i + s, j + f};
                    corners[2] = {i + s + f, j + f - s};
                    corners[3] = {i + f, j - s};

                    if (valid_corners(corners, grid))
                        count++;
                }
            }
        }
    }

    std::print("ans = {}\n", count);

    return 0;
}
