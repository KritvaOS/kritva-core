//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : identity_verifier_test.cpp
// Description : Principal and identity verifier contract tests, with a test-only verifier.
//
// Component   : Kritva Core
// Module      : Tests
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-001, CORE-SECIF-003
// API         : CORE-TEST-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include <kritva/core/platform/adapter.hpp>
#include <kritva/core/platform/context.hpp>
#include <kritva/core/runtime/component_id.hpp>

#include "../security/reference_verifier.hpp"

using namespace kritva::core;
using namespace kritva::core::security;
using namespace kritva::core::security::test;

// --- Compile-time: a Principal cannot be made outside a verifier ---
static_assert(!std::is_default_constructible_v<Principal>);
static_assert(!std::is_aggregate_v<Principal>);
static_assert(!std::is_constructible_v<Principal, std::string, std::string, PrincipalKind>);
static_assert(!std::is_constructible_v<Principal, IdentityAssertion>);
static_assert(!std::is_constructible_v<Principal, IdentityAssertion, PrincipalKind>);
static_assert(!std::is_constructible_v<Principal, runtime::ComponentId>);
static_assert(!std::is_constructible_v<Principal, CapabilityId>);
static_assert(!std::is_constructible_v<Principal, VerificationRejection>);

// establish() is reachable from an implementation only, not by calling it on the interface or on a verifier.
template<class V> concept can_establish_from_outside =
    requires(const IdentityAssertion& assertion) { V::establish(assertion, PrincipalKind::SERVICE); };
static_assert(!can_establish_from_outside<IIdentityVerifier>);
static_assert(!can_establish_from_outside<ReferenceVerifier>);

// The verifier is a service of its own: the platform adapter and context do not know it.
static_assert(!std::is_base_of_v<IIdentityVerifier, platform::IPlatformAdapter>);
static_assert(!std::is_constructible_v<platform::PlatformContext, IIdentityVerifier&>);

namespace {

const std::vector<std::byte> good_proof{std::byte{0x4B}, std::byte{0x52}};
const std::vector<std::byte> bad_proof{std::byte{0x00}};

struct Bench {
    ReferenceVerifier verifier;
    ManualClock clock{utc(1200)};
    IdentityAssertion assertion{well_formed_assertion()};

