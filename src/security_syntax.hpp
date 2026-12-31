//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : security_syntax.hpp
// Description : Character-set checks shared by the security contract types (internal, not installed).
//
// Component   : Kritva Core
// Module      : Security Contract
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-002, CORE-SECIF-006
// API         : Internal
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#pragma once

#include <algorithm>
#include <cstddef>
#include <string_view>

namespace kritva::core::security::detail {

// Written out as ranges: std::isalnum depends on the process locale.
[[nodiscard]] constexpr bool is_identifier_char(char c) noexcept {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
           c == '.' || c == '_' || c == ':' || c == '-';
}

[[nodiscard]] constexpr bool is_visible_ascii(char c) noexcept { return c >= '!' && c <= '~'; }

/// 1 to max_length characters from A-Z a-z 0-9 . _ : -
[[nodiscard]] constexpr bool is_identifier(std::string_view text, std::size_t max_length) noexcept {
    return !text.empty() && text.size() <= max_length && std::all_of(text.begin(), text.end(), is_identifier_char);
}

/// 1 to max_length visible ASCII characters
[[nodiscard]] constexpr bool is_identity_name(std::string_view text, std::size_t max_length) noexcept {
    return !text.empty() && text.size() <= max_length && std::all_of(text.begin(), text.end(), is_visible_ascii);
}

} // namespace kritva::core::security::detail
