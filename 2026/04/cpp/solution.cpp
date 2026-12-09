#include <print>
#include <vector>
#include <fstream>
#include <string>

int count_instructions(const std::string& label) {
    int count { 0 };

    std::vector<std::string> sliced;
    for (size_t sz { 1 }; sz <= label.size(); sz++) {
        sliced.clear();
        for (size_t pos { 0 }; pos < label.size(); pos += sz) {
            sliced.push_back(label.substr(pos, sz));
        }

        int lc { 0 };
        char uc { '?' };
        for (size_t j { 0 }; j < sliced[0].size(); j++) {
            lc = 0;
            uc = '?';
            for (size_t i { 0 }; i < sliced.size(); i++) {
                if (j >= sliced[i].size())
                    break;
                if (sliced[i][j] != '?') {
                    if (sliced[i][j] != uc) {
                        uc = sliced[i][j];
                        lc++;
                    }
                }
            }
            if (lc > 1)
                break;
        }
        if (lc < 2) {
            count = sz;
            break;
        }
    }

    return count;
}

int main(int argc, char **argv)
{
    std::fstream fs { "../input" };
    std::string line;
    std::string bigline { "" };
    int count { 0 };

    while (std::getline(fs, line)) {
        count += count_instructions(line);
        bigline += line;
    }

    std::println("ans = {}", count);
    std::println("ans = {}", count_instructions(bigline));

    return 0;
}
