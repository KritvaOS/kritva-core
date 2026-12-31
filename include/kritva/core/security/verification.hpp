//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : verification.hpp
// Description : Verification outcomes, result and context, and the evaluation of time and audience claims.
//
// Component   : Kritva Core
// Module      : Security Contract
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-004, CORE-SECIF-005
// API         : CORE-API-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

// Stability: experimental

#pragma once

#include "../error/result.hpp"
#include "../time/clock.hpp"
#include "../types/duration.hpp"
#include "../types/timestamp.hpp"
#include "identity_assertion.hpp"
#include "principal.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <variant>

namespace kritva::core::security {

//------------------------------------------------------------------------------
// VerificationOutcome (CORE-SECIF-004)
//
// Why a verifier rejected an assertion. Every value is a rejection: there is no
// "verified" value, and 0 is not a value, so a zero-initialized outcome is never
// mistaken for one.
//   MALFORMED          the assertion fails structural validation.
//   UNAUTHENTICATED    the proof does not establish the claims.
//   EXPIRED            now is at or after expires_at.
//   NOT_YET_VALID      now is before not_before.
//   AUDIENCE_MISMATCH  the expected audience is not among the assertion's audiences.
//   INVALID            well-formed, but not acceptable to this verifier for another
//                      reason, which the rejection states.
//   REVOKED            the verifier's revocation source reports the assertion or its
//                      subject revoked, as of what that source knew at the time.
//
// This is not an ErrorCode. A verifier that could not decide (its key store is
// unreachable, its clock is wrong) fails with an Error instead; see
// IIdentityVerifier::verify().
//------------------------------------------------------------------------------
enum class VerificationOutcome : std::uint8_t {
    MALFORMED = 1,
    UNAUTHENTICATED = 2,
    EXPIRED = 3,
    NOT_YET_VALID = 4,
    AUDIENCE_MISMATCH = 5,
    INVALID = 6,
    REVOKED = 7,
};

/// A typed rejection. `reason` is for people and logs: decide on `outcome`, never on the
/// text. It must not contain the proof or any secret.
struct VerificationRejection {
    VerificationOutcome outcome{VerificationOutcome::INVALID};
    std::string reason{};
};

//------------------------------------------------------------------------------
// VerificationResult (CORE-SECIF-004)
//
// What a verifier decided: either a Principal or a rejection, never both and never a
// partial Principal. evaluated_at() is the reading of the context clock the decision
// used, for audit.
//
//   - principal() has the precondition is_verified(); rejection() has the
//     precondition !is_verified(). A violation ends the process with std::abort() in
//     every build, as for Result. Asking a rejection for its principal therefore
//     never yields an identity.
//   - rejected() has the precondition that the outcome is one of the enumerators.
//   - There is no conversion to bool. verify() returns Result<VerificationResult>,
//     whose own bool only says that the verifier reached a decision; is_verified()
//     says which.
//   - If assigning to a result throws, the target may hold neither. It then reports
//     is_verified() == false and has no rejection either.
//
// A value; copying may allocate, nothing blocks. Concurrent reads are safe.
//------------------------------------------------------------------------------
class [[nodiscard]] VerificationResult {
public:
    static VerificationResult verified(const Principal& principal, Timestamp evaluated_at);
    static VerificationResult rejected(VerificationRejection rejection, Timestamp evaluated_at);

    [[nodiscard]] bool is_verified() const noexcept { return std::holds_alternative<Principal>(decision_); }
    /// Precondition: is_verified().
    [[nodiscard]] const Principal& principal() const& noexcept;
    /// Precondition: !is_verified().
    [[nodiscard]] const VerificationRejection& rejection() const& noexcept;
    [[nodiscard]] Timestamp evaluated_at() const noexcept { return evaluated_at_; }

private:
    using Decision = std::variant<Principal, VerificationRejection>;
    VerificationResult(Decision decision, Timestamp evaluated_at);
    Decision decision_;
    Timestamp evaluated_at_;
};

//------------------------------------------------------------------------------
// VerificationContext (CORE-SECIF-005)
//
// What the consumer tells the verifier for one verification.
//
//   clock                   the platform's UTC wall clock: ClockDomain::REALTIME,
//                           counting from 1970-01-01T00:00:00Z. A reference, never
//                           owned; it must outlive the context.
//   expected_audience       the name the consumer goes by. When the assertion carries
//                           audiences, one of them must equal it. Every consumer
//                           should set it. When it is not set, an assertion that
//                           carries audiences is refused, because nothing shows that
//                           it was meant for this consumer.
//   allow_missing_audience  whether an assertion without an audience is acceptable.
//                           It is not, unless the consumer says so here.
//   allow_any_audience      whether an assertion meant for any audience is acceptable
//                           to a consumer that sets no expected_audience. It is not,
//                           unless the consumer says so here. It has no effect when
//                           expected_audience is set, and does not allow a missing
//                           audience.
//
// There is no skew setting: allowed clock skew belongs to the verifier, so a caller
// cannot widen it.
//------------------------------------------------------------------------------
struct VerificationContext {
    const time::IClock& clock;
    std::optional<std::string> expected_audience{};
    bool allow_missing_audience{false};
    bool allow_any_audience{false};
};

/// What evaluate_claims() found. No rejection means only that the structure, times and
/// audience are acceptable. It does NOT mean that the assertion is verified.
struct ClaimsEvaluation {
    Timestamp evaluated_at{};
    std::optional<VerificationRejection> rejection{};
};

//------------------------------------------------------------------------------
// evaluate_claims() (CORE-SECIF-005)
//
// The shared rules for structure, time and audience, so that every verifier applies
// them the same way. A verifier calls this and separately checks the proof. It reads
// context.clock once and checks, in this order:
//
//   1. structure      IdentityAssertion::validate() fails       MALFORMED
//   2. expiry         now - skew >= expires_at                  EXPIRED
//   3. start          now + skew <  not_before                  NOT_YET_VALID
//   4. audience       none carried and none allowed:
//                       with an expected audience               AUDIENCE_MISMATCH
//                       without one                             INVALID
//                     some carried, the expected one missing    AUDIENCE_MISMATCH
//                     some carried, none expected, and the
//                       context does not allow any audience     INVALID
//
// Expiry is exclusive: at exactly expires_at the assertion is expired. At exactly
// not_before it is valid. `allowed_clock_skew` is the verifier's own configuration
// and defaults to none; the arithmetic saturates and never wraps.
//
// It fails with INVALID_ARGUMENT, and decides nothing, when the clock is not a
// REALTIME clock, the skew is negative or expected_audience is not a well-formed
// name. A failure is never a success and never a rejection.
//
// Allocates only for a rejection or an error. Blocks only if the clock does.
//------------------------------------------------------------------------------
[[nodiscard]] Result<ClaimsEvaluation> evaluate_claims(const IdentityAssertion& assertion,
                                                       const VerificationContext& context,
                                                       Duration allowed_clock_skew = Duration{});

} // namespace kritva::core::security
