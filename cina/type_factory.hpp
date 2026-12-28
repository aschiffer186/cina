#ifndef CINA_TYPE_FACTORY_HPP
#define CINA_TYPE_FACTORY_HPP

#include <cina/skills.hpp>
#include <cina/strong_type.hpp>

#include <utility>

namespace cina {
namespace _detail {
template <typename Derived, typename IndexSequence, auto SkillList>
struct _strong_type_skills_dispatch;

template <typename Derived, auto SkillList, std::size_t... Is>
  requires(sizeof...(Is) > 0)
struct _strong_type_skills_dispatch<Derived, std::index_sequence<Is...>,
                                    SkillList>
    : public[:SkillList[Is]:] ::template skill<Derived>... {};

template <typename Derived, auto SkillList, std::size_t... Is>
  requires(sizeof...(Is) == 0)
struct _strong_type_skills_dispatch<Derived, std::index_sequence<Is...>,
                                    SkillList> {};

template <typename T, static_string Tag>
struct _strong_type_impl
    : public strong_type<T, Tag>,
      public _strong_type_skills_dispatch<
          _strong_type_impl<T, Tag>,
          std::make_index_sequence<detect_skills<T>().size()>,
          detect_skills<T>()> {
  using strong_type<T, Tag>::strong_type;
};

template <typename T, static_string Tag, typename... Args>
struct _new_type_impl {
  using type = _strong_type_impl<T, Tag>;
};
} // namespace _detail

template <typename T, static_string Tag, typename... Args>
using new_type = _detail::_new_type_impl<T, Tag, Args...>::type;
} // namespace cina

#endif