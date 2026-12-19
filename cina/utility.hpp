#ifndef CINA_UTILITY_HPP
#define CINA_UTILITY_HPP

#include <string>
#include <string_view>
#include <type_traits>

namespace cina {
constexpr auto incompatible_tags_message(const std::string_view tag1,
                                         const std::string_view tag2)
    -> std::string {
  std::string message = "Attempting to construct type with tag ";
  message.append(tag1);
  message.append(" from a type with a different tag ");
  message.append(tag2);
  return message;
}

template <typename> constexpr bool dependent_false = false;
} // namespace cina

#endif