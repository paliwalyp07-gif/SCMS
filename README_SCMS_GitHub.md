# Smart Campus Management System (SCMS)


SCMS demonstrates how classes, inheritance, abstraction, polymorphism, composition, STL containers, exception handling and file handling can be applied to a practical campus-management scenario.

> **Project level:** Second-year B.Tech / C++ OOP  
> **Language:** C++17  
> **Interface:** Console-based  
> **External dependencies:** None

---

## Overview

The Smart Campus Management System is designed as a learning project. It organizes campus-related records and operations into six modules:

| Module | Main functionality |
|---|---|
| Person Management | Register, list, search and manage students, graduate students, faculty and staff |
| Courses & Enrollment | Create courses, enroll students, enforce capacity, maintain a waiting list and promote waiting students |
| Library Management | Add books and journals, issue and return items, retain issue history and calculate overdue fines |
| Fees & Finance | Maintain fee records, record payments, add fines, view outstanding balances and print invoices |
| Hostel Management | Create rooms, view occupancy, allocate rooms and record room vacancies |
| Campus Reports | Display campus summaries and save consolidated report files |

## OOP concepts demonstrated

- **Encapsulation:** Class data is kept behind controlled public methods.
- **Abstraction:** Abstract base classes define common interfaces.
- **Inheritance:** Specialized classes reuse and extend base-class behavior.
- **Runtime polymorphism:** Virtual functions allow derived implementations to be used through base-class interfaces.
- **Multiple and virtual inheritance:** Demonstrated through service-interface relationships.
- **Composition:** Larger campus services manage related objects.
- **Operator overloading:** Selected operators provide meaningful behavior for project classes.
- **Static members:** A shared in-memory invoice counter demonstrates class-level data.
- **STL:** Standard containers and algorithms support record management.
- **Exception handling:** Invalid operations and input conditions are handled with exceptions.
- **File handling:** Text files preserve application records between runs.

## Getting started

### Requirements

- A C++17-compatible compiler:
  - GCC / MinGW-w64
  - Clang
  - Microsoft Visual C++ with C++17 support
- A terminal or C++ IDE such as VS Code or Code::Blocks
- No third-party libraries are required.

### Compile and run on Windows

Open a terminal in the folder containing `main.cpp`:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o scms.exe
```

Run the program:

```powershell
.\scms.exe
```

### Compile and run on Linux or macOS

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o scms
./scms
```

The application creates a `data` directory in its working directory when it saves records.

## Data storage

SCMS uses simple text files for educational persistence. Depending on the module, the application stores records such as:

- Person records
- Courses and enrollments
- Library catalog and issued-item records
- Fee records
- Hostel rooms and allocations
- Generated campus and hostel reports

The text format uses `|` as a field separator. The program replaces that character in entered fields to avoid breaking the record format.


## Testing

The project includes a manual test checklist covering normal operations and invalid or boundary conditions, including:

- Duplicate or invalid person records
- Course capacity and waiting-list promotion
- Library issue and return operations
- Overdue fine calculation
- Fee payment and outstanding balance
- Hostel room capacity and allocation
- Saving and reloading records

## Known limitations and possible improvements

This is a classroom learning project, not a production university portal.

| Current limitation | Possible future improvement |
|---|---|
| Console-only interface | Add a desktop or web front end |
| Plain-text file storage | Move to SQLite or another database |
| No user login or role-based permissions | Add authentication and access control |
| Library dates use simulated campus-day numbers | Use real calendar dates and date validation |
| Library overdue fines are not automatically posted to the finance module | Add a verified fine-transfer workflow |
| Invoice counter is in-memory | Persist invoice numbering and add transaction/audit records |
| No concurrent multi-user operation | Add safe data access and transaction handling |

## Learning reference and attribution

This project was independently written as a student learning implementation. Its **high-level module organization** was informed by the public [Smart Campus Management System reference repository], which describes people, courses/enrollment, library, finance, hostel and reporting modules.



## Academic note

This project was developed to practise C++ Object-Oriented Programming and software organization. Review the implementation, run the program, and make sure you can explain the classes, design choices, limitations and test cases before presenting or submitting it.

---


