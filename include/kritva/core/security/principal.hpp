//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : principal.hpp
// Description : Principal: an identity that an identity verifier established.
//
// Component   : Kritva Core
// Module      : Security Contract
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-001
// API         : CORE-API-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

// Stability: experimental

#pragma once

#include <cstdint>
#include <string>

namespace kritva::core::security {

class IIdentityVerifier;

//------------------------------------------------------------------------------
// PrincipalKind (CORE-SECIF-001)
//
// What sort of entity a principal is. The verifier decides it; the caller does not
// claim it. There is no "unknown" kind: a verifier that cannot tell the kind has not
// established the identity.
//   SERVICE   a software service or component acting on its own behalf.
//   OPERATOR  a person operating the system.
//   DEVICE    a machine or hardware unit.
//------------------------------------------------------------------------------
enum class PrincipalKind : std::uint8_t {
    SERVICE = 1,
    OPERATOR = 2,
    DEVICE = 3,
};

//------------------------------------------------------------------------------
// Principal (CORE-SECIF-001)
//
// The identity a verifier established by a successful verification: an issuer, a
// subject that is unique within that issuer, and a kind. Issuer and subject are
// opaque and mean something only together, so compare whole principals.
//
// Only an IIdentityVerifier implementation can create one
// (IIdentityVerifier::establish). There is no public constructor, so a Principal
// cannot be made from a ComponentId, a capability, an unverified assertion or any
// other caller-supplied field. It is always complete: there is no empty Principal,
// and moving from one copies it.
//
// This is a guard against mistakes, not against hostile code in the same process.
// How far a Principal can be trusted is how far the verifier that made it can be.
//
// A verified identity is not an authorized one. What a principal may do is decided
// by each consumer; Core decides nothing (SD-R09-05). A Principal records a past
// verification: it does not expire, and it does not notice a later expiry or
// revocation of the assertion it came from.
//
// A value that owns its strings. Copying may allocate; nothing blocks. Concurrent
// reads are safe; concurrent changes need external synchronization.
//------------------------------------------------------------------------------
class Principal {
public:
    Principal(const Principal&) = default;
    Principal& operator=(const Principal&) = default;
    ~Principal() = default;

    [[nodiscard]] const std::string& issuer() const noexcept { return issuer_; }
    [[nodiscard]] const std::string& subject() const noexcept { return subject_; }
    [[nodiscard]] PrincipalKind kind() const noexcept { return kind_; }

    friend bool operator==(const Principal&, const Principal&) noexcept = default;

private:
    friend class IIdentityVerifier;
    Principal(const std::string& issuer, const std::string& subject, PrincipalKind kind)
        : issuer_(issuer), subject_(subject), kind_(kind) {}

    std::string issuer_;
    std::string subject_;
    PrincipalKind kind_;
};

} // namespace kritva::core::security