    Result<VerificationResult> verify(std::span<const std::byte> proof = good_proof) {
        IIdentityVerifier& service = verifier;                       // through the interface, as a consumer does
        return service.verify(assertion, proof, VerificationContext{clock, "motion"});
    }
};

// Every path that is not a success, with what must come back.
void expect_rejected(VerificationOutcome outcome, const std::function<void(Bench&)>& arrange, std::span<const std::byte> proof = good_proof) {
    Bench bench;
    arrange(bench);
    const auto result = bench.verify(proof);
    assert(result);                                                 // the verifier decided ...
    assert(!result.value().is_verified());                          // ... and the decision is no
    assert(result.value().rejection().outcome == outcome);
    assert(result.value().evaluated_at() == bench.clock.now());
}

void test_success_yields_the_claimed_identity() {
    for (const auto kind : {PrincipalKind::SERVICE, PrincipalKind::OPERATOR, PrincipalKind::DEVICE}) {
        Bench bench;
        bench.verifier.kind = kind;
        const auto result = bench.verify();
        assert(result && result.value().is_verified());
        const Principal& who = result.value().principal();
        assert(who.issuer() == bench.assertion.issuer);
        assert(who.subject() == bench.assertion.subject);
        assert(who.kind() == kind);
        assert(result.value().evaluated_at() == utc(1200));
    }
}

void test_each_rejection_is_distinguishable() {
    expect_rejected(VerificationOutcome::MALFORMED, [](Bench& b) { b.assertion.issuer.clear(); });
    expect_rejected(VerificationOutcome::UNAUTHENTICATED, [](Bench&) {}, bad_proof);
    expect_rejected(VerificationOutcome::UNAUTHENTICATED, [](Bench&) {}, {});
    expect_rejected(VerificationOutcome::EXPIRED, [](Bench& b) { b.clock.set(utc(1300)); });
    expect_rejected(VerificationOutcome::NOT_YET_VALID, [](Bench& b) { b.clock.set(utc(1099)); });
    expect_rejected(VerificationOutcome::AUDIENCE_MISMATCH, [](Bench& b) { b.assertion.audience = {"skill"}; });
    expect_rejected(VerificationOutcome::INVALID, [](Bench& b) { b.verifier.refused_subjects = {b.assertion.subject}; });
    expect_rejected(VerificationOutcome::REVOKED, [](Bench& b) {
        b.verifier.declared.revocation = RevocationDeclaration{"test list", Duration{60 * second}};
        b.verifier.revoked_assertions = {b.assertion.assertion_id};
    });
}

void test_an_operational_failure_is_an_error_and_never_a_success() {
    for (const auto code : {ErrorCode::RESOURCE_UNAVAILABLE, ErrorCode::TIMEOUT}) {
        Bench bench;
        bench.verifier.outage = code;                               // the proof is good, but cannot be checked
        const auto result = bench.verify();
        assert(!result);
        assert(result.error().code == code);
    }
    Bench bench;
    bench.clock.set(Timestamp{1200 * second, ClockDomain::MONOTONIC});     // the wrong kind of clock
    const auto result = bench.verify();
    assert(!result);
    assert(result.error().code == ErrorCode::INVALID_ARGUMENT);
}

void test_declaration_states_skew_and_revocation() {
    Bench bench;
    const IIdentityVerifier& service = bench.verifier;
    assert(service.declaration().allowed_clock_skew == Duration{});
    assert(!service.declaration().revocation);
    // Without a declared source nothing is ever reported revoked.
    bench.verifier.revoked_assertions = {bench.assertion.assertion_id};
    assert(bench.verify().value().is_verified());
    // The declared skew is the one applied.
    bench.verifier.declared.allowed_clock_skew = Duration{5 * second};
    bench.clock.set(utc(1304));
    assert(bench.verify().value().is_verified());
}

void test_declaration_states_replay_detection() {
    static_assert(!VerifierDeclaration{}.detects_replay);            // a verifier that says nothing does not detect it
    Bench silent;
    assert(silent.verify().value().is_verified());
    assert(silent.verify().value().is_verified());                  // and the same assertion works again

    Bench strict;
    strict.verifier.declared.detects_replay = true;
    const IIdentityVerifier& service = strict.verifier;
    assert(service.declaration().detects_replay);
    // Neither a rejection nor a failure uses the assertion up.
    assert(!strict.verify(bad_proof).value().is_verified());
    strict.verifier.outage = ErrorCode::TIMEOUT;
    assert(!strict.verify());
    strict.verifier.outage.reset();
    assert(strict.verify().value().is_verified());
    const auto again = strict.verify();
    assert(again && !again.value().is_verified());
    assert(again.value().rejection().outcome == VerificationOutcome::INVALID);
    // The identifier is the issuer's: another assertion, or the same name at another issuer, is not a replay.
    strict.assertion.assertion_id = "a-0002";
    assert(strict.verify().value().is_verified());
    strict.assertion.issuer = "https://other.example/robots";
    assert(strict.verify().value().is_verified());
}

// An implementation that is careless with establish() still cannot make an incomplete principal.
class CarelessVerifier final : public IIdentityVerifier {
public:
    Result<VerificationResult> verify(const IdentityAssertion&, std::span<const std::byte>, const VerificationContext&) override {
        return Result<VerificationResult>::failure(Error{ErrorCode::UNSUPPORTED, ErrorSeverity::ERROR, {}, {}, "not used"});
    }
    VerifierDeclaration declaration() const override { return {}; }
    static Result<Principal> attempt(const IdentityAssertion& assertion, PrincipalKind kind) { return establish(assertion, kind); }
};

void test_establish_refuses_malformed_input() {
    const auto refused = [](const Result<Principal>& r) { return !r && r.error().code == ErrorCode::INVALID_ARGUMENT; };
    auto assertion = well_formed_assertion();
    assert(CarelessVerifier::attempt(assertion, PrincipalKind::DEVICE));
    assert(refused(CarelessVerifier::attempt(assertion, static_cast<PrincipalKind>(0))));
    assert(refused(CarelessVerifier::attempt(assertion, static_cast<PrincipalKind>(4))));
    assertion.subject.clear();
    assert(refused(CarelessVerifier::attempt(assertion, PrincipalKind::DEVICE)));
}

void test_principals_compare_whole_and_stay_complete() {
    const auto make = [](std::string issuer, std::string subject, PrincipalKind kind) {
        auto assertion = well_formed_assertion();
        assertion.issuer = std::move(issuer);
        assertion.subject = std::move(subject);
        return CarelessVerifier::attempt(assertion, kind).value();
    };
    auto a = make("one", "robot", PrincipalKind::DEVICE);
    assert(a == make("one", "robot", PrincipalKind::DEVICE));
    assert(a != make("two", "robot", PrincipalKind::DEVICE));       // the same subject at another issuer is someone else
    assert(a != make("one", "Robot", PrincipalKind::DEVICE));
    assert(a != make("one", "robot", PrincipalKind::SERVICE));
    const Principal taken = std::move(a);
    assert(taken.subject() == "robot" && a.subject() == "robot");   // moving copies: no empty principal is left behind
}

void test_messages_do_not_repeat_the_proof() {
    Bench bench;
    const std::string_view secret = "s3cr3t-proof";
    const auto result = bench.verify(std::as_bytes(std::span{secret.data(), secret.size()}));
    assert(result.value().rejection().reason.find("s3cr3t") == std::string::npos);
}

} // namespace

int main() {
    test_success_yields_the_claimed_identity();
    test_each_rejection_is_distinguishable();
    test_an_operational_failure_is_an_error_and_never_a_success();
    test_declaration_states_skew_and_revocation();
    test_declaration_states_replay_detection();
    test_establish_refuses_malformed_input();
    test_principals_compare_whole_and_stay_complete();
    test_messages_do_not_repeat_the_proof();
    return 0;
}
