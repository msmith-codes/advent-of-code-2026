#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

const int cycle = 6;

// Waypoints repeat in the order r o y g b v. Returns the index of a color
// in that cycle, or -1 for anything that isn't a color (e.g. whitespace).
int color_index(char c)
{
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default:  return -1;
    }
}

int distance_to(int position, int target)
{
    int distance = (target - position + cycle) % cycle;
    return distance == 0 ? cycle : distance;
}

long run_in_order(const std::vector<int>& program, int start)
{
    int position = start;
    long total = 0;

    for (int target : program) {
        total += distance_to(position, target);
        position = target;
    }

    return total;
}

long run_greedy(const std::vector<int>& program, int start)
{
    std::array<long, cycle> remaining{};
    for (int target : program) {
        ++remaining[target];
    }

    int position = start;
    long total = 0;

    for (size_t step = 0; step < program.size(); ++step) {
        int best = -1;
        for (int target = 0; target < cycle; ++target) {
            if (remaining[target] == 0) {
                continue;
            }
            if (best < 0 || distance_to(position, target) > distance_to(position, best)) {
                best = target;
            }
        }

        --remaining[best];
        total += distance_to(position, best);
        position = best;
    }

    return total;
}

int main(int argc, char* argv[])
{
    std::ifstream file;
    std::istream* in = &std::cin;

    if (argc > 1) {
        file.open(argv[1]);
        if (!file) {
            std::cerr << "Failed to open '" << argv[1] << "'" << std::endl;
            return 1;
        }
        in = &file;
    }

    std::vector<int> program;
    char c;
    while (in->get(c)) {
        int target = color_index(c);
        if (target >= 0) {
            program.push_back(target);
        }
    }

    int start = color_index('r'); // robot starts at a red waypoint

    std::cout << "TOTAL DISTANCE: " << run_in_order(program, start) << std::endl;
    std::cout << "REARRANGED DISTANCE: " << run_greedy(program, start) << std::endl;

    return 0;
}
