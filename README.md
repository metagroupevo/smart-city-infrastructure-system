# Smart City Infrastructure System

A beginner-friendly standard C++ Data Structures project. It uses structures, fixed and dynamic arrays, pointers, manual traversal, shifting, searching, Merge Sort, and a two-dimensional matrix. Data is intentionally kept only during one program run.

## Requirement and lecture map

The referenced PDF and PowerPoint files were not present in the accessible workspace on November 24, 2026. The mapping therefore uses the lecture titles supplied in the request; slide numbers are marked unavailable rather than invented.

| Required feature | Data structure or method | Relevant lecture | Slide |
|---|---|---|---|
| Five record modules | Structures plus arrays and separate counts | Static Arrays & Traversal Operations | Not available |
| Road positional insertion | Right-shift loop | Static Arrays & Traversal Operations | Not available |
| Record deletion | Left-shift loop | Static Arrays & Traversal Operations | Not available |
| Utility records | Validated fixed-capacity `new[]` array | C++ Pointers & Memory Allocation | Not available |
| Address/dereference | `&`, `*`, `->`, and `pointer + index` | C++ Pointers & Memory Allocation | Not available |
| District links | Fixed `int[5][5]`, nested loops, row processing | Multi-Dimensional Arrays & Matrices | Not available |
| ID lookup | Manual sequential and iterative binary search | Searching Algorithms | Not available |
| ID/name/status ordering | Manual recursive Merge Sort | Advanced Sorting Algorithms | Not available |
| Validation/audit | Input-process-output functions, bounds, tests, Big-O | Linear Architecture & Peer Code Audit | Not available |

Linked lists, stacks, queues, priority queues, and trees are not included because the requested system is completely served by the required arrays, matrix, and algorithms.

## Folder structure

```text
include/  roads.h, facilities.h, emergency.h, utilities.h, requests.h
          algorithms.h, models.h, modules.h, input.h, module_menu.h
src/
  main.cpp         Main dashboard
  roads.cpp        Road records
  facilities.cpp   Public facility records
  emergency.cpp    Emergency service records
  utilities.cpp    Utility monitoring records and pointer access
  requests.cpp     Citizen service requests
  statistics.cpp   City statistics
  search.cpp       Search and Sort Center and ID searches
  sorting.cpp      Merge Sort
  matrix.cpp       District connectivity matrix
  city.cpp         System information, setup, and memory cleanup
  input.cpp        Input validation
  module_menu.cpp  Shared menu for the five management modules
docs/              Technical_Manual.pdf, System_Architecture.pdf, Test_Report.pdf
screenshots/       Folder for your group's screenshots
```

## Compile and run

From `C:\Users\milton\Desktop\Final Project`:

### MinGW g++

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
$sourceFiles = Get-ChildItem src -Filter '*.cpp' -File | ForEach-Object { $_.FullName }
g++ -std=c++17 -Wall -Wextra -pedantic $sourceFiles -Iinclude -o smart_city.exe
.\smart_city.exe
```

The PATH line is required because `g++.exe` and its backend need DLL files stored in `C:\msys64\ucrt64\bin`.

### Visual Studio Developer Command Prompt

```bat
cl /std:c++17 /EHsc /W4 /Iinclude src\*.cpp /Fe:smart_city.exe
smart_city.exe
```

At startup, choose Utility Monitoring capacity from 1 to 100. This is intentionally not auto-resized: a `new[]` allocation has runtime-selected but still fixed capacity until a programmer explicitly reallocates it.

## Valid field values

- Traffic: Low, Medium, High
- Road condition: Good, Fair, Poor, Closed
- Facility status: Operational, Maintenance, Closed
- Emergency availability: Available, Unavailable
- Response status: Ready, Responding, Returning
- Utility status: Normal, Warning, Outage; usage 0–100
- Request priority: Low, Medium, High, Critical
- Request status: Pending, In Progress, Resolved
