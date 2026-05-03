/**
 * @file subproccess.h
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2023-12-20
 *
 * @copyright Copyright (c) 2023
 *
 */

#ifndef SUBPROCESS_H
#define SUBPROCESS_H

#include <sys/wait.h>

// #include <experimental/scope>
// #include <format>

#include "tools.h"

enum class stdoutin { in, out, err, outerr };

class Subprocess {
 public:
  Subprocess() = default;
  Subprocess(const std::vector<std::string>& args, stdoutin& reddit)
      : args_{args}, reddit_io_{reddit} {
    std::cout << "Proceso creado con éxito\n";
  };
  Subprocess(const std::vector<std::string>& args) : args_{args} {
    std::cout << "Proceso creado con éxito\n";
  };

  pid_t get_pid();
  int get_in_fd();
  int get_out_fd();

  std::error_code exec();
  std::error_code wait();
  std::error_code kill();

  bool WhatSUp();

  void setReddit(stdoutin reddit) { reddit_io_ = reddit; }

 private:
  const std::vector<std::string>& args_;
  int out_fd_, in_fd_;
  pid_t pid_;

  stdoutin reddit_io_;
};

#endif