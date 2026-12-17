#ifndef LAB6_TEMPLATES_H_
#define LAB6_TEMPLATES_H_

#include <cstddef>
#include <vector>

/// <summary>Подсчитывает число различных элементов вектора. Исходный вектор не изменяется.</summary>
/// <typeparam name="T">Тип элементов; должен поддерживать operator==. Доступны int, double и std::string.</typeparam>
/// <param name="values">Исходный вектор.</param>
/// <returns>Количество различных элементов; 0 для пустого вектора.</returns>
template <typename T>
std::size_t countDistinct(const std::vector<T>& values);

/// <summary>Список, который умеет находить наименьший и наибольший элементы.</summary>
/// <typeparam name="T">Тип элементов; должен поддерживать operator&lt; и вывод в поток. Доступны int, double, std::string и Record.</typeparam>
template <typename T>
class RangeList {
 public:
  /// <summary>Создаёт пустой список.</summary>
  RangeList();

  /// <summary>Возвращает количество элементов.</summary>
  /// <returns>Размер списка.</returns>
  std::size_t size() const;

  /// <summary>Проверяет, пуст ли список.</summary>
  /// <returns>true, если элементов нет.</returns>
  bool empty() const;

  /// <summary>Добавляет элемент в конец списка.</summary>
  /// <param name="item">Добавляемый элемент.</param>
  void add(const T& item);

  /// <summary>Возвращает наименьший элемент (при равенстве — первый).</summary>
  /// <returns>Ссылка на наименьший элемент.</returns>
  /// <exception cref="std::out_of_range">Список пуст.</exception>
  const T& min() const;

  /// <summary>Возвращает наибольший элемент (при равенстве — первый).</summary>
  /// <returns>Ссылка на наибольший элемент.</returns>
  /// <exception cref="std::out_of_range">Список пуст.</exception>
  const T& max() const;

  /// <summary>Выводит элементы в порядке хранения; для пустого списка выводит «[пусто]».</summary>
  void print() const;

 private:
  std::vector<T> items_;
};

#endif
