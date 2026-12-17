#include "input_utils.h"

#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

namespace validation {

double Positive(double value, const std::string& parameter_name) {
  if (!std::isfinite(value) || value <= 0.0) {
    throw std::invalid_argument(
        parameter_name + " должно быть конечным положительным числом");
  }
  return value;
}

double Percent(double value, const std::string& parameter_name) {
  if (!std::isfinite(value) || value < 0.0 || value > 100.0) {
    throw std::invalid_argument(parameter_name +
                                " должно быть числом от 0 до 100");
  }
  return value;
}

int NonNegativeCount(int value, const std::string& parameter_name) {
  if (value < 0) {
    throw std::invalid_argument(parameter_name +
                                " должно быть целым неотрицательным числом");
  }
  return value;
}

std::string NonEmptyName(const std::string& name) {
  if (name.find_first_not_of(" \t") == std::string::npos) {
    throw std::invalid_argument("Название не должно быть пустым");
  }
  return name;
}

}

namespace input {

std::string ReadLine(const std::string& prompt) {
  std::string line;
  std::cout << prompt;
  if (!std::getline(std::cin, line)) {
    throw std::runtime_error("Ввод данных прерван");
  }
  return line;
}

bool TryParseDouble(const std::string& text, double* value) {
  char* end_position = nullptr;
  *value = std::strtod(text.c_str(), &end_position);
  return end_position != text.c_str() && *end_position == '\0' &&
         std::isfinite(*value);
}

bool TryParseInt(const std::string& text, int* value) {
  char* end_position = nullptr;
  long parsed_value = 0;
  errno = 0;
  parsed_value = std::strtol(text.c_str(), &end_position, 10);
  if (end_position == text.c_str() || *end_position != '\0' ||
      errno == ERANGE || parsed_value < INT_MIN || parsed_value > INT_MAX) {
    return false;
  }
  *value = static_cast<int>(parsed_value);
  return true;
}

std::string ReadNonEmptyString(const std::string& prompt) {
  std::string line;
  while (true) {
    line = ReadLine(prompt);
    if (line.find_first_not_of(" \t") != std::string::npos) {
      return line;
    }
    std::cout << "Ошибка: строка не должна быть пустой.\n";
  }
}

double ReadPositiveDouble(const std::string& prompt) {
  std::string line;
  double value = 0.0;
  while (true) {
    line = ReadLine(prompt);
    if (TryParseDouble(line, &value) && value > 0.0) {
      return value;
    }
    std::cout << "Ошибка: введите конечное положительное число.\n";
  }
}

double ReadPercent(const std::string& prompt) {
  std::string line;
  double value = 0.0;
  while (true) {
    line = ReadLine(prompt);
    if (TryParseDouble(line, &value) && value >= 0.0 && value <= 100.0) {
      return value;
    }
    std::cout << "Ошибка: введите число от 0 до 100.\n";
  }
}

int ReadIntInRange(const std::string& prompt, int min_value, int max_value) {
  std::string line;
  int value = 0;
  while (true) {
    line = ReadLine(prompt);
    if (TryParseInt(line, &value) && value >= min_value &&
        value <= max_value) {
      return value;
    }
    std::cout << "Ошибка: введите целое число от " << min_value << " до "
              << max_value << ".\n";
  }
}

}
