#include "CampusSort.h"

#include <iomanip>
#include <iostream>
#include <vector>

void printDirectory(const char* heading, const std::vector<RoomRecord>& rooms)
{
    std::cout << heading << '\n';
    std::cout << std::setw(4) << "ID" << "  Location\n";
    for (const RoomRecord& room : rooms)
    {
        std::cout << std::setw(4) << room.id << "  " << room.location << '\n';
    }
    std::cout << '\n';
}

int main()
{
    std::vector<RoomRecord> rooms =
    {
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"}
    };

    std::cout << "Campus Directory\n\n";
    printDirectory("Before sorting:", rooms);

    sortRooms(rooms);

    printDirectory("After sorting:", rooms);
    return 0;
}
