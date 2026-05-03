/**
 * @file socket.cc
 * @author your name (you@domain.com)
 * @brief Implementation of the Socket class for creating and managing socket
 * connections.
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "socket.h"

Socket::Socket() {
  sock_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock_fd_ < 0) {
    throw std::runtime_error("Error al crear el socket");
    // close(sock_fd_);
  }
}

void Socket::bindSocket() {
  auto address = Socket::make_ip_address(std::nullopt);
  if (!address) {
    throw std::runtime_error("Error al crear la dirección del socket");
  }
  int result = bind(sock_fd_, reinterpret_cast<const sockaddr*>(&address),
                    sizeof(address));
  if (result < 0) {
    throw std::runtime_error("Error al asignar dirección al socket");
  }
}

std::optional<sockaddr_in> Socket::make_ip_address(
    const std::optional<std::string>& in_address, uint16_t port) {
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_port = htons(port);

  if (in_address) {
    std::string ip = *in_address;
    size_t posicion = ip.find(':');

    if (posicion != std::string::npos) {
      port = std::stoi(ip.substr(posicion + 1));
      address.sin_port = htons(port);
      ip = ip.substr(0, posicion);
    } else {
      throw std::invalid_argument(
          "La dirección IP no contiene un número de puerto válido");
      return std::nullopt;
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

std::string Socket::ip_address_to_string(const sockaddr_in& address) {
  char ip[INET_ADDRSTRLEN];
  inet_ntop(AF_INET, &(address.sin_addr), ip, INET_ADDRSTRLEN);
  return std::string(ip) + ":" + std::to_string(ntohs(address.sin_port));
}

int Socket::make_socket(std::optional<sockaddr_in> address) {
  if (sock_fd_ < 0) {
    throw std::runtime_error("Error: Socket already created");
  }

  if (address) {
    int result =
        bind(sock_fd_, reinterpret_cast<const sockaddr*>(&address.value()),
             sizeof(sockaddr_in));
    if (result < 0) {
      close(sock_fd_);
      throw std::runtime_error("Error: Failed to bind address to the socket");
    }
  }

  return sock_fd_;
}

std::error_code Socket::sendTo(const std::vector<uint8_t>& buffer,
                               const sockaddr_in& destAddress) {
  int bytes_sent = sendto(sock_fd_, buffer.data(), buffer.size(), 0,
                          reinterpret_cast<const sockaddr*>(&destAddress),
                          sizeof(destAddress));

  std::cout << "Enviar info" << buffer.data() << std::endl;
  if (bytes_sent < 0) {
    return std::error_code(errno, std::generic_category());
    close(sock_fd_);
  }
  return std::error_code();
}
