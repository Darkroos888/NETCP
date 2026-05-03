# NETCP_1 - File Transfer Utility

## Overview

NETCP_1 is a simple file transfer utility designed for educational purposes. It consists of a C++ program that allows users to transfer files from one system to another using UDP. The program includes three main components:

1. **File Class (`file.h`, `file.cc`):** Handles file I/O operations, such as opening, reading, and obtaining file information.

2. **Socket Class (`socket.h`):** Manages socket connections for sending and receiving data between systems.

3. **Tools (`tools.h`, `tools.cc`):** Provides utility functions for displaying program information and handling command-line arguments.

## Usage

To use NETCP_1, follow these steps:

1. **Compile the Code:**
    - Execute the `make` command to compile the source code.
    - The executable will be named `netcp_1` and will be located in the `bin` directory.

2. **Run the Program:**
    - Run the compiled program with the following command:
        ```bash
        ./bin/netcp_1 <filename>
        ```
    - Replace `<filename>` with the path of the file you want to transfer.

3. **Additional Options:**
    - Use the `-h` or `--help` option to display program usage information:
        ```bash
        ./bin/netcp_1 -h
        ```

## Dependencies

- The program relies on standard C++ libraries and system calls for file and socket operations.
- It is developed and tested on a Unix-based system.

## Author

- **Author:** Lucciano Sileo
- **Contact:** alu0101501253@ull.edu.es

## Version and Date

- **Version:** 0.1
- **Date:** 02/12/23

## License

This program is provided under the MIT License. See the LICENSE file for details.

## Disclaimer

This program is a learning project and may not be suitable for production use. Use it at your own risk.