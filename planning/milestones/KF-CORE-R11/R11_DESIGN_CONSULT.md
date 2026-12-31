# KF-CORE-R11 — Design Consult

## Decision

**APPROVED by the Owner on 2026-12-31 (kritva-program D-253).** The proposed decisions below are the approved ones; their text is unchanged. The Security Owner answers in D-253 are: Q2, the principal kinds are service, operator and device, and they are part of the contract; Q3, the proof travels beside the envelope and the binding hands it straight to the verifier; Q4, the outcome set is the one proposed, with NOT_YET_VALID and AUDIENCE_MISMATCH kept separate. Q10 (scope syntax) was decided by the Owner later the same day: this version defines none, see `R11_SCOPE_CONFIRMATION.md`.

Prepared in the design phase authorized by kritva-program D-232. Drafted by Claude after alignment with ChatGPT on 2026-12-13, both advisory only. The Owner's review is held under the interim roles of D-047 and is not independent.

Each question below has a **Proposed decision**. Questions marked **Security Owner** need the Security Owner's explicit answer (kritva-program D-032) before Scope Confirmation.

## Core Decision

R11 adds an **interface-only platform security contract**: shared types, a verifier interface and a language-neutral representation. It adds no mechanism. Verification is done by a platform adapter; authorization is done by each consumer.

## Baseline Findings

- Core has no authentication or authorization boundary, and its security documents say so: `ComponentId` is a logical identity, not proof of authenticated origin; capability claims are never credentials; Core infers no authorization (SD-R09-02, 03, 05; `SECURITY_ARCHITECTURE.md`).
- SD-R09-07 and SD-R10-05 require a separate architecture decision for any security mechanism. R11 is that decision for an interface; the clauses stay in force for mechanisms.
- SD-R10-07: a stable C++ API is not a wire, IPC or serialization contract. The consumers that need this contract (Motion, Skill, Mind, the Control Plane API) are JSON-Schema contracts, so C++ headers alone cannot give them a format to pin.
- Platform services follow one pattern: an interface the integrator implements, a non-owning reference held by Core, adapter-defined threading, failures through `Result`/`Error`, no Core-owned thread (`include/kritva/core/platform/`, CORE-PLAT-007 for `IWatchdog`).
- `ErrorCode` is a closed enum whose values are compatibility-sensitive under the R1.0 policy.

## Architecture Questions and Decisions

### Q1 — What does R11 add?

**Proposed decision:** A principal type, an identity-assertion envelope, a verifier interface with typed outcomes, a permission-identifier type, an optional scope syntax, and their language-neutral representation with test vectors. Nothing else.

### Q2 — What is a principal?

**Proposed decision:** A principal is the identity a verifier established after a successful verification. It carries an issuer identifier and a subject identifier, both opaque strings meaningful only together (a subject is unique within its issuer), plus a principal kind. A principal is never constructed from a `ComponentId`, a capability or any caller-supplied field without verification, and the type offers no public constructor for doing so outside a verifier.

**Security Owner:** the set of principal kinds (for example service, operator, device) and whether the kind is part of the 1.1 contract or left to bindings.

### Q3 — What is the identity-assertion envelope?

**Proposed decision:** A versioned set of claims a caller presents: format version, issuer, subject, optional audience, issued-at, optional not-before, expires-at (all times UTC), and an assertion identifier for audit and replay detection. Core defines the shape and validation of the claims and never interprets anything beyond them.

The envelope is **not a credential**. It carries no secret and no proof format defined by Core. Whatever proves the claims (a signature, a token, a channel binding) is supplied by the binding and handed to the verifier with the envelope.

**Security Owner:** whether the proof travels alongside the envelope (recommended: the binding supplies it to the verifier separately) or inside it as an opaque field Core never reads.

### Q4 — What does verification return?

**Proposed decision:** A verifier returns either a principal or a typed rejection, never both and never a partial principal. Two kinds of failure are kept apart:

- **The assertion was rejected** — a `VerificationOutcome`: MALFORMED (fails structural validation), UNAUTHENTICATED (the proof does not establish the claims), EXPIRED (now is at or after expires-at), NOT_YET_VALID (now is before not-before), AUDIENCE_MISMATCH (the expected audience is not among the assertion's audiences), INVALID (well-formed but not acceptable to this verifier for another stated reason), REVOKED (the adapter's revocation source reports the assertion or its subject revoked).
- **The verifier could not decide** — an operational failure through the existing `Result`/`Error`, for example `RESOURCE_UNAVAILABLE` or `TIMEOUT`. A caller must treat it as "not verified", never as success.

