/**
 * @file socket.h
 * @author your name (you@domain.com)
 * @brief Declaration of the Socket class for creating and managing socket
 * connections.
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "tools.h"

// using make_socket_result = std::expected<int, std::error_code>;

class Socket {
 public:
  Socket();

  ~Socket() { close(sock_fd_); }

  void bindSocket();

  std::optional<sockaddr_in> make_ip_address(const std::optional<std::string>&,
                                             uint16_t = 0);

  std::string ip_address_to_string(const sockaddr_in& address);

  int make_socket(std::optional<sockaddr_in> address = std::nullopt);

  std::error_code sendTo(const std::vector<uint8_t>& message,
                         const sockaddr_in& destAddress);

  int getFD() const { return sock_fd_; }

 private:
  int sock_fd_;
  //   struct sockaddr_in local_address_;
  //   struct sockaddr_in
  //       dest_address_;  // Nueva estructura para la dirección de destino
};
