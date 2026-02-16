# Advance C Final Project - File System Simulator

This project is a file system simulator implemented in C. It provides a command-line interface to interact with a virtual file system, supporting common operations like listing files, changing directories, creating/removing directories, and more.

## Features

The simulator supports the following commands:

-   `ls`: List directory contents.
-   `cd [path]`: Change the current directory.
-   `mkdir [name]`: Create a new directory.
-   `rmdir [name]`: Remove an empty directory.
-   `put [filename]`: Create a file in the current directory.
-   `get [filename]`: Read a file (simulated).
-   `cat [filename]`: Display file content.
-   `rm [filename]`: Remove a file.
-   `status`: Show file system status (e.g., remaining space).
-   `help`: Display available commands and help information.
-   `exit`: Exit the simulator and save state.

## Compilation

To compile the project, you can use the provided `makefile`. Ensure you have `gcc` and `make` installed.

```bash
make
```

 This will generate an executable named `run.exe`.

## Usage

Run the compiled executable:

```bash
./run.exe
```

Follow the on-screen prompts to interact with the file system.

## Project Structure

-   `main.c`: Entry point of the application. Handles the main loop and user input.
-   `ui.c`: Handles user interface and input parsing.
-   `data.c`: core logic for file system data structures and operations.
-   `data.h`, `main.h`, `ui.h`: Header files.
-   `makefile`: Build script.

## Author

-   [Chiang-Chun-Hung]
