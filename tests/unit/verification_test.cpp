//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : verification_test.cpp
// Description : Verification result and claim evaluation contract tests (expiry, start time, audience, clock).
//
// Component   : Kritva Core
// Module      : Tests
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-004, CORE-SECIF-005
// API         : CORE-TEST-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <string>
#include <type_traits>

#include <kritva/core/security/verification.hpp>

#include "../security/reference_verifier.hpp"

#if defined(__unix__) || defined(__APPLE__)
#define KRITVA_TEST_FORK 1
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#endif

using namespace kritva::core;
using namespace kritva::core::security;
using namespace kritva::core::security::test;

// A result cannot be made without a decision, and it does not convert to a truth value
// that would hide whether the decision was a rejection.
static_assert(!std::is_default_constructible_v<VerificationResult>);
static_assert(!std::is_constructible_v<bool, VerificationResult>);
// The outcomes are their own type: not an ErrorCode, and no enumerator means success.
static_assert(!std::is_convertible_v<VerificationOutcome, ErrorCode>);

namespace {

std::optional<VerificationOutcome> outcome_at(Timestamp now, const IdentityAssertion& assertion, std::optional<std::string> expected = "motion",
                                              bool allow_missing = false, Duration skew = Duration{}, bool allow_any = false) {
    const ManualClock clock{now};
    const VerificationContext context{clock, std::move(expected), allow_missing, allow_any};
    const auto claims = evaluate_claims(assertion, context, skew);
    assert(claims);
    assert(claims.value().evaluated_at == now);
    assert(clock.readings() == 1);                                 // one reading: every rule sees the same time
    if (!claims.value().rejection) return std::nullopt;
    assert(!claims.value().rejection->reason.empty());
    return claims.value().rejection->outcome;
}

constexpr auto accepted = std::nullopt;

void test_expiry_is_exclusive() {
    const auto a = well_formed_assertion();                          // valid from 1100 s, expires at 1300 s
    const std::int64_t expires = 1300 * second;
    assert(outcome_at(Timestamp{expires - 1, ClockDomain::REALTIME}, a) == accepted);
    assert(outcome_at(Timestamp{expires, ClockDomain::REALTIME}, a) == VerificationOutcome::EXPIRED);
    assert(outcome_at(utc(5000), a) == VerificationOutcome::EXPIRED);
}

void test_not_before_is_inclusive_and_optional() {
    auto a = well_formed_assertion();
    const std::int64_t start = 1100 * second;
    assert(outcome_at(Timestamp{start - 1, ClockDomain::REALTIME}, a) == VerificationOutcome::NOT_YET_VALID);
    assert(outcome_at(Timestamp{start, ClockDomain::REALTIME}, a) == accepted);
    a.not_before.reset();
    assert(outcome_at(utc(1), a) == accepted);                       // issued_at is for audit: no rule uses it
}

void test_skew_is_the_verifiers_and_widens_both_ends() {
    const auto a = well_formed_assertion();
    const Duration skew{5 * second};
    assert(outcome_at(utc(1304), a, "motion", false, skew) == accepted);
    assert(outcome_at(utc(1305), a, "motion", false, skew) == VerificationOutcome::EXPIRED);
    assert(outcome_at(utc(1095), a, "motion", false, skew) == accepted);
    assert(outcome_at(utc(1094), a, "motion", false, skew) == VerificationOutcome::NOT_YET_VALID);
}

void test_extreme_times_do_not_wrap() {
    constexpr std::int64_t max = std::numeric_limits<std::int64_t>::max();
    constexpr std::int64_t min = std::numeric_limits<std::int64_t>::min();
    auto a = well_formed_assertion();
    assert(outcome_at(Timestamp{max, ClockDomain::REALTIME}, a) == VerificationOutcome::EXPIRED);
    assert(outcome_at(Timestamp{min, ClockDomain::REALTIME}, a) == VerificationOutcome::NOT_YET_VALID);
    // Unlimited skew accepts any time, and neither end wraps into the opposite answer.
    assert(outcome_at(Timestamp{max, ClockDomain::REALTIME}, a, "motion", false, Duration{max}) == accepted);
    assert(outcome_at(Timestamp{min, ClockDomain::REALTIME}, a, "motion", false, Duration{max}) == VerificationOutcome::NOT_YET_VALID);
    a.not_before.reset();
    assert(outcome_at(Timestamp{min, ClockDomain::REALTIME}, a, "motion", false, Duration{max}) == accepted);
    // The latest representable expiry is still an expiry.
    a.expires_at = Timestamp{max, ClockDomain::REALTIME};
    assert(outcome_at(Timestamp{max, ClockDomain::REALTIME}, a) == VerificationOutcome::EXPIRED);
}

void test_audience() {
    const Timestamp now = utc(1200);
    auto a = well_formed_assertion();
    a.audience = {"skill", "motion"};
    assert(outcome_at(now, a, "motion") == accepted);
    assert(outcome_at(now, a, "mind") == VerificationOutcome::AUDIENCE_MISMATCH);
    assert(outcome_at(now, a, "Motion") == VerificationOutcome::AUDIENCE_MISMATCH);   // whole string, case-sensitive
    assert(outcome_at(now, a, "moti") == VerificationOutcome::AUDIENCE_MISMATCH);
    assert(outcome_at(now, a, "mind", true) == VerificationOutcome::AUDIENCE_MISMATCH);   // allowing none does not allow a wrong one
    assert(outcome_at(now, a, std::nullopt) == VerificationOutcome::INVALID);        // the consumer did not say who it is
    assert(outcome_at(now, a, std::nullopt, true) == VerificationOutcome::INVALID);  // allowing none does not allow any
    assert(outcome_at(now, a, std::nullopt, false, Duration{}, true) == accepted);   // the consumer says that any will do
    assert(outcome_at(now, a, "mind", false, Duration{}, true) == VerificationOutcome::AUDIENCE_MISMATCH);   // a named one is still compared
    assert(outcome_at(now, a, "motion", false, Duration{}, true) == accepted);
    a.audience.clear();
    assert(outcome_at(now, a, std::nullopt, false, Duration{}, true) == VerificationOutcome::INVALID);       // allowing any does not allow none
    assert(outcome_at(now, a, "motion", false, Duration{}, true) == VerificationOutcome::AUDIENCE_MISMATCH);
    assert(outcome_at(now, a, "motion") == VerificationOutcome::AUDIENCE_MISMATCH);
    assert(outcome_at(now, a, std::nullopt) == VerificationOutcome::INVALID);
    assert(outcome_at(now, a, "motion", true) == accepted);
    assert(outcome_at(now, a, std::nullopt, true) == accepted);
}

void test_structure_comes_first() {
    auto a = well_formed_assertion();
    a.subject.clear();
    assert(outcome_at(utc(9000), a, "mind") == VerificationOutcome::MALFORMED);      // also expired and for someone else
}

void test_a_context_that_cannot_decide_is_an_error() {
    const auto a = well_formed_assertion();
    const ManualClock monotonic{Timestamp{1200 * second, ClockDomain::MONOTONIC}};
    const ManualClock clock{utc(1200)};
    const auto undecided = [](const Result<ClaimsEvaluation>& r) { return !r && r.error().code == ErrorCode::INVALID_ARGUMENT; };
    assert(undecided(evaluate_claims(a, VerificationContext{monotonic, "motion"})));
    assert(undecided(evaluate_claims(a, VerificationContext{clock, "motion"}, Duration{-1})));
    assert(undecided(evaluate_claims(a, VerificationContext{clock, ""})));
    assert(undecided(evaluate_claims(a, VerificationContext{clock, "two words"})));
}

void test_a_rejection_keeps_its_outcome_and_time() {
    for (const auto outcome : {VerificationOutcome::MALFORMED, VerificationOutcome::UNAUTHENTICATED, VerificationOutcome::EXPIRED,
                               VerificationOutcome::NOT_YET_VALID, VerificationOutcome::AUDIENCE_MISMATCH, VerificationOutcome::INVALID,
                               VerificationOutcome::REVOKED}) {
        const auto result = VerificationResult::rejected({outcome, "why"}, utc(7));
        assert(!result.is_verified());
        assert(result.rejection().outcome == outcome);
        assert(result.rejection().reason == "why");
        assert(result.evaluated_at() == utc(7));
    }
}

#ifdef KRITVA_TEST_FORK
// True if fn() ends the child process with SIGABRT.
template<class F> bool aborts(F fn) {
    const pid_t pid = fork();
    if (pid < 0) return false;
    if (pid == 0) {
        fn();
        _exit(0);
    }
    int status = 0;
    if (waitpid(pid, &status, 0) != pid) return false;
    return WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT;
}

void test_a_rejection_never_yields_a_principal() {
    const auto rejected = VerificationResult::rejected({VerificationOutcome::EXPIRED, "why"}, utc(7));
    assert(aborts([&] { (void)rejected.principal().subject(); }));
    // Not an outcome: zero, and one past the last.
    assert(aborts([] { (void)VerificationResult::rejected({static_cast<VerificationOutcome>(0), ""}, utc(7)); }));
    assert(aborts([] { (void)VerificationResult::rejected({static_cast<VerificationOutcome>(8), ""}, utc(7)); }));
}
#endif

} // namespace

int main() {
    test_expiry_is_exclusive();
    test_not_before_is_inclusive_and_optional();
    test_skew_is_the_verifiers_and_widens_both_ends();
    test_extreme_times_do_not_wrap();
    test_audience();
    test_structure_comes_first();
    test_a_context_that_cannot_decide_is_an_error();
    test_a_rejection_keeps_its_outcome_and_time();
#ifdef KRITVA_TEST_FORK
    test_a_rejection_never_yields_a_principal();
#endif
    return 0;
}
