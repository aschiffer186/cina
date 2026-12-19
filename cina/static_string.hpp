#ifndef CINA_STATIC_STRING_HPP
#define CINA_STATIC_STRING_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <string_view>

namespace cina {
template <std::size_t Length> struct static_string {
  std::array<char, Length> m_data;

  constexpr static_string(const char (&str)[Length]) {
    std::ranges::copy(str, m_data.begin());
  }

  constexpr operator std::string_view() const {
    return std::string_view{m_data.begin(), m_data.end()};
  }

  friend auto constexpr operator==(const static_string& lhs,
                                   const static_string& rhs) -> bool = default;
};
} // namespace cina

#endif