/**
 * @file socket.cc
 * @author Lucciano Sileo (alu0101501253@ull.edu.es)
 * @brief Implementation of the Socket class for creating and managing socket
 * connections.
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 */

#include "socket.h"

/**
 * @brief Constructor for the Socket class.
 */
Socket::Socket() {
  sock_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock_fd_ < 0 && errno != EINTR) {
    throw std::runtime_error("Error al crear el socket");
  }
  const char* netcp_ip = std::getenv("NETCP_IP");
  const char* netcp_port = std::getenv("NETCP_PORT");

  local_address_.sin_family = AF_INET;
  local_address_.sin_port =
      netcp_port ? htons(std::stoi(netcp_port)) : htons(8080);
  local_address_.sin_addr.s_addr =
      netcp_ip ? inet_addr(netcp_ip) : INADDR_LOOPBACK;
}

/**
 * @brief Binds the socket to the specified address.
 */
std::error_code Socket::bindSocket(const sockaddr_in& address) {
  // auto address = Socket::make_ip_address(std::nullopt);
  int result = bind(sock_fd_, reinterpret_cast<const sockaddr*>(&address),
                    sizeof(address));
  if (result < 0 && errno != EINTR) {
    throw std::runtime_error("Error al asignar dirección al socket");
    return std::error_code(errno, std::system_category());
  }
  return std::error_code(0, std::system_category());
}

/**
 * @brief Creates a sockaddr_in structure representing the IP address.
 * @param in_address Optional input IP address as a string.
 * @param port Port number.
 * @return std::optional<sockaddr_in> Optional containing sockaddr_in structure.
 */
std::optional<sockaddr_in> Socket::make_ip_address(
    const std::optional<std::string>& in_address, uint16_t port) {
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_port = htons(port);
  if (in_address) {
    std::string ip = *in_address;
    size_t posicion = ip.find(':');
    if (posicion != std::string::npos) {  ///< std::string::npos ~ size_t(-1)
      port = std::stoi(ip.substr(posicion + 1));
      address.sin_port = htons(port);
      ip = ip.substr(0, posicion);
    }
    if (inet_pton(AF_INET, ip.c_str(), &(address.sin_addr)) != 1) {
      throw std::invalid_argument("La dirección IP no es válida");
      return std::nullopt;
    }
  } else {
    throw std::invalid_argument("No se proporcionó una dirección IP");
    return std::nullopt;
  }
  std::cout << std::endl
            << "La ip es: " << ip_address_to_string(address) << std::endl;
  return address;
}

/**
 * @brief Converts a sockaddr_in structure to a string.
 * @param address The sockaddr_in structure.
 * @return std::string The IP address and port as a string.
 */
std::string Socket::ip_address_to_string(const sockaddr_in& address) {
  char ip[INET_ADDRSTRLEN];
  inet_ntop(AF_INET, &(address.sin_addr), ip, INET_ADDRSTRLEN);
  return std::string(ip) + ":" + std::to_string(ntohs(address.sin_port));
}

/**
 * @brief Creates a socket and optionally binds it to a specified address.
 * @param address Optional address to bind to.
 * @return int The file descriptor of the created socket.
 */
int Socket::make_socket(std::optional<sockaddr_in> address) {
  sock_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock_fd_ < 0 && errno != EINTR) {
    throw std::runtime_error("Error: Socket already created");
  }
  if (address) {
    std::error_code result = bindSocket(address.value());
    if (result) {
      throw std::runtime_error("Error: Failed to bind address to the socket");
    }
  }
  return sock_fd_;
}

/**
 * @brief Sends data to the specified destination address.
 * @param buffer The data to be sent.
 * @param destAddress The destination address.
 * @return std::error_code An error code indicating success or failure.
 */
std::error_code Socket::sendTo(const std::vector<uint8_t>& buffer,
                               const sockaddr_in& destAddress) {
  int bytes_sent = sendto(sock_fd_, buffer.data(), buffer.size(), 0,
                          reinterpret_cast<const sockaddr*>(&destAddress),
                          sizeof(destAddress));
  if (bytes_sent < 0 && errno != EINTR) {
    return std::error_code(errno, std::generic_category());
  }
  return std::error_code();
}

/**
 * @brief Receives data from the socket.
 * @param message The buffer to store the received data.
 * @param address The source address.
 * @param buffer_size The size of the buffer.
 * @return std::error_code An error code indicating success or failure.
 */
std::error_code Socket::receive_from(std::vector<uint8_t>& buffer,
                                     sockaddr_in& address) {
  socklen_t src_len = sizeof(address);

  ssize_t bytes_read =
      recvfrom(sock_fd_, buffer.data(), buffer.size(), 0,
               reinterpret_cast<sockaddr*>(&address), &src_len);

  if (bytes_read < 0 && errno != EINTR) {
    ///< Error during reception
    return std::error_code(errno, std::system_category());
  } // else if (bytes_read == 0) {
  //   ///< Connection closed at the other end
  //   return std::make_error_code(std::errc::connection_reset);
  // }

  buffer.resize(bytes_read);

  ///< Success
  return std::error_code(0, std::system_category());
}

/**
 * @brief Receives data from the socket.
 * @param buffer The buffer to store the received data.
 * @param add The source address.
 * @param buffer_size The size of the buffer.
 * @return std::error_code An error code indicating success or failure.
 */
int Socket::make_listen_socket(const sockaddr_in& add) {
  if (sock_fd_ < 0 && errno != EINTR) {
    throw std::runtime_error("Error: Socket already created");
  }

  std::error_code result = bindSocket(add);
  if (result) {
    close(sock_fd_);
    throw std::runtime_error("Error: Failed to bind address to the socket");
  }

  int error_result =
      listen(sock_fd_, 1);  ///< Allow only one connection in listening mode
  if (error_result < 0 && errno != EINTR) {
    close(sock_fd_);
    throw std::runtime_error("Error: Failed to listen on the socket");
  }

  return sock_fd_;
}
