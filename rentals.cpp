#include "rentals.h"

#include <iostream>

#include "input_utils.h"

namespace inheritance {

Rental::Rental(const std::string& name)
    : name_(validation::NonEmptyName(name)) {}

const std::string& Rental::getName() const { return name_; }

void Rental::print() const { std::cout << "Название: " << name_ << "\n"; }

HourlyRental::HourlyRental(const std::string& name, double hours,
                           double rate_per_hour)
    : Rental(name),
      hours_(validation::Positive(hours, "Часы")),
      rate_per_hour_(validation::Positive(rate_per_hour, "Ставка за час")) {}

void HourlyRental::print() const {
  std::cout << "Название: " << getName() << "\n"
            << "Тип: Почасовая аренда\n"
            << "Часы: " << hours_ << "\n"
            << "Ставка за час, руб.: " << rate_per_hour_ << "\n";
}

double HourlyRental::value() const { return hours_ * rate_per_hour_; }

DailyRental::DailyRental(const std::string& name, int days, double rate_per_day,
                         double fee)
    : Rental(name),
      days_(validation::NonNegativeCount(days, "Сутки")),
      rate_per_day_(validation::Positive(rate_per_day, "Ставка за сутки")),
      fee_(validation::Positive(fee, "Сбор")) {}

void DailyRental::print() const {
  std::cout << "Название: " << getName() << "\n"
            << "Тип: Посуточная аренда\n"
            << "Сутки: " << days_ << "\n"
            << "Ставка за сутки, руб.: " << rate_per_day_ << "\n"
            << "Сбор, руб.: " << fee_ << "\n";
}

double DailyRental::value() const { return days_ * rate_per_day_ + fee_; }

LongTermRental::LongTermRental(const std::string& name, int days,
                               double rate_per_day, double discount_percent)
    : Rental(name),
      days_(validation::NonNegativeCount(days, "Сутки")),
      rate_per_day_(validation::Positive(rate_per_day, "Ставка за сутки")),
      discount_percent_(validation::Percent(discount_percent, "Скидка")) {}

void LongTermRental::print() const {
  std::cout << "Название: " << getName() << "\n"
            << "Тип: Долгосрочная аренда\n"
            << "Сутки: " << days_ << "\n"
            << "Ставка за сутки, руб.: " << rate_per_day_ << "\n"
            << "Скидка, %: " << discount_percent_ << "\n";
}

double LongTermRental::value() const {
  return days_ * rate_per_day_ * (1.0 - discount_percent_ / 100.0);
}

}

namespace polymorphism {

Rental::Rental(const std::string& name)
    : name_(validation::NonEmptyName(name)) {}

const std::string& Rental::getName() const { return name_; }

void Rental::printName() const {
  std::cout << "Название: " << name_ << "\n";
}

HourlyRental::HourlyRental(const std::string& name, double hours,
                           double rate_per_hour)
    : Rental(name),
      hours_(validation::Positive(hours, "Часы")),
      rate_per_hour_(validation::Positive(rate_per_hour, "Ставка за час")) {}

void HourlyRental::print() const {
  printName();
  std::cout << "Тип: Почасовая аренда\n"
            << "Часы: " << hours_ << "\n"
            << "Ставка за час, руб.: " << rate_per_hour_ << "\n";
}

double HourlyRental::value() const { return hours_ * rate_per_hour_; }

DailyRental::DailyRental(const std::string& name, int days, double rate_per_day,
                         double fee)
    : Rental(name),
      days_(validation::NonNegativeCount(days, "Сутки")),
      rate_per_day_(validation::Positive(rate_per_day, "Ставка за сутки")),
      fee_(validation::Positive(fee, "Сбор")) {}

void DailyRental::print() const {
  printName();
  std::cout << "Тип: Посуточная аренда\n"
            << "Сутки: " << days_ << "\n"
            << "Ставка за сутки, руб.: " << rate_per_day_ << "\n"
            << "Сбор, руб.: " << fee_ << "\n";
}

double DailyRental::value() const { return days_ * rate_per_day_ + fee_; }

LongTermRental::LongTermRental(const std::string& name, int days,
                               double rate_per_day, double discount_percent)
    : Rental(name),
      days_(validation::NonNegativeCount(days, "Сутки")),
      rate_per_day_(validation::Positive(rate_per_day, "Ставка за сутки")),
      discount_percent_(validation::Percent(discount_percent, "Скидка")) {}

void LongTermRental::print() const {
  printName();
  std::cout << "Тип: Долгосрочная аренда\n"
            << "Сутки: " << days_ << "\n"
            << "Ставка за сутки, руб.: " << rate_per_day_ << "\n"
            << "Скидка, %: " << discount_percent_ << "\n";
}

double LongTermRental::value() const {
  return days_ * rate_per_day_ * (1.0 - discount_percent_ / 100.0);
}

}
