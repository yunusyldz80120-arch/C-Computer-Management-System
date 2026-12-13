# C Computer Management System

## Overview
![Language](https://img.shields.io/badge/Language-C-blue)
![Compiler](https://img.shields.io/badge/Compiler-GCC-green)
![Status](https://img.shields.io/badge/Status-In%20Development-yellow)
![Memory](https://img.shields.io/badge/Memory-Dynamic-orange)
![Concept](https://img.shields.io/badge/Concept-Pointers-purple)
![Concept](https://img.shields.io/badge/Concept-Structs-blue)
![Design](https://img.shields.io/badge/Design-Encapsulation-teal)

This repository presents a progressive implementation of a computer management system written in the C programming language.

The project explores fundamental and intermediate C programming concepts through four incremental implementations. Each version builds upon the previous one, introducing new programming techniques while improving code organization, memory management, data integrity, and maintainability.

Rather than focusing solely on the functionality of a computer management system, this project demonstrates how a simple C program can evolve into a more structured and maintainable software design.

## Learning Objectives

- Understanding structures and nested structures
- Simplifying data types using `typedef`
- Working with pointers and memory addresses
- Managing dynamically allocated memory
- Understanding pass-by-value and pointer-based parameter passing
- Implementing const correctness
- Separating read and write operations
- Understanding static storage duration and internal linkage
- Implementing basic encapsulation techniques
- Managing object lifecycles
- Validating data and handling errors

## Project Structure

```text
C-Computer-Management-System/
│
├── 01_Nested_Struct.c.c
├── 02_Typedef_and_Pointers.c.c
├── 03_Const_and_Memory.c.c
├── 04_Static.c
└── README.md
```

## Project Architecture

The system represents a computer using three interconnected data structures.

```text
Computer
│
├── Name
├── ID (Version 04)
│
├── Processor (CPU)
│   ├── Model
│   ├── Frequency
│   └── Core Count
│
└── Memory (RAM)
    ├── Capacity
    └── Speed
```

This hierarchical structure provides a practical example of composition in C, where complex data models are created by combining smaller, reusable structures.

---

## Implementation Stages

### 01 — Nested Structures

The first implementation introduces the fundamental concepts of structures and nested structures.

A computer is represented as a combination of processor and memory structures, allowing related hardware information to be organized within a single data model.

**Key concepts:**

- Structure declaration and initialization
- Nested structures
- Character arrays and string operations
- Structure assignment
- Member access using the dot operator
- Passing structures to functions by value

In this version, the `info()` function receives a copy of the computer structure and displays its hardware specifications.

```c
void info(struct computer cmp1);
```

This implementation establishes the foundation for the following versions.

---

### 02 — Typedef and Pointers

The second implementation improves the initial design by introducing type aliases, pointers, and dynamic memory allocation.

The `typedef` keyword simplifies structure declarations and improves code readability.

Instead of passing an entire structure by value, functions receive a pointer to the corresponding structure.

```c
void info(computer_t *cmp0);
```

**Key improvements:**

- Custom data types using `typedef`
- Pointer-based structure access
- Arrow operator (`->`)
- Dynamic memory allocation using `malloc()`
- Memory deallocation using `free()`
- NULL pointer validation
- Avoiding unnecessary structure copies

Dynamic memory allocation is performed using:

```c
computer_t *cmp1 = malloc(sizeof(*cmp1));
```

The allocated memory is released when it is no longer required:

```c
free(cmp1);
```

This version introduces explicit control over memory allocation and object lifetime.

---

### 03 — Const Correctness and Memory Management

The third implementation focuses on data integrity, controlled modification, and clearer function responsibilities.

The `const` keyword is introduced to distinguish functions that only read data from functions that modify it.

```c
void info(const computer_t *cmp0);
```

This prevents the function from accidentally modifying the computer structure through its parameter.

Pointers to nested structures are also used to simplify access to hardware components.

```c
const precessor_t *cpu = &cmp0->cpu;
const memory_t *ram = &cmp0->ram;
```

Dedicated functions are introduced for updating hardware specifications.

```c
int update_cpu(computer_t *cmp0,
               float frequency0,
               int cores0);

int update_ram(computer_t *cmp0,
               int capacity0,
               int speed0);
```

**Key improvements:**

- Const correctness
- Read-only access through pointers
- Controlled data modification
- Direct access to nested structures through pointers
- Function return status handling
- Floating-point CPU frequency representation
- Separation of read and write responsibilities

This implementation demonstrates how function interfaces can communicate their intended behavior while improving data integrity.

---

### 04 — Static Variables and Encapsulation

The fourth implementation combines the previous concepts into a more comprehensive computer management system.

It introduces file-scope static variables, private helper functions, persistent local state, hardware validation, automatic ID generation, and object lifecycle management.

#### Internal State Management

```c
static int active_computers = 0;
static int total_created = 0;
static const int MAX_COMPUTERS = 100;
```

These variables are used to track system-level information, including the number of active computers, total successful creations, and a configured capacity limit.

The file-scope `static` keyword gives these variables internal linkage, preventing direct access by name from other translation units.

#### Automatic ID Generation

```c
static int generate_last_id(void)
{
    static int last_id = 1000;
    last_id++;

    return last_id;
}
```

The local static variable retains its value between function calls, allowing sequential IDs to be generated for newly created computers.

#### Input Validation

Internal validation functions check whether CPU and RAM specifications contain positive values.

```c
static int vallast_idate_cpu(float frequency, int cores);

static int vallast_idate_ram(int capacity, int speed);
```

These functions are used during computer creation and hardware updates to reject invalid numeric parameters.

#### Object Lifecycle Management

The system provides dedicated functions for creating, updating, displaying, and destroying computer objects.

| Function | Responsibility |
|---|---|
| `create_computer()` | Allocates and initializes a computer |
| `destroy_computer()` | Releases allocated memory and updates the active counter |
| `info()` | Displays computer specifications |
| `update_cpu()` | Validates and updates CPU specifications |
| `update_ram()` | Validates and updates RAM specifications |
| `show_statistics()` | Displays system statistics |
| `generate_last_id()` | Generates sequential computer IDs |
| `vallast_idate_cpu()` | Validates CPU parameters |
| `vallast_idate_ram()` | Validates RAM parameters |

**Key improvements:**

- File-scope static variables
- Local static variables
- Internal linkage
- Private helper functions
- Automatic ID generation
- Hardware parameter validation
- Centralized object creation and destruction
- System statistics
- Basic encapsulation techniques

Although C does not provide native classes or access modifiers, this implementation demonstrates how similar design principles can be approached using structures, functions, pointers, and internal linkage.

---

## Implementation Comparison

| Feature | V1 | V2 | V3 | V4 |
|---|:---:|:---:|:---:|:---:|
| Structures | ✓ | ✓ | ✓ | ✓ |
| Nested structures | ✓ | ✓ | ✓ | ✓ |
| Typedef | — | ✓ | ✓ | ✓ |
| Pointers | — | ✓ | ✓ | ✓ |
| Dynamic memory allocation | — | ✓ | ✓ | ✓ |
| Const correctness | — | — | ✓ | ✓ |
| Hardware update functions | — | — | ✓ | ✓ |
| Static variables | — | — | — | ✓ |
| Internal helper functions | — | — | — | ✓ |
| Hardware validation | — | — | — | ✓ |
| Automatic ID generation | — | — | — | ✓ |
| Object lifecycle functions | — | — | — | ✓ |
| System statistics | — | — | — | ✓ |

## Technologies and Tools

- **Language:** C
- **Compiler:** GCC
- **Development environment:** Visual Studio Code
- **Version control:** Git
- **Repository hosting:** GitHub

The project uses standard C libraries and does not require external dependencies.

## Compilation and Execution

Each source file contains its own `main()` function and should be compiled independently.

### Requirements

- GCC or another compatible C compiler
- Terminal or command-line environment

### Compile

```bash
gcc -std=c11 -Wall -Wextra 04_Static.c -o computer.exe
```

### Run on Windows

```powershell
.\computer.exe
```

### Run on Linux or macOS

```bash
gcc -std=c11 -Wall -Wextra 04_Static.c -o computer
./computer
```

## Software Design Principles

Throughout its development, the project explores several important software engineering principles:

- **Composition:** Combining smaller structures into complex data models.
- **Encapsulation:** Restricting access to internal state and helper functions.
- **Separation of concerns:** Assigning specific responsibilities to individual functions.
- **Data integrity:** Protecting data through const correctness and parameter validation.
- **Resource management:** Explicitly controlling memory allocation and deallocation.
- **Maintainability:** Progressively improving code organization and readability.

## Known Limitations

This repository is an educational implementation and is still under development.

The current version requires further improvements in allocation failure handling, string bounds checking, capacity-limit enforcement, and pointer validation within the demonstration code.

## Future Improvements

- Modular programming using `.h` and `.c` files
- Opaque structures and stronger encapsulation
- Improved error handling
- Safe string operations
- Consistent capacity management
- Dynamic computer collections
- Computer searching and filtering
- File-based data persistence
- Automated unit testing
- Makefile-based compilation
- Interactive command-line interface

## Conclusion

This project documents a step-by-step progression from basic C structures to more advanced programming techniques involving pointers, dynamic memory management, const correctness, and internal state management.

Its primary purpose is to develop a deeper understanding of the C programming language and establish a strong foundation for modular programming, systems programming, and maintainable software development.

## Author

**Yunus Yıldız**

Developed as part of an ongoing journey in C programming, memory management, and software engineering.
