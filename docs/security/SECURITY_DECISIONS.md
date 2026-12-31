# Security Decisions

## R0.9 baseline

1. Security impact must be assessed for public API changes.
2. Capability identity is not a security credential.
3. Logical Component identity is not authenticated identity.
4. Core does not infer authorization from lifecycle, health, or capability claims.
5. New security mechanisms require explicit architecture justification.

## R0.9 capability, requirement and readiness decisions

Recorded at R09-006 (see `planning/milestones/KF-CORE-R09/R09_SECURITY_REVIEW.md`; classification **SECURITY IMPACT: DOCUMENTATION ONLY**).

- **SD-R09-01** A `Capability` and its `CapabilityId` are descriptive contract metadata, never a credential, token, proof of trust or evidence (`docs/api/capability/CAPABILITY.md`).
- **SD-R09-02** Capability matching is identity-only; a satisfied requirement shows only that a provider *declared* an id and is never an authorization decision (`docs/api/capability/CAPABILITY_REQUIREMENTS.md`, `docs/api/platform/PLATFORM_REQUIREMENTS.md`).
- **SD-R09-03** Capability names, versions and provider information are untrusted descriptive metadata; Core never uses them for a decision.
- **SD-R09-04** An entry with an invalid `CapabilityId` is storable data, not an authoritative declaration, and can never satisfy a requirement; providers must not publish one.
- **SD-R09-05** Core calculates no readiness and infers nothing from lifecycle, health or capability claims about authorization or trust (`docs/api/lifecycle/LIFECYCLE.md`).
- **SD-R09-06** No discovery, change notification, background execution, retry or recovery exists around capabilities; a Component decides for itself whether a prerequisite is sufficient for one of its own lifecycle operations.
- **SD-R09-07** No security mechanism (authentication, authorization, capability tokens, cryptographic identity, key management, secure transport) is introduced; each requires a separate architecture decision.

## R1.0 compatibility, package and release decisions

Recorded at R10-008 (see `planning/milestones/KF-CORE-R10/R10_SECURITY_REVIEW.md`; classification **SECURITY IMPACT: DOCUMENTATION ONLY**; requirement `CORE-SEC-001`).

- **SD-R10-01** Compatibility is not authenticity or provenance. A compatible version, a stable classification or a satisfied package request says nothing about who produced an artifact or whether it is trustworthy (`docs/compatibility/COMPATIBILITY_POLICY.md`, `docs/compatibility/VERSIONING_POLICY.md`).
- **SD-R10-02** Package version selection is not a trust decision. `find_package(kritva_core ...)` accepts whichever installed package satisfies the version rule; which package is found, and that it is the intended one, is controlled by the integrator through the package search path and artifact provenance, not by Core (`docs/compatibility/VERSIONING_POLICY.md`).
- **SD-R10-03** A `stable` or `Compatible` classification is not a safety or security guarantee. Semantic compatibility preserves documented behavior, including documented limitations; a security or safety defect in a stable item is corrected through the correction rule or the architecture-reviewed emergency exception of `docs/compatibility/VERSIONING_POLICY.md` and is recorded with its justification.
- **SD-R10-04** Deprecation and migration never relax validation, ownership or authority boundaries. A deprecated item keeps its security properties until removal, and a replacement must not weaken them (`docs/compatibility/DEPRECATION_POLICY.md`).
- **SD-R10-05** No signing, provenance, secure-transport, key-management or credential mechanism is introduced in Core 1.0; each requires a separate architecture decision.
- **SD-R10-06** The absence of an ABI promise (`docs/compatibility/ABI_POLICY.md`) makes mixing binaries unsupported and unverified; it is a compatibility statement, not a security boundary.
- **SD-R10-07** A stable C++ API is not a wire, IPC or serialization contract. Nothing in Core 1.x implies a stable or authenticated representation across a process, network or persistence boundary.

## R11 platform security contract decisions

Recorded for KF-CORE-R11 (design approved in kritva-program D-253; classification **SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED**; requirement `CORE-SEC-002`). They take effect as reviewed decisions when the R11 Security Architecture Review passes (`planning/milestones/KF-CORE-R11/R11_SECURITY_REVIEW.md`). R11 is the separate architecture decision that SD-R09-07 and SD-R10-05 require, for an interface only. Both stay in force for every mechanism.

- **SD-R11-01** Core defines the identity contract and supplies no mechanism. Verification belongs to a verifier that the platform or the integrator implements; Core ships none (`docs/api/security/IDENTITY_VERIFIER.md`).
- **SD-R11-02** An identity assertion is a set of claims, never a credential and never evidence. A document that is valid against the schema, or an `IdentityAssertion` that passes `validate()`, is not trusted (`docs/security/IDENTITY_ASSERTION_SPECIFICATION.md`).
- **SD-R11-03** The proof travels beside the assertion and the binding hands it to the verifier. Core never reads, copies, stores or logs it, and no reason or error message may contain it.
- **SD-R11-04** Only a verifier implementation creates a `Principal`. The private constructor guards against mistakes. It is not a defence against hostile code in the same process, because Core provides no process isolation.
- **SD-R11-05** A rejection never carries a principal, and a verifier that could not decide returns an error. Consumers treat both as "not verified".
- **SD-R11-06** Time is judged on one reading of the UTC clock in the verification context. Expiry is exclusive. Clock skew is the verifier's own configuration, which it declares, and a caller cannot widen it.
- **SD-R11-07** An assertion without an audience is refused unless the consumer accepts that explicitly. A consumer names the audience it expects. If it names none, an assertion that carries audiences is refused unless the consumer explicitly accepts any audience, so a consumer that forgets to say who it is cannot accept a claim meant for another.
- **SD-R11-08** `REVOKED` states only what the verifier's declared source reported at that moment, within its declared freshness. Core promises no instant or universal revocation, and a `Principal` does not notice a later one.
- **SD-R11-09** A verified identity is not an authorized one, and a permission identifier grants nothing. Core still infers no authorization (SD-R09-05); each consumer decides.
- **SD-R11-10** The verifier is a service of its own. It is not reached through `IPlatformAdapter`, `PlatformContext` or the Runtime, and Core adds no thread, cache, retry or background work around it.
- **SD-R11-11** The JSON form is a separate, versioned contract. A stable C++ API still implies no wire format (SD-R10-07). Passing the test vectors is no evidence of any authentication mechanism.
- **SD-R11-12** Core does not detect replay. A verifier declares whether it refuses an assertion it has already verified, and a verifier that says nothing counts as one that does not. A consumer that must not act twice on one assertion checks the declaration first.
