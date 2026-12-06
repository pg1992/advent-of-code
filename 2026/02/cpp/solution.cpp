#include <map>
#include <iostream>
#include <fstream>

int main(int argc, char **argv)
{
    std::fstream fs { "../input" };
    const int NUM_WAY = 6;
    std::map<char, int> waypoints {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };
    int count = 0;
    char w {};

    while (fs >> w) {
        int curr_pos = count % NUM_WAY;
        int jump = waypoints[w] - curr_pos;
        jump = jump > 0 ? jump : NUM_WAY + jump;
        count += jump;
    }

    std::cout << "ans = " << count << '\n';

    return 0;
}
