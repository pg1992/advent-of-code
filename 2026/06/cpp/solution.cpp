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
    while (sn.size() > 1) {
        std::vector<int> cs;
        for (const auto& [key, val] : sn)
            if (val.size() == 2)
                cs.push_back(key);

        int curr { cs[0] };
        int next { curr };
        do {
            for (const auto& v : sn[curr]) {
                if (vs.contains(v))
                    continue;
                else if (sn[v].size() == 2 || sn[v].size() == 3) {
                    next = v;
                    break;
                }
            }
            if (next == curr)
                break;
            curr = next;
            vs.insert(curr);
        } while (1);

        for (const auto& v : vs) {
            if (sn.contains(v))
                sn.erase(v);
            for (const auto& [key, val] : sn)
                if (val.contains(v))
                    sn[key].erase(v);
        }
    }

    std::println("sn = {}", sn);

    return 0;
}
