//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : identity_assertion_test.cpp
// Description : Identity-assertion envelope contract tests.
//
// Component   : Kritva Core
// Module      : Tests
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-002
// API         : CORE-TEST-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <string>
#include <string_view>

#include <kritva/core/security/identity_assertion.hpp>

using namespace kritva::core;
using namespace kritva::core::security;

namespace {

constexpr std::int64_t second = 1'000'000'000;

Timestamp utc(std::int64_t seconds) { return Timestamp{seconds * second, ClockDomain::REALTIME}; }

IdentityAssertion well_formed() {
    IdentityAssertion a;
    a.issuer = "https://issuer.example/robots";
    a.subject = "arm-controller@cell-7";
    a.issued_at = utc(1000);
    a.expires_at = utc(1300);
    a.assertion_id = "a-0001";
    return a;
}

void accept(const std::function<void(IdentityAssertion&)>& change) {
    IdentityAssertion a = well_formed();
    change(a);
    assert(a.validate());
}

// A rejection is INVALID_ARGUMENT and its message starts with the field at fault.
void reject(std::string_view field, const std::function<void(IdentityAssertion&)>& change) {
    IdentityAssertion a = well_formed();
    change(a);
    const auto result = a.validate();
    assert(!result);
    assert(result.error().code == ErrorCode::INVALID_ARGUMENT);
    assert(std::string_view{result.error().message}.substr(0, field.size()) == field);
}

void test_minimal_and_full_assertions() {
    accept([](IdentityAssertion&) {});
    accept([](IdentityAssertion& a) {
        a.audience = {"motion", "skill"};
        a.not_before = utc(1100);
    });
    // A default assertion claims nothing and is not valid.
    assert(!IdentityAssertion{}.validate());
    assert(IdentityAssertion{}.format_version == identity_assertion_format_version);
}

void test_format_version() {
    accept([](IdentityAssertion& a) { a.format_version.patch = 9; });
    reject("format_version", [](IdentityAssertion& a) { a.format_version = Version{0, 0, 0}; });
    reject("format_version", [](IdentityAssertion& a) { a.format_version = Version{0, 2, 0}; });
    reject("format_version", [](IdentityAssertion& a) { a.format_version = Version{1, 1, 0}; });
}

void test_names() {
    using Field = std::string IdentityAssertion::*;
    const struct { std::string_view name; Field field; } names[] = {
        {"issuer", &IdentityAssertion::issuer}, {"subject", &IdentityAssertion::subject}};
    for (const auto& n : names) {
        accept([&](IdentityAssertion& a) { a.*n.field = "!~"; });                                       // first and last allowed character
        accept([&](IdentityAssertion& a) { a.*n.field = std::string(max_identity_name_length, 'x'); });
        reject(n.name, [&](IdentityAssertion& a) { a.*n.field = ""; });
        reject(n.name, [&](IdentityAssertion& a) { a.*n.field = std::string(max_identity_name_length + 1, 'x'); });
        for (const char* bad : {"a b", "a\nb", "a\tb", "a\x7F", "caf\xC3\xA9"}) {
            reject(n.name, [&](IdentityAssertion& a) { a.*n.field = bad; });
        }
        reject(n.name, [&](IdentityAssertion& a) { a.*n.field = std::string("a\0b", 3); });
    }
}

void test_audience() {
    const auto entries = [](std::size_t count) {
        std::vector<std::string> list;
        for (std::size_t i = 0; i < count; ++i) list.push_back("consumer-" + std::to_string(i));
        return list;
    };
    accept([&](IdentityAssertion& a) { a.audience = entries(max_audience_count); });
    accept([](IdentityAssertion& a) { a.audience = {"motion", "Motion"}; });                             // case-sensitive: two names
    reject("audience", [&](IdentityAssertion& a) { a.audience = entries(max_audience_count + 1); });
    reject("audience", [](IdentityAssertion& a) { a.audience = {"motion", ""}; });
    reject("audience", [](IdentityAssertion& a) { a.audience = {"motion", "skill", "motion"}; });
}

void test_times() {
    accept([](IdentityAssertion& a) { a.issued_at = utc(0); });                                          // the epoch itself
    accept([](IdentityAssertion& a) { a.expires_at = Timestamp{1000 * second + 1, ClockDomain::REALTIME}; });   // one nanosecond
    accept([](IdentityAssertion& a) { a.expires_at = Timestamp{std::numeric_limits<std::int64_t>::max(), ClockDomain::REALTIME}; });
    accept([](IdentityAssertion& a) { a.not_before = utc(900); });                                       // may be earlier than issued_at
    reject("issued_at", [](IdentityAssertion& a) { a.issued_at = Timestamp{1000 * second, ClockDomain::MONOTONIC}; });
    reject("issued_at", [](IdentityAssertion& a) { a.issued_at = Timestamp{-1, ClockDomain::REALTIME}; });
    reject("issued_at", [](IdentityAssertion& a) { a.issued_at = a.expires_at; });
    reject("not_before", [](IdentityAssertion& a) { a.not_before = Timestamp{1100 * second, ClockDomain::MONOTONIC}; });
    reject("not_before", [](IdentityAssertion& a) { a.not_before = Timestamp{-1, ClockDomain::REALTIME}; });
    reject("not_before", [](IdentityAssertion& a) { a.not_before = a.expires_at; });
    reject("expires_at", [](IdentityAssertion& a) { a.expires_at = Timestamp{1300 * second, ClockDomain::MONOTONIC}; });
}

void test_assertion_id() {
    accept([](IdentityAssertion& a) { a.assertion_id = "7f0c6d1e-2b1a-4c55-9a0e-1f2e3d4c5b6a"; });
    accept([](IdentityAssertion& a) { a.assertion_id = std::string(max_assertion_id_length, 'x'); });
    reject("assertion_id", [](IdentityAssertion& a) { a.assertion_id = ""; });
    reject("assertion_id", [](IdentityAssertion& a) { a.assertion_id = "a/b"; });
    reject("assertion_id", [](IdentityAssertion& a) { a.assertion_id = std::string(max_assertion_id_length + 1, 'x'); });
}

void test_errors_do_not_repeat_values() {
    IdentityAssertion a = well_formed();
    a.subject = "secret looking subject";
    assert(a.validate().error().message.find("secret") == std::string::npos);
}

} // namespace

int main() {
    test_minimal_and_full_assertions();
    test_format_version();
    test_names();
    test_audience();
    test_times();
    test_assertion_id();
    test_errors_do_not_repeat_values();
    return 0;
}
