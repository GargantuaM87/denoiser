# Denoiser

A native Linux desktop application to find wasted disk space in software development projects and explain where it exactly went.

Can help get rid of accumulated gigabytes of build artifacts, dependency caches, old binaries, generated files, and duplicate assets.

(Most of this is still under the works...)

## Features

- Visualizing a directory as a nested tree
- Printing out summaries of directory information
- Searching for the largest files, filtering with minimum memory requirements, and filtering for file extensions

## Requirements 
- Linux (Ubuntu, and my other distros should suffice)
- CMake 3.20 or newer
- A C++20 compiler 
- The following dependences:
    - `fmt`
    - `GoogleTest` (only if testing)

## Build Instructions
Make sure to have the required libraries installed system-wide before building.

1. Clone the repository
```bash
git clone https://github.com/GargantuaM87/denoiser
cd denoiser
```

2. Build the project
```bash
cmake -S . -B build
cmake --build build
```

3. Optionally run the tests
```bash
cd build && ctest
```
or
```bash
cd build && ./test/tests
```

## Usage Examples
The CLI binary is listed under `build/src` as `denoiser`

### To Start
```bash
./build/src/denoiser ~/whatever-path tree --human --ignore build .git
```

Each invocation scans the specified directory, runs one command, prints its result, and exits. Pass multiple file or directory names after a single `--ignore`, separated by spaces.

### Commands
``` 
 /home/ayinde-abrams/Documents/Denoiser/build/src/denoiser <directory> tree [--human] [--ignore <name> ...]
	Prints the directory in a tree format.
  /home/ayinde-abrams/Documents/Denoiser/build/src/denoiser<directory> search <parameter> [--ignore <name> ...]
	--largest [--dir | --file] <n>
		Lists the n largest files with optional file and directory filters.
	--min-size <size>
		Lists files and directories that meet the minimum size requirement.
	--extension <ext>
		List files with the following extention.
  /home/ayinde-abrams/Documents/Denoiser/build/src/denoiser help
```
Run `denoiser help` to print the command syntax.

## Limitations
- So far, operating on giant directories is a very slow task unless the user excludes large directories with `--ignore`
- Of course operating on directories with insufficient permissions is a no-go. 

## Future Plans
- Making the architecture much more modular
- Creating a more thorough scanning engine
- Adding a Qt interface


