#ifndef CINA_SKILLS_HPP
#define CINA_SKILLS_HPP

#include <cina/config.hpp>
#include <cina/strong_type.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <istream>
#include <meta>
#include <ostream>
#include <ranges>
#include <utility>

namespace cina {
namespace skills {
struct no_skills;

template <template <typename> typename Filter> struct skill_map;

template <typename> struct enable_dereference : std::true_type {};

namespace _detail {
template <typename T> auto cina_dereference_impl(T&&) -> void = delete;

struct _dereference {
  template <typename T>
    requires requires(T&& value) {
      cina_dereference_impl(std::forward<T>(value));
    }
  constexpr auto operator()(T&& value) const
      noexcept(noexcept(cina_dereference_impl(std::forward<T>(value))))
          -> decltype(auto) {
    return cina_dereference_impl(std::forward<T>(value));
  }

  template <typename T>
    requires std::is_pointer_v<typename T::value_type>
  constexpr auto operator()(const T& ptr) const noexcept -> auto&& {
    return *(ptr.unwrap());
  }

  template <typename T>
    requires(
        !std::is_reference_v<typename std::remove_reference_t<T>::value_type> &&
        !std::is_pointer_v<typename std::remove_reference_t<T>::value_type>)
  constexpr auto operator()(T&& value) const noexcept -> decltype(auto) {
    return std::forward<T>(value).unwrap();
  }

  template <typename T>
    requires(std::is_reference_v<typename T::value_type>)
  constexpr auto operator()(const T& value) const noexcept ->
      typename T::value_type {
    return value.unwrap();
  }
};
} // namespace _detail

constexpr _detail::_dereference cina_dereference{};

struct dereference {
  template <typename> struct skill {
    template <typename Self>
    constexpr auto operator*(this Self&& self) noexcept(noexcept(
        cina_dereference(std::forward<Self>(self)))) -> decltype(auto) {
      return cina_dereference(std::forward<Self>(self));
    }
  };
};

template <> struct skill_map<enable_dereference> {
  using skill = dereference;
};

template <typename> struct enable_indirection : std::true_type {};

namespace _detail {
template <typename T> constexpr auto cina_indirection_impl(T&&) = delete;

struct _indirection {
  template <typename T>
    requires requires(T&& value) {
      cina_indirection_impl(std::forward<T>(value));
    }
  constexpr auto operator()(T&& value) const
      noexcept(noexcept(cina_indirection_impl(std::forward<T>(value))))
          -> decltype(auto) {
    return cina_indirection_impl(std::forward<T>(value));
  }

  template <typename T>
    requires std::is_pointer_v<typename T::value_type>
  constexpr auto operator()(const T& value) const noexcept ->
      typename T::value_type* {
    return value.unwrap();
  }

  template <typename T>
    requires(
        !std::is_pointer_v<typename std::remove_reference_t<T>::value_type> &&
        !std::is_reference_v<typename std::remove_reference_t<T>::value_type>)
  constexpr auto operator()(T&& value) const noexcept -> auto* {
    return &std::forward<T>(value)._m_warning_do_not_use;
  }

  template <typename T>
    requires std::is_reference_v<typename T::value_type>
  constexpr auto operator()(const T& value) const noexcept
      -> std::remove_reference_t<typename T::value_type>* {
    return &value.unwrap();
  }
};
} // namespace _detail

constexpr _detail::_indirection cina_indirection{};

struct indirection {
  template <typename> struct skill {
    template <typename Self>
    constexpr auto operator->(this Self&& self) noexcept(
        noexcept(noexcept(cina_indirection(std::forward<Self>(self)))))
        -> decltype(auto) {
      return cina_indirection(std::forward_like<Self>(self));
    }
  };
};

template <> struct skill_map<enable_indirection> {
  using skill = indirection;
};

namespace _detail {
template <typename T>
constexpr auto cina_equality_impl(T&&, T&&) -> void = delete;

struct _equality {
  template <typename T>
    requires requires(T&& lhs, T&& rhs) {
      {
        cina_equality(std::forward<T>(lhs), std::forward<T>(rhs))
      } -> std::convertible_to<bool>;
    }
  constexpr auto operator()(T&& lhs, T&& rhs) const
      noexcept(noexcept(cina_equality_impl(std::forward<T>(lhs),
                                           std::forward<T>(rhs)))) -> bool {
    return cina_equality_impl(std::forward<T>(lhs), std::forward<T>(rhs));
  }

