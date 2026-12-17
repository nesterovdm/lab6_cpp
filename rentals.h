#ifndef LAB6_RENTALS_H_
#define LAB6_RENTALS_H_

#include <string>

/// <summary>Задание 1: иерархия классов аренды с конкретным базовым классом.</summary>
namespace inheritance {

/// <summary>Базовый класс «Аренда», хранит название объекта аренды.</summary>
class Rental {
 public:
  /// <summary>Создаёт аренду с заданным названием.</summary>
  /// <param name="name">Непустое название объекта.</param>
  /// <exception cref="std::invalid_argument">Название пустое.</exception>
  explicit Rental(const std::string& name);

  /// <summary>Возвращает название объекта.</summary>
  /// <returns>Название объекта аренды.</returns>
  const std::string& getName() const;

  /// <summary>Выводит название объекта.</summary>
  void print() const;

 private:
  std::string name_;
};

/// <summary>Почасовая аренда. Стоимость: h * p.</summary>
class HourlyRental : public Rental {
 public:
  /// <summary>Создаёт почасовую аренду.</summary>
  /// <param name="name">Название объекта.</param>
  /// <param name="hours">Количество часов (положительное).</param>
  /// <param name="rate_per_hour">Ставка за час, руб. (положительная).</param>
  /// <exception cref="std::invalid_argument">Некорректный параметр.</exception>
  HourlyRental(const std::string& name, double hours, double rate_per_hour);

  /// <summary>Выводит название, тип и все параметры аренды.</summary>
  void print() const;

  /// <summary>Вычисляет стоимость аренды.</summary>
  /// <returns>Стоимость в рублях.</returns>
  double value() const;

 private:
  double hours_;
  double rate_per_hour_;
};

/// <summary>Посуточная аренда. Стоимость: n * p + b.</summary>
class DailyRental : public Rental {
 public:
  /// <summary>Создаёт посуточную аренду.</summary>
  /// <param name="name">Название объекта.</param>
  /// <param name="days">Количество суток (целое, допускается 0).</param>
  /// <param name="rate_per_day">Ставка за сутки, руб. (положительная).</param>
  /// <param name="fee">Сбор, руб. (положительный).</param>
  /// <exception cref="std::invalid_argument">Некорректный параметр.</exception>
  DailyRental(const std::string& name, int days, double rate_per_day,
              double fee);

  /// <summary>Выводит название, тип и все параметры аренды.</summary>
  void print() const;

  /// <summary>Вычисляет стоимость аренды.</summary>
  /// <returns>Стоимость в рублях.</returns>
  double value() const;

 private:
  int days_;
  double rate_per_day_;
  double fee_;
};

/// <summary>Долгосрочная аренда. Стоимость: n * p * (1 - k / 100).</summary>
class LongTermRental : public Rental {
 public:
  /// <summary>Создаёт долгосрочную аренду.</summary>
  /// <param name="name">Название объекта.</param>
  /// <param name="days">Количество суток (целое, допускается 0).</param>
  /// <param name="rate_per_day">Ставка за сутки, руб. (положительная).</param>
  /// <param name="discount_percent">Скидка в процентах от 0 до 100.</param>
  /// <exception cref="std::invalid_argument">Некорректный параметр.</exception>
  LongTermRental(const std::string& name, int days, double rate_per_day,
                 double discount_percent);

  /// <summary>Выводит название, тип и все параметры аренды.</summary>
  void print() const;

  /// <summary>Вычисляет стоимость аренды.</summary>
  /// <returns>Стоимость в рублях.</returns>
  double value() const;

 private:
  int days_;
  double rate_per_day_;
  double discount_percent_;
};

}

/// <summary>Задание 2: иерархия классов аренды с абстрактным базовым классом.</summary>
namespace polymorphism {

/// <summary>Абстрактный базовый класс «Аренда».</summary>
class Rental {
 public:
  /// <summary>Создаёт аренду с заданным названием.</summary>
  /// <param name="name">Непустое название объекта.</param>
  /// <exception cref="std::invalid_argument">Название пустое.</exception>
  explicit Rental(const std::string& name);

  /// <summary>Виртуальный деструктор для корректного удаления через указатель на базовый класс.</summary>
  virtual ~Rental() = default;

  /// <summary>Возвращает название объекта.</summary>
  /// <returns>Название объекта аренды.</returns>
  const std::string& getName() const;

  /// <summary>Вычисляет стоимость аренды.</summary>
  /// <returns>Стоимость в рублях.</returns>
  virtual double value() const = 0;

  /// <summary>Выводит название, тип и все параметры аренды.</summary>
  virtual void print() const = 0;

 protected:
  /// <summary>Выводит общее поле — название объекта.</summary>
  void printName() const;

 private:
  std::string name_;
};

/// <summary>Почасовая аренда. Стоимость: h * p.</summary>
class HourlyRental : public Rental {
 public:
  /// <summary>Создаёт почасовую аренду.</summary>
  /// <param name="name">Название объекта.</param>
  /// <param name="hours">Количество часов (положительное).</param>
  /// <param name="rate_per_hour">Ставка за час, руб. (положительная).</param>
  /// <exception cref="std::invalid_argument">Некорректный параметр.</exception>
  HourlyRental(const std::string& name, double hours, double rate_per_hour);

  /// <summary>Выводит название, тип и все параметры аренды.</summary>
  void print() const override;

  /// <summary>Вычисляет стоимость аренды.</summary>
  /// <returns>Стоимость в рублях.</returns>
  double value() const override;

 private:
  double hours_;
  double rate_per_hour_;
};

/// <summary>Посуточная аренда. Стоимость: n * p + b.</summary>
class DailyRental : public Rental {
 public:
  /// <summary>Создаёт посуточную аренду.</summary>
  /// <param name="name">Название объекта.</param>
  /// <param name="days">Количество суток (целое, допускается 0).</param>
  /// <param name="rate_per_day">Ставка за сутки, руб. (положительная).</param>
  /// <param name="fee">Сбор, руб. (положительный).</param>
  /// <exception cref="std::invalid_argument">Некорректный параметр.</exception>
  DailyRental(const std::string& name, int days, double rate_per_day,
              double fee);

  /// <summary>Выводит название, тип и все параметры аренды.</summary>
  void print() const override;

  /// <summary>Вычисляет стоимость аренды.</summary>
  /// <returns>Стоимость в рублях.</returns>
  double value() const override;

 private:
  int days_;
  double rate_per_day_;
  double fee_;
};

/// <summary>Долгосрочная аренда. Стоимость: n * p * (1 - k / 100).</summary>
class LongTermRental : public Rental {
 public:
  /// <summary>Создаёт долгосрочную аренду.</summary>
  /// <param name="name">Название объекта.</param>
  /// <param name="days">Количество суток (целое, допускается 0).</param>
  /// <param name="rate_per_day">Ставка за сутки, руб. (положительная).</param>
  /// <param name="discount_percent">Скидка в процентах от 0 до 100.</param>
  /// <exception cref="std::invalid_argument">Некорректный параметр.</exception>
  LongTermRental(const std::string& name, int days, double rate_per_day,
                 double discount_percent);

  /// <summary>Выводит название, тип и все параметры аренды.</summary>
  void print() const override;

  /// <summary>Вычисляет стоимость аренды.</summary>
  /// <returns>Стоимость в рублях.</returns>
  double value() const override;

 private:
  int days_;
  double rate_per_day_;
  double discount_percent_;
};

}

#endif
