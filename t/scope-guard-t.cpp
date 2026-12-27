/// @file t/scope-guard-t.cpp
/// @brief Tests of smallcxx/scope_guard.hpp
/// SPDX-License-Identifier: BSD-3-Clause

#include "smallcxx/scope_guard.hpp"
#include "smallcxx/test.hpp"

TEST_FILE

using smallcxx::makeScopeGuard;

void
test_scope_exit()
{
    int order = 0;
    {
        auto first = makeScopeGuard([&]() { order = order * 10 + 1; });
        auto second = makeScopeGuard([&]() { order = order * 10 + 2; });
        cmp_ok(order, ==, 0);
    }
    cmp_ok(order, ==, 21);
}

void
test_unwind()
{
    int calls = 0;
    try {
        auto guard = makeScopeGuard([&]() { ++calls; });
        throw std::runtime_error("unwind");
    } catch(const std::runtime_error&) {
        cmp_ok(calls, ==, 1);
    }
}

void
test_move()
{
    int calls = 0;
    {
        auto guard = makeScopeGuard([&]() { ++calls; });
        static_assert(!std::is_copy_constructible<decltype(guard)>::value,
                      "Copying a guard would duplicate the cleanup");
        {
            auto moved = std::move(guard);
            cmp_ok(calls, ==, 0);
        }
        cmp_ok(calls, ==, 1);
    }
    cmp_ok(calls, ==, 1);
}

void
test_dismiss()
{
    int calls = 0;
    {
        auto guard = makeScopeGuard([&]() { ++calls; });
        guard.dismiss();
        auto moved = std::move(guard);
    }
    cmp_ok(calls, ==, 0);
}

int
main()
{
    TEST_CASE(test_scope_exit);
    TEST_CASE(test_unwind);
    TEST_CASE(test_move);
    TEST_CASE(test_dismiss);
    TEST_RETURN;
}
