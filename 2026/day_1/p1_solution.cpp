///@note PART 1 OF DAY 1

#include <fstream>
#include <string>
#include <vector>
#include <cstddef>
#include <cstdlib>
#include <algorithm>
#include <numeric>
#include <iostream>
#include <inplace_vector>

struct my_pair final {
    std::size_t first  { 0uz };
    std::size_t second { 0uz };
};

int main() {
    std::ifstream input("input.txt", std::ios::in);
    static std::inplace_vector<my_pair, 500> refcount;
    static std::inplace_vector<std::size_t, 1993> ids;

    if ( !input )
        return EXIT_FAILURE;

    std::string current_line;

    while ( std::getline(input, current_line) ) {
        ids.push_back(
            std::stoul(current_line)
        );
    }

    for (
        std::size_t idx { 0uz };
        idx < ids.capacity();
        idx++
    ) {
        if ( refcount.size() > 0uz ) {
            bool is_unique = true;
            for ( my_pair& sub_obj : refcount ) {
                if ( sub_obj.first == ids[idx] ) {
                    sub_obj.second += 1uz;
                    is_unique = false;
                }
            }

            if ( is_unique ) {
                refcount.push_back({
                    ids[idx],
                    1uz
                }
                );
            }
        } else {
            refcount.push_back({
                ids[idx],
                1uz
            }
            );
        }
    }

    constexpr auto compare_op = [](
        my_pair lhs,
        my_pair rhs
    ) static -> bool {
        return lhs.second > rhs.second;
    };

    std::ranges::sort(
        refcount,
        compare_op
    );

    std::cout << []( 
    ){
        return refcount[0].first * refcount[1].first * refcount[2].first;
    }();

    return EXIT_SUCCESS;
}