`VerificationOutcome` is a new type and does not add values to `ErrorCode`.

**Security Owner:** the final outcome set, and whether NOT_YET_VALID and AUDIENCE_MISMATCH stay separate or fold into INVALID.

### Q5 — Who evaluates expiry, and on which clock?

**Proposed decision:** The verifier evaluates not-before and expires-at against a clock supplied in the verification context. The clock is the platform's UTC wall clock through the existing clock contract; the verifier states it in its result for audit. Expiry is exclusive (an assertion is expired at exactly expires-at). Allowed clock skew is adapter configuration and is reported by the adapter, not fixed by Core.

### Q6 — What does REVOKED promise?

**Proposed decision:** Only that the adapter's revocation source reported revocation at verification time. Core makes no promise of instant or universal revocation. Each verifier adapter declares its revocation source and the freshness bound of its revocation data; a consumer that needs a tighter bound must check that declaration.

### Q7 — Is audience binding in scope?

**Proposed decision:** Yes, as an optional claim. When the verification context names an expected audience and the assertion carries audiences, the verifier rejects a mismatch with AUDIENCE_MISMATCH. An assertion without an audience is acceptable only if the verification context allows it.

### Q8 — What is a permission identifier?

**Proposed decision:** A strong type for a permission name, using the identifier character set the capability contracts already share (`A-Z a-z 0-9 . _ : -`, 1 to 128 characters; cross-capability architecture section 6). Core validates the syntax only. Meanings, catalogues and grants belong to each consumer (for example Motion contract 16.3 names `motion.command.submit`). A permission identifier never grants anything by existing.

### Q9 — Does Core decide authorization?

**Proposed decision:** No. Core provides no policy engine, role model, permission catalogue or decision function. SD-R09-05 stays: Core infers no authorization. A verified principal is an authenticated identity, not an authorized one.

### Q10 — Is a scope syntax needed in 1.1?

**Proposed decision:** Include a minimal, optional scope syntax only if a consumer needs it at Scope Confirmation: a permission identifier with an optional target selector (Motion 16.3 evaluates permission on the operation and the target). Validation is syntax only; a well-formed scope grants nothing. If no consumer needs it, defer it to a later MINOR.

### Q11 — How is the contract represented outside C++?

**Proposed decision:** Core owns a language-neutral, versioned representation of the envelope and the outcome codes: a Markdown specification under `docs/security/` and a normative JSON Schema (Draft 2020-12, the dialect the capability contracts use), with positive and negative test vectors. It is language-neutral, not encoding-agnostic: JSON is the normative encoding. Core production code gains no JSON dependency; the schema and vectors are data that consumers validate against, and Core's own tests check that the C++ types and the vectors agree. Each binding owner maps its transport to this representation (the Control Plane API owns its HTTP binding, under D-163).

### Q12 — How do consumers reach the verifier?

**Proposed decision:** The verifier is a standalone platform-service interface. The integrator owns the implementation and passes a non-owning reference to the components that need it. R11 does **not** add a virtual function to `IPlatformAdapter` or an accessor to `PlatformContext`, because both are compatibility-sensitive under the R1.0 virtual-interface rules. Exposing the verifier through the adapter is a later decision with its own compatibility review.

### Q13 — What threading and lifetime rules apply?

**Proposed decision:** The platform-service rules that already apply: the verifier is adapter-owned and outlives every reference to it; a verification call runs in the caller's thread; thread safety is adapter-defined and declared; no Core-owned thread, timer, network client, cache or background work; callbacks, if any, follow `kritva::core::Callback`. Whether verification may block, and its bound, is declared by the adapter.

### Q14 — What is the compatibility impact?

**Proposed decision:** Additive only: new headers under `include/kritva/core/security/`, new types, no change to any existing declaration, enum value or behaviour. Classified as a MINOR change under section 3 of `docs/compatibility/VERSIONING_POLICY.md`, released in the next Core preview under its section 2A (not as 1.1.0). The API inventory, API-surface snapshot and API documentation index are updated through the evolution review.

### Q15 — How is security impact recorded?

**Proposed decision:** The milestone is classified `SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED`. New decisions SD-R11-NN are added to `docs/security/SECURITY_DECISIONS.md` and referenced from `THREAT_MODEL.md`; `TRUST_BOUNDARIES.md` gains the verifier boundary. `scripts/audit/check_security_docs.py` is extended to R11 in the same way it covers R10.

## Recommended Next Step

Done in kritva-program D-253 (2026-12-31). Next: R11 Scope Confirmation (`R11_SCOPE_CONFIRMATION.md`).
