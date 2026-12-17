#include "templates.h"

#include <iostream>
#include <stdexcept>
#include <string>

#include "record.h"

template <typename T>
std::size_t countDistinct(const std::vector<T>& values) {
  std::vector<T> distinct_values;
  std::size_t i;
  std::size_t j;
  bool found;
  for (i = 0; i < values.size(); ++i) {
    found = false;
    for (j = 0; j < distinct_values.size(); ++j) {
      if (distinct_values[j] == values[i]) {
        found = true;
        break;
      }
    }
    if (!found) {
      distinct_values.push_back(values[i]);
    }
  }
  return distinct_values.size();
}

template <typename T>
RangeList<T>::RangeList() {}

template <typename T>
std::size_t RangeList<T>::size() const {
  return items_.size();
}

template <typename T>
bool RangeList<T>::empty() const {
  return items_.empty();
}

template <typename T>
void RangeList<T>::add(const T& item) {
  items_.push_back(item);
}

template <typename T>
const T& RangeList<T>::min() const {
  std::size_t i;
  std::size_t min_index = 0;
  if (items_.empty()) {
    throw std::out_of_range("Список пуст: минимального элемента нет");
  }
  for (i = 1; i < items_.size(); ++i) {
    if (items_[i] < items_[min_index]) {
      min_index = i;
    }
  }
  return items_[min_index];
}

template <typename T>
const T& RangeList<T>::max() const {
  std::size_t i;
  std::size_t max_index = 0;
  if (items_.empty()) {
    throw std::out_of_range("Список пуст: максимального элемента нет");
  }
  for (i = 1; i < items_.size(); ++i) {
    if (items_[max_index] < items_[i]) {
      max_index = i;
    }
  }
  return items_[max_index];
}

template <typename T>
void RangeList<T>::print() const {
  std::size_t i;
  if (items_.empty()) {
    std::cout << "[пусто]\n";
    return;
  }
  std::cout << "[";
  for (i = 0; i < items_.size(); ++i) {
    if (i > 0) {
      std::cout << ", ";
    }
    std::cout << items_[i];
  }
  std::cout << "]\n";
}

template std::size_t countDistinct<int>(const std::vector<int>&);
template std::size_t countDistinct<double>(const std::vector<double>&);
template std::size_t countDistinct<std::string>(
    const std::vector<std::string>&);

template class RangeList<int>;
template class RangeList<double>;
template class RangeList<std::string>;
template class RangeList<Record>;
