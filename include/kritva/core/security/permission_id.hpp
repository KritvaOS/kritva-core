//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : permission_id.hpp
// Description : Permission identifier: a validated name that grants nothing.
//
// Component   : Kritva Core
// Module      : Security Contract
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-006
// API         : CORE-API-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

// Stability: experimental

#pragma once

#include "../error/result.hpp"

#include <compare>
#include <cstddef>
#include <string>
#include <string_view>

namespace kritva::core::security {

//------------------------------------------------------------------------------
// PermissionId (CORE-SECIF-006)
//
// The name of a permission, for example "motion.command.submit". Core checks the
// syntax only: 1 to 128 characters from A-Z a-z 0-9 . _ : -, the identifier
// character set the Kritva capability contracts share. Names are case-sensitive
// and are compared as plain text; Core gives the separators no meaning.
//
// A PermissionId is a name, not a grant. Having one, or one being well-formed,
// authorizes nothing. What a permission means, which permissions exist and who
// holds them belong to the consumer that defines them; Core keeps no catalogue
// and makes no authorization decision (SD-R09-05).
//
// parse() is the only way to create one. It fails with INVALID_ARGUMENT, and the
// error does not repeat the rejected text. A PermissionId always holds a valid
// name: the type has no default constructor, and moving from one copies it.
//
// Allocation: parse() and copying may allocate (std::string). No blocking, no
// synchronization; const access from several threads is safe. parse() is linear
// in the length of the text, up to max_length + 1 characters.
//------------------------------------------------------------------------------
class PermissionId {
public:
    static constexpr std::size_t max_length = 128;

    [[nodiscard]] static Result<PermissionId> parse(std::string_view text);

    PermissionId(const PermissionId&) = default;
    PermissionId& operator=(const PermissionId&) = default;
    ~PermissionId() = default;

    [[nodiscard]] const std::string& value() const noexcept { return value_; }

    friend bool operator==(const PermissionId&, const PermissionId&) noexcept = default;
    friend std::strong_ordering operator<=>(const PermissionId&, const PermissionId&) noexcept = default;

private:
    explicit PermissionId(std::string_view text) : value_(text) {}
    std::string value_;
};

} // namespace kritva::core::security
