# Automated Typeahead Search Core

A high-performance prefix indexing engine built in modern C++. This project demonstrates a memory-efficient implementation of a Trie (Prefix Tree) data structure, designed to execute automated typeahead search queries with microsecond-level dictionary lookup speeds.

## Features

* **$O(L)$ Lookup Complexity:** Prefix resolution time is strictly tied to the length of the query ($L$), completely bypassing standard linear substring scanning bottlenecks.
* **Memory-Safe Architecture:** Utilizes C++ smart pointers (`std::unique_ptr`) to ensure robust memory management and zero memory leaks.
* **Prefix-Sharing Optimization:** Significantly reduces text data replication overhead by sharing structural nodes for common word prefixes.
* **Real-Time Terminal Dashboard:** Features a dynamic, POSIX-style terminal user interface built using the native Windows API (`<windows.h>`) to capture live keystrokes without waiting for the `Enter` key.

## Technical Stack

* **Language:** C++ (compiled with C++17/20 standards)
* **Core Data Structure:** Trie (Prefix Tree)
* **Environment:** Windows (utilizes `<windows.h>` for console manipulation)
* **Compiler:** GCC (MinGW)

## Getting Started

### Prerequisites
You need the `g++` compiler installed on your Windows machine (via MinGW or MSYS2).

### Compilation
Open your terminal in the project directory and run the following command to compile the code:

```bash
g++ main.cpp -o engine
