#ifndef CINA_STRONG_TYPE_HPP
#define CINA_STRONG_TYPE_HPP

#include <cina/static_string.hpp>
#include <cina/utility.hpp>

#include <concepts>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace cina {
template <typename UnderlyingType, static_string Tag> class strong_type;

namespace _detail {
template <typename> constexpr static bool c_is_strong_type = false;

template <typename UT, static_string T>
constexpr static bool c_is_strong_type<strong_type<UT, T>> = true;
} // namespace _detail

template <typename UnderlyingType, static_string Tag> class strong_type {
  static_assert(!std::is_rvalue_reference_v<UnderlyingType>);

public:
  using value_type = UnderlyingType;

  UnderlyingType _m_warning_do_not_use{};

  constexpr strong_type() = default;

  template <typename U>
    requires std::constructible_from<UnderlyingType, U&&> &&
             (!_detail::c_is_strong_type<std::remove_cvref_t<U>>) &&
             (!std::same_as<U, std::in_place_t>)
  constexpr strong_type(U&& value)
      : _m_warning_do_not_use(std::forward<U>(value)) {}

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr strong_type(strong_type<UT, T> /*that*/) = delete (
      "Attempting to construct a strong_type from an incompatible strong_type");

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr auto operator=(const strong_type<UT, T>& /*that*/) = delete (
      "Attempting to assign a strong_type of an incompatible type to *this");

  template <typename Self>
  constexpr auto unwrap(this Self&& self) noexcept -> auto&& {
    return std::forward_like<Self>(self._m_warning_do_not_use);
  }

  constexpr auto operator*() const noexcept -> decltype(auto) {
    return unwrap();
  }

  template <typename U = UnderlyingType>
  constexpr auto operator->() const noexcept -> UnderlyingType* {
    return &_m_warning_do_not_use;
  }

private:
  friend auto swap(strong_type& lhs, strong_type& rhs) noexcept(
      std::is_nothrow_swappable_v<UnderlyingType>) -> void
    requires std::swappable<UnderlyingType>
  {
    std::ranges::swap(lhs, rhs);
  }
};

template <typename UnderlyingType, static_string Tag>
class strong_type<UnderlyingType&, Tag> {
public:
  using value_type = UnderlyingType&;

  UnderlyingType* _m_warning_do_not_use;

  template <typename U>
    requires std::constructible_from<UnderlyingType&, U&&> &&
             (!std::is_rvalue_reference_v<U &&> &&
              !_detail::c_is_strong_type<std::remove_cvref_t<U>>) &&
             (!std::same_as<std::remove_cvref_t<U>, std::in_place_t>)
  constexpr strong_type(U&& value) : _m_warning_do_not_use(&value) {}

  template <typename U>
    requires(!_detail::c_is_strong_type<std::remove_cvref_t<U>> &&
             !std::same_as<std::remove_cvref_t<U>, std::in_place_t>)
  constexpr strong_type(const U&& /*value*/) =
      delete ("Attempting to form reference to temporary");

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr strong_type(strong_type<UT, T> /*that*/) = delete (
      "Attempting to construct a strong_type from an incompatible strong_type");

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr auto operator=(const strong_type<UT, T>& /*that*/) = delete (
      "Attempting to assign a strong_type of an incompatible type to *this");

  constexpr auto unwrap() const noexcept -> UnderlyingType& {
    return *_m_warning_do_not_use;
  }

  constexpr auto operator*() const noexcept -> UnderlyingType& {
    return unwrap();
  }

  constexpr auto operator->() const noexcept -> UnderlyingType& {
    return _m_warning_do_not_use;
  }
};

template <typename UnderlyingType, static_string Tag>
class strong_type<UnderlyingType*, Tag> {
public:
  using value_type = UnderlyingType*;

  UnderlyingType* _m_warning_do_not_use{nullptr};

  constexpr strong_type() = default;

  constexpr strong_type(std::nullptr_t) noexcept {}

  template <typename U>
    requires std::constructible_from<UnderlyingType*, U&&> &&
             (!_detail::c_is_strong_type<std::remove_cvref_t<U>>) &&
             (!std::same_as<std::remove_cvref_t<U>, std::in_place_t>)
  constexpr strong_type(U&& value)
      : _m_warning_do_not_use(std::forward<U>(value)) {}

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr strong_type(strong_type<UT, T> /*that*/) = delete (
      "Attempting to construct a strong_type from an incompatible strong_type");

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr auto operator=(const strong_type<UT, T>& /*that*/) = delete (
      "Attempting to assign a strong_type of an incompatible type to *this");

  template <typename Self>
  constexpr auto unwrap(this Self&& self) noexcept -> auto&& {
    return std::forward_like<Self>(self._m_warning_do_not_use);
  }

  constexpr auto operator*() const noexcept -> auto&& { return unwrap(); }

  constexpr auto operator->() const noexcept -> UnderlyingType* {
    return _m_warning_do_not_use;
  }
};
} // namespace cina

#endif