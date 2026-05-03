#include <arpa/inet.h>   // inet_aton
#include <fcntl.h>       // open
#include <netinet/in.h>  // inet_aton
#include <netinet/ip.h>  // sockaddr_in
#include <sys/mman.h>    // mmap
#include <sys/socket.h>  // inet_aton
#include <sys/stat.h>    // stat, fstat
#include <unistd.h>      // ssize_t read(int, )

#include <cstring>
#include <fstream>
#include <functional>  // reference_wrapper
#include <iostream>
#include <optional>      //std::optional
#include <system_error>  // std::error_code, std::generic_category,
                         //std::system_error
#include <vector>        // std::vector

const std::string k_ERROR_FILE = "ERROR: can't open the file.\n";
const std::string k_ERROR_MAX = "ERROR: you can't read more than 1024 bytes.\n";

const size_t k_MAX_BYTE = 1024;