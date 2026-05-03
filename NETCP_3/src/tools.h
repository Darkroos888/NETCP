/**
 * @file tools.h
 * @author Lucciano Sileo (alu0101501253@ull.edu.es)
 * @brief
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 */

#include <arpa/inet.h>
// Provides functions for handling IP addresses and network byte order
// conversion.

#include <fcntl.h>
// Used for file control functions (open).

#include <netinet/in.h>
// Contains structures and constants for internet addresses.

#include <sys/socket.h>
// Provides socket-related functions and structures.

#include <sys/stat.h>
// Defines the structure of data returned by the 'fstat' function, which is used
// to get file status.

#include <unistd.h>
// Provides various low-level functions related to file descriptors, including
// 'read' and 'write'.

#include <atomic>
// For using atomic variables, used for signaling in the program.

#include <cerrno>
// For the 'errno' variable that stores the code of the last error.

#include <csignal>
// For handling signals in the program.

#include <cstdint>
// For fixed-size integer types.

#include <cstring>
// For the 'strerror' function that converts error codes to readable strings.

#include <fstream>
// For file stream operations.

#include <iostream>
// For standard input and output operations.

#include <optional>
// For using the optional type to handle optional program arguments.

#include <stdexcept>
// For standard exception types.

#include <string>
// For string-related operations.

#include <system_error>
// For using std::error_code to represent error conditions.

#include <vector>
// For using std::vector to handle dynamic arrays.

#define BUFFER_MAX 1024  ///< Maximum buffer size for data transfer.

/**
 * @brief Displays help information for netcp.
 */
void show_help();

/**
 * @brief Atomic flag to indicate if a termination signal has been received.
 */
extern std::atomic<bool> quit_requested;

/**
 * @brief Signal handler function to handle termination signals.
 * @param signum The signal number.
 */
void signal_handler(int signum);

/**
 * @brief Receives a file and stores it with the specified filename.
 * @param filename The name of the file to receive.
 * @return std::error_code An error code indicating success or failure.
 */
// static std::error_code netcp_receive_file(const std::string&, sockaddr_in&);

/**
 * @brief Sends a file to the specified destination.
 * @param filename The name of the file to send.
 * @return std::error_code An error code indicating success or failure.
 */
// static std::error_code netcp_send_file(const std::string, sockaddr_in&);

/**
 * @brief
 *
 * @param name
 * @return std::string
 */
std::string getenv(const std::string& name);
