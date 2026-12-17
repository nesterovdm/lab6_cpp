#include "record.h"

Record::Record(int id, const std::string& name) : id_(id), name_(name) {}

int Record::id() const { return id_; }

const std::string& Record::name() const { return name_; }

bool operator==(const Record& left, const Record& right) {
  return left.id() == right.id();
}

bool operator<(const Record& left, const Record& right) {
  return left.id() < right.id();
}

std::ostream& operator<<(std::ostream& stream, const Record& record) {
  return stream << "(" << record.id() << ", " << record.name() << ")";
}
