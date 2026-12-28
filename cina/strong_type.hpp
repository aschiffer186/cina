/**
 * \file strong_type.hpp
 * \author Alex Schiffer
 * \brief Strong type wrapper base for C++ types
 * \version 0.1
 * \date 2026-12-23
 *
 * \copyright Copyright (c) 2026
 *
 */

#ifndef CINA_STRONG_TYPE_HPP
#define CINA_STRONG_TYPE_HPP

#include <cina/config.hpp>
#include <cina/static_string.hpp>
#include <cina/utility.hpp>

#include <concepts>
#include <cstddef>
#include <type_traits>
#include <utility>

/// \brief Namespace containg strong type wrappers and utilities
namespace cina {
template <typename UnderlyingType, static_string Tag> class strong_type;

/// \cond
namespace _detail {
template <typename> constexpr static bool c_is_strong_type = false;

template <typename UT, static_string T>
constexpr static bool c_is_strong_type<strong_type<UT, T>> = true;
} // namespace _detail
/// \endcond
struct unitialized_t {
  constexpr explicit unitialized_t() = default;
};

/// \brief Tag indicating the value a \c strong_type wraps should be left
/// unitialized.
///
/// The unitialized tag constructs a \c strong_type wrapper whose underlying
/// value is unitialized. This is useful if you plan to immediately initialize
/// the value (e.g. by reading into it using >>).
constexpr unitialized_t unitialized{};

/// \brief Concept indicating that a type can be value initialized
template <typename T>
concept value_initializable = requires { new T{}; };

/// \brief Strongly type wrapper type
///
/// Class template \c strong_type provides a strong-type wrapper for types in
/// C++. The type behaves as closely to the underlying type as possibe except it
/// is not possible to construct from or assign from an instance of \c
/// strong_type with a different tag.
///
/// \tparam UnderlyingType The type being wrapped.
/// \tparam Tag The tag used to make the wrapper strongly-typed.
template <typename UnderlyingType, static_string Tag> class strong_type {
  static_assert(!std::is_rvalue_reference_v<UnderlyingType>);

public:
  /// The type being wrapped.
  using value_type = UnderlyingType;
  /// The tag used to make the wrapper strong-typed.
  constexpr static auto tag = Tag;

  /// \internal The underlying value of the wrapper.
  UnderlyingType _m_warning_do_not_use;

  /// \brief Constructs a new \c strong_type
  ///
  /// Constructs a new \c strong_type by value initializing the underlying value
  /// of the \c strong_type.
  ///
  /// \post \c unwrap is equal to \c UnderlyingType{}
  constexpr strong_type()
    requires value_initializable<UnderlyingType>
      : _m_warning_do_not_use{} {}

  constexpr explicit strong_type(unitialized_t) {}

  template <typename U>
    requires std::constructible_from<UnderlyingType, U&&> &&
             (!_detail::c_is_strong_type<std::remove_cvref_t<U>>) &&
             (!std::same_as<U, std::in_place_t>)
  constexpr explicit strong_type(U&& value)
      : _m_warning_do_not_use(std::forward<U>(value)) {}

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr strong_type(strong_type<UT, T> /*that*/) = delete (
      "Attempting to construct a strong_type from an incompatible strong_type");

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr auto operator=(const strong_type<UT, T>& /*that*/) = delete (
      "Attempting to assign a strong_type of an incompatible type to *this");

  constexpr operator strong_type<UnderlyingType&, Tag>()
    requires(!std::is_const_v<UnderlyingType>)
  {
    return strong_type<UnderlyingType&, Tag>(_m_warning_do_not_use);
  }

  constexpr operator strong_type<const UnderlyingType&, Tag>() {
    return strong_type<const UnderlyingType&, Tag>(_m_warning_do_not_use);
  }

  template <typename Self>
  constexpr auto unwrap(this Self&& self) noexcept -> auto&& {
    if constexpr (!std::is_const_v<std::remove_reference_t<Self>> &&
                  std::is_lvalue_reference_v<Self>) {
      using base_return_type = UnderlyingType&;
      using proper_return_type = std::add_lvalue_reference_t<
          std::add_const_t<std::remove_reference_t<base_return_type>>>;
      return static_cast<proper_return_type>(
          std::forward_like<Self>(self._m_warning_do_not_use));
    } else {
      return std::forward_like<Self>(self._m_warning_do_not_use);
    }
  }

  template <typename Self>
  constexpr auto unwrap_unsafe(this Self&& self) noexcept -> auto&& {
    PUSH_WARNING()
    SUPPRESS_ATTRIBUTE_WARNING()
    return std::forward<Self>(self).unwrap_unsafe_imp();
    POP_WARNING()
  }

private:
  friend auto swap(strong_type& lhs, strong_type& rhs) noexcept(
      std::is_nothrow_swappable_v<UnderlyingType>) -> void
    requires std::swappable<UnderlyingType>
  {
    std::ranges::swap(lhs._m_warning_do_not_use, rhs._m_warning_do_not_use);
  }

  template <typename Self>
  WARNING("Using this function is unsafe and can potentially circumvent type "
          "safety checks.")
  constexpr auto unwrap_unsafe_imp(this Self&& self) noexcept -> auto&& {
    return std::forward_like<Self>(self._m_warning_do_not_use);
  }
};

template <typename UnderlyingType, static_string Tag>
class strong_type<UnderlyingType&, Tag> {
public:
  using value_type = UnderlyingType&;
  constexpr static auto tag = Tag;

