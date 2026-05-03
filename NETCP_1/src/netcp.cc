/**
 * @file netcp.cc
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 *
 */
#include "file.h"
#include "socket.h"
#include "tools.h"

const size_t kMaxSize = 1024;

int main(int argc, char* argv[]) {
  Usage(argc, argv);

  // Obtener el nombre del archivo de origen
  File file(argv[1]);

  // Verificar si el archivo existe
  if (file.getFD() < 0) {
    std::cerr
        << "netcp: no se puede abrir el archivo : No such file or directory\n";
    return 1;  // Código de salida no válido
  }

  // Verificar si el archivo es mayor de 1 KiB
  if (file.getSize() > kMaxSize) {
    std::cerr << "netcp: el archivo tiene un tamaño superior a 1 KiB\n";
    return 1;  // Código de salida no válido
  }

  // Leer el contenido del archivo en un vector
  std::vector<uint8_t> buffer(file.getSize());
  std::error_code result1 = file.read_file(buffer);

  if (result1) {
    std::cerr << result1 << " Error al leer el archivo: " << result1.message()
              << std::endl;
    // Manejar el error
  } else {
    std::cout << "Se abrió correctamente el archivo" << std::endl;
  }

  // Crear un objeto Socket
  Socket mySocket;

  // Establecer la dirección IP y puerto de destino
  auto destAddress = mySocket.make_ip_address("127.0.0.1:8080");
  if (!destAddress) {
    std::cerr << "netcp: error al crear la dirección IP\n";
    return 1;  // Código de salida no válido
  } else {
    std::cout << mySocket.ip_address_to_string(*destAddress)
              << " netcp: Se estableció la IP y el puerto correctamente\n";
  }

  // Enviar el contenido del archivo al servidor usando UDP
  try {
    mySocket.sendTo(buffer, destAddress.value());
    // Envío exitoso, hacer algo más si es necesario
  } catch (const std::invalid_argument& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    // Manejar el error de descriptor de socket no válido
  } catch (const std::system_error& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    // Manejar otros errores de sistema
  }
  std::cout << "Archivo enviado correctamente\n";

  close(file.getFD());
  close(mySocket.getFD());

  return 0;  // Código de salida válido
}