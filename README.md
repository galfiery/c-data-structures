# C Data Structures

A collection of data structures and algorithms implemented from scratch in C.

This is a learning project, built to explore fundamental computer science concepts, manual memory management and efficient data organization. Every structure is written in plain, standard C with no external dependencies.

## Goals

- **Understand the fundamentals** by implementing classic data structures and algorithms by hand.
- **Manage memory explicitly**: every allocation has a clear owner and a matching function to release it.
- **Write clean, portable C**: code targets the C17 standard and builds with strict compiler warnings treated as errors.
- **Keep each structure self-contained**, with its own public interface, implementation and example program.

## Repository structure

The repository is organized into independent **modules**, one per data structure family, plus a set of example programs:

```
c-data-structures/
├── Makefile               # Builds every module and example
├── LICENSE
├── docs/                  # Study notes with diagrams, one folder per module
│   └── <module>/
├── <module>/              # One folder per data structure family
│   ├── include/           # Public headers (the module's API)
│   └── src/               # Implementation files
└── examples/
    └── <module>/
        └── main.c         # Example program for the module
```

- `include/` contains the public interface of a module.
- `src/` contains its implementation. Internal types and helper functions stay private to the source files whenever possible.
- `examples/<module>/main.c` is a small program that shows how to use the module.
- `docs/<module>/` contains short study notes on the module's data structures, with diagrams and complexity tables.

## Documentation

Each note explains a data structure conceptually, with diagrams of its layout and main operations, and a summary of their complexity.

- **Linked lists**
  - [Singly linked list](docs/linked-lists/SINGLY-LINKED-LIST.md)
  - [Doubly linked list](docs/linked-lists/DOUBLY-LINKED-LIST.md)
- **Stack**
  - [Stack](docs/stack/STACK.md)
- **Queue**
  - [Queue](docs/queue/QUEUE.md)

## Requirements

- **GCC** with C17 support
- **GNU Make**
- A POSIX-like shell (Linux, macOS, or on Windows MSYS2/MinGW, Git Bash or WSL)

## Building and running

From the repository root:

```sh
make          # build all modules and example programs
make clean    # remove build artifacts
```

Each example is compiled into an executable under `build/examples/<module>/`, and can be run with:

```sh
./build/examples/<module>/main.exe
```

Notes:

- Code is compiled with `-Wall -Wextra -Wpedantic -Werror -std=c17`, so **any warning fails the build**.
- Object files and executables are placed in `build/`, which is ignored by git. Executables use the `.exe` extension on every platform.

## How the build works

The `Makefile` is generic and does not need to be rewritten for each new data structure:

1. The `MODULES` variable lists the modules in the project.
2. Example programs are discovered automatically by looking for `examples/*/main.c`.
3. For each module, a template generates the rules to compile its sources into `build/<module>/`, compile its example, and link them together into `build/examples/<module>/main.exe`.

Each module's `include/` folder, along with those of the modules listed in `<module>_DEPS`, is added to the include path, so headers can be included directly by name.

## Adding a new module

1. Create the module folder with its headers and sources:
   ```
   <module>/
   ├── include/<module>.h
   └── src/<module>.c
   ```
2. Add an example program in `examples/<module>/main.c`. The folder name must match the module name.
3. Add the module to the `MODULES` variable in the `Makefile`. If it depends on other modules, also list them in `<module>_DEPS` (e.g. `queue_DEPS := linked-lists`).
4. Run `make`.
5. Optionally, add a study note in `docs/<module>/` and link it in the [Documentation](#documentation) section.

## Development environment

The `.vscode/` folder contains an IntelliSense configuration for Visual Studio Code (C17). Builds always go through the `Makefile` and `gcc`, so on Windows a GCC toolchain such as MinGW/MSYS2 is required.

## License

This project is released under the MIT License. See [LICENSE](LICENSE) for details.
