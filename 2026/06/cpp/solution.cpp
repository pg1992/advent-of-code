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
        // get id
        int f { std::stoi(l.substr(0, l.find('-'))) };
        std::set<int> ns;
        std::string n;
        std::stringstream ss { l.substr(l.find('-') + 1) };
        // get set of ids connected to it
        while (std::getline(ss, n, ','))
            ns.insert(std::stoi(n));
        // add connected ids to the set
        if (sn.contains(f))
            for (const auto n : ns)
                sn[f].insert(n);
        // create new entry
        else
            sn.insert({f, ns});
        // create entries for each connected id
        for (const auto& n : ns)
            if (sn.contains(n))
                sn[n].insert(f);
            else
                sn.insert({n, {f}});
    }

    std::set<int> vs;
    std::vector<std::vector<int>> rows;
    std::vector<int> row;
    int cs {0};
    for (const auto& [key, val] : sn)
        if (val.size() <= 2) {
            cs = key;
            break;
        }

    int curr { cs };
    int next { -1 };
    row.push_back(curr);
    vs.insert(curr);
    do {
        for (const auto& v : sn[curr]) {
            if (vs.contains(v))
                continue;
            else if (sn[v].size() <= 3) {
                next = v;
                break;
            }
        }
        curr = next;
        row.push_back(curr);
        vs.insert(curr);
    } while (sn[curr].size() != 2);
    rows.push_back(row);

    const int n { static_cast<int>(rows[0].size()) };

    for (int r {1}; r < n; r++) {
        std::vector<int> row;
        for (int i {0}; i < n; i++) {
            int d {0};
            int curr { rows[rows.size() - 1][i] };
            for (const auto& v : sn[curr]) {
                if (vs.contains(v))
                    continue;
                else {
                    d = v;
                    break;
                }
            }
            row.push_back(d);
            vs.insert(d);
        }
        rows.push_back(row);
    }

    std::println("rows[n/2][n/2] = {}", rows[n/2][n/2]);

    int x {};
    int y {};
    for (int i {0}; i < n; i++) {
        for (int j {0}; j < n; j++) {
            if (rows[i][j] == 2026) {
                std::println("{}: {}, {}", rows[i][j], j, i);
                x = j;
                y = i;
            }
            if (rows[i][j] <= 3)
                std::println("{}: {}, {}", rows[i][j], j, i);
        }
    }

    std::println("Using Octave to solve the linear equation:");
    std::println("{},{}", -y + 60, x + 26);

    return 0;
}
