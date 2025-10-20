#pragma once

#include <exception>
#include <format>
#include <iostream>
#include <utility>

class Logger {
  Logger() = default;

  // log_level > 0 : log critical
  // log_level > 1 : log error
  // log_level > 2 : log info
  // log_level > 3 : log debug
  const int log_level = 0;

 public:
  Logger(const Logger &) = delete;
  Logger(Logger &&) = delete;
  Logger &operator=(const Logger &) = delete;
  Logger &operator=(Logger &&) = delete;

  static Logger &get() {
    static Logger logger;
    return logger;
  }

  void info(const char *message) {
    if (log_level > 2) {
      std::cout << "[Info] " << message << "\n";
    }
  }

  template <typename... Args>
  void info(std::format_string<Args...> fmt, Args &&...args) {
    if (log_level > 2) {
      std::cout << "[Info] " << std::format(fmt, std::forward<Args>(args)...)
                << "\n";
    }
  }

  void debug(const char *message) {
    if (log_level > 3) {
      std::cout << "[Debug] " << message << "\n";
    }
  }

  template <typename... Args>
  void debug(std::format_string<Args...> fmt, Args &&...args) {
    if (log_level > 3) {
      std::cout << "[Debug] " << std::format(fmt, std::forward<Args>(args)...)
                << "\n";
    }
  }

  void error(const char *message) {
    if (log_level > 1) {
      std::cout << "[Error] " << message << "\n";
    }
  }

  template <typename... Args>
  void error(std::format_string<Args...> fmt, Args &&...args) {
    if (log_level > 1) {
      std::cout << "[Error] " << std::format(fmt, std::forward<Args>(args)...)
                << "\n";
    }
  }

  void error(const std::exception &e) {
    if (log_level > 1) {
      error(e.what());
    }
  }

  void critical(const char *message) {
    if (log_level > 0) {
      std::cout << "[Critical] " << message << "\n";
    }
    exit(1);
  }

  template <typename... Args>
  void critical(std::format_string<Args...> fmt, Args &&...args) {
    if (log_level > 0) {
      std::cout << "[Critical] "
                << std::format(fmt, std::forward<Args>(args)...) << "\n";
    }
    exit(1);
  }

  void critical(const std::exception &e) {
    if (log_level > 0) {
      critical(e.what());
    }
    exit(1);
  }
};