//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : identity_verifier.cpp
// Description : Creation of a principal on behalf of an identity verifier.
//
// Component   : Kritva Core
// Module      : Security Contract
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-001, CORE-SECIF-003
// API         : CORE-API-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#include <kritva/core/security/identity_verifier.hpp>

namespace kritva::core::security {

namespace {

bool is_kind(PrincipalKind kind) noexcept {
    switch (kind) {
        case PrincipalKind::SERVICE:
        case PrincipalKind::OPERATOR:
        case PrincipalKind::DEVICE:
            return true;
    }
    return false;
}

} // namespace

Result<Principal> IIdentityVerifier::establish(const IdentityAssertion& assertion, PrincipalKind kind) {
    if (const auto structure = assertion.validate(); !structure) return Result<Principal>::failure(structure.error());
    if (!is_kind(kind)) {
        return Result<Principal>::failure(
            Error{ErrorCode::INVALID_ARGUMENT, ErrorSeverity::ERROR, {}, {}, "the principal kind is not one of the defined kinds"});
    }
    return Result<Principal>::success(Principal{assertion.issuer, assertion.subject, kind});
}

} // namespace kritva::core::security
