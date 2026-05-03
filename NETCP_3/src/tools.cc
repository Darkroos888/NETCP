/**
 * @file tools.cc
 * @author Lucciano Sile (alu0101501253@ull.edu.es)
 * @brief
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 */

#include "tools.h"

#include "file.h"
#include "socket.h"

/**
 * @brief Displays help information for netcp.
 */
void show_help() {
  std::cout << "netcp: falta un archivo como argumento\nModo de empleo: netcp "
               "[-h] ORIGEN\n";
}

/**
 * @brief Signal handler function to handle termination signals.
 * @param signum The signal number.
 */
void signal_handler(int signum) {
  write(STDERR_FILENO, "netcp: terminando... (signal ", 29);
  write(STDERR_FILENO, std::to_string(signum).c_str(), 1);
  write(STDERR_FILENO, ")\n", 2);
  quit_requested.store(true);
}

/**
 * @brief Atomic flag to indicate if a termination signal has been received.
 */
std::atomic<bool> quit_requested(false);

/**
 * @brief
 *
 * @param name
 * @return std::string
 */
std::string getenv(const std::string& name) {
  char* value = getenv(name.c_str());
  return (value) ? std::string(value) : std::string();
}
