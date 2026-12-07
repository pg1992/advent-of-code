#include <map>
#include <print>
#include <vector>
#include <iostream>
#include <fstream>

int main(int argc, char **argv)
{
    std::fstream fs { "../input" };
    const int NUM_WAY = 6;
    std::map<char, int> wm {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };
    std::map<char, int> wc {
        {'r', 0},
        {'o', 0},
        {'y', 0},
        {'g', 0},
        {'b', 0},
        {'v', 0},
    };
    std::vector<char> ws;
    int count = 0;
    char w {};

    while (fs >> w) {
        ws.push_back(w);
        wc[w]++;
        int curr_pos = count % NUM_WAY;
        int jump = wm[w] - curr_pos;
        jump = jump > 0 ? jump : NUM_WAY + jump;
        count += jump;
    }

    std::cout << "ans = " << count << '\n';

    count = 0;
    size_t i { 0 };
    for (const char& w : {'r', 'v', 'b', 'g', 'y', 'o'}) {
        while (wc[w] > 0) {
            ws[i++] = w;
            wc[w]--;
        }
    }

    for (const char& w : ws) {
        int curr_pos = count % NUM_WAY;
        int jump = wm[w] - curr_pos;
        jump = jump > 0 ? jump : NUM_WAY + jump;
        count += jump;
    }

    std::cout << "ans = " << count << '\n';

    return 0;
}
