/*
* Copyright (c) 2024 Stephen O Driscoll
*
* Distributed under the MIT License (See accompanying file LICENSE)
* Official repository: https://github.com/Stephen-ODriscoll/PlutoUtils
*/

#ifndef PLUTO_UTILS_SCOPE_HPP
#define PLUTO_UTILS_SCOPE_HPP

#include <stack>
#include <vector>
#include <utility>
#include <exception>
#include <functional>

#include "version.hpp"

namespace pluto
{
    class on_scope_exit
    {
        typedef std::stack<std::function<void()>, std::vector<std::function<void()>>> stack_type;

        stack_type m_tasks{};

    public:
        inline on_scope_exit() = default;

        inline explicit on_scope_exit(std::function<void()> task)
        {
            add(std::move(task));
        }

        ~on_scope_exit()
        {
            for (; !m_tasks.empty(); m_tasks.pop())
            {
                const auto& task{ m_tasks.top() };

                if (task)
                {
                    try
                    {
                        task();
                    }
                    catch (...) {}
                }
            }
        }

        on_scope_exit(const on_scope_exit&) = delete;

        on_scope_exit(on_scope_exit&&) = delete;

        on_scope_exit& operator=(const on_scope_exit&) = delete;

        on_scope_exit& operator=(on_scope_exit&&) = delete;

        inline void add(std::function<void()> task)
        {
            m_tasks.push(std::move(task));
        }
    };

    class on_scope_success
    {
        typedef std::stack<std::function<void()>, std::vector<std::function<void()>>> stack_type;

        stack_type  m_tasks{};
#if PLUTO_UTILS_HAS_CXX_17
        const int   m_uncaughtExceptions{ std::uncaught_exceptions() };
#endif

    public:
        inline on_scope_success() = default;

        inline explicit on_scope_success(std::function<void()> task)
        {
            add(std::move(task));
        }

        ~on_scope_success()
        {
#if PLUTO_UTILS_HAS_CXX_17
            if (std::uncaught_exceptions() <= m_uncaughtExceptions)
#else
            if (!std::uncaught_exception())
#endif
            {
                for (; !m_tasks.empty(); m_tasks.pop())
                {
                    const auto& task{ m_tasks.top() };

                    if (task)
                    {
                        try
                        {
                            task();
                        }
                        catch (...) {}
                    }
                }
            }
        }

        on_scope_success(const on_scope_success&) = delete;

        on_scope_success(on_scope_success&&) = delete;

        on_scope_success& operator=(const on_scope_success&) = delete;

        on_scope_success& operator=(on_scope_success&&) = delete;

        inline void add(std::function<void()> task)
        {
            m_tasks.push(std::move(task));
        }
    };

    class on_scope_fail
    {
        typedef std::stack<std::function<void()>, std::vector<std::function<void()>>> stack_type;

        stack_type  m_tasks{};
#if PLUTO_UTILS_HAS_CXX_17
        const int   m_uncaughtExceptions{ std::uncaught_exceptions() };
#endif

    public:
        inline on_scope_fail() = default;

        inline explicit on_scope_fail(std::function<void()> task)
        {
            add(std::move(task));
        }

        ~on_scope_fail()
        {
#if PLUTO_UTILS_HAS_CXX_17
            if (m_uncaughtExceptions < std::uncaught_exceptions())
#else
            if (std::uncaught_exception())
#endif
            {
                for (; !m_tasks.empty(); m_tasks.pop())
                {
                    const auto& task{ m_tasks.top() };

                    if (task)
                    {
                        try
                        {
                            task();
                        }
                        catch (...) {}
                    }
                }
            }
        }

        on_scope_fail(const on_scope_fail&) = delete;

        on_scope_fail(on_scope_fail&&) = delete;

        on_scope_fail& operator=(const on_scope_fail&) = delete;

        on_scope_fail& operator=(on_scope_fail&&) = delete;

        inline void add(std::function<void()> task)
        {
            m_tasks.push(std::move(task));
        }
    };
}

#endif
