# Dynamic Array Library

A C library providing a dynamic array implementation specifically designed for 
string storage. The array automatically resizes as needed and provides common 
operations like insert, remove, push, and pop.

## Features

- **Automatic resizing**: Grows dynamically as items are added
- **String-specific**: Optimized for storing and managing strings
- **Memory efficient**: Includes optimization functions to minimize memory usage
- **Full API**: Complete set of operations for array manipulation
- **Safe**: Proper memory management and error handling

## Installation

### Clone the Repository

```bash
git clone https://github.com/NahtannL/DynArray.git
cd DynArray
```

### Build

```bash
# Build library
cmake -DCMAKE_BUILD_TYPE:STRING=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS:BOOL=TRUE --no-warn-unused-cli -S . -B build/

cd build/
cmake --build .
```

### CTest

```bash
cd build/
ctest
```

## Changelog

### Version 1.0.0 (2025-10-01)
- Initial release
- Basic dynamic array functionality
- String storage and manipulation
- Memory optimization features