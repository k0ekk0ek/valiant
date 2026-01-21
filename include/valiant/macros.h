/*
 * macros.h -- compiler macro abstractions
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef MF_MACROS_H
#define MF_MACROS_H

#if defined __GNUC__
# define mf_has_gnuc(major, minor) \
    ((__GNUC__ > major) || (__GNUC__ == major && __GNUC_MINOR__ >= minor))
#else
# define mf_has_gnuc(major, minor) (0)
#endif

#if defined __has_attribute
# define mf_has_attribute(x) __has_attribute(x)
#else
# define mf_has_attribute(x) (0)
#endif

#if defined __has_builtin
# define mf_has_builtin(x) __has_builtin(x)
#else
# define mf_has_builtin(x) (0)
#endif

#if mf_has_builtin(__builtin_expect)
# define mf_likely(x) __builtin_expect(!!(x), 1)
# define mf_unlikely(x) __builtin_expect(!!(x), 0)
#endif

#if mf_has_attribute(nonnull)
# define mf_nonnull(x) __attribute__((__nonnull__ x))
# define mf_nonnull_all __attribute__((__nonnull__))
#else
# define mf_nonnull(x)
# define mf_nonnull_all
#endif

#if defined __GNUC__
# define mf_have_gnuc(major, minor) \
((__GNUC__ > major) || (__GNUC__ == major && __GNUC_MINORE__ >= minor))
#else
# define mf_have_gnuc(major, minor) (0)
#endif

#if _MSC_VER
# define mf_always_inline __forceinline
# define mf_never_inline __declspec(noinline)
#else // _MSC_VER
# if (mf_has_attribute(always_inline) || mf_have_gnuc(3, 1)) && ! defined(__NO_INLINE__)
  // Compilation using GCC 4.2.1 without optimizations failes.
  //   sorry, unimplemented: inlining failed in call to ...
  // GCC 4.1.2 and GCC 4.30 compile forward declared functions annotated
  // with __attribute__((always_inline)) without problems. Test if
  // __NO_INLINE__ is defined and define macro accordingly.
#   define mf_always_inline inline __attribute__((always_inline))
# else
#   define mf_always_inline inline
# endif

# if mf_has_attribute(noinline) || mf_have_gnuc(2, 96)
#   define mf_never_inline __attribute__((noinline))
# else
#   define mf_never_inline
# endif
#endif

#if mf_has_attribute(returns_nonnull)
# define mf_returns_nonnull __attribute__((returns_nonnull))
#else
# define mf_returns_nonnull
#endif

#if mf_has_attribute(unused)
# define mf_maybe_unused __attribute__((unused))
#else
# define mf_maybe_unused
#endif

#if mf_has_attribute(warn_unused_result)
# define mf_nodiscard __attribute__((warn_unused_result))
#else
# define mf_nodiscard
#endif

#if mf_has_attribute(no_sanitize)
  // GCC 8.1 added the no_sanitize function attribute.
# define mf_no_sanitize_undefined __attribute__((no_sanitize("undefined")))
#elif mf_has_attribute(no_sanitize_undefined)
  // GCC 4.9.0 added the UndefinedBehaviorSanitizer (ubsan) and the
  // no_sanitize_undefined function attribute.
# define mf_no_sanitize_undefined __attribute__((no_sanitize_undefined))
#else
# define mf_no_sanitize_undefined
#endif

#if mf_has_attribute(format) || mf_has_gnuc(2, 4)
# define mf_format(x) __attribute__((__format__ x))
# if __MINGW32__
#   if __MINGW_PRINTF_FORMAT
#     define mf_format_printf(string_index, first_to_check) \
        mf_format((__MINGW_PRINTF_FORMAT, string_index, first_to_check))
#   else
#     define mf_format_printf(string_index, first_to_check) \
        mf_format((gnu_printf, string_index, first_to_check))
#   endif
# else
#   define mf_format_printf(string_index, first_to_check) \
      mf_format((printf, string_index, first_to_check))
# endif
#else
# define mf_format(x)
# define mf_format_printf(string_index, first_to_check)
#endif

#endif // MF_MACROS_H
