//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : result_release_contract_test.cpp
// Description : Result<T>/Result<void> precondition checks with NDEBUG defined.
//
// Component   : Kritva Core
// Module      : Tests
// Layer       : Core Foundation
//
// Requirements: CORE-ERR-004
// API         : CORE-TEST-RESULT
//
// Author      : KritvaOS Core Team
// Created     : 16-12-2026
//==============================================================================

// This file is compiled as a Release consumer sees result.hpp: NDEBUG is defined
// before any header, whatever the build type and despite the -UNDEBUG that the test
// targets receive (CMakeLists.txt). assert() is therefore a no-op here, so the checks
// below use plain branches. Each precondition violation must end the process with
// SIGABRT in this mode too (CORE-ERR-004, audit finding KCI-CORE-03).
#define NDEBUG 1

#include <cstdio>
#include <string>
#include <type_traits>
#include <utility>
#include <kritva/core/error/result.hpp>

#ifndef NDEBUG
#error "result_release_contract_test.cpp must be compiled with NDEBUG defined"
#endif

#if defined(__unix__) || defined(__APPLE__)
#define KRITVA_TEST_FORK 1
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace {

int failures = 0;

void check(bool condition, const char* what) {
    if (!condition) {
        std::printf("FAIL: %s\n", what);
        ++failures;
    }
}

#ifdef KRITVA_TEST_FORK
// True if fn() ends the child process with SIGABRT (and nothing else).
template<class F> bool aborts(F fn) {
    const pid_t pid = fork();
    if (pid < 0) return false;
    if (pid == 0) {
        fn();
        _exit(0);
    }
    int status = 0;
    if (waitpid(pid, &status, 0) != pid) return false;
    return WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT;
}
#endif

kritva::core::Error make_error() {
    kritva::core::Error error{};
    error.code = kritva::core::ErrorCode::INVALID_ARGUMENT;
    error.severity = kritva::core::ErrorSeverity::ERROR;
    error.message = "bad argument";
    return error;
}

} // namespace

int main() {
    using namespace kritva::core;
    const Error error = make_error();

    // Valid use is unchanged with NDEBUG defined.
    const auto ok = Result<std::string>::success("kritva");
    check(ok.has_value() && ok.value() == "kritva", "success value readable");
    const auto bad = Result<int>::failure(error);
    check(!bad.has_value() && bad.error().code == ErrorCode::INVALID_ARGUMENT, "failure error readable");
    check(!Result<void>::failure(error).has_value(), "void failure");

    // Accessors stay noexcept: a violation ends the process, it never throws.
    static_assert(noexcept(std::declval<const Result<int>&>().value()));
    static_assert(noexcept(std::declval<Result<int>&>().value()));
    static_assert(noexcept(std::declval<Result<int>&&>().value()));
    static_assert(noexcept(std::declval<const Result<int>&>().error()));
    static_assert(noexcept(std::declval<const Result<void>&>().error()));

#ifdef KRITVA_TEST_FORK
    // Every precondition is checked in this NDEBUG build.
    check(aborts([&] { const auto r = Result<std::string>::failure(error); (void)r.value(); }),
          "const& value() on a failure aborts");
    check(aborts([&] { auto r = Result<std::string>::failure(error); (void)r.value(); }),
          "& value() on a failure aborts");
    check(aborts([&] { auto r = Result<std::string>::failure(error); std::string s = std::move(r).value(); (void)s; }),
          "&& value() on a failure aborts");
    check(aborts([&] { const auto r = Result<std::string>::success("x"); (void)r.error(); }),
          "error() on a success aborts");
    check(aborts([&] { const auto r = Result<void>::success(); (void)r.error(); }),
          "Result<void>::error() on a success aborts");
    Error none{};  // code == ErrorCode::NONE
    check(aborts([&] { (void)Result<int>::failure(none); }), "Result<T>::failure(NONE) aborts");
    check(aborts([&] { (void)Result<void>::failure(none); }), "Result<void>::failure(NONE) aborts");

    // Valid access does not abort.
    check(!aborts([&] { (void)Result<int>::success(1).value(); }), "valid value() does not abort");
    check(!aborts([&] { (void)Result<void>::failure(error).error(); }), "valid error() does not abort");
#else
    std::printf("SKIP: no fork() on this platform; the death checks did not run\n");
    return 77;  // CTest SKIP_RETURN_CODE: reported as skipped, never as passed
#endif

    if (failures != 0) {
        std::printf("%d check(s) failed\n", failures);
        return 1;
    }
    std::printf("result release contract: all checks passed\n");
    return 0;
}
