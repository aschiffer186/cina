#ifndef CINA_STATIC_STRING_HPP
#define CINA_STATIC_STRING_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <string_view>

namespace cina {
template <std::size_t Length> struct static_string {
  char m_data[Length]{};

  constexpr static_string(const char (&str)[Length]) {
    std::ranges::copy(str, m_data);
  }

  constexpr operator std::string_view() const {
    return std::string_view{m_data, m_data + Length};
  }

  friend auto constexpr operator==(const static_string& lhs,
                                   const static_string& rhs) -> bool = default;
};

template <std::size_t Length1, std::size_t Length2>
constexpr auto operator==([[maybe_unused]] const static_string<Length1>& lhs,
                          [[maybe_unused]] const static_string<Length2>& rhs)
    -> bool {
  if constexpr (Length1 != Length2) {
    return false;
  } else {
    return std::equal(lhs.m_data, lhs.m_data + Length1, rhs.m_data,
                      rhs.m_data + Length2);
  }
}
} // namespace cina

#endif