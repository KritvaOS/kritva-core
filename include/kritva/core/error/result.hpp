//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : result.hpp
// Description : Explicit success/failure propagation.
//
// Component   : Kritva Core
// Module      : Error
// Layer       : Core Foundation
//
// Requirements: CORE-ERR-004
// API         : CORE-API-RESULT
//
// Author      : KritvaOS Core Team
// Created     : 26-09-2026
//==============================================================================


#pragma once
#include "error.hpp"
#include <cstdlib>
#include <optional>
#include <utility>

namespace kritva::core {

//------------------------------------------------------------------------------
// Result<T> / Result<void>
//
// Contract (CORE-ERR-004):
//   - A Result is exactly one of: success (has_value() == true) or failure
//     (has_value() == false, carrying an Error).
//   - value()  has the precondition has_value() == true.
//   - error()  has the precondition has_value() == false.
//   - Violating a precondition is a programming error. It is checked in every
//     build, whether or not NDEBUG is defined: the process ends with
//     std::abort() (SIGABRT). It is never undefined behavior and never an
//     exception. Callers must check has_value() / operator bool first.
//   - failure(Error) has the precondition error.code != ErrorCode::NONE, so a
//     failure never carries the "no error" code. Same check as above.
//   - Result is [[nodiscard]]: a call that returns a Result and ignores it is
//     diagnosed by the compiler. Discard one deliberately with a (void) cast.
//   - Copy and move: Result is copyable and movable when T is. A copy has the
//     same outcome (success/failure) and an equal payload as its source. A
//     moved-from Result keeps its outcome (has_value() is unchanged) but its
//     payload (T or Error) is in a valid-but-unspecified moved-from state; it
//     may only be destroyed or assigned to. Assignment replaces both the
//     outcome and the payload of the destination.
//
// Real-time notes:
//   - Allocation: none for Result itself; success(T)/failure(Error) allocate
//     only as T / Error::message do (Error holds a std::string).
//   - Blocking / synchronization: none. Not thread-safe; a Result object must
//     not be accessed concurrently without external synchronization.
//   - Complexity: all operations are O(1) apart from moving/copying T or Error.
//     A precondition check is one branch.
//   - Exceptions: accessors never throw. A precondition violation calls
//     std::abort(), which does not return.
//------------------------------------------------------------------------------
template<class T> class [[nodiscard]] Result {
public:
    static Result success(T value) { return Result{std::move(value), std::nullopt}; }
    /// Precondition: error.code != ErrorCode::NONE.
    static Result failure(Error error) {
        if (error.code == ErrorCode::NONE) std::abort();
        return Result{std::nullopt, std::move(error)};
    }

    [[nodiscard]] bool has_value() const noexcept { return value_.has_value(); }
    [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }

    /// Precondition: has_value().
    [[nodiscard]] const T& value() const& noexcept { if (!has_value()) std::abort(); return *value_; }
    [[nodiscard]] T& value() & noexcept { if (!has_value()) std::abort(); return *value_; }
    [[nodiscard]] T&& value() && noexcept { if (!has_value()) std::abort(); return std::move(*value_); }

    /// Precondition: !has_value().
    [[nodiscard]] const Error& error() const& noexcept { if (has_value()) std::abort(); return *error_; }

private:
    Result(std::optional<T> value, std::optional<Error> error)
        : value_(std::move(value)), error_(std::move(error)) {}
    std::optional<T> value_;
    std::optional<Error> error_;
};

template<> class [[nodiscard]] Result<void> {
public:
    static Result success() { return Result{true, std::nullopt}; }
    /// Precondition: error.code != ErrorCode::NONE.
    static Result failure(Error error) {
        if (error.code == ErrorCode::NONE) std::abort();
        return Result{false, std::move(error)};
    }

    [[nodiscard]] bool has_value() const noexcept { return success_; }
    [[nodiscard]] explicit operator bool() const noexcept { return success_; }

    /// Precondition: !has_value().
    [[nodiscard]] const Error& error() const& noexcept { if (success_) std::abort(); return *error_; }

private:
    Result(bool success, std::optional<Error> error) : success_(success), error_(std::move(error)) {}
    bool success_{false};
    std::optional<Error> error_;
};

} // namespace kritva::core
