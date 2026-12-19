#include "CampusSort.h"

#include <iostream>
#include <limits>
#include <vector>

using Rooms = std::vector<RoomRecord>;

bool check(const char* label, Rooms input, const Rooms& expected)
{
    sortRooms(input);
    if (input.size() != expected.size())
    {
        std::cerr << "FAIL  " << label << ": expected " << expected.size()
                  << " records, received " << input.size() << '\n';
        return false;
    }
    for (std::size_t i = 0; i < expected.size(); ++i)
    {
        if (input[i].id != expected[i].id || input[i].location != expected[i].location)
        {
            std::cerr << "FAIL  " << label << " at index " << i
                      << ": expected {" << expected[i].id << ", \"" << expected[i].location
                      << "\"}, received {" << input[i].id << ", \"" << input[i].location << "\"}\n";
            return false;
        }
    }
    std::cout << "PASS  " << label << '\n';
    return true;
}

int main()
{
    int failed = 0;
    const unsigned maxId = std::numeric_limits<unsigned>::max();

    failed += !check("empty", {}, {});
    failed += !check("singleton", {{0, ""}}, {{0, ""}});
    failed += !check("two out of order", {{2, "Lab"}, {1, "Gym"}},
                     {{1, "Gym"}, {2, "Lab"}});
    failed += !check("campus directory",
                     {{24, "Computer Lab"}, {31, "Library"}, {17, "Tutoring"},
                      {10, "Library"}, {11, "Cafeteria"}},
                     {{11, "Cafeteria"}, {24, "Computer Lab"}, {10, "Library"},
                      {31, "Library"}, {17, "Tutoring"}});
    failed += !check("same location, numeric IDs",
                     {{maxId, "Lab"}, {10, "Lab"}, {0, "Lab"}, {2, "Lab"}},
                     {{0, "Lab"}, {2, "Lab"}, {10, "Lab"}, {maxId, "Lab"}});
    failed += !check("case, prefixes, and an empty location",
                     {{5, "lab"}, {9, "Labs"}, {1, ""}, {4, "Lab"}, {0, "LAB"}},
                     {{1, ""}, {0, "LAB"}, {4, "Lab"}, {9, "Labs"}, {5, "lab"}});

    const Rooms ordered = {{5, "Advising"}, {2, "Gym"}, {7, "Gym"}, {1, "Library"}};
    failed += !check("already sorted", ordered, ordered);
    failed += !check("reverse sorted", Rooms(ordered.rbegin(), ordered.rend()), ordered);

    if (failed != 0)
        std::cerr << failed << " public case(s) failed.\n";
    return failed == 0 ? 0 : 1;
}
