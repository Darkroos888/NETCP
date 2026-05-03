/**
 * @file netcp.cc
 * @author Lucciano Sileo (alu0101501253@ull.edu.es)
 * @brief
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 */

#include "file.h"
#include "socket.h"
#include "tools.h"

#define kTakeIp "NETCP_IP"
#define kTakePort "NETCP_PORT"

/**
 * @brief Structure to hold program options parsed from command line arguments.
 */
struct program_options {
  bool show_help = false;  ///< Flag to indicate if help should be displayed.
  std::string filename;    ///< The filename specified in the command line.
  bool listen = false;     ///< Flag to indicate if the program should listen.
};

/**
 * @brief Parses command line arguments to obtain program options.
 * @param argc The number of command line arguments.
 * @param argv Array of command line argument strings.
 * @return std::optional<program_options> Optional containing program options.
 */
std::optional<program_options> parse_args(int argc, char* argv[]) {
  std::vector<std::string_view> args(argv + 1, argv + argc);
  program_options options;
  for (auto it = args.begin(), end = args.end(); it != end; ++it) {
    if (*it == "-h" || *it == "--help") {
      options.show_help = true;
    } else if (*it == "-l") {
      options.listen = true;
    } else {
      options.filename = *it;
    }
  };
  return options;
}

std::error_code netcp_receive_file(const std::string& filename,
                                   sockaddr_in& address) {
  File file(filename, O_WRONLY | O_CREAT | O_TRUNC);
  Socket socket;
  // Buffer size for reading and sending fragments of the file
  try {
    socket.bindSocket(address);
  } catch (const std::invalid_argument& e) {
    close(socket.getFD());
    close(file.getFD());
    std::cerr << "Error: " << e.what() << std::endl;
  }

  std::vector<uint8_t> buffer(BUFFER_MAX);

  do {
    try {
      // Send the fragment through the socket
      socket.receive_from(buffer, address);
    } catch (const std::invalid_argument& e) {
      close(socket.getFD());
      close(file.getFD());
      std::cerr << "Error: " << e.what() << std::endl;
      // Handle invalid socket descriptor error
      return std::error_code(errno, std::system_category());
    } catch (const std::system_error& e) {
      close(socket.getFD());
      close(file.getFD());
      std::cerr << "Error: " << e.what() << std::endl;
      // Handling other system errors
      return std::error_code(errno, std::system_category());
    }

    try {
      file.write_file(buffer);
    } catch (const std::invalid_argument& e) {
      close(socket.getFD());
      close(file.getFD());
      std::cerr << "Error: " << e.what() << std::endl;
      return std::error_code(errno, std::system_category());
    } catch (const std::system_error& e) {
      close(socket.getFD());
      close(file.getFD());
      std::cerr << "Error: " << e.what() << std::endl;
      // Handling other system errors
      return std::error_code(errno, std::system_category());
    }
  } while (!buffer.empty() && !quit_requested);
  close(file.getFD());
  close(socket.getFD());
  // Success
  return std::error_code(0, std::system_category());
}

/**
 * @brief
 *
 * @param filename
 * @param address
 * @return std::error_code
 */
std::error_code netcp_send_file(const std::string& filename,
                                sockaddr_in& address) {
  File file(filename, O_RDONLY);

  std::vector<uint8_t> buffer(BUFFER_MAX);
  Socket socket;

  do {
    sleep(0.0001);
    // buffer.resize(BUFFER_MAX);
    try {
      file.read_file(buffer);
    } catch (const std::invalid_argument& e) {
      close(socket.getFD());
      close(file.getFD());
      std::cerr << "Error: " << e.what() << std::endl;
      // Handle invalid socket descriptor error
      return std::error_code(errno, std::system_category());
    } catch (const std::system_error& e) {
      close(socket.getFD());
      close(file.getFD());
      std::cerr << "Error: " << e.what() << std::endl;
      // Handling other system errors
      return std::error_code(errno, std::system_category());
    }

    try {
      socket.sendTo(buffer, address);
    } catch (const std::invalid_argument& e) {
      close(socket.getFD());
      close(file.getFD());
      std::cerr << "Error: " << e.what() << std::endl;
      return std::error_code(errno, std::system_category());
    } catch (const std::system_error& e) {
      close(socket.getFD());
      close(file.getFD());
      std::cerr << "Error: " << e.what() << std::endl;
      return std::error_code(errno, std::system_category());
    }
  } while (!buffer.empty() && !quit_requested);

  close(file.getFD());
  close(socket.getFD());

  return std::error_code(0, std::system_category());
}

/**
 * @brief Main function of the netcp program.
 * @param argc The number of command line arguments.
 * @param argv Array of command line argument strings.
 * @return int The exit status of the program.
 */
int main(int argc, char* argv[]) {
  std::optional<program_options> types_program = parse_args(argc, argv);

  // Programme interruption signals
  struct sigaction signal_action {};
  signal_action.sa_handler = &signal_handler;
  sigaction(SIGQUIT, &signal_action, NULL);
  sigaction(SIGHUP, &signal_action, NULL);
  sigaction(SIGTERM, &signal_action, NULL);
  sigaction(SIGINT, &signal_action, NULL);

  std::string ip_string = getenv(kTakeIp) ? getenv(kTakeIp) : "127.0.0.1";

  uint16_t port_uint =
      getenv(kTakePort) ? static_cast<uint16_t>(atoi(getenv(kTakePort))) : 8080;

  sockaddr_in address = Socket::make_ip_address(ip_string, port_uint).value();

  std::error_code result;
  // Different options
  if (!types_program) {
    show_help();
    return EXIT_FAILURE;
  } else if (types_program.value().show_help) {
    show_help();
    return EXIT_SUCCESS;
  } else if (types_program.value().listen) {
    try {
      netcp_receive_file(argv[2], address);
    } catch (const std::invalid_argument& e) {
      std::cerr << "Error: " << e.what() << std::endl;
      return errno;
    } catch (const std::system_error& e) {
      std::cerr << "Error: " << e.what() << std::endl;
      // Handling other system errors
      return errno;
    }
  } else {
    try {
      result = netcp_send_file(argv[1], address);
    } catch (const std::invalid_argument& e) {
      std::cerr << "Error: " << e.what() << std::endl;
      return errno;
    } catch (const std::system_error& e) {
      std::cerr << "Error: " << e.what() << std::endl;
      // Handling other system errors
      return errno;
    }
  }

  if (result) {
    // An error occurred during execution
    std::cerr << "Error: " << result.message() << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
