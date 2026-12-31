//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : assertion_decoder.hpp
// Description : Test-only decoder from the JSON form of an identity assertion to the C++ type.
//
// Component   : Kritva Core
// Module      : Security Reference
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-007
// API         : CORE-TEST-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#pragma once

#include <charconv>
#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

#include <kritva/core/security/identity_assertion.hpp>

#include "json_reader.hpp"

namespace kritva::core::security::test {

template<class T> [[nodiscard]] bool read_digits(std::string_view text, T& out) {
    if (text.empty()) return false;
    for (const char c : text) if (c < '0' || c > '9') return false;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), out);
    return error == std::errc{} && end == text.data() + text.size();
}

/// The time form of the specification, section 2: YYYY-MM-DDThh:mm:ss[.f{1,9}]Z, 1970 to 2261, a real date.
[[nodiscard]] inline std::optional<Timestamp> decode_time(std::string_view t) {
    if (t.size() < 20 || t.size() > 30 || t.back() != 'Z') return std::nullopt;
    if (t[4] != '-' || t[7] != '-' || t[10] != 'T' || t[13] != ':' || t[16] != ':') return std::nullopt;
    int year = 0;
    unsigned month = 0, day = 0;
    std::int64_t hour = 0, minute = 0, second_of_minute = 0;
    if (!read_digits(t.substr(0, 4), year) || !read_digits(t.substr(5, 2), month) || !read_digits(t.substr(8, 2), day) ||
        !read_digits(t.substr(11, 2), hour) || !read_digits(t.substr(14, 2), minute) || !read_digits(t.substr(17, 2), second_of_minute)) return std::nullopt;
    if (year < 1970 || year > 2261 || hour > 23 || minute > 59 || second_of_minute > 59) return std::nullopt;
    const std::chrono::year_month_day date{std::chrono::year{year}, std::chrono::month{month}, std::chrono::day{day}};
    if (!date.ok()) return std::nullopt;

    std::int64_t fraction = 0;
    if (t.size() > 20) {
        const std::string_view digits = t.substr(20, t.size() - 21);
        if (t[19] != '.' || !read_digits(digits, fraction)) return std::nullopt;
        for (std::size_t i = digits.size(); i < 9; ++i) fraction *= 10;
    }
    const std::int64_t days = std::chrono::sys_days{date}.time_since_epoch().count();
    const std::int64_t seconds = ((days * 24 + hour) * 60 + minute) * 60 + second_of_minute;
    return Timestamp{seconds * 1'000'000'000 + fraction, ClockDomain::REALTIME};
}

[[nodiscard]] inline std::optional<Version> decode_version(std::string_view text) {
    Version version;
    std::uint32_t* parts[] = {&version.major, &version.minor, &version.patch};
    for (int i = 0; i < 3; ++i) {
        const std::size_t dot = i < 2 ? text.find('.') : text.size();
        if (dot == std::string_view::npos) return std::nullopt;
        const std::string_view part = text.substr(0, dot);
        if (part.size() > 9 || (part.size() > 1 && part.front() == '0') || !read_digits(part, *parts[i])) return std::nullopt;
        text.remove_prefix(i < 2 ? dot + 1 : dot);
    }
    return version;
}

/// What a binding does with a received document: the rules of the specification that are about the JSON
/// form (members, types, encodings). IdentityAssertion::validate() checks the rest. nullopt: malformed.
[[nodiscard]] inline std::optional<IdentityAssertion> decode_assertion(const Json& document) {
    if (document.type != Json::Type::OBJECT) return std::nullopt;
    IdentityAssertion a;
    bool version = false, issuer = false, subject = false, issued = false, not_before = false, expires = false, id = false, audience = false;
    const auto once = [](bool& seen) { const bool first = !seen; seen = true; return first; };
    for (const auto& [name, value] : document.members) {
        if (name == "audience") {
            if (!once(audience) || value.type != Json::Type::ARRAY || value.items.empty()) return std::nullopt;
            for (const auto& item : value.items) {
                if (item.type != Json::Type::STRING) return std::nullopt;
                a.audience.push_back(item.text);
            }
            continue;
        }
        if (value.type != Json::Type::STRING) return std::nullopt;
        if (name == "issuer" && once(issuer)) { a.issuer = value.text; continue; }
        if (name == "subject" && once(subject)) { a.subject = value.text; continue; }
        if (name == "assertion_id" && once(id)) { a.assertion_id = value.text; continue; }
        if (name == "format_version" && once(version)) {
            const auto decoded = decode_version(value.text);
            if (!decoded) return std::nullopt;
            a.format_version = *decoded;
            continue;
        }
        const auto time = decode_time(value.text);
        if (!time) return std::nullopt;
        if (name == "issued_at" && once(issued)) { a.issued_at = *time; continue; }
        if (name == "not_before" && once(not_before)) { a.not_before = *time; continue; }
        if (name == "expires_at" && once(expires)) { a.expires_at = *time; continue; }
        return std::nullopt;                                  // unknown or repeated
    }
    if (!version || !issuer || !subject || !issued || !expires || !id) return std::nullopt;
    return a;
}

} // namespace kritva::core::security::test
