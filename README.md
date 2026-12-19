# CIS-277 Assignment 7: Alphabetical Campus Directory

## Student

Benjamin Ruffin

## Initial Plan and Prediction

*Written before `CampusSort.cpp` was implemented.*

**Algorithm:** merge sort.

**Plan:** split the vector in half until each run holds zero or one
record, then merge neighboring runs back together in order. All of the
merges share one scratch vector of `n` records.

**Comparing two records:**

1. Compare `location` with the normal case-sensitive `std::string`
   order. The smaller name goes first.
2. If the names are equal, the smaller numeric `id` goes first.

If neither record comes before the other, the merge takes the left one.

**Predicted order of the IDs:** 11, 24, 10, 31, 17

| Position | ID | Location     | Reason                                     |
|----------|----|--------------|--------------------------------------------|
| 1        | 11 | Cafeteria    | `Ca` comes before `Co`                     |
| 2        | 24 | Computer Lab | `C` comes before `L`                       |
| 3        | 10 | Library      | Tied with 31 on name, and 10 is less than 31 |
| 4        | 31 | Library      | Tied with 10 on name, larger ID            |
| 5        | 17 | Tutoring     | `T` comes last                             |

**Result:** the prediction matched the program's output.

## Description

`sortRooms` sorts a vector of `RoomRecord` values in place for the
caller, by location and then by numeric ID. The sort is a hand-written
top-down merge sort in `CampusSort.cpp`:

- `comesBefore` compares two records using both keys.
- `mergeRuns` merges two neighboring sorted runs.
- `mergeSort` splits a range in half, sorts each half, and merges them.

No library sorting, merging, or heap functions are used. `main.cpp`
prints the five-record example before and after sorting.

## How to Compile and Run

Run these from the repository root with a C++23-capable `g++`.

