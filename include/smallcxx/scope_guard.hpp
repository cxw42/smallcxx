/// @file smallcxx/scope_guard.hpp
/// @brief Run a cleanup action on scope exit.
/// SPDX-License-Identifier: BSD-3-Clause

#ifndef SMALLCXX_SCOPE_GUARD_HPP_
#define SMALLCXX_SCOPE_GUARD_HPP_

#include <type_traits>
#include <utility>

namespace smallcxx
{

/// Own a cleanup action until destruction, dismissal or transfer to another
/// guard. Use makeScopeGuard() to deduce the action type.
/// @pre Calling the action must not throw, even during stack unwinding.
template<class F>
class ScopeGuard
{
    static_assert(std::is_nothrow_move_constructible<F>::value,
                  "A scope guard action must be movable without throwing");

    F action_;
    bool active_;

public:
    explicit ScopeGuard(F action) noexcept
        : action_(std::move(action)), active_(true)
    {}

    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;

    ScopeGuard(ScopeGuard&& other) noexcept
        : action_(std::move(other.action_)), active_(other.active_)
    {
        other.dismiss();
    }

    ~ScopeGuard() noexcept
    {
        if(active_) {
            action_();
        }
    }

    /// Cancel the cleanup action.
    void dismiss() noexcept
    {
        active_ = false;
    }
};

/// Store @p action by value. Keep the returned guard in a local variable
/// so the action runs at the end of the scope.
template<class F>
ScopeGuard<typename std::decay<F>::type>
makeScopeGuard(F&& action)
{
    return ScopeGuard<typename std::decay<F>::type>(std::forward<F>(action));
}

} // namespace smallcxx

#endif // SMALLCXX_SCOPE_GUARD_HPP_
