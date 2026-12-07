///@note PART 1 OF DAY 1

#include <fstream>
#include <string>
#include <vector>
#include <cstddef>
#include <cstdlib>
#include <algorithm>
#include <numeric>
#include <iostream>
#include <array>

int main() {
    std::ifstream input("input.txt", std::ios::in);
    static std::array<std::pair<std::size_t, std::size_t>, 1994> refcount;
    static std::array<std::size_t, 1994> ids;

    if ( !input )
        return EXIT_FAILURE;

    std::string current_line;

    std::size_t curr_idx { 0uz };
    while ( std::getline(input, current_line) ) {
        ids[curr_idx] = std::stoi(current_line);
        ++curr_idx;
    }

    for (
        std::size_t idx { 0uz };
        idx < ids.size();
        idx++
    ) {
        if ( refcount.size() > 0uz ) {
            bool is_unique = true;
            for ( std::pair<std::size_t, std::size_t>& sub_obj : refcount ) {
                if ( sub_obj.first == ids.at(idx) ) {
                    sub_obj.second += 1uz;
                    is_unique = false;
                }
            }

            if ( is_unique ) {
                refcount.emplace_back(
                    ids.at(idx),
                    1uz
                );
            }
        } else {
            refcount.emplace_back(
                ids.at(idx),
                1uz
            );
        }
    }

    constexpr auto compare_op = [](
            const std::pair<std::size_t, std::size_t>& lhs,
            const std::pair<std::size_t, std::size_t>& rhs
        ) static {
            return lhs.second < rhs.second;
        };

    std::ranges::sort(
        refcount,
        compare_op
    );

    std::cout << std::ranges::accumulate(
        refcount.begin() + 1, refcount.begin() + 3, refcount[0], [](
        std::size_t lhs, std::size_t rhs
        ) {
            return lhs * rhs;
        }
    ) << '\n';

    return EXIT_SUCCESS;
}
