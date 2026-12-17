#ifndef LAB6_RECORD_H_
#define LAB6_RECORD_H_

#include <ostream>
#include <string>

/// <summary>Запись с числовым идентификатором и названием. Равенство и порядок определяются только по id.</summary>
class Record {
 public:
  /// <summary>Создаёт запись.</summary>
  /// <param name="id">Целочисленный идентификатор.</param>
  /// <param name="name">Название записи.</param>
  Record(int id, const std::string& name);

  /// <summary>Возвращает идентификатор записи.</summary>
  /// <returns>Значение id.</returns>
  int id() const;

  /// <summary>Возвращает название записи.</summary>
  /// <returns>Название записи.</returns>
  const std::string& name() const;

 private:
  int id_;
  std::string name_;
};

/// <summary>Сравнивает записи на равенство по id (name не учитывается).</summary>
/// <param name="left">Левая запись.</param>
/// <param name="right">Правая запись.</param>
/// <returns>true, если id совпадают.</returns>
bool operator==(const Record& left, const Record& right);

/// <summary>Сравнивает записи по id.</summary>
/// <param name="left">Левая запись.</param>
/// <param name="right">Правая запись.</param>
/// <returns>true, если id левой записи меньше id правой.</returns>
bool operator<(const Record& left, const Record& right);

/// <summary>Выводит запись в поток в формате «(id, name)».</summary>
/// <param name="stream">Выходной поток.</param>
/// <param name="record">Выводимая запись.</param>
/// <returns>Ссылка на поток для цепочки вывода.</returns>
std::ostream& operator<<(std::ostream& stream, const Record& record);

#endif
