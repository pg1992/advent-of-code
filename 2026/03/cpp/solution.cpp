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

    // count rotated squares
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid.size(); j++) {
            if (grid[i][j] != '#')
                continue;

            for (int k = i; k < grid.size(); k++) {
                for (int l = j; l < grid.size(); l++) {
                    if (grid[k][l] != '#')
                        continue;

                    int di { k - i };
                    int dj { l - j };

                    // same row and col
                    if (di == 0 && dj == 0)
                        continue;

                    // same row different col
                    if (di == 0) {
                        // out of bounds
                        if (i + dj >= grid.size())
                            continue;

                        if (grid[i + dj][j] == '#' && grid[i + dj][l] == '#')
                            count++;

                        continue;
                    }

                    if (dj == 0)
                        continue;

#ifdef INCLUDE_ROTATED
                    // rotated square
                    int third_i { k + dj };
                    int third_j { l - di };

                    if (third_i >= grid.size() || third_i < 0)
                        continue;

                    if (third_j >= grid.size() || third_j < 0)
                        continue;

                    if (grid[third_i][third_j] != '#')
                        continue;

                    int fourth_i { k + dj - di };
                    int fourth_j { l - di - dj };

                    if (fourth_i >= grid.size() || fourth_i < 0)
                        continue;

                    if (fourth_j >= grid.size() || fourth_j < 0)
                        continue;

                    if (grid[fourth_i][fourth_j] != '#')
                        continue;

                    count++;
#endif
                }
            }
        }
    }

    std::println("ans = {}", count);

    return 0;
}
