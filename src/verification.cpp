//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : verification.cpp
// Description : Verification result and the evaluation of time and audience claims.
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

#include <kritva/core/security/verification.hpp>

#include "security_syntax.hpp"

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <utility>

namespace kritva::core::security {

namespace {

bool is_outcome(VerificationOutcome outcome) noexcept {
    switch (outcome) {
        case VerificationOutcome::MALFORMED:
        case VerificationOutcome::UNAUTHENTICATED:
        case VerificationOutcome::EXPIRED:
        case VerificationOutcome::NOT_YET_VALID:
        case VerificationOutcome::AUDIENCE_MISMATCH:
        case VerificationOutcome::INVALID:
        case VerificationOutcome::REVOKED:
            return true;
    }
    return false;
}

using Nanoseconds = std::int64_t;
constexpr Nanoseconds latest = std::numeric_limits<Nanoseconds>::max();
constexpr Nanoseconds earliest = std::numeric_limits<Nanoseconds>::min();

// Saturating; skew is never negative here.
constexpr Nanoseconds later(Nanoseconds time, Nanoseconds skew) noexcept { return time > latest - skew ? latest : time + skew; }
constexpr Nanoseconds sooner(Nanoseconds time, Nanoseconds skew) noexcept { return time < earliest + skew ? earliest : time - skew; }

Result<ClaimsEvaluation> undecided(const char* message) {
    return Result<ClaimsEvaluation>::failure(Error{ErrorCode::INVALID_ARGUMENT, ErrorSeverity::ERROR, {}, {}, message});
}

std::optional<VerificationRejection> check_audience(const IdentityAssertion& assertion, const VerificationContext& context) {
    if (assertion.audience.empty()) {
        if (context.allow_missing_audience) return std::nullopt;
        return VerificationRejection{context.expected_audience ? VerificationOutcome::AUDIENCE_MISMATCH : VerificationOutcome::INVALID,
                                     "the assertion carries no audience and the context does not allow that"};
    }
    if (!context.expected_audience) {
        if (context.allow_any_audience) return std::nullopt;
        return VerificationRejection{VerificationOutcome::INVALID,
                                     "the context names no expected audience and does not allow any audience"};
    }
    const auto& carried = assertion.audience;
    if (std::find(carried.begin(), carried.end(), *context.expected_audience) != carried.end()) return std::nullopt;
    return VerificationRejection{VerificationOutcome::AUDIENCE_MISMATCH, "the expected audience is not among the assertion's audiences"};
}

} // namespace

VerificationResult::VerificationResult(Decision decision, Timestamp evaluated_at)
    : decision_(std::move(decision)), evaluated_at_(evaluated_at) {}

VerificationResult VerificationResult::verified(const Principal& principal, Timestamp evaluated_at) {
    return VerificationResult{Decision{principal}, evaluated_at};
}

VerificationResult VerificationResult::rejected(VerificationRejection rejection, Timestamp evaluated_at) {
    if (!is_outcome(rejection.outcome)) std::abort();
    return VerificationResult{Decision{std::move(rejection)}, evaluated_at};
}

const Principal& VerificationResult::principal() const& noexcept {
    const auto* principal = std::get_if<Principal>(&decision_);
    if (principal == nullptr) std::abort();
    return *principal;
}

const VerificationRejection& VerificationResult::rejection() const& noexcept {
    const auto* rejection = std::get_if<VerificationRejection>(&decision_);
    if (rejection == nullptr) std::abort();
    return *rejection;
}

Result<ClaimsEvaluation> evaluate_claims(const IdentityAssertion& assertion, const VerificationContext& context,
                                         Duration allowed_clock_skew) {
    const Timestamp now = context.clock.now();
    if (now.domain() != ClockDomain::REALTIME) return undecided("the verification clock is not a REALTIME clock");
    const Nanoseconds skew = allowed_clock_skew.nanoseconds();
    if (skew < 0) return undecided("the allowed clock skew is negative");
    if (context.expected_audience && !detail::is_identity_name(*context.expected_audience, max_identity_name_length)) {
        return undecided("the expected audience is malformed");
    }

    const auto decided = [now](std::optional<VerificationRejection> rejection) {
        return Result<ClaimsEvaluation>::success(ClaimsEvaluation{now, std::move(rejection)});
    };

    if (const auto structure = assertion.validate(); !structure) {
        return decided(VerificationRejection{VerificationOutcome::MALFORMED, structure.error().message});
    }
    if (sooner(now.nanoseconds(), skew) >= assertion.expires_at.nanoseconds()) {
        return decided(VerificationRejection{VerificationOutcome::EXPIRED, "the assertion has expired"});
    }
    if (assertion.not_before && later(now.nanoseconds(), skew) < assertion.not_before->nanoseconds()) {
        return decided(VerificationRejection{VerificationOutcome::NOT_YET_VALID, "the assertion is not valid yet"});
    }
    return decided(check_audience(assertion, context));
}

} // namespace kritva::core::security
