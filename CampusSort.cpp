#include "CampusSort.h"

#include <cstddef>
#include <utility>

namespace
{
    // True if a must be listed before b: location first, then numeric ID.
    bool comesBefore(const RoomRecord& a, const RoomRecord& b)
    {
        if (a.location != b.location)
        {
            return a.location < b.location;
        }
        return a.id < b.id;
    }

    // Merges the sorted runs [first, middle) and [middle, last) of rooms.
    // The merged run is built in scratch and then moved back into rooms.
    void mergeRuns(std::vector<RoomRecord>& rooms,
                   std::vector<RoomRecord>& scratch,
                   std::size_t first, std::size_t middle, std::size_t last)
    {
        std::size_t left = first;
        std::size_t right = middle;
        std::size_t out = first;

        // One record comparison per pass. The right record is taken only
        // when it is strictly smaller, so the left record wins a tie.
        while (left < middle && right < last)
        {
            if (comesBefore(rooms[right], rooms[left]))
            {
                scratch[out] = std::move(rooms[right]);
                ++right;
            }
            else
            {
                scratch[out] = std::move(rooms[left]);
                ++left;
            }
            ++out;
        }

        // One run is now empty. Whatever is left in the other run is already
        // sorted, so it is moved over without any more comparisons. Only one
        // of these two loops does any work.
        while (left < middle)
        {
            scratch[out] = std::move(rooms[left]);
            ++left;
            ++out;
        }
        while (right < last)
        {
            scratch[out] = std::move(rooms[right]);
            ++right;
            ++out;
        }

        for (std::size_t i = first; i < last; ++i)
        {
            rooms[i] = std::move(scratch[i]);
        }
    }

    // Sorts the half-open range [first, last) of rooms.
    void mergeSort(std::vector<RoomRecord>& rooms,
                   std::vector<RoomRecord>& scratch,
                   std::size_t first, std::size_t last)
    {
        // A run of zero or one record is already sorted.
        if (last - first < 2)
        {
            return;
        }

        const std::size_t middle = first + (last - first) / 2;
        mergeSort(rooms, scratch, first, middle);
        mergeSort(rooms, scratch, middle, last);
        mergeRuns(rooms, scratch, first, middle, last);
    }
}

void sortRooms(std::vector<RoomRecord>& rooms)
{
    if (rooms.size() < 2)
    {
        return;
    }

    // Allocated once here and reused by every merge.
    std::vector<RoomRecord> scratch(rooms.size());
    mergeSort(rooms, scratch, 0, rooms.size());
}