  template <typename T>
    requires requires(const T& lhs, const T& rhs) {
      { lhs.unwrap() == rhs.unwrap() } -> std::convertible_to<bool>;
    }
  constexpr auto operator()(const T& lhs, const T& rhs) const
      noexcept(noexcept(lhs.unwrap() == rhs.unwrap())) -> bool {
    return lhs.unwrap() == rhs.unwrap();
  }
};
} // namespace _detail

constexpr _detail::_equality cina_equality{};

template <typename T> struct enable_equality : std::false_type {};

template <typename T>
  requires requires(T&& lhs, T&& rhs) {
    cina_equality(std::forward<T>(lhs), std::forward<T>(rhs));
  }
struct enable_equality<T> : std::true_type {};

struct equality {
  template <typename Derived> struct skill {
    template <typename U = Derived>
      requires std::convertible_to<U, Derived>
    friend auto operator==(U&& lhs, U&& rhs) -> bool {
      return cina_equality(std::forward<U>(lhs), std::forward<U>(rhs));
    }
  };
};

template <> struct skill_map<enable_equality> {
  using skill = equality;
};

namespace _detail {
template <typename T>
constexpr auto cina_compare_three_way_impl(T&&, T&&) = delete;

template <typename T>
constexpr bool _enable_compare_three_way = requires(T&& lhs, T&& rhs) {
  std::compare_three_way(std::forward<T>(lhs), std::forward<T>(rhs));
};

template <typename T>
constexpr bool _enable_three_way_operator = requires(T&& lhs, T&& rhs) {
  std::forward<T>(lhs) <=> std::forward<T>(rhs);
} && !_enable_compare_three_way<T>;

struct _compare_three_way {
  template <typename T>
    requires requires(T&& lhs, T&& rhs) {
      cina_compare_three_way_impl(std::forward<T>(lhs), std::forward<T>(rhs));
    }
  constexpr auto operator()(T&& lhs, T&& rhs) const
      noexcept(noexcept(cina_compare_three_way_impl(std::forward<T>(lhs),
                                                    std::forward<T>(rhs)))) {
    return cina_compare_three_way_impl(std::forward<T>(lhs),
                                       std::forward<T>(rhs));
  }

  template <typename T>
    requires _enable_compare_three_way<
        typename std::remove_reference_t<T>::value_type>
  constexpr auto operator()(T&& lhs, T&& rhs) const
      noexcept(noexcept(std::compare_three_way(
          std::forward<T>(lhs).unwrap(), std::forward<T>(rhs).unwrap()))) {
    return std::compare_three_way(std::forward<T>(lhs).unwrap(),
                                  std::forward<T>(rhs).unwrap());
  }

  template <typename T>
    requires _enable_three_way_operator<
        typename std::remove_reference_t<T>::value_type>
  constexpr auto operator()(T&& lhs, T&& rhs) const
      noexcept(noexcept(std::forward<T>(lhs).unwrap() <=>
                        std::forward<T>(rhs).unwrap())) {
    return std::forward<T>(lhs).unwrap() <=> std::forward<T>(rhs).unwrap();
  }
};
} // namespace _detail

constexpr _detail::_compare_three_way cina_compare_three_way{};

template <typename T> struct enable_compare_three_way : std::false_type {};

template <typename T>
  requires requires(T&& lhs, T&& rhs) {
    cina_compare_three_way(std::forward<T>(lhs), std::forward<T>(rhs));
  }
struct enable_compare_three_way<T> : std::true_type {};

struct compare_three_way {
  template <typename Derived> struct skill {
    template <typename U = Derived>
      requires std::convertible_to<U, Derived>
    friend constexpr auto operator<=>(U&& lhs, U&& rhs) {
      return cina_compare_three_way(std::forward<U>(lhs), std::forward<U>(rhs));
    }
  };
};

template <> struct skill_map<enable_compare_three_way> {
  using skill = compare_three_way;
};

namespace _detail {
template <typename T>
constexpr auto cina_print_impl(std::ostream&, T&&) -> void = delete;

struct _print {
  template <typename T>
    requires requires(std::ostream& os, T&& value) {
      {
        cina_print_impl(os, std::forward<T>(value))
      } -> std::convertible_to<std::ostream&>;
    }
  constexpr auto operator()(std::ostream& os, T&& value) const
      noexcept(noexcept(cina_print_impl(os, std::forward<T>(value))))
          -> std::ostream& {
    return cina_print_impl(os, std::forward<T>(value));
  }

