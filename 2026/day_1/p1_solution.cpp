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
    std::vector<std::pair<std::size_t, std::size_t>> refcount;
    std::vector<std::size_t> ids;

    refcount.reserve(1994);
    ids.reserve(1994);

    if ( !input )
        return EXIT_FAILURE;

    std::string current_line;

    while ( std::getline(input, current_line) ) {
        ids.push_back(
            std::stoi(current_line)
        );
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

    auto compare_op = [](
            const std::pair<std::size_t, std::size_t>& lhs,
            const std::pair<std::size_t, std::size_t>& rhs
        ) {
            return lhs.second < rhs.second;
        };
    std::array<std::size_t, 3> id_results;

    for (
        std::size_t idx { 0uz };
        idx < id_results.size();
        idx++
    ) {
        auto result_it = std::ranges::max_element(
            refcount,
            compare_op
        );

        id_results[idx] = result_it->first;
        refcount.erase(result_it);
    }

    std::cout << std::accumulate(id_results.begin() + 1, id_results.end(), id_results[0], [](
        std::size_t lhs, std::size_t rhs
    ){
        return lhs * rhs;
    } ) << '\n';

    return EXIT_SUCCESS;
}
