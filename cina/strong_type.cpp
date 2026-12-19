#include <cina/strong_type.hpp>

void foo() {
  std::string str;
  cina::strong_type<std::string&, "Tag"> st{str};
}