# CSV Table (C)

This project is a small C library for loading, manipulating and saving tabular data
stored in CSV files.

The main goal of the project is to explore low-level programming concepts such as
manual memory management, modular code organization, dynamic libraries and robust
file processing in C.

The library loads a CSV file into an in-memory table structure, allows simple
operations on the data (such as filtering rows), and writes the result back to a CSV
file.

CSV loading is implemented using the **libcsv** library and follows a streaming
approach. The file is processed in small chunks instead of being read all at once.
Fields may arrive split across multiple reads, which requires explicit memory
management and clear ownership of allocated strings. This avoids common issues found
in naive line-based CSV parsing and handles quoted fields correctly.

The internal representation of the table is not exposed in the public API. Users
interact with the table only through a small set of functions, keeping implementation
details encapsulated and separated from the interface.

The code was refactored during development to reduce duplication, improve clarity and
separate responsibilities between modules.
