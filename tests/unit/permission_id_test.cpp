//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : permission_id_test.cpp
// Description : Permission identifier contract tests.
//
// Component   : Kritva Core
// Module      : Tests
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-006
// API         : CORE-TEST-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#include <cassert>
#include <cstddef>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

#include <kritva/core/security/permission_id.hpp>

using namespace kritva::core;
using kritva::core::security::PermissionId;

// parse() is the only way in: no default, string or literal construction.
static_assert(!std::is_default_constructible_v<PermissionId>);
static_assert(!std::is_constructible_v<PermissionId, std::string>);
static_assert(!std::is_constructible_v<PermissionId, std::string_view>);
static_assert(!std::is_constructible_v<PermissionId, const char*>);
// A permission name is not a decision: it converts to nothing a condition could test.
static_assert(!std::is_constructible_v<bool, PermissionId>);

namespace {

void test_accepts_the_shared_identifier_set() {
    for (const std::string_view text : {"motion.command.submit", "a", "A-Z_0:9.x", "::", "MOTION"}) {
        const auto id = PermissionId::parse(text);
        assert(id);
        assert(id.value().value() == text);
    }
    assert(PermissionId::parse(std::string(PermissionId::max_length, 'p')));
}

void test_rejects_everything_else() {
    const std::string too_long(PermissionId::max_length + 1, 'p');
    const std::string embedded_nul("a\0b", 3);
    for (const std::string_view text : {std::string_view{}, std::string_view{" "}, std::string_view{"motion command"},
                                        std::string_view{"motion/command"}, std::string_view{"motion.*"}, std::string_view{"a\n"},
                                        std::string_view{"p\xC3\xA9"}, std::string_view{embedded_nul}, std::string_view{too_long}}) {
        const auto id = PermissionId::parse(text);
        assert(!id);
        assert(id.error().code == ErrorCode::INVALID_ARGUMENT);
    }
    // Every single-character name: exactly the 66 characters of the shared set are accepted.
    std::size_t accepted = 0;
    for (int c = 0; c < 256; ++c) {
        const char text[] = {static_cast<char>(c)};
        if (PermissionId::parse(std::string_view{text, 1})) ++accepted;
    }
    assert(accepted == 26 + 26 + 10 + 4);
}

void test_the_error_does_not_repeat_the_input() {
    const auto id = PermissionId::parse("do not log me");
    assert(!id);
    assert(id.error().message.find("log me") == std::string::npos);
}

void test_compares_as_case_sensitive_text() {
    const auto a = PermissionId::parse("motion.command.submit").value();
    const auto b = PermissionId::parse("motion.command.submit").value();
    const auto c = PermissionId::parse("motion.command.Submit").value();
    assert(a == b);
    assert(a != c);
    assert(c < a);   // plain text order: 'S' before 's'
}

void test_always_holds_a_valid_name() {
    auto source = PermissionId::parse("motion.target.stop").value();
    const auto taken = std::move(source);
    assert(taken.value() == "motion.target.stop");
    assert(source.value() == "motion.target.stop");   // moving copies
}

} // namespace

int main() {
    test_accepts_the_shared_identifier_set();
    test_rejects_everything_else();
    test_the_error_does_not_repeat_the_input();
    test_compares_as_case_sensitive_text();
    test_always_holds_a_valid_name();
    return 0;
}
