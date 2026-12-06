#include <algorithm>
#include <map>
#include <vector>
#include <iostream>
#include <fstream>

int main(int argc, char **argv)
{
    std::fstream fs { "../input" };
    std::map<int, int> ids {};
    int id {};

    while (fs >> id)
        if (ids.contains(id))
            ids[id]++;
        else
            ids.insert({id, 0});

    std::vector<std::pair<int, int>> counts;

    for (const auto& [id, count] : ids)
        counts.push_back({id, count});

    std::sort(counts.begin(), counts.end(), [](auto& left, auto& right) {
        return left.second > right.second;
    });

    int ans1 { 1 };
    const size_t num_elems { 3 };
    for (size_t i = 0; i < num_elems; i++)
        ans1 *= counts[i].first;

    std::cout << "ans 1 = " << ans1 << '\n';

    int ans2 { 1 };
    for (size_t i = counts.size() - num_elems; i < counts.size(); i++)
        ans2 *= counts[i].first;

    std::cout << "ans 2 = " << ans2 << '\n';

    return 0;
}
