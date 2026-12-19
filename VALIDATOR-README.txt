CIS 277 | Assignment 7 | Campus directory sorting

Extract the ZIP into the root of the repository for this assignment. Preserve
the tests and .github directories. CampusSort.h declares the record and the
function that the checks call. Implement sortRooms in CampusSort.cpp using
your chosen algorithm. Keep your demo main in main.cpp and your own executable
checks in tests/student_tests.cpp; each test executable has its own main.

From the repository root, run:
    python validate.py
On macOS and Linux you can use python3. The script needs Python 3 and a
C++23-capable g++ on PATH. To use Clang, set CXX to clang++ instead. On
Windows with Visual Studio, open a Developer PowerShell and run:
    $env:CXX = 'cl'
    python validate.py

The script compiles CampusSort.cpp with tests/public_tests.cpp and runs the
result. Compilation requires your CampusSort.cpp. Each failed comparison gives
the first unexpected record or vector length. The included GitHub Actions
workflow runs the same checks on pushes and pull requests.

Record your own tests and the public results in README.md. The public checks
assess output order and record preservation on sample inputs. Your instructor
also reviews the implementation of your chosen algorithm, trace, and analysis.
