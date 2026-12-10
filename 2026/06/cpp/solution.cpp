#include <cmath>
#include <fstream>
#include <map>
#include <print>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main(int argc, char **argv)
{
    std::fstream fs { "../input" };
    std::string l;
    std::map<int, std::set<int>> sn;

    while (std::getline(fs, l)) {
        int f { std::stoi(l.substr(0, l.find('-'))) };
        std::set<int> ns;
        std::string n;
        std::stringstream ss { l.substr(l.find('-') + 1) };
        while (std::getline(ss, n, ','))
            ns.insert(std::stoi(n));
        if (sn.contains(f))
            for (const auto n : ns)
                sn[f].insert(n);
        else
            sn.insert({f, ns});
        for (const auto& n : ns)
            if (sn.contains(n))
                sn[n].insert(f);
            else
                sn.insert({n, {f}});
    }

    std::println("number of ids: {}", sn.size());
    std::println("corners:");
    std::vector<int> cs;
    for (const auto& [key, value] : sn) {
        if (value.size() == 2) {
            std::println("  key = {}\n    value = {}", key, value);
            cs.push_back(key);
        }
    }

    const int n { static_cast<int>(std::sqrt(sn.size())) };
    std::println("n = {}", n);
    int m[n][n] {};

    for (int k {0}; k < n/2; k++) {

        int curr {cs[0]};
        std::set<int> vs;
        for (int i{1}; i < n; i++) {
            vs.insert(curr);
            for (const auto c : sn[curr]) {
                if (!vs.contains(c) && (sn[c].size() == 3 || sn[c].size() == 2)) {
                    curr = c;
                    m[0][i] = curr;
                    break;
                }
            }
        }
        for (int i{1}, curr = m[0][n - 1]; i < n; i++) {
            vs.insert(curr);
            for (const auto c : sn[curr]) {
                if (!vs.contains(c) && (sn[c].size() == 3 || sn[c].size() == 2)) {
                    curr = c;
                    m[i][n - 1] = curr;
                    break;
                }
            }
        }
        for (int i{n - 2}, curr = m[n - 1][n - 1]; i >= 0; i--) {
            vs.insert(curr);
            for (const auto c : sn[curr]) {
                if (!vs.contains(c) && (sn[c].size() == 3 || sn[c].size() == 2)) {
                    curr = c;
                    m[n - 1][i] = curr;
                    break;
                }
            }
        }
        for (int i{n - 2}, curr = m[n - 1][0]; i >= 0; i--) {
            vs.insert(curr);
            for (const auto c : sn[curr]) {
                if (!vs.contains(c) && (sn[c].size() == 3 || sn[c].size() == 2)) {
                    curr = c;
                    m[i][0] = curr;
                    break;
                }
            }
        }
        for (auto [k, v] : sn) {
            for (auto c : v) {
                if (vs.contains(c))
                    sn[k].erase(c);
            }
        }
        cs.clear();
        std::println("===========================");
        for (const auto& [key, value] : sn) {
            if (value.size() == 2) {
                std::println("  key = {}\n    value = {}", key, value);
                cs.push_back(key);
            }
        }
        for (const auto v : vs)
            sn.erase(v);
    }
    std::println("sn = {}", sn);

    return 0;
}
