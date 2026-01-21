/*
 * diagnostic.h -- compiler diagnostic abstractions
 *
 * Copyright (c) 2026, Jeroen Koekkoek
 * Copyright (c) 2022-2023, NLnet Labs. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef MF_DIAGNOSTIC_H
#define MF_DIAGNOSTIC_H

#if _MSC_VER
# define mf_diagnostic_push() \
           __pragma(warning(push))
# define mf_msvc_diagnostic_disable(warning_specifier) \
           __pragma(warning(disable:warning_specifier))
# define mf_diagnostic_pop() \
           __pragma(warning(pop))
// Support for selectively enabling and disabling warnings via
// #pragma GCC diagnostic was added in GCC 4.6
// (https://gcc.gnu.org/gcc-4.6/changes.html).
#elif (defined __clang__) \
   || (defined __GNUC__ && (((__GNUC__ * 100) + __GNUC_MINOR__) >= 406))
# define mf_stringify(x) #x
# define mf_paste(flag, warning) mf_stringify(flag ## warning)
# define mf_pragma(x) _Pragma(#x)
# define mf_diagnostic_disable(warning) mf_pragma(warning)

# define mf_diagnostic_push() _Pragma("GCC diagnostic push")
# define mf_diagnostic_pop() _Pragma("GCC diagnostic pop")
# if __clang__
#   define clang_diagnostic_ignored(warning) \
      mf_diagnostic_disable(GCC diagnostic ignored mf_paste(-W,warning))
# else
#   define mf_gcc_diagnostic_disable(warning) \
      mf_diagnostic_disable(GCC diagnostic ignored mf_paste(-W,warning))
# endif
#endif

#if !defined mf_diagnostic_push
# define mf_diagnostic_push()
# define mf_diagnostic_pop()
#endif

#if !defined mf_gcc_diagnostic_disable
# define mf_gcc_diagnostic_disable(warning)
#endif

#if !defined clang_diagnostic_disable
# define mf_clang_diagnostic_disable(warning)
#endif

#if !defined mf_msvc_diagnostic_disable
# define mf_msvc_diagnostic_disable(warning)
#endif

#endif // MF_DIAGNOSTIC_H
