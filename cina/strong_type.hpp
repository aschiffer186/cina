#ifndef CINA_STRONG_TYPE_HPP
#define CINA_STRONG_TYPE_HPP

#include <cina/static_string.hpp>
#include <cina/utility.hpp>

#include <concepts>
#include <type_traits>
#include <utility>

namespace cina {
template <typename UnderlyingType, static_string Tag> class strong_type {
  template <typename> constexpr static bool c_is_strong_type = false;

  template <typename UT, static_string T>
  constexpr static bool c_is_strong_type<strong_type<UT, T>> = true;

public:
  using value_type = UnderlyingType;

  UnderlyingType _m_warning_do_not_use{};

  constexpr strong_type() = default;

  template <typename U>
    requires std::constructible_from<UnderlyingType, U&&> &&
             (!c_is_strong_type<std::remove_cvref_t<U>>) &&
             (!std::same_as<U, std::in_place_t>)
  constexpr strong_type(U&& value)
      : _m_warning_do_not_use(std::forward<U>(value)) {}

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr strong_type(strong_type<UT, T> /*that*/) {
    static_assert(dependent_false<UT>, incompatible_tags_message(Tag, T));
  }

  template <typename Self>
  constexpr auto unwrap(this Self&& self) noexcept -> auto&& {
    return std::forward_like<Self>(self._m_warning_do_not_use_this);
  }

private:
  friend auto swap(strong_type& lhs, strong_type& rhs) noexcept(
      std::is_nothrow_swappable_v<UnderlyingType>) -> void
    requires std::swappable<UnderlyingType>
  {
    std::ranges::swap(lhs, rhs);
  }
};
} // namespace cina

#endif