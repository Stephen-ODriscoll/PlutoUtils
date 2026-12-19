/*
* Copyright (c) 2025 Stephen O Driscoll
*
* Distributed under the MIT License (See accompanying file LICENSE)
* Official repository: https://github.com/Stephen-ODriscoll/PlutoUtils
*/

#ifndef PLUTO_UTILS_VERSION_HPP
#define PLUTO_UTILS_VERSION_HPP

#define PLUTO_UTILS_STRINGIFY_INNER(x) #x
#define PLUTO_UTILS_STRINGIFY(x) PLUTO_UTILS_STRINGIFY_INNER(x)

#define PLUTO_UTILS_VERSION_MAJOR 2
#define PLUTO_UTILS_VERSION_MINOR 1
#define PLUTO_UTILS_VERSION_PATCH 0
#define PLUTO_UTILS_VERSION_STRING \
    PLUTO_UTILS_STRINGIFY(PLUTO_UTILS_VERSION_MAJOR) "." \
    PLUTO_UTILS_STRINGIFY(PLUTO_UTILS_VERSION_MINOR) "." \
    PLUTO_UTILS_STRINGIFY(PLUTO_UTILS_VERSION_PATCH)

#ifndef PLUTO_UTILS_HAS_CXX_11
#if (defined(__cplusplus) && 199711L < __cplusplus) || (defined(_MSVC_LANG) && 199711L < _MSVC_LANG)
#define PLUTO_UTILS_HAS_CXX_11 1
#else
#define PLUTO_UTILS_HAS_CXX_11 0
#endif
#endif

#ifndef PLUTO_UTILS_HAS_CXX_14
#if (defined(__cplusplus) && 201103L < __cplusplus) || (defined(_MSVC_LANG) && 201103L < _MSVC_LANG)
#define PLUTO_UTILS_HAS_CXX_14 1
#else
#define PLUTO_UTILS_HAS_CXX_14 0
#endif
#endif

#ifndef PLUTO_UTILS_HAS_CXX_17
#if (defined(__cplusplus) && 201402L < __cplusplus) || (defined(_MSVC_LANG) && 201402L < _MSVC_LANG)
#define PLUTO_UTILS_HAS_CXX_17 1
#else
#define PLUTO_UTILS_HAS_CXX_17 0
#endif
#endif

#ifndef PLUTO_UTILS_HAS_CXX_20
#if (defined(__cplusplus) && 201703L < __cplusplus) || (defined(_MSVC_LANG) && 201703L < _MSVC_LANG)
#define PLUTO_UTILS_HAS_CXX_20 1
#else
#define PLUTO_UTILS_HAS_CXX_20 0
#endif
#endif

#ifndef PLUTO_UTILS_HAS_CXX_23
#if (defined(__cplusplus) && 202002L < __cplusplus) || (defined(_MSVC_LANG) && 202002L < _MSVC_LANG)
#define PLUTO_UTILS_HAS_CXX_23 1
#else
#define PLUTO_UTILS_HAS_CXX_23 0
#endif
#endif

#ifndef PLUTO_UTILS_HAS_CXX_26
#if (defined(__cplusplus) && 202302L < __cplusplus) || (defined(_MSVC_LANG) && 202302L < _MSVC_LANG)
#define PLUTO_UTILS_HAS_CXX_26 1
#else
#define PLUTO_UTILS_HAS_CXX_26 0
#endif
#endif

#ifndef PLUTO_UTILS_HAS_FORMAT
#if PLUTO_UTILS_HAS_CXX_20
#if __has_include(<format>)
#define PLUTO_UTILS_HAS_FORMAT 1
#endif
#endif
#ifndef PLUTO_UTILS_HAS_FORMAT
#define PLUTO_UTILS_HAS_FORMAT 0
#endif
#endif

#ifndef PLUTO_UTILS_HAS_SOURCE_LOCATION
#if PLUTO_UTILS_HAS_CXX_20
#if __has_include(<source_location>)
#define PLUTO_UTILS_HAS_SOURCE_LOCATION 1
#endif
#endif
#ifndef PLUTO_UTILS_HAS_SOURCE_LOCATION
#define PLUTO_UTILS_HAS_SOURCE_LOCATION 0
#endif
#endif

#ifndef PLUTO_UTILS_HAS_32_BIT_WCHAR
#ifdef _WIN32
#define PLUTO_UTILS_HAS_32_BIT_WCHAR 0
#else
#define PLUTO_UTILS_HAS_32_BIT_WCHAR 1
#endif
#endif

#ifndef PLUTO_UTILS_HAS_THREAD_NATIVE_HANDLE
#define PLUTO_UTILS_HAS_THREAD_NATIVE_HANDLE 1
#endif

#ifndef PLUTO_UTILS_NODISCARD
#if PLUTO_UTILS_HAS_CXX_17
#define PLUTO_UTILS_NODISCARD [[nodiscard]]
#else
#define PLUTO_UTILS_NODISCARD
#endif
#endif

#ifndef PLUTO_UTILS_IF_CONSTEXPR
#if PLUTO_UTILS_HAS_CXX_17
#define PLUTO_UTILS_IF_CONSTEXPR if constexpr
#else
#define PLUTO_UTILS_IF_CONSTEXPR if
#endif
#endif

#ifndef PLUTO_UTILS_CONSTEXPR
#if PLUTO_UTILS_HAS_CXX_20
#define PLUTO_UTILS_CONSTEXPR constexpr
#else
#define PLUTO_UTILS_CONSTEXPR inline
#endif
#endif

#ifndef PLUTO_UTILS_NODISCARD_CONSTEXPR
#define PLUTO_UTILS_NODISCARD_CONSTEXPR PLUTO_UTILS_NODISCARD PLUTO_UTILS_CONSTEXPR
#endif

#endif
