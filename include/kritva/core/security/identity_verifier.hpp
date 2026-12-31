//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : identity_verifier.hpp
// Description : Identity verifier: the platform service that checks an identity assertion.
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

// Stability: experimental

#pragma once

#include "../error/result.hpp"
#include "../types/duration.hpp"
#include "identity_assertion.hpp"
#include "principal.hpp"
#include "verification.hpp"

#include <cstddef>
#include <optional>
#include <span>
#include <string>

namespace kritva::core::security {

/// Where a verifier gets revocation data and how old that data can be.
struct RevocationDeclaration {
    std::string source;          ///< names the source, for people and audit
    Duration freshness_bound;    ///< the longest a published revocation can go unseen
};

/// What a verifier states about itself, for a consumer that needs a tighter bound.
struct VerifierDeclaration {
    Duration allowed_clock_skew{};                       ///< the skew it applies to expires_at and not_before
    std::optional<RevocationDeclaration> revocation{};   ///< absent: it checks no revocation and never reports REVOKED
    bool detects_replay{false};                          ///< whether it refuses an assertion it has already accepted; see verify()
};

//------------------------------------------------------------------------------
// IIdentityVerifier (CORE-SECIF-003)
//
// The contract of the platform service that decides whether an identity assertion
// holds. Core defines it and provides no implementation: the mechanism (signatures,
// tokens, a channel binding) belongs to the platform or the integrator.
//
// verify(assertion, proof, context)
//   `proof` is whatever the binding received that is meant to prove the claims. It is
//   passed beside the assertion, never inside it. Core never reads, copies or stores
//   it, and it may be empty when the mechanism needs no bytes. The verifier must not
//   keep the view after the call, or put the proof in a reason or an error message.
//
//   Exactly one of three things comes back:
//     verified            a VerificationResult that holds a Principal.
//     rejected            a VerificationResult that holds a VerificationRejection.
//     could not decide    an Error, for example RESOURCE_UNAVAILABLE or TIMEOUT. The
//                         caller must treat it as "not verified".
//   So a caller has an identity only when the Result has a value AND
//   value().is_verified(). Anything else is not verified.
//
//   An implementation:
//     - applies evaluate_claims() with its declared skew, and returns its rejection
//       or its error unchanged;
//     - reports UNAUTHENTICATED when the proof does not establish the claims;
//     - never verifies because something it needed was unavailable;
//     - returns the evaluated_at that evaluate_claims() gave it.
//   When several rejections apply, which one is reported is up to the implementation,
//   except that a malformed assertion is always MALFORMED. Replay detection, if any,
//   is the implementation's and is reported as INVALID. It states in its declaration
//   whether it does this. detects_replay == true promises that once this verifier has
//   verified an assertion (issuer and assertion_id together), it does not verify it
//   again for as long as the assertion could still be accepted, also after a restart.
//   A verifier that cannot keep that promise leaves it false. The promise covers this
//   verifier only, not another one that accepts the same assertions.
//
// declaration()
//   What the implementation applies. It does not change while the verifier is in use.
//   What it leaves out counts as not done: a declaration that says nothing about
//   replay says that a used assertion can be used again until it expires.
//   Core never reads it. REVOKED promises only that the declared source reported the
//   revocation at the time of the call, within the freshness it declares.
//
// establish(assertion, kind)
//   The only way to create a Principal, for implementations only. Call it after the
//   proof and the claims have been accepted. It takes issuer and subject from the
//   assertion, so the principal is always the identity that was claimed and proven. It
//   fails with INVALID_ARGUMENT when the assertion is malformed or the kind is not an
//   enumerator.
//
// OWNERSHIP, THREADS
//   - The integrator owns the verifier and passes a non-owning reference to the
//     components that need it. The verifier outlives every such reference. It is not
//     reached through IPlatformAdapter or PlatformContext.
//   - verify() runs on the caller's thread. Core adds no thread, timer, cache, retry
//     or background work. Thread safety, whether verify() may block, and for how long,
//     are implementation-defined and must be documented.
//   - No operation throws by contract; failures use Result. Core makes no real-time
//     claim.
//------------------------------------------------------------------------------
class IIdentityVerifier {
public:
    virtual ~IIdentityVerifier() = default;

    [[nodiscard]] virtual Result<VerificationResult> verify(const IdentityAssertion& assertion,
                                                            std::span<const std::byte> proof,
                                                            const VerificationContext& context) = 0;

    [[nodiscard]] virtual VerifierDeclaration declaration() const = 0;

protected:
    [[nodiscard]] static Result<Principal> establish(const IdentityAssertion& assertion, PrincipalKind kind);
};

} // namespace kritva::core::security
