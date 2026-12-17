#include <cstddef>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "input_utils.h"
#include "record.h"
#include "rentals.h"
#include "templates.h"

namespace {

/// <summary>Максимальное количество суток при вводе.</summary>
const int kMaxDays = 1000000;

/// <summary>Выводит главное меню программы.</summary>
void PrintMenu() {
  std::cout << "\n===== Лабораторная работа №6 (вариант 12) =====\n"
            << "1 - Задание 1. Наследование (Rental)\n"
            << "2 - Задание 2. Абстрактные классы и полиморфизм\n"
            << "3 - Задание 3. Шаблон функции countDistinct\n"
            << "4 - Задание 4. Шаблон класса RangeList\n"
            << "0 - Выход\n";
}

/// <summary>Задание 1: вводит с клавиатуры параметры трёх видов аренды и демонстрирует наследование.</summary>
void RunTask1() {
  std::string name;
  double hours = 0.0;
  double rate = 0.0;
  double fee = 0.0;
  double discount_percent = 0.0;
  int days = 0;

  std::cout << "\n=== Задание 1. Наследование ===\n";

  std::cout << "\nПочасовая аренда\n";
  name = input::ReadNonEmptyString("Название объекта: ");
  hours = input::ReadPositiveDouble("Часы: ");
  rate = input::ReadPositiveDouble("Ставка за час, руб.: ");
  inheritance::HourlyRental hourly_rental(name, hours, rate);

  std::cout << "\nПосуточная аренда\n";
  name = input::ReadNonEmptyString("Название объекта: ");
  days = input::ReadIntInRange("Сутки (целое, от 0): ", 0, kMaxDays);
  rate = input::ReadPositiveDouble("Ставка за сутки, руб.: ");
  fee = input::ReadPositiveDouble("Сбор, руб.: ");
  inheritance::DailyRental daily_rental(name, days, rate, fee);

  std::cout << "\nДолгосрочная аренда\n";
  name = input::ReadNonEmptyString("Название объекта: ");
  days = input::ReadIntInRange("Сутки (целое, от 0): ", 0, kMaxDays);
  rate = input::ReadPositiveDouble("Ставка за сутки, руб.: ");
  discount_percent = input::ReadPercent("Скидка, % (от 0 до 100): ");
  inheritance::LongTermRental long_term_rental(name, days, rate,
                                               discount_percent);

  std::cout << "\n--- Результаты ---\n";
  hourly_rental.print();
  std::cout << "Стоимость: " << hourly_rental.value() << " руб.\n\n";
  daily_rental.print();
  std::cout << "Стоимость: " << daily_rental.value() << " руб.\n\n";
  long_term_rental.print();
  std::cout << "Стоимость: " << long_term_rental.value() << " руб.\n\n";

  std::cout << "Метод print базового класса для первого объекта:\n";
  hourly_rental.inheritance::Rental::print();
  std::cout << "Имя через getName(): " << hourly_rental.getName() << "\n";
}

/// <summary>Выводит сведения об аренде и её стоимость; работает с любым производным типом.</summary>
/// <param name="rental">Аренда произвольного вида.</param>
void PrintRentalDetails(const polymorphism::Rental& rental) {
  rental.print();
  std::cout << "Стоимость: " << rental.value() << " руб.\n";
}

/// <summary>Выводит все объекты коллекции, сумму, среднее значение и объект с максимальной стоимостью. Для пустой коллекции среднее и максимум не вычисляются.</summary>
/// <param name="rentals">Коллекция аренд.</param>
void ProcessRentals(
    const std::vector<std::unique_ptr<polymorphism::Rental>>& rentals) {
  double total = 0.0;
  double current_value = 0.0;
  double max_value = 0.0;
  std::size_t i;
  std::size_t max_index = 0;

  if (rentals.empty()) {
    std::cout << "Коллекция пуста: среднее и максимум не вычисляются.\n";
    std::cout << "Сумма значений: " << total << " руб.\n";
    return;
  }

  for (i = 0; i < rentals.size(); ++i) {
    std::cout << "\nОбъект " << i + 1 << ":\n";
    PrintRentalDetails(*rentals[i]);
    current_value = rentals[i]->value();
    total += current_value;
    if (i == 0 || current_value > max_value) {
      max_value = current_value;
      max_index = i;
    }
  }

  std::cout << "\nСумма значений: " << total << " руб.\n";
  std::cout << "Среднее значение: "
            << total / static_cast<double>(rentals.size()) << " руб.\n";
  std::cout << "Максимальная стоимость: " << max_value << " руб. ("
            << rentals[max_index]->getName() << ")\n";
}

/// <summary>Задание 2: демонстрирует полиморфизм на коллекции std::unique_ptr, пустую коллекцию и очистку.</summary>
void RunTask2() {
  std::vector<std::unique_ptr<polymorphism::Rental>> rentals;
  std::vector<std::unique_ptr<polymorphism::Rental>> empty_rentals;

  std::cout << "\n=== Задание 2. Абстрактные классы и полиморфизм ===\n";

  rentals.push_back(
      std::make_unique<polymorphism::HourlyRental>("Лодка", 3.0, 150.0));
  rentals.push_back(std::make_unique<polymorphism::HourlyRental>(
      "Теннисный корт", 5.5, 80.0));
  rentals.push_back(std::make_unique<polymorphism::DailyRental>(
      "Автомобиль", 2, 1200.0, 300.0));
  rentals.push_back(
      std::make_unique<polymorphism::DailyRental>("Палатка", 4, 900.0, 150.0));
  rentals.push_back(std::make_unique<polymorphism::LongTermRental>(
      "Квартира", 30, 1000.0, 20.0));
  rentals.push_back(
      std::make_unique<polymorphism::LongTermRental>("Дача", 60, 800.0, 35.0));

  ProcessRentals(rentals);

  std::cout << "\n--- Пустая коллекция ---\n";
  ProcessRentals(empty_rentals);

  rentals.clear();
  std::cout << "\nКоллекция очищена, размер: " << rentals.size() << "\n";
}

/// <summary>Выводит элементы вектора через запятую в квадратных скобках.</summary>
/// <typeparam name="T">Тип элементов вектора.</typeparam>
/// <param name="values">Выводимый вектор.</param>
template <typename T>
void PrintVector(const std::vector<T>& values) {
  std::size_t i;
  std::cout << "[";
  for (i = 0; i < values.size(); ++i) {
    if (i > 0) {
      std::cout << ", ";
    }
    std::cout << values[i];
  }
  std::cout << "]";
}

/// <summary>Выводит вектор и число его различных элементов.</summary>
/// <typeparam name="T">Тип элементов вектора.</typeparam>
/// <param name="description">Описание тестового случая.</param>
/// <param name="values">Проверяемый вектор.</param>
template <typename T>
void DemoCountDistinct(const std::string& description,
                       const std::vector<T>& values) {
  std::cout << description << ": ";
  PrintVector(values);
  std::cout << " -> различных: " << countDistinct(values) << "\n";
}

/// <summary>Задание 3: проверяет countDistinct на int, double и std::string.</summary>
void RunTask3() {
  std::cout << "\n=== Задание 3. Шаблон функции countDistinct ===\n";

  std::cout << "\nТип int\n";
  DemoCountDistinct("Пустой вектор", std::vector<int>{});
  DemoCountDistinct("Один элемент", std::vector<int>{7});
  DemoCountDistinct("Есть повторы", std::vector<int>{4, 2, 4, 4, 9, 2});
  DemoCountDistinct("Все равны", std::vector<int>{5, 5, 5});

  std::cout << "\nТип double\n";
  DemoCountDistinct("Пустой вектор", std::vector<double>{});
  DemoCountDistinct("Один элемент", std::vector<double>{2.5});
  DemoCountDistinct("Есть повторы",
                    std::vector<double>{1.5, 2.5, 1.5, 0.0, 2.5});
  DemoCountDistinct("Все равны", std::vector<double>{3.25, 3.25, 3.25});

  std::cout << "\nТип std::string\n";
  DemoCountDistinct("Пустой вектор", std::vector<std::string>{});
  DemoCountDistinct("Один элемент", std::vector<std::string>{"cat"});
  DemoCountDistinct(
      "Есть повторы",
      std::vector<std::string>{"cat", "dog", "cat", "bird", "dog"});
  DemoCountDistinct("Все равны", std::vector<std::string>{"a", "a", "a"});
}

/// <summary>Показывает работу всех методов RangeList, включая обработку ошибок пустого списка.</summary>
/// <typeparam name="T">Тип элементов списка.</typeparam>
/// <param name="type_name">Название типа для заголовка.</param>
/// <param name="values">Элементы, добавляемые в список.</param>
template <typename T>
void DemoRangeList(const std::string& type_name,
                   const std::vector<T>& values) {
  RangeList<T> list;
  std::size_t i;

  std::cout << "\n--- RangeList<" << type_name << "> ---\n";
  std::cout << "Пустой список: size = " << list.size()
            << ", empty = " << (list.empty() ? "да" : "нет") << "\n";
  std::cout << "print: ";
  list.print();

  try {
    const T& min_item = list.min();
    std::cout << "min: " << min_item << "\n";
  } catch (const std::out_of_range& error) {
    std::cout << "Ошибка min(): " << error.what() << "\n";
  }
  try {
    const T& max_item = list.max();
    std::cout << "max: " << max_item << "\n";
  } catch (const std::out_of_range& error) {
    std::cout << "Ошибка max(): " << error.what() << "\n";
  }

  for (i = 0; i < values.size(); ++i) {
    list.add(values[i]);
  }

  std::cout << "После добавления: ";
  list.print();
  std::cout << "size = " << list.size()
            << ", empty = " << (list.empty() ? "да" : "нет") << "\n";
  std::cout << "min: " << list.min() << "\n";
  std::cout << "max: " << list.max() << "\n";
}

/// <summary>Задание 4: демонстрирует RangeList на int, std::string и Record.</summary>
void RunTask4() {
  Record first_record(1, "Boris");
  Record second_record(1, "Dmitry");

  std::cout << "\n=== Задание 4. Шаблон класса RangeList ===\n";

  DemoRangeList<int>("int", std::vector<int>{5, 3, 8, 3, 1});
  DemoRangeList<std::string>(
      "std::string",
      std::vector<std::string>{"pear", "apple", "orange", "apple", "banana"});
  DemoRangeList<Record>("Record", std::vector<Record>{Record(3, "Anna"),
                                                      first_record,
                                                      Record(5, "Clara"),
                                                      second_record,
                                                      Record(4, "Elena")});

  std::cout << "\nСравнение Record по id: " << first_record << " == "
            << second_record << " -> "
            << (first_record == second_record ? "равны" : "не равны") << "\n";
}

}

/// <summary>Точка входа: показывает меню и запускает выбранное задание.</summary>
/// <returns>0 при нормальном завершении, 1 при ошибке.</returns>
int main() {
  int choice = 0;

  std::cout << std::fixed << std::setprecision(2);

  try {
    do {
      PrintMenu();
      choice = input::ReadIntInRange("Выберите пункт меню (0-4): ", 0, 4);
      switch (choice) {
        case 1:
          RunTask1();
          break;
        case 2:
          RunTask2();
          break;
        case 3:
          RunTask3();
          break;
        case 4:
          RunTask4();
          break;
        default:
          break;
      }
    } while (choice != 0);
  } catch (const std::exception& error) {
    std::cout << "\nОшибка: " << error.what() << "\n";
    return 1;
  }

  std::cout << "Работа программы завершена.\n";
  return 0;
}
