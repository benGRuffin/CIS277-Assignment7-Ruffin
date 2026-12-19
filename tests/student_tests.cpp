#include "CampusSort.h"

#include <cstddef>
#include <iostream>
#include <vector>

using Rooms = std::vector<RoomRecord>;

void printRooms(const Rooms& rooms)
{
    if (rooms.empty())
    {
        std::cout << "(no records)";
    }
    for (const RoomRecord& room : rooms)
    {
        std::cout << '{' << room.id << ", \"" << room.location << "\"} ";
    }
    std::cout << '\n';
}

// True only if both vectors have the same length and every ID and location
// matches, position by position.
bool sameRecords(const Rooms& a, const Rooms& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); ++i)
    {
        if (a[i].id != b[i].id || a[i].location != b[i].location)
        {
            return false;
        }
    }
    return true;
}

// Sorts a copy of input, prints both outcomes, and returns true on a match.
bool runTest(const char* name, Rooms input, const Rooms& expected)
{
    sortRooms(input);
    const bool passed = sameRecords(input, expected);

    std::cout << (passed ? "PASS  " : "FAIL  ") << name << '\n';
    std::cout << "  expected: ";
    printRooms(expected);
    std::cout << "  actual:   ";
    printRooms(input);
    return passed;
}

int main()
{
    int total = 0;
    int failed = 0;

    const auto test = [&](const char* name, const Rooms& input, const Rooms& expected)
    {
        ++total;
        if (!runTest(name, input, expected))
        {
            ++failed;
        }
    };

    test("assignment example",
         {{24, "Computer Lab"}, {31, "Library"}, {17, "Tutoring"},
          {10, "Library"}, {11, "Cafeteria"}},
         {{11, "Cafeteria"}, {24, "Computer Lab"}, {10, "Library"},
          {31, "Library"}, {17, "Tutoring"}});

    test("empty vector", {}, {});

    test("one room", {{42, "Bookstore"}}, {{42, "Bookstore"}});

    const Rooms sorted =
    {
        {8, "Advising"}, {3, "Bookstore"}, {5, "Gym"},
        {20, "Gym"}, {1, "Theater"}, {6, "Tutoring"}
    };
    const Rooms reversed =
    {
        {6, "Tutoring"}, {1, "Theater"}, {20, "Gym"},
        {5, "Gym"}, {3, "Bookstore"}, {8, "Advising"}
    };
    test("already sorted", sorted, sorted);
    test("reverse sorted", reversed, sorted);

    // My own case: empty names, ID zero, repeated names, a name that is a
    // prefix of another name, and a lowercase name (which sorts after every
    // name that starts with a capital letter).
    test("empty name and ID zero",
         {{9, "library"}, {6, ""}, {12, "Library"},
          {2, "Library Annex"}, {0, ""}, {4, "Library"}},
         {{0, ""}, {6, ""}, {4, "Library"},
          {12, "Library"}, {2, "Library Annex"}, {9, "library"}});

    // IDs must compare as numbers. As text, "100" would come before "9".
    test("same name, numeric IDs",
         {{100, "Lab"}, {9, "Lab"}, {0, "Lab"}, {25, "Lab"}},
         {{0, "Lab"}, {9, "Lab"}, {25, "Lab"}, {100, "Lab"}});

    std::cout << '\n' << (total - failed) << " of " << total << " tests passed.\n";
    return failed == 0 ? 0 : 1;
}
