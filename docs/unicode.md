# Pluto Utils
[Back to README](../README.md#documentation)

## unicode.hpp
When referring to strings, this includes **std::string**, **std::wstring**, **std::u8string**, **std::u16string** and **std::u32string**.

Whether **std::wstring** is treated as UTF-16 or UTF-32 is dependent on [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR).

The Unicode endianness is expected to match the system endianness: UTF-16BE and UTF-32BE on big-endian systems, and UTF-16LE and UTF-32LE on little-endian systems.

Tested against the same behaviour in Python for all valid Unicode characters, 0 to 0x10FFFF. All conversions are tested by unit tests.

Invalid characters are represented as U+FFFD (�). This is a "best effort" approach; no other errors or exceptions will be thrown.

All conversions in the ASCII range are optimised to only require 1 check before the character is copied.

### utf16_swap_endian()
1. Takes a pointer to the start of a modifiable UTF-16 element array and the array size. Swaps the endianness of each element.
2. Takes a modifiable UTF-16 string. Swaps the endianness of each element.

### utf32_swap_endian()
1. Takes a pointer to the start of a modifiable UTF-32 element array and the array size. Swaps the endianness of each element.
2. Takes a modifiable UTF-32 string. Swaps the endianness of each element.

### utf8_to_utf16()
1. Takes a pointer to the start of a UTF-8 element array, the array size and a modifiable UTF-16 string. Converts each element and writes it to the modifiable string.
2. Takes a UTF-8 string and a modifiable UTF-16 string. Converts each element and writes it to the modifiable string.

### utf16_to_utf8()
1. Takes a pointer to the start of a UTF-16 element array, the array size and a modifiable UTF-8 string. Converts each element and writes it to the modifiable string.
2. Takes a UTF-16 string and a modifiable UTF-8 string. Converts each element and writes it to the modifiable string.

### utf8_to_utf32()
1. Takes a pointer to the start of a UTF-8 element array, the array size and a modifiable UTF-32 string. Converts each element and writes it to the modifiable string.
2. Takes a UTF-8 string and a modifiable UTF-32 string. Converts each element and writes it to the modifiable string.

### utf32_to_utf8()
1. Takes a pointer to the start of a UTF-32 element array, the array size and a modifiable UTF-8 string. Converts each element and writes it to the modifiable string.
2. Takes a UTF-32 string and a modifiable UTF-8 string. Converts each element and writes it to the modifiable string.

### utf16_to_utf32()
1. Takes a pointer to the start of a UTF-16 element array, the array size and a modifiable UTF-32 string. Converts each element and writes it to the modifiable string.
2. Takes a UTF-16 string and a modifiable UTF-32 string. Converts each element and writes it to the modifiable string.

### utf32_to_utf16()
1. Takes a pointer to the start of a UTF-32 element array, the array size and a modifiable UTF-16 string. Converts each element and writes it to the modifiable string.
2. Takes a UTF-32 string and a modifiable UTF-16 string. Converts each element and writes it to the modifiable string.

### str()
1. Takes a pointer to the start of a **wchar_t** array and the array size. Converts from either UTF-16 or UTF-32 to UTF-8. Returns the corresponding **std::string**.
2. Takes a **std::wstring**. Converts from either UTF-16 or UTF-32 to UTF-8. Returns the corresponding **std::string**.
3. Takes a pointer to the start of a **char8_t** array and the array size. Assumes same encoding. Returns the corresponding **std::string**.
    - Requires C++ 20 or above.
4. Takes a **std::u8string**. Assumes same encoding. Returns the corresponding **std::string**.
    - Requires C++ 20 or above.
5. Takes a pointer to the start of a **char16_t** array and the array size. Converts from UTF-16 to UTF-8. Returns the corresponding **std::string**.
6. Takes a **std::u16string**. Converts from UTF-16 to UTF-8. Returns the corresponding **std::string**.
7. Takes a pointer to the start of a **char32_t** array and the array size. Converts from UTF-32 to UTF-8. Returns the corresponding **std::string**.
8. Takes a **std::u32string**. Converts from UTF-32 to UTF-8. Returns the corresponding **std::string**.

### wstr()
1. Takes a pointer to the start of a **char** array and the array size. Converts from UTF-8 to either UTF-16 or UTF-32. Returns the corresponding **std::wstring**.
2. Takes a **std::string**. Converts from UTF-8 to either UTF-16 or UTF-32. Returns the corresponding **std::wstring**.
3. Takes a pointer to the start of a **char8_t** array and the array size. Converts from UTF-8 to either UTF-16 or UTF-32. Returns the corresponding **std::wstring**.
    - Requires C++ 20 or above.
4. Takes a **std::u8string**. Converts from UTF-8 to either UTF-16 or UTF-32. Returns the corresponding **std::wstring**.
    - Requires C++ 20 or above.
5. Takes a pointer to the start of a **char16_t** array and the array size. Returns the corresponding **std::wstring**.
    - Assumes same encoding when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 0.
    - Converts from UTF-16 to UTF-32 when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 1.
6. Takes a **std::u16string**. Returns the corresponding **std::wstring**.
    - Assumes same encoding when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 0.
    - Converts from UTF-16 to UTF-32 when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 1.
7. Takes a pointer to the start of a **char32_t** array and the array size. Returns the corresponding **std::wstring**.
    - Converts from UTF-32 to UTF-16 when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 0.
    - Assumes same encoding when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 1.
8. Takes a **std::u32string**. Returns the corresponding **std::wstring**.
    - Converts from UTF-32 to UTF-16 when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 0.
    - Assumes same encoding when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 1.

### u8str()
1. Takes a pointer to the start of a **char** array and the array size. Assumes same encoding. Returns the corresponding **std::u8string**.
    - Requires C++ 20 or above.
2. Takes a **std::string**. Assumes same encoding. Returns the corresponding **std::u8string**.
    - Requires C++ 20 or above.
3. Takes a pointer to the start of a **wchar_t** array and the array size. Converts from either UTF-16 or UTF-32 to UTF-8. Returns the corresponding **std::u8string**.
    - Requires C++ 20 or above.
4. Takes a **std::wstring**. Converts from either UTF-16 or UTF-32 to UTF-8. Returns the corresponding **std::u8string**.
    - Requires C++ 20 or above.
5. Takes a pointer to the start of a **char16_t** array and the array size. Converts from UTF-16 to UTF-8. Returns the corresponding **std::u8string**.
    - Requires C++ 20 or above.
6. Takes a **std::u16string**. Converts from UTF-16 to UTF-8. Returns the corresponding **std::u8string**.
    - Requires C++ 20 or above.
7. Takes a pointer to the start of a **char32_t** array and the array size. Converts from UTF-32 to UTF-8. Returns the corresponding **std::u8string**.
    - Requires C++ 20 or above.
8. Takes a **std::u32string**. Converts from UTF-32 to UTF-8. Returns the corresponding **std::u8string**.
    - Requires C++ 20 or above.

### u16str()
1. Takes a pointer to the start of a **char** array and the array size. Converts from UTF-8 to UTF-16. Returns the corresponding **std::u16string**.
2. Takes a **std::string**. Converts from UTF-8 to UTF-16. Returns the corresponding **std::u16string**.
3. Takes a pointer to the start of a **wchar_t** array and the array size. Returns the corresponding **std::u16string**.
    - Assumes same encoding when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 0.
    - Converts from UTF-32 to UTF-16 when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 1.
4. Takes a **std::wstring**. Returns the corresponding **std::u16string**.
    - Assumes same encoding when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 0.
    - Converts from UTF-32 to UTF-16 when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 1.
5. Takes a pointer to the start of a **char8_t** array and the array size. Converts from UTF-8 to UTF-16. Returns the corresponding **std::u16string**.
    - Requires C++ 20 or above.
6. Takes a **std::u8string**. Converts from UTF-8 to UTF-16. Returns the corresponding **std::u16string**.
    - Requires C++ 20 or above.
7. Takes a pointer to the start of a **char32_t** array and the array size. Converts from UTF-32 to UTF-16. Returns the corresponding **std::u16string**.
8. Takes a **std::u32string**. Converts from UTF-32 to UTF-16. Returns the corresponding **std::u16string**.

### u32str()
1. Takes a pointer to the start of a **char** array and the array size. Converts from UTF-8 to UTF-32. Returns the corresponding **std::u32string**.
2. Takes a **std::string**. Converts from UTF-8 to UTF-32. Returns the corresponding **std::u32string**.
3. Takes a pointer to the start of a **wchar_t** array and the array size. Returns the corresponding **std::u32string**.
    - Converts from UTF-16 to UTF-32 when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 0.
    - Assumes same encoding when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 1.
4. Takes a **std::wstring**. Returns the corresponding **std::u32string**.
    - Converts from UTF-16 to UTF-32 when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 0.
    - Assumes same encoding when [PLUTO_UTILS_HAS_32_BIT_WCHAR](./version.md#PLUTO_UTILS_HAS_32_BIT_WCHAR) is 1.
5. Takes a pointer to the start of a **char8_t** array and the array size. Converts from UTF-8 to UTF-32. Returns the corresponding **std::u32string**.
    - Requires C++ 20 or above.
6. Takes a **std::u8string**. Converts from UTF-8 to UTF-32. Returns the corresponding **std::u32string**.
    - Requires C++ 20 or above.
7. Takes a pointer to the start of a **char16_t** array and the array size. Converts from UTF-16 to UTF-32. Returns the corresponding **std::u32string**.
8. Takes a **std::u16string**. Converts from UTF-16 to UTF-32. Returns the corresponding **std::u32string**.
