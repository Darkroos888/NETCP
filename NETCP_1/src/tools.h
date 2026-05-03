/**
 * @file tools.h
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 *
 */

#include <arpa/inet.h>
#include <fcntl.h>  // Para las funciones de control de archivos (e.g., open)
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>  // Para las funciones de bajo nivel relacionadas con el sistema de archivos (e.g., read, write)
#include <unistd.h>

#include <cerrno>  // Para la variable errno que almacena el código del último error
#include <cstring>  // Para la función strerror que convierte códigos de error en cadenas legibles
#include <fstream>
#include <iostream>  // Para la entrada y salida estándar
#include <optional>
#include <stdexcept>
#include <string>
#include <system_error>  // Para el uso de std::error_code
#include <vector>        // Para el uso de std::vector

void show_help();

void Usage(int argc, char* argv[]);
