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

template <std::size_t Length1, std::size_t Length2>
constexpr auto operator==([[maybe_unused]] const static_string<Length1>& lhs,
                          [[maybe_unused]] const static_string<Length2>& rhs)
    -> bool {
  if constexpr (Length1 != Length2) {
    return false;
  } else {
    return std::ranges::equal(lhs.m_data, rhs.m_data);
  }
}
} // namespace cina

#endif