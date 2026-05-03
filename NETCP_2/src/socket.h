/**
 * @file socket.h
 * @author Lucciano Sileo (alu0101501253@ull.edu.es)
 * @brief Declaration of the Socket class for creating and managing socket
 * connections.
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 */

#include "tools.h"

class Socket {
 public:
  /**
   * @brief Constructor for the Socket class.
   */
  Socket();

  /**
   * @brief Binds the socket to the specified address.
   */
  std::error_code bindSocket(const sockaddr_in&);

  /**
   * @brief Creates a sockaddr_in structure representing the IP address.
   * @param in_address Optional input IP address as a string.
   * @param port Port number.
   * @return std::optional<sockaddr_in> Optional containing sockaddr_in
   * structure.
   */
  static std::optional<sockaddr_in> make_ip_address(
      const std::optional<std::string>&, uint16_t = 0);

  /**
   * @brief Converts a sockaddr_in structure to a string.
   * @param address The sockaddr_in structure.
   * @return std::string The IP address and port as a string.
   */
  static std::string ip_address_to_string(const sockaddr_in&);

  /**
   * @brief Creates a socket and optionally binds it to a specified address.
   * @param address Optional address to bind to.
   * @return int The file descriptor of the created socket.
   */
  int make_socket(std::optional<sockaddr_in> = std::nullopt);

  /**
   * @brief Sends data to the specified destination address.
   * @param buffer The data to be sent.
   * @param destAddress The destination address.
   * @return std::error_code An error code indicating success or failure.
   */
  std::error_code sendTo(const std::vector<uint8_t>&, const sockaddr_in&);

  /**
   * @brief Gets the file descriptor of the socket.
   * @return int The file descriptor of the socket.
   */
  int getFD() const { return sock_fd_; }

  /**
   * @brief Gets the local address associated with the socket.
   * @return sockaddr_in The local address.
   */
  sockaddr_in getLocalAddress() const { return local_address_; }

  /**
   * @brief Receives data from the socket.
   * @param message The buffer to store the received data.
   * @param address The source address.
   * @param buffer_size The size of the buffer.
   * @return std::error_code An error code indicating success or failure.
   */
  std::error_code receive_from(std::vector<uint8_t>&, sockaddr_in&);

  /**
   * @brief Creates a listening socket bound to the specified address.
   * @param address The address to bind to.
   * @return int The file descriptor of the created listening socket.
   */
  int make_listen_socket(const sockaddr_in&);

 private:
  int sock_fd_;  ///< File descriptor of the socket.
  struct sockaddr_in
      local_address_;  ///< Local address associated with the socket.
};
