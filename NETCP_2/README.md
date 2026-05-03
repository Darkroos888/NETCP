# NETCP_2 - Práctica 2: Programación de aplicaciones - Parte II

## Autor
- **Nombre:** Lucciano Sileo
- **Correo:** alu0101501253@ull.edu.es
- **Fecha:** 13/09/2023

## Descripción
Este proyecto implementa un programa de transferencia de archivos entre dos sistemas utilizando sockets UDP. El programa consta de tres archivos principales: `file.cc`, `netcp.cc`, y `socket.cc`. Estos archivos contienen la implementación de las clases `File` y `Socket`, que se encargan de manejar operaciones de entrada/salida de archivos y conexiones de sockets, respectivamente.

## Archivos

### file.cc
Contiene la implementación de la clase `File`, utilizada para manejar operaciones de entrada/salida de archivos.

#### Funciones

- **Constructor File(const char*, int):** Crea una instancia de la clase `File` con el nombre del archivo y las banderas especificadas.

- **Constructor sobrecargado File(const char*, int, size_t):** Constructor adicional que permite especificar el tamaño del archivo.

- **read_file(std::vector<uint8_t>&):** Lee datos desde el archivo y los almacena en el búfer proporcionado.

- **write_file(const std::vector<uint8_t>&):** Escribe datos desde el búfer al archivo.

### netcp.cc
Contiene la función principal `main` y otras funciones auxiliares para ejecutar el programa de transferencia de archivos.

#### Funciones

- **parse_args(int, char*[]):** Analiza los argumentos de la línea de comandos y devuelve una estructura con las opciones del programa.

- **main(int, char*[]):** Función principal del programa. Inicia la transferencia de archivos según las opciones proporcionadas.

### socket.cc
Contiene la implementación de la clase `Socket`, que se encarga de crear y gestionar conexiones de sockets.

#### Funciones

- **Constructor Socket():** Crea una instancia de la clase `Socket` y un socket UDP.

- **bindSocket():** Asocia el socket a una dirección específica.

- **make_ip_address(const std::optional<std::string>&, uint16_t):** Crea una estructura sockaddr_in que representa una dirección IP.

- **ip_address_to_string(const sockaddr_in&):** Convierte una estructura sockaddr_in a una cadena de texto.

- **make_socket(std::optional<sockaddr_in>):** Crea un socket y, opcionalmente, lo asocia a una dirección específica.

- **sendTo(const std::vector<uint8_t>&, const sockaddr_in&):** Envía datos a una dirección específica.

- **getLocalAddress():** Obtiene la dirección local asociada al socket.

- **receive_from(std::vector<uint8_t>&, sockaddr_in&, size_t):** Recibe datos del socket.

- **make_listen_socket(const sockaddr_in&):** Crea un socket en modo escucha y lo asocia a una dirección.

### tools.cc
Contiene funciones de utilidad utilizadas en el programa.

#### Funciones

- **show_help():** Muestra información de ayuda para el programa.

- **netcp_receive_file(const std::string&):** Recibe un archivo y lo almacena con el nombre especificado.

- **netcp_send_file(const char*):** Envía un archivo a la dirección especificada.

- **signal_handler(int):** Función manejadora de señales de terminación.

## Compilación y Ejecución

### Makefile
El archivo `Makefile` proporciona reglas para compilar y limpiar el proyecto.

- **make:** Compila el proyecto y crea un ejecutable en el directorio `bin`.

- **make clean:** Elimina los directorios `obj` y `bin`.

- **make clean_all:** Elimina todos los archivos generados por la compilación.

### Compilación
Para compilar el proyecto, ejecuta el comando `make` en el directorio del proyecto.

### Ejecución
Después de compilar, puedes ejecutar el programa con el comando `./bin/netcp_2` seguido de las opciones necesarias.

## Notas
- El programa utiliza sockets UDP para la transferencia de archivos.
- Se implementa un mecanismo de señales para manejar la terminación del programa.

