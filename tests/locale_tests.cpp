/*
* Copyright (c) 2024 Stephen O Driscoll
*
* Distributed under the MIT License (See accompanying file LICENSE)
* Official repository: https://github.com/Stephen-ODriscoll/PlutoUtils
*/

#include <gtest/gtest.h>

#include <pluto/locale.hpp>

class locale_tests : public testing::Test
{};

TEST_F(locale_tests, test_c_locale)
{
    const auto& cLocale{ pluto::c_locale() };
    ASSERT_EQ(cLocale.name(), "C");
}

TEST_F(locale_tests, test_system_locale)
{
    const auto& systemLocale{ pluto::system_locale() };
    ASSERT_NO_THROW(systemLocale.name());
}

TEST_F(locale_tests, test_default_locale)
{
    const auto& defaultLocale{ pluto::default_locale() };
    ASSERT_EQ(defaultLocale.name(), PLUTO_LOCALE_DEFAULT_LOCALE);
}

TEST_F(locale_tests, test_use_facet)
{
    const auto& defaultLocale{ pluto::default_locale() };
    ASSERT_EQ(pluto::use_facet<char>(defaultLocale).toupper('a'), 'A');
}
