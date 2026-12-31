//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : reference_verifier.hpp
// Description : Test-only identity verifier and clock. Not a security mechanism.
//
// Component   : Kritva Core
// Module      : Security Reference
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-003
// API         : CORE-TEST-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include <kritva/core/security/identity_verifier.hpp>

namespace kritva::core::security::test {

inline constexpr std::int64_t second = 1'000'000'000;
[[nodiscard]] constexpr Timestamp utc(std::int64_t seconds) { return Timestamp{seconds * second, ClockDomain::REALTIME}; }

/// A clock the test sets by hand. It counts its readings.
class ManualClock final : public time::IClock {
public:
    explicit ManualClock(Timestamp now) : now_(now) {}
    [[nodiscard]] Timestamp now() const noexcept override { ++readings_; return now_; }
    void set(Timestamp now) { now_ = now; }
    [[nodiscard]] int readings() const { return readings_; }

private:
    Timestamp now_;
    mutable int readings_{0};
};

[[nodiscard]] inline IdentityAssertion well_formed_assertion() {
    IdentityAssertion a;
    a.issuer = "https://issuer.example/robots";
    a.subject = "arm-controller@cell-7";
    a.audience = {"motion"};
    a.issued_at = utc(1000);
    a.not_before = utc(1100);
    a.expires_at = utc(1300);
    a.assertion_id = "a-0001";
    return a;
}

/// Follows the IIdentityVerifier contract with a stand-in for a mechanism: the proof is
/// "established" when its bytes equal the ones the test configured. It proves nothing about
/// any real authentication mechanism.
class ReferenceVerifier final : public IIdentityVerifier {
public:
    std::vector<std::byte> accepted_proof{std::byte{0x4B}, std::byte{0x52}};
    PrincipalKind kind{PrincipalKind::SERVICE};
    VerifierDeclaration declared{};
    std::vector<std::string> refused_subjects;       ///< INVALID: this verifier's own policy
    std::vector<std::string> revoked_assertions;     ///< consulted only when revocation is declared
    std::optional<ErrorCode> outage;                 ///< the proof cannot be checked at all

    [[nodiscard]] Result<VerificationResult> verify(const IdentityAssertion& assertion, std::span<const std::byte> proof,
                                                    const VerificationContext& context) override {
        using R = Result<VerificationResult>;
        const auto claims = evaluate_claims(assertion, context, declared.allowed_clock_skew);
        if (!claims) return R::failure(claims.error());
        const Timestamp at = claims.value().evaluated_at;
        const auto reject = [at](VerificationOutcome outcome, std::string reason) {
            return R::success(VerificationResult::rejected({outcome, std::move(reason)}, at));
        };
        if (const auto& rejection = claims.value().rejection) return R::success(VerificationResult::rejected(*rejection, at));
        if (outage) return R::failure(Error{*outage, ErrorSeverity::ERROR, {}, at, "the proof could not be checked"});
        if (!std::ranges::equal(proof, accepted_proof)) return reject(VerificationOutcome::UNAUTHENTICATED, "the proof does not match");
        if (contains(refused_subjects, assertion.subject)) return reject(VerificationOutcome::INVALID, "the subject is refused here");
        if (declared.revocation && contains(revoked_assertions, assertion.assertion_id)) {
            return reject(VerificationOutcome::REVOKED, "reported revoked by " + declared.revocation->source);
        }
        const std::pair used{assertion.issuer, assertion.assertion_id};
        if (declared.detects_replay && std::ranges::find(verified_, used) != verified_.end()) {
            return reject(VerificationOutcome::INVALID, "the assertion has already been used");
        }
        const auto principal = establish(assertion, kind);
        if (!principal) return R::failure(principal.error());
        if (declared.detects_replay) verified_.push_back(used);      // only a success uses an assertion up
        return R::success(VerificationResult::verified(principal.value(), at));
    }

    [[nodiscard]] VerifierDeclaration declaration() const override { return declared; }

private:
    static bool contains(const std::vector<std::string>& list, const std::string& item) {
        return std::find(list.begin(), list.end(), item) != list.end();
    }
    std::vector<std::pair<std::string, std::string>> verified_;      ///< in memory: enough for a test, not for a real verifier
};

} // namespace kritva::core::security::test
