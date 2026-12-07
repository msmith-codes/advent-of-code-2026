#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main(int argc, char* argv[])
{
    std::ifstream file;
    std::istream* in = &std::cin;

    if (argc > 1) {
        file.open(argv[1]);
        if (!file) {
            std::cerr << "Failed to open '" << argv[1] << std::endl;
            return 1;
        }
        in = &file;
    }

    std::vector<long> ids;
    long x = 0;
    while(*in >> x) {
        ids.push_back(x);
    }

    std::unordered_map<long, long> unique_ids;
    for(long id : ids) {
        if (std::find(ids.begin(), ids.end(), id) == ids.end()) {
            unique_ids[id] = 1;
        } else {
            long new_count = ++unique_ids[id];
            unique_ids[id] = new_count;
        }
    }

    std::vector<std::pair<long, long>> sorted(unique_ids.begin(), unique_ids.end());
    
    std::sort(sorted.begin(), sorted.end(), 
        [](const std::pair<long, long>& a, const std::pair<long, long>& b) {
            return a.second > b.second;
        }
    );

    std::vector<long> top_three;
    for (long i = 0; i < 3; ++i) {
        long id = sorted[i].first;
        long n = sorted[i].second;

        std::cout << id << ": " << n << '\n';
        top_three.push_back(id);
    }

    long top_result = top_three[0] * top_three[1] * top_three[2];    
    std::cout << "TOP RESULT: " << top_result << std::endl;

    std::vector<long> bottom_three;
    for (long i = sorted.size() - 1; i > sorted.size() - 4; --i) {
        long id = sorted[i].first;
        long n = sorted[i].second;

        std::cout << id << ": " << n << '\n';
        bottom_three.push_back(id);
    }

    long bottom_result = bottom_three[0] * bottom_three[1] * bottom_three[2];    
    std::cout << "BOTTOM RESULT: " << bottom_result << std::endl;

    return 0;
}