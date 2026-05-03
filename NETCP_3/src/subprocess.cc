/**
 * @file subproccess.cc
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2023-12-20
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "subprocess.h"

/**
 * @brief
 *
 * @return pid_t
 */
pid_t Subprocess::get_pid() { return pid_; }

/**
 * @brief
 *
 * @return int
 */
int Subprocess::get_in_fd() { return in_fd_; }

/**
 * @brief
 *
 * @return int
 */
int Subprocess::get_out_fd() { return out_fd_; }

/**
 * @brief
 *
 * @return std::error_code
 */
std::error_code Subprocess::exec() {
  int fds[2];
  int return_code = pipe(fds);
  pid_ = fork();
  if (pid_ == 0) {
    if (reddit_io_ == stdoutin::out) {
      dup2(fds[1], STDOUT_FILENO);
    } else if (reddit_io_ == stdoutin::in) {
      dup2(fds[0], STDIN_FILENO);
    } else if (reddit_io_ == stdoutin::err) {
      dup2(fds[1], STDERR_FILENO);
    } else if (reddit_io_ == stdoutin::outerr) {
      dup2(fds[1], STDOUT_FILENO & STDERR_FILENO);
    }
    close(*fds);

    std::vector<const char*> argv(args_.size() + 1);
    for (auto& arg : args_) {
      argv.push_back(arg.c_str());
    }
    argv.push_back(nullptr);

    int error = execvp(argv[0], const_cast<char* const*>(argv.data()));
    if (error == -1) {
      exit(EXIT_FAILURE);
    }

  } else if (pid_ > 0) {
    if (reddit_io_ == stdoutin::in) {
      close(fds[0]);
      in_fd_ = fds[1];
    } else {
      close(fds[1]);
      out_fd_ = fds[0];
    }
  } else {
    return std::error_code(errno, std::system_category());
  }

  return std::error_code(return_code, std::system_category());
}

/**
 * @brief
 *
 * @return std::error_code
 */
std::error_code Subprocess::wait() {
  if (pid_ == -1) {
    return std::error_code(errno, std::system_category());
  }
  int status;
  int result = waitpid(pid_, &status, 0);

  if (result < 0) {
    return std::error_code(errno, std::system_category());
  } else {
    return std::error_code(0, std::system_category());
  }
}

/**
 * @brief
 *
 * @return std::error_code
 */
std::error_code Subprocess::kill() {
  if (pid_ == -1) {
    return std::error_code(errno, std::system_category());
  }
  int killing_it = ::kill(pid_, SIGTERM);
  if (killing_it == -1) {
    return std::error_code(errno, std::system_category());
  }

  pid_ = -1;
  return std::error_code(0, std::system_category());
}

bool Subprocess::WhatSUp() {
  int status;
  return waitpid(pid_, &status, WNOHANG) != 0
             ? false
             : true;  ///< WNOHANG waitpid vuelve directamente sin terminar el
                      ///< proceso
}
