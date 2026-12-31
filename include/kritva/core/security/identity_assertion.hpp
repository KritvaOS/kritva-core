//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : identity_assertion.hpp
// Description : Identity-assertion envelope: the claims a caller presents about who it is.
//
// Component   : Kritva Core
// Module      : Security Contract
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-002
// API         : CORE-API-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

// Stability: experimental

#pragma once

#include "../error/result.hpp"
#include "../types/timestamp.hpp"
#include "../types/version.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace kritva::core::security {

/// Version of the envelope format this Core release defines. It is the version of the
/// format, not of Core.
inline constexpr Version identity_assertion_format_version{0, 1, 0};

inline constexpr std::size_t max_identity_name_length = 255;   ///< issuer, subject and each audience
inline constexpr std::size_t max_assertion_id_length = 128;    ///< assertion_id
inline constexpr std::size_t max_audience_count = 16;          ///< entries in audience

//------------------------------------------------------------------------------
// IdentityAssertion (CORE-SECIF-002)
//
// The claims a caller presents about who it is. They are only claims: anyone can
// fill in this struct. An assertion is not evidence, not a credential and not an
// authenticated identity, and a well-formed one is not a trusted one. Only an
// identity verifier turns an assertion, together with the proof that the binding
// supplies separately, into a verified identity.
//
// The proof never goes in here. There is no field for a signature, token or
// secret, so an assertion can be logged for audit like any other untrusted input.
//
// Fields:
//   format_version  version of this format. Supported while the format is 0.x: the
//                   same MAJOR and MINOR as identity_assertion_format_version, with
//                   any PATCH.
//   issuer          who vouches for the subject.
//   subject         who the caller claims to be. It is unique only within its
//                   issuer, so the pair is the identity; neither is one alone.
//   audience        optional: the parties the assertion is meant for. Empty means
//                   the claim is absent.
//   issued_at       when the assertion was made. For audit: no acceptance rule in
//                   this contract depends on it.
//   not_before      optional: not valid before this time.
//   expires_at      not valid at or after this time.
//   assertion_id    names this assertion, for audit and replay detection.
//
// Core never interprets issuer, subject or audience. It compares them only as
// whole strings, case-sensitive and without normalization.
//
// Every time is UTC: a ClockDomain::REALTIME Timestamp that counts nanoseconds
// since 1970-01-01T00:00:00Z.
//
// validate() checks the structure only and is the single place that does. It
// succeeds when all of these hold, and otherwise fails with INVALID_ARGUMENT and a
// message that names the field and never repeats its value:
//   - format_version is supported;
//   - issuer, subject and each audience entry are 1 to max_identity_name_length
//     visible ASCII characters (0x21 to 0x7E, so no space or control character);
//   - audience has at most max_audience_count entries and none twice;
//   - assertion_id is 1 to max_assertion_id_length characters from
//     A-Z a-z 0-9 . _ : -;
//   - every time is in the REALTIME domain and not before 1970;
//   - issued_at and, when present, not_before are earlier than expires_at.
// It does not read a clock, so an expired assertion can be structurally valid.
//
// A plain value that owns its strings. Copying and a failing validate() may
// allocate; nothing blocks. Not synchronized: concurrent reads are safe,
// concurrent changes are not.
//------------------------------------------------------------------------------
struct IdentityAssertion {
    Version format_version{identity_assertion_format_version};
    std::string issuer;
    std::string subject;
    std::vector<std::string> audience;
    Timestamp issued_at{};
    std::optional<Timestamp> not_before;
    Timestamp expires_at{};
    std::string assertion_id;

    [[nodiscard]] Result<void> validate() const;
};

} // namespace kritva::core::security
