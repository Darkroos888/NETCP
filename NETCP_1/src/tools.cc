/**
 * @file tools.cc
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2023-12-06
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "tools.h"

struct program_options {
  bool show_help = false;
  std::string input_filename;
};

/**
 * @brief Función para mostrar la información del programa
 */
void show_help() {
  std::cout << "netcp: falta un archivo como argumento\nModo de empleo: netcp "
               "[-h] ORIGEN\n";
}

/**
 * @brief Comprobar los argumentos pasados por consola
 * @param argc
 * @param argv
 * @return std::optional<program_options>
 */
void Usage(int argc, char* argv[]) {
  std::vector<std::string_view> args(argv + 1, argv + argc);
  program_options options;
  for (auto it = args.begin(), end = args.end(); it != end; ++it) {
    if (*it == "-h" || *it == "--help") {
      options.show_help = true;
    } else {
      options.input_filename = *it;
    }
  }
}
