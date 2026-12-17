#ifndef LAB6_INPUT_UTILS_H_
#define LAB6_INPUT_UTILS_H_

#include <string>

/// <summary>
/// Функции проверки значений параметров. При нарушении условия
/// выбрасывают std::invalid_argument.
/// </summary>
namespace validation {

/// <summary>Проверяет, что число конечное и строго положительное.</summary>
/// <param name="value">Проверяемое значение.</param>
/// <param name="parameter_name">Название параметра для сообщения об ошибке.</param>
/// <returns>Исходное значение, если оно корректно.</returns>
/// <exception cref="std::invalid_argument">Значение не является конечным положительным числом.</exception>
double Positive(double value, const std::string& parameter_name);

/// <summary>Проверяет, что число конечное и лежит в диапазоне [0; 100].</summary>
/// <param name="value">Проверяемое значение в процентах.</param>
/// <param name="parameter_name">Название параметра для сообщения об ошибке.</param>
/// <returns>Исходное значение, если оно корректно.</returns>
/// <exception cref="std::invalid_argument">Значение вне диапазона от 0 до 100.</exception>
double Percent(double value, const std::string& parameter_name);

/// <summary>Проверяет, что целое число неотрицательно (допускается 0).</summary>
/// <param name="value">Проверяемое количество.</param>
/// <param name="parameter_name">Название параметра для сообщения об ошибке.</param>
/// <returns>Исходное значение, если оно корректно.</returns>
/// <exception cref="std::invalid_argument">Значение отрицательное.</exception>
int NonNegativeCount(int value, const std::string& parameter_name);

/// <summary>Проверяет, что название не пустое и не состоит только из пробелов.</summary>
/// <param name="name">Проверяемое название.</param>
/// <returns>Исходное название, если оно корректно.</returns>
/// <exception cref="std::invalid_argument">Название пустое.</exception>
std::string NonEmptyName(const std::string& name);

}

/// <summary>
/// Функции ввода данных с клавиатуры с проверкой и повторным запросом
/// при ошибке.
/// </summary>
namespace input {

/// <summary>Выводит приглашение и считывает строку.</summary>
/// <param name="prompt">Текст приглашения.</param>
/// <returns>Введённая строка.</returns>
/// <exception cref="std::runtime_error">Поток ввода закрыт.</exception>
std::string ReadLine(const std::string& prompt);

/// <summary>Пытается преобразовать строку в конечное вещественное число.</summary>
/// <param name="text">Исходная строка.</param>
/// <param name="value">Указатель на результат преобразования.</param>
/// <returns>true, если строка целиком является конечным числом.</returns>
bool TryParseDouble(const std::string& text, double* value);

/// <summary>Пытается преобразовать строку в целое число типа int.</summary>
/// <param name="text">Исходная строка.</param>
/// <param name="value">Указатель на результат преобразования.</param>
/// <returns>true, если строка целиком является целым числом в диапазоне int.</returns>
bool TryParseInt(const std::string& text, int* value);

/// <summary>Запрашивает непустую строку, пока ввод не станет корректным.</summary>
/// <param name="prompt">Текст приглашения.</param>
/// <returns>Непустая строка.</returns>
std::string ReadNonEmptyString(const std::string& prompt);

/// <summary>Запрашивает конечное положительное число.</summary>
/// <param name="prompt">Текст приглашения.</param>
/// <returns>Введённое положительное число.</returns>
double ReadPositiveDouble(const std::string& prompt);

/// <summary>Запрашивает процент от 0 до 100 включительно.</summary>
/// <param name="prompt">Текст приглашения.</param>
/// <returns>Введённый процент.</returns>
double ReadPercent(const std::string& prompt);

/// <summary>Запрашивает целое число из заданного диапазона.</summary>
/// <param name="prompt">Текст приглашения.</param>
/// <param name="min_value">Минимально допустимое значение.</param>
/// <param name="max_value">Максимально допустимое значение.</param>
/// <returns>Введённое целое число.</returns>
int ReadIntInRange(const std::string& prompt, int min_value, int max_value);

}

#endif