  template <typename T>
    requires requires(std::ostream& os, T&& value) {
      {
        os << std::forward<T>(value).unwrap()
      } -> std::convertible_to<std::ostream&>;
    }
  constexpr auto operator()(std::ostream& os, T&& value) const
      noexcept(noexcept(os << std::forward<T>(value).unwrap()))
          -> std::ostream& {
    return os << std::forward<T>(value).unwrap();
  }
};
} // namespace _detail

constexpr _detail::_print cina_print{};

template <typename T> struct enable_print : std::false_type {};

template <typename T>
  requires requires(std::ostream os, T&& value) {
    cina_print(os, std::forward<T>(value));
  }
struct enable_print<T> : std::true_type {};

struct print {
  template <typename Derived> struct skill {
    template <typename U = Derived>
      requires std::convertible_to<U, Derived>
    friend constexpr auto operator<<(std::ostream& os, U&& value)
        -> std::ostream& {
      return cina_print(os, std::forward<U>(value));
    }
  };
};

template <> struct skill_map<enable_print> {
  using skill = print;
};

namespace _detail {
template <typename T>
constexpr auto cina_read_impl(std::istream&, T&) -> void = delete;

struct _read {
  template <typename T>
    requires requires(std::istream& is, T& value) {
      { cina_read_impl(is, value) } -> std::convertible_to<std::istream&>;
    }
  constexpr auto operator()(std::istream& is, T& value) const
      noexcept(noexcept(cina_read_impl(is, value))) -> std::istream& {
    return cina_read_impl(is, value);
  }

  template <typename T>
    requires requires(std::istream& is, T& value) {
      {
        is >> value._m_warning_do_not_use
      } -> std::convertible_to<std::istream&>;
    }
  constexpr auto operator()(std::istream& is, T& value) const
      noexcept(noexcept(is >> value._m_warning_do_not_use)) -> std::istream& {
    // Safety: this is ok because we are the library and we know what we are
    // doing...
    return is >> value._m_warning_do_not_use;
  }
};
} // namespace _detail

constexpr _detail::_read cina_read{};

template <typename T> struct enable_read : std::false_type {};

template <typename T>
  requires requires(std::istream& is, T& value) { cina_read(is, value); }
struct enable_read<T> : std::true_type {};

struct read {
  template <typename Derived> struct skill {
    friend auto operator<<(std::istream& is, Derived& value) -> std::istream& {
      return cina_real(is, value);
    }
  };
};

template <> struct skill_map<enable_read> {
  using skill = read;
};
} // namespace skills

template <typename T>
consteval auto detect_skills() -> std::ranges::random_access_range auto {
  constexpr auto skills_namespace = ^^::cina::skills;
  constexpr auto ctx = std::meta::access_context::current();
  constexpr auto reflected_type = ^^T;
  constexpr auto is_supported_skill =
      [reflected_type](const std::meta::info& info) consteval {
        try {
          const auto substituted_filter = substitute(info, {reflected_type});
          return is_base_of_type(^^std::true_type, substituted_filter);
        } catch (const std::meta::exception&) {
          return false;
        }
      };

  constexpr std::size_t concept_count = std::ranges::count_if(
      members_of(skills_namespace, ctx), is_supported_skill);
  std::array<std::meta::info, concept_count> skills;

  std::size_t index = 0;
  template for (constexpr auto filter_reflection :
                define_static_array(members_of(skills_namespace, ctx))) {
    if constexpr (is_supported_skill(filter_reflection)) {
      constexpr auto skill_map =
          substitute(^^skills::skill_map, {
                                              filter_reflection});
      skills[index++] = ^^typename[:skill_map:] ::skill;
    }
  }
  return skills;
}
} // namespace cina

#endif