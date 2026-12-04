# Smart Calculator (C++17)

A modular, object-oriented terminal **Smart Calculator** built with **C++17** and **CMake** for Windows 10 and Windows 11 using MinGW / MSYS2 GCC.

## Features

- **Basic Calculator**: Addition (`+`), subtraction (`-`), multiplication (`*`), division (`/`), and modulus (`%`) with decimal and negative number support.
- **Scientific Calculator**: `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `log10`, `ln`, `e^x`, `n!`, absolute value, rounding, ceiling, and floor in **DEG** or **RAD** mode.
- **Percentage Calculator**: Percentage of a number, percentage increase/decrease, percentage difference, discount & final price, and tax/VAT calculations.
- **Power & Root Calculator**: Square (`x^2`), cube (`x^3`), general power (`x^y`), square root, cube root, and nth root.
- **Number System Converter**: Conversions between Decimal, Binary, Octal, and Hexadecimal with base-specific validation.
- **Calculation History**: Automatic timestamped history saved to `data/history.txt`, searchable, viewable, and clearable with confirmation.
- **Persistent Settings**: Configurable decimal precision (`0–15`), angle mode (`DEG`/`RAD`), ANSI colors, number formatting (`standard`, `fixed`, `scientific`), and history clearing saved in `data/settings.txt`.
- **Safe Input Validation**: Rejects empty/non-numeric input and catches invalid math domains without crashing.

## Technologies Used

- **Language**: C++17 (STL: `<string>`, `<vector>`, `<cmath>`, `<filesystem>`, `<fstream>`, `<chrono>`, `<sstream>`)
- **Compiler**: MinGW GCC / MSYS2 GCC (`g++` with `-std=c++17`)
- **Build System**: CMake (3.16+)
- **Editor**: Visual Studio Code
- **Target OS**: Windows 10 & Windows 11

## Project Folder Structure

```text
SmartCalculator/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
├── src/
├── data/
└── tests/
```

## Prerequisites

1. Install **MSYS2** on Windows (`https://www.msys2.org/`).
2. Open the **MSYS2 UCRT64** (or **MinGW64**) terminal and install the toolchain:
   ```bash
   pacman -Syu
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
   ```
3. Add `C:\msys64\ucrt64\bin` to your Windows **Path** environment variable if you run commands from PowerShell or Command Prompt.
4. Install **Visual Studio Code** with the **C/C++** and **CMake Tools** extensions.

## Installation & Compilation Instructions (Windows + CMake + MinGW)

Open PowerShell or Command Prompt inside the `SmartCalculator` directory:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

## Execution Instructions

Run the application from the project root so `data/history.txt` and `data/settings.txt` resolve cleanly:

```powershell
.\build\smart_calculator.exe
```

## Testing Instructions

Build and run the unit test suite:

```powershell
cmake --build build --target calculator_tests
.\build\calculator_tests.exe
ctest --test-dir build --output-on-failure
```

## Known Limitations

- Factorials are capped at `20!` (`2432902008176640000`) to prevent 64-bit unsigned integer overflow.
- Base conversions operate on signed 64-bit integers (`long long`) rather than arbitrary-precision big integers.
- Math operations are performed menu-driven per operation rather than parsing multi-operator parenthesized infix strings like `(2 + 3) * 4`.

## Future Improvements

- Add a recursive-descent / shunting-yard expression parser for full infix expressions.
- Add statistics helpers (mean, median, standard deviation) and unit conversions.
- Add export options (such as CSV) for calculation history.