Demo:

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
./directory_demo
```

My tests:

```
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
./student_tests
```

Public validator:

```
python validate.py
```

In PowerShell, run the programs as `.\directory_demo.exe` and
`.\student_tests.exe`. `CMakeLists.txt` is included so the project also
opens in CLion, with one target for each program.

## Test Results

Compiled with GCC 13.1.0 on Windows 11 with no warnings.

### My tests (`tests/student_tests.cpp`): 7 of 7 passed

Each test compares the length and every ID and location with the
expected records. An empty location is written as `""`.

| Test | Input | Expected | Actual | Result |
|------|-------|----------|--------|--------|
| Assignment example | 24 Computer Lab, 31 Library, 17 Tutoring, 10 Library, 11 Cafeteria | 11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library, 17 Tutoring | Same as expected | PASS |
| Empty vector | no records | no records | Same as expected | PASS |
| One room | 42 Bookstore | 42 Bookstore | Same as expected | PASS |
| Already sorted | 8 Advising, 3 Bookstore, 5 Gym, 20 Gym, 1 Theater, 6 Tutoring | 8 Advising, 3 Bookstore, 5 Gym, 20 Gym, 1 Theater, 6 Tutoring | Same as expected | PASS |
| Reverse sorted | 6 Tutoring, 1 Theater, 20 Gym, 5 Gym, 3 Bookstore, 8 Advising | 8 Advising, 3 Bookstore, 5 Gym, 20 Gym, 1 Theater, 6 Tutoring | Same as expected | PASS |
| Empty name and ID zero (my own case) | 9 library, 6 `""`, 12 Library, 2 Library Annex, 0 `""`, 4 Library | 0 `""`, 6 `""`, 4 Library, 12 Library, 2 Library Annex, 9 library | Same as expected | PASS |
| Same name, numeric IDs | 100 Lab, 9 Lab, 0 Lab, 25 Lab | 0 Lab, 9 Lab, 25 Lab, 100 Lab | Same as expected | PASS |

### Public validator (`python validate.py`): 8 of 8 passed

```
PASS  empty
PASS  singleton
PASS  two out of order
PASS  campus directory
PASS  same location, numeric IDs
PASS  case, prefixes, and an empty location
PASS  already sorted
PASS  reverse sorted
```

## Analysis Questions

**1. Trace one step.**

This is the last merge of the five-record example. The input was split
into its first two records and its last three, and each half has already
been sorted:

- Left run: 24 Computer Lab, 31 Library
- Right run: 11 Cafeteria, 10 Library, 17 Tutoring

| Choice | Left front | Right front | Taken | Why | Merged run so far |
|--------|------------|-------------|-------|-----|-------------------|
| 1 | 24 Computer Lab | 11 Cafeteria | 11 (right) | Cafeteria is before Computer Lab | 11 |
| 2 | 24 Computer Lab | 10 Library | 24 (left) | Computer Lab is before Library | 11, 24 |
| 3 | 31 Library | 10 Library | 10 (right) | Same name, and 10 is less than 31 | 11, 24, 10 |
| 4 | 31 Library | 17 Tutoring | 31 (left) | Library is before Tutoring | 11, 24, 10, 31 |
| 5 | (empty) | 17 Tutoring | 17 (right) | Left run is used up, so no comparison is needed | 11, 24, 10, 31, 17 |

Merged run: 11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library,
17 Tutoring.

This keeps the ordering rule because both runs are already sorted, so
the front of each run is the smallest record left in that run. The
smaller of the two fronts is therefore the smallest record left overall,
and nothing taken later can belong before it. Choice 5 is the case where
one run still has records left. The two `while` loops after the main
loop in `mergeRuns` handle it by moving the rest over in the order it
already has.

**2. Explain the tie.**

A stable sort keeps records with equal keys in the order they arrived.
If the only key were location, the two Library records would be equal,
so a stable sort would guarantee that 31 stays ahead of 10.

My merge sort would give that guarantee with a location-only comparison.
`mergeRuns` takes the right record only when it is strictly smaller, so
the left record is taken on a tie. Everything in the left run came
before everything in the right run in the input, so equal records never
trade places.

The submitted program puts 10 first because its comparison has two keys.
The Library records tie on location, but then 10 is less than 31, so they
are not equal and 10 must come first. Since every ID is unique, no two
records are ever fully equal, and the result does not depend on
stability.

**3. Account for the cost.**

*Comparisons:* O(n log n) in the worst case. All of them happen in the
first `while` loop of `mergeRuns`, which makes one call to `comesBefore`
per pass. Each pass places one record, and the loop stops once a run is
empty, so merging `k` records takes at most `k - 1` comparisons. The
merges at one level of the recursion cover at most `n` records
altogether, so each level costs fewer than `n` comparisons. `mergeSort`
halves the range on every call, which gives ceil(log2 n) levels. The
total is less than `n * ceil(log2 n)`.

For the five-record example, the four merges use 1 + 1 + 2 + 4 = 8
comparisons, which is under 5 * 3 = 15.

*Extra storage:* O(n). `sortRooms` creates one scratch vector of `n`
records, and every merge reuses it. The recursive calls in `mergeSort`
also use the stack. At most ceil(log2 n) + 1 of those calls are active at
once, and each one stores only a few indexes and references, so the stack
adds O(log n). The total is O(n) + O(log n) = O(n).

**4. Connect to Assignment 6.**

At a front desk, the visitor or staff member already has a room ID and
needs one location. A hash table uses the ID to go almost straight to the
right bucket, so a lookup takes O(1) time on average, and no other record
matters.

Browsing is different because the visitor does not have an ID and wants
to scan the names. Bucket order depends on the hash of each ID and the
size of the table, not on the location. Two Library rooms could be
printed far apart, related names would not be grouped, and the order
could change after a rehash. The visitor might have to read the whole
list to find one place or to be sure it is missing. Sorting a snapshot
by location puts matching names together and lets the visitor skip to
the right part of the alphabet, while the hash table stays in use for ID
lookups.
