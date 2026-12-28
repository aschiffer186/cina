#ifndef CINA_CONFIG_HPP
#define CINA_CONFIG_HPP

#if defined(__clang__) || defined(__GNUC__)
#define WARNING(text) [[gnu::warning(text)]]
#elif defined(_MSVC_VER)
#define WARNING(text) [[deprecated(text)]]
#else
#define WARNING(text)
#endif

#if defined(__clang__) || defined(__GNUC__)
#define PUSH_WARNING() _Pragma("GCC diagnostic push")
#elif defined(_MSVC_VER)
#define PUSH_WARNING() warning(push)
#else
define PUSH_WARNING()
#endif

#if defined(__clang__) || defined(__GNUC__)
#define SUPPRESS_ATTRIBUTE_WARNING()                                           \
  _Pragma("GCC diagnostic warning \"-Wattribute-warning\"")
#elif defined(_MSVC_VER)
#define SUPPRESS_ATTRIBUTE_WARNING(warning) warning(default : warning)
#else
#define SUPPRESS_ATTRIBUTE_WARNING()
#endif

#if defined(__clang__) || defined(__GNUC__)
#define REMOVE_ATTRIBUTE_WARNING()                                             \
  _Pragma("GCC diagnostic ignored \"-Wattribute-warning\"")
#elif defined(_MSVC_VER)
#define REMOVE_ATTRIBUTE_WARNING(warning) warning(default : warning)
#else
#define SUPPRESS_ATTRIBUTE_WARNING()
#endif

#if defined(__clang__) || defined(__GNUC__)
#define POP_WARNING() _Pragma("GCC diagnostic pop")
#elif defined(_MSVC_VER)
#define POP_WARNING() warning(pop)
#else
#define POP_WARNING()
#endif

#endif