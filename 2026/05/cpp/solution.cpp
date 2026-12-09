#include <cctype>
#include <format>
#include <fstream>
#include <numeric>
#include <print>
#include <set>
#include <string>
#include <vector>

int calculate(std::vector<std::string> buttons, int calc = 0) {
    int res {};

    for (const std::string& button : buttons) {
        if (button.size() == 0)
            continue;
        if (std::isdigit(button[1])) {
            // [n] or [n->m]
            if (button[2] == ']') {
                // [n]: concat (if not zero)
                if (std::format("{}", calc).size() < 4)
                    calc = std::stoi(std::format("{}{}", calc, button[1]));
            }
            else {
                // [n->m]: change num
                std::string temp { "" };
                for (const auto& c : std::format("{}", calc))
                    if (c == button[1])
                        temp += button[4];
                    else
                        temp += c;
                calc = std::stoi(temp);
            }
        }
        else if (button[1] == '*') {
            // [*n]: multiply
            res = calc;
            res *= static_cast<int>(button[2] - '0');
            if (std::format("{}", res).size() > 4)
                continue;
            calc = res;
        }
        else if (button[1] == '/') {
            // [/n]: divide
            calc /= static_cast<int>(button[2] - '0');
        }
        else if (button[1] == 'o') {
            // [oct]: to octal
            res = std::stoi(std::format("{:o}", calc));
            if (std::format("{}", res).size() > 4)
                continue;
            calc = res;
        }
        else if (button[1] == 'b') {
            // [bksp]: backspace
            std::string num = std::format("{}", calc);
            calc = num.size() > 1 ? std::stoi(num.substr(0, num.size() - 1)) : 0;
        }
    }

    return calc;
}

void test() {
    std::vector<std::string> bs;
    bs.push_back("[1]");
    bs.push_back("[2]");
    bs.push_back("[3]");
    bs.push_back("[oct]");
    bs.push_back("[oct]");
    bs.push_back("[bksp]");
    bs.push_back("[bksp]");
    bs.push_back("[bksp]");
    bs.push_back("[bksp]");
    bs.push_back("[1]");
    bs.push_back("[1]");
    bs.push_back("[8]");
    bs.push_back("[/7]");
    bs.push_back("[/7]");
    bs.push_back("[7]");
    bs.push_back("[7->8]");
    bs.push_back("[7->8]");
    bs.push_back("[oct]");
    bs.push_back("[*3]");
    bs.push_back("[5->8]");
    std::println("test seq = {}", bs);
    std::println("test = {}", calculate(bs));
}

int main(int argc, char **argv)
{
    std::fstream fs { "../input" };
    std::string button;
    std::set<int> vals;
    std::vector<std::string> bs;

    while (std::getline(fs, button, ' '))
        bs.push_back(button);

    for (const auto& b1 : bs)
        for (const auto& b2 : bs)
            for (const auto& b3 : bs)
                vals.insert(calculate({ b1, b2, b3 }));

    int count { std::accumulate(vals.begin(), vals.end(), 0) };
    std::println("ans = {}", count);

    vals.clear();

    size_t vsz { vals.size() };
    vals.insert(0);
    do {
        vsz = vals.size();
        for (const auto& val : vals)
            for (const auto& b : bs)
                vals.insert(calculate({ b }, val));
    } while (vals.size() != vsz);

    std::println("ans = {}", std::accumulate(vals.begin(), vals.end(), 0));

    return 0;
}