  UnderlyingType* _m_warning_do_not_use;

  template <typename U>
    requires std::constructible_from<UnderlyingType&, U&&> &&
             (!std::is_rvalue_reference_v<U &&> &&
              !_detail::c_is_strong_type<std::remove_cvref_t<U>>) &&
             (!std::same_as<std::remove_cvref_t<U>, std::in_place_t>)
  constexpr explicit strong_type(U&& value) : _m_warning_do_not_use(&value) {}

  template <typename U>
    requires(!_detail::c_is_strong_type<std::remove_cvref_t<U>> &&
             !std::same_as<std::remove_cvref_t<U>, std::in_place_t>) &&
                (std::constructible_from<UnderlyingType, U &&>)
  constexpr explicit strong_type(const U&& /*value*/) =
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

private:
  friend auto swap(strong_type& lhs, strong_type& rhs) noexcept -> void {
    std::ranges::swap(lhs._m_warning_do_not_use, rhs._m_warning_do_not_use);
  }
};

template <typename UnderlyingType, static_string Tag>
class strong_type<UnderlyingType*, Tag> {
public:
  using value_type = UnderlyingType*;
  constexpr static auto tag = Tag;

  UnderlyingType* _m_warning_do_not_use;

  constexpr strong_type() : _m_warning_do_not_use{nullptr} {}

  constexpr explicit strong_type(unitialized_t) noexcept {}

  constexpr strong_type(std::nullptr_t) noexcept {}

  template <typename U>
    requires std::convertible_to<U*, UnderlyingType*>
  constexpr explicit strong_type(U* value) : _m_warning_do_not_use(value) {}

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr strong_type(strong_type<UT, T> /*that*/) = delete (
      "Attempting to construct a strong_type from an incompatible strong_type");

  template <typename UT, static_string T>
    requires(Tag != T)
  constexpr auto operator=(const strong_type<UT, T>& /*that*/) = delete (
      "Attempting to assign a strong_type of an incompatible type to *this");

  constexpr operator strong_type<UnderlyingType*&, Tag>()
    requires(!std::is_const_v<UnderlyingType>)
  {
    return strong_type<UnderlyingType*&, Tag>(_m_warning_do_not_use);
  }

  constexpr operator strong_type<const UnderlyingType*&, Tag>() {
    return strong_type<const UnderlyingType*&, Tag>(_m_warning_do_not_use);
  }

  constexpr auto unwrap() const noexcept -> UnderlyingType* {
    return _m_warning_do_not_use;
  }

  template <typename Self>
  constexpr auto unwrap_unsafe(this Self&& self) noexcept -> auto&& {
    PUSH_WARNING()
    SUPPRESS_ATTRIBUTE_WARNING()
    return std::forward<Self>(self).unwrap_unsafe_imp();
    POP_WARNING()
  }

private:
  template <typename Self>
  WARNING("Using this function is unsafe and can potentially circumvent type "
          "safety checks.")
  constexpr auto unwrap_unsafe_impl(this Self&& self) noexcept -> auto&& {
    return std::forward<Self>(self._m_warning_do_not_use);
  }

  friend auto swap(strong_type& lhs, strong_type& rhs) noexcept -> void {
    std::ranges::swap(lhs._m_warning_do_not_use, rhs._m_warning_do_not_use);
  }
};

namespace _detail {
template <typename T, static_string Tag>
constexpr auto _base_type(strong_type<T, Tag>) -> strong_type<T, Tag>;

template <typename T, typename = void> constexpr bool _is_strong_type_v = false;

template <typename T>
constexpr bool
    _is_strong_type_v<T, std::void_t<decltype(_base_type(std::declval<T>()))>> =
        true;
} // namespace _detail

template <typename T>
concept strong_type_like = _detail::_is_strong_type_v<T>;
} // namespace cina

#endif