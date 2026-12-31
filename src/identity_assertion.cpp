//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : identity_assertion.cpp
// Description : Structural validation of the identity-assertion envelope.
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

#include <kritva/core/security/identity_assertion.hpp>

#include "security_syntax.hpp"

#include <algorithm>

namespace kritva::core::security {

namespace {

Result<void> malformed(const char* message) {
    return Result<void>::failure(Error{ErrorCode::INVALID_ARGUMENT, ErrorSeverity::ERROR, {}, {}, message});
}

// While the format is 0.x a MINOR step may break it, so MAJOR and MINOR must both match.
bool is_supported(const Version& version) noexcept {
    return version.major == identity_assertion_format_version.major &&
           version.minor == identity_assertion_format_version.minor;
}

bool is_utc_time(Timestamp time) noexcept {
    return time.domain() == ClockDomain::REALTIME && time.nanoseconds() >= 0;
}

} // namespace

Result<void> IdentityAssertion::validate() const {
    if (!is_supported(format_version)) return malformed("format_version is not supported");
    if (!detail::is_identity_name(issuer, max_identity_name_length)) return malformed("issuer is missing or malformed");
    if (!detail::is_identity_name(subject, max_identity_name_length)) return malformed("subject is missing or malformed");

    if (audience.size() > max_audience_count) return malformed("audience has too many entries");
    for (auto entry = audience.begin(); entry != audience.end(); ++entry) {
        if (!detail::is_identity_name(*entry, max_identity_name_length)) return malformed("audience has a malformed entry");
        if (std::find(audience.begin(), entry, *entry) != entry) return malformed("audience has a repeated entry");
    }

    if (!is_utc_time(issued_at)) return malformed("issued_at is not a UTC time");
    if (not_before && !is_utc_time(*not_before)) return malformed("not_before is not a UTC time");
    if (!is_utc_time(expires_at)) return malformed("expires_at is not a UTC time");
    if (issued_at.nanoseconds() >= expires_at.nanoseconds()) return malformed("issued_at is not before expires_at");
    if (not_before && not_before->nanoseconds() >= expires_at.nanoseconds()) {
        return malformed("not_before is not before expires_at");
    }

    if (!detail::is_identifier(assertion_id, max_assertion_id_length)) return malformed("assertion_id is missing or malformed");
    return Result<void>::success();
}

} // namespace kritva::core::security
