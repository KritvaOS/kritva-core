//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : identity_vectors_test.cpp
// Description : Runs the identity-assertion conformance vectors against the C++ security contract, and compares the schema with it.
//
// Component   : Kritva Core
// Module      : Tests
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-007
// API         : CORE-TEST-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

// KRITVA_SOURCE_DIR (from CMake) is the repository root: the vectors and the schema are read from there.

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include <kritva/core/security/identity_verifier.hpp>
#include <kritva/core/security/permission_id.hpp>

#include "../security/assertion_decoder.hpp"
#include "../security/json_reader.hpp"
#include "../security/reference_verifier.hpp"

using namespace kritva::core;
using namespace kritva::core::security;
using namespace kritva::core::security::test;

namespace {

int failures = 0;
void check(bool condition, const std::string& what) {
    if (!condition) {
        std::cerr << "FAIL: " << what << '\n';
        ++failures;
    }
}

std::string_view name(VerificationOutcome outcome) {
    switch (outcome) {
        case VerificationOutcome::MALFORMED: return "MALFORMED";
        case VerificationOutcome::UNAUTHENTICATED: return "UNAUTHENTICATED";
        case VerificationOutcome::EXPIRED: return "EXPIRED";
        case VerificationOutcome::NOT_YET_VALID: return "NOT_YET_VALID";
        case VerificationOutcome::AUDIENCE_MISMATCH: return "AUDIENCE_MISMATCH";
        case VerificationOutcome::INVALID: return "INVALID";
        case VerificationOutcome::REVOKED: return "REVOKED";
    }
    return "?";
}
std::string_view name(PrincipalKind kind) {
    switch (kind) {
        case PrincipalKind::SERVICE: return "SERVICE";
        case PrincipalKind::OPERATOR: return "OPERATOR";
        case PrincipalKind::DEVICE: return "DEVICE";
    }
    return "?";
}
constexpr VerificationOutcome outcomes[] = {
    VerificationOutcome::MALFORMED, VerificationOutcome::UNAUTHENTICATED, VerificationOutcome::EXPIRED, VerificationOutcome::NOT_YET_VALID,
    VerificationOutcome::AUDIENCE_MISMATCH, VerificationOutcome::INVALID, VerificationOutcome::REVOKED};
constexpr PrincipalKind kinds[] = {PrincipalKind::SERVICE, PrincipalKind::OPERATOR, PrincipalKind::DEVICE};

Json load(const std::string& path) {
    std::ifstream file{std::string{KRITVA_SOURCE_DIR} + "/" + path, std::ios::binary};
    const std::string text{std::istreambuf_iterator<char>{file}, {}};
    auto parsed = JsonReader::parse(text);
    if (!parsed) {
        std::cerr << "cannot read " << path << '\n';
        std::exit(EXIT_FAILURE);
    }
    return *std::move(parsed);
}

// A missing member in a data file is a broken test, not a failed vector.
const Json& at(const Json& object, std::string_view member) {
    const Json* found = object.find(member);
    if (found == nullptr) {
        std::cerr << "the test data has no member " << member << '\n';
        std::exit(EXIT_FAILURE);
    }
    return *found;
}

std::string describe(const Result<VerificationResult>& answer) {
    if (!answer) return answer.error().code == ErrorCode::RESOURCE_UNAVAILABLE ? "error RESOURCE_UNAVAILABLE" : "error";
    if (!answer.value().is_verified()) return "outcome " + std::string{name(answer.value().rejection().outcome)};
    const Principal& who = answer.value().principal();
    return "principal " + who.issuer() + " " + who.subject() + " " + std::string{name(who.kind())};
}

std::string describe(const Json& expected) {
    if (const Json* error = expected.find("error")) return "error " + error->text;
    if (const Json* outcome = expected.find("outcome")) return "outcome " + outcome->text;
    const Json& who = at(expected, "principal");
    return "principal " + at(who, "issuer").text + " " + at(who, "subject").text + " " + at(who, "kind").text;
}

std::string run(const Json& vector) {
    const Json* text = vector.find("assertion_text");
    const std::optional<Json> document = text != nullptr ? JsonReader::parse(text->text) : std::optional<Json>{at(vector, "assertion")};
    const auto assertion = document ? decode_assertion(*document) : std::nullopt;
    if (!assertion) return "outcome MALFORMED";

    const Json& context = at(vector, "context");
    const auto now = decode_time(at(context, "now").text);
    const Json& setup = at(vector, "verifier");
    std::int64_t skew_ms = 0;
    if (!now || !read_digits(at(setup, "allowed_clock_skew_ms").text, skew_ms)) return "unreadable vector";

    ReferenceVerifier verifier;
    verifier.declared.allowed_clock_skew = Duration::from_milliseconds(skew_ms);
    const auto kind = std::find_if(std::begin(kinds), std::end(kinds), [&](PrincipalKind k) { return name(k) == at(setup, "kind").text; });
    if (kind == std::end(kinds)) return "unreadable vector";
    verifier.kind = *kind;
    if (at(setup, "refuses_subject").boolean) verifier.refused_subjects = {assertion->subject};
    if (at(setup, "reports_revoked").boolean) {
        verifier.declared.revocation = RevocationDeclaration{"test list", Duration{}};
        verifier.revoked_assertions = {assertion->assertion_id};
    }
    std::vector<std::byte> proof = verifier.accepted_proof;
    const std::string& state = at(setup, "proof").text;
    if (state == "DOES_NOT_ESTABLISH") proof = {std::byte{0}};
    else if (state == "ABSENT") proof.clear();
    else if (state == "CANNOT_BE_CHECKED") verifier.outage = ErrorCode::RESOURCE_UNAVAILABLE;
    else if (state != "ESTABLISHES") return "unreadable vector";

    const ManualClock clock{*now};
    VerificationContext request{clock};
    if (const Json* expected = context.find("expected_audience")) request.expected_audience = expected->text;
    request.allow_missing_audience = at(context, "allow_missing_audience").boolean;
    if (const Json* any = context.find("allow_any_audience")) request.allow_any_audience = any->boolean;
    return describe(verifier.verify(*assertion, proof, request));
}

void test_vectors() {
    const Json file = load("tests/security/vectors/identity-assertion-vectors.json");
    std::set<std::string> covered;
    std::set<std::string> ids;
    for (const Json& vector : at(file, "vectors").items) {
        const std::string& id = at(vector, "id").text;
        check(ids.insert(id).second, "vector id used twice: " + id);
        const std::string expected = describe(at(vector, "expected"));
        const std::string actual = run(vector);
        check(actual == expected, id + ": expected " + expected + ", got " + actual);
        covered.insert(expected.substr(0, expected.find(' ', expected.find(' ') + 1)));
        if (const Json* who = at(vector, "expected").find("principal")) covered.insert("kind " + at(*who, "kind").text);
    }
    // Every outcome, every kind and the operational failure have a vector.
    for (const auto outcome : outcomes) check(covered.contains("outcome " + std::string{name(outcome)}), "no vector for " + std::string{name(outcome)});
    for (const auto kind : kinds) check(covered.contains("kind " + std::string{name(kind)}), "no vector for " + std::string{name(kind)});
    check(covered.contains("error RESOURCE_UNAVAILABLE"), "no vector for an operational failure");
    std::cout << ids.size() << " vectors\n";
}

// The schema states the same names, limits and version as the headers.
void test_schema_agrees_with_the_headers() {
    const Json schema = load("docs/security/schema/identity-assertion.schema.json");
    const Json& defs = at(schema, "$defs");
    const auto listed = [&](std::string_view def) {
        std::vector<std::string> values;
        for (const Json& item : at(at(defs, def), "enum").items) values.push_back(item.text);
        return values;
    };
    std::vector<std::string> outcome_names, kind_names;
    for (const auto outcome : outcomes) outcome_names.emplace_back(name(outcome));
    for (const auto kind : kinds) kind_names.emplace_back(name(kind));
    check(listed("VerificationOutcome") == outcome_names, "schema outcomes differ from VerificationOutcome");
    check(listed("PrincipalKind") == kind_names, "schema kinds differ from PrincipalKind");
    check(at(at(defs, "Name"), "maxLength").text == std::to_string(max_identity_name_length), "schema name length differs");
    check(at(at(defs, "Identifier"), "maxLength").text == std::to_string(max_assertion_id_length), "schema identifier length differs");
    check(at(at(defs, "Identifier"), "maxLength").text == std::to_string(PermissionId::max_length), "schema permission length differs");
    check(at(at(at(schema, "properties"), "audience"), "maxItems").text == std::to_string(max_audience_count), "schema audience count differs");
    check(at(schema, "$id").text == "urn:kritva:core:security:identity-assertion:" + identity_assertion_format_version.to_string(), "schema $id has another version");
    const Json vectors = load("tests/security/vectors/identity-assertion-vectors.json");
    check(at(vectors, "format_version").text == identity_assertion_format_version.to_string(), "the vectors have another version");
}

} // namespace

int main() {
    test_vectors();
    test_schema_agrees_with_the_headers();
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
