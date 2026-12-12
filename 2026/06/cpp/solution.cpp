#include <cmath>
#include <fstream>
#include <map>
#include <print>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using vector_t = std::vector<double>;
using matrix_t = std::vector<vector_t>;

inline constexpr void print_matrix(matrix_t mat)
{
    std::println("mat =");
    for (size_t i{0}; i < mat.size(); i++)
    {
        for (size_t j{0}; j < mat[0].size(); j++)
            std::print("{:10.2f}", mat[i][j]);
        std::println();
    }
    std::println();
}

inline constexpr vector_t gauss(matrix_t mat)
{
    vector_t res;
    auto m{ mat.size() };
    auto n{ mat[0].size() };
    size_t i, j, k;
    double t;

    for (i = 0; i < m; i++)
    {
        if (mat[i][i] == 0)
        {
            for (k = i + 1; k < m; k++)
                if (mat[k][i] != 0)
                    break;
            for (j = i; j < n; j++)
            {
                t = mat[i][j];
                mat[i][j] = mat[k][j];
                mat[k][j] = t;
            }
        }
        t = mat[i][i];
        for (j = i; j < n; j++)
            mat[i][j] /= t;
        for (k = 0; k < m; k++)
        {
            if (k == i)
                continue;
            t = mat[k][i];
            for (j = i; j < n; j++)
                mat[k][j] -= t * mat[i][j];
        }
    }

    for (i = 0; i < m; i++)
        res.push_back(mat[i][n - 1]);

    return res;
}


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

    double  x{},  y{};
    double x1{}, y1{};
    double x2{}, y2{};
    double x3{}, y3{};
    for (int i {0}; i < n; i++) {
        for (int j {0}; j < n; j++) {
            if (rows[i][j] == 2026) {
                x = j;
                y = i;
            }
            if (rows[i][j] == 1) {
                x1 = j;
                y1 = i;
            }
            if (rows[i][j] == 2) {
                x2 = j;
                y2 = i;
            }
            if (rows[i][j] == 3) {
                x3 = j;
                y3 = i;
            }
        }
    }

    double tx1{47}, ty1{30};
    double tx2{29}, ty2{59};
    double tx3{56}, ty3{35};

    matrix_t m = {
        {x1, y1,  0,  0, 1, 0, tx1},
        { 0,  0, x1, y1, 0, 1, ty1},
        {x2, y2,  0,  0, 1, 0, tx2},
        { 0,  0, x2, y2, 0, 1, ty2},
        {x3, y3,  0,  0, 1, 0, tx3},
        { 0,  0, x3, y3, 0, 1, ty3},
    };

    vector_t res = gauss(m);

    long xans = std::lround(res[0] * x + res[1] * y + res[4]);
    long yans = std::lround(res[2] * x + res[3] * y + res[5]);

    std::println("2026: {},{}", xans, yans);

    return 0;
}
