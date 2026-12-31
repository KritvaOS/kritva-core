# KF-CORE-R11 — Security Architecture Review

## Status

**AWAITING REVIEW.** This record is prepared for the reviewer. It holds no verdict, and nothing in it is a review result.

Two separate reviews are needed for AC-R11-12, and neither has been done:

1. the R11 Security Architecture Review;
2. the Security Owner review (kritva-program D-032).

## Classification (exactly one)

**SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED**

Rationale: R11 adds a public trust-boundary contract. It adds no mechanism, but consumers will base security decisions on its answers.

## What to Review

| Subject | Where |
|---|---|
| The decisions | `docs/security/SECURITY_DECISIONS.md`, SD-R11-01 to SD-R11-12 |
| The boundary | `docs/security/TRUST_BOUNDARIES.md`, "Identity verifier boundary" |
| The concerns and what remains open | `docs/security/THREAT_MODEL.md`, "R11 notes" |
| The C++ contract | `include/kritva/core/security/`, `docs/api/security/` |
| The JSON contract | `docs/security/IDENTITY_ASSERTION_SPECIFICATION.md` and its schema |

## Threats From the Planning Record

`R11_SECURITY_ARCHITECTURE.md` lists the threats to assess. The last column is what the implementation offers as evidence, not a finding.

| Threat | Decision | Evidence offered |
|---|---|---|
| A principal constructed without verification | SD-R11-04 | Compile-time tests in `tests/unit/identity_verifier_test.cpp` |
| An assertion valid against the schema treated as authenticated | SD-R11-02 | Statements in the header, the specification (section 1) and the schema description |
| An operational verifier failure treated as success | SD-R11-05 | `identity_verifier_test.cpp`; vector `cannot-decide` |
| A partial principal returned alongside a rejection | SD-R11-05 | `VerificationResult` holds one or the other; `tests/unit/verification_test.cpp` |
| Expiry on the wrong clock, or skew silently widened | SD-R11-06 | Clock-domain, boundary and overflow tests in `verification_test.cpp`; ten time vectors |
| Revocation assumed instant or universal | SD-R11-08 | `VerifierDeclaration::revocation`; specification section 3 |
| Audience omitted where the consumer needs it | SD-R11-07 | A missing audience, and a consumer that does not name its own, are both refused by default; audience tests and vectors |
| The envelope used as a bearer credential | SD-R11-02, SD-R11-03 | No proof field; unknown members rejected (vector `unknown-member-proof`) |
| A permission identifier treated as a grant | SD-R11-09 | `tests/unit/permission_id_test.cpp` |
| The verifier reached through a changed `IPlatformAdapter` | SD-R11-10 | Surface snapshot: additions only |
| Test vectors that diverge from the C++ types | SD-R11-11 | `tests/contract/identity_vectors_test.cpp` |

## Questions for the Reviewer

- [ ] Do the decisions cover every threat above, and is any threat missing?
- [ ] Is the audience rule right (SD-R11-07)? A consumer that names no expected audience refuses an assertion that carries audiences, unless it sets `allow_any_audience`.
- [ ] Is it acceptable that replay is left to the verifier, which declares whether it detects it and reports it as `INVALID` (SD-R11-12)?
- [ ] Is it acceptable that `Principal` guards against mistakes only, not against hostile code in the same process (SD-R11-04)?
- [ ] Are the names limited well enough? Issuer, subject and audience are visible ASCII, up to 255 characters. That excludes spaces and line breaks, not quotes or angle brackets.
- [ ] Is any mechanism, credential or authorization decision introduced?

## Choices Made Before the Review

The Owner made these on 2026-12-31 (12:47 UTC, "Agree with all four"; the one on replay at 13:05 UTC, "Yes, change 6"). They are choices, not a review result.

- **Reviewer:** the Owner does the Security Architecture Review, in the interim role of kritva-program D-047. It is recorded as not independent.
- **Audience:** a consumer that does not name its own audience refuses an assertion that carries audiences (SD-R11-07), fixed before the freeze.
- **Replay:** a verifier states whether it detects a used assertion, and one that says nothing counts as not detecting it (SD-R11-12), added before the freeze.
- **Known limits accepted for this preview:**

| Limit | Where it is stated | Who deals with it |
|---|---|---|
| A captured assertion and its proof can be used again until they expire. A verifier declares whether it detects that, and one that says nothing counts as not detecting it. Core cannot check the declaration. | `docs/security/THREAT_MODEL.md`, "R11 notes" | The verifier. **Motion settles it before it relies on this contract.** |
| A `Principal` carries no expiry, so a consumer that keeps one can use it too long. | `security/principal.hpp` | The consumer. **Motion settles it before it relies on this contract.** |
| Core cannot tell whether a verifier really checked the proof, the times or revocation. | `security/identity_verifier.hpp`; `docs/security/TRUST_BOUNDARIES.md` | The integrator who chooses the verifier |
| Asking a rejected result for its principal ends the process. On a robot this stops that software at once. | `VerificationResult` in `security/verification.hpp` | The consumer, by checking `is_verified()` first |
| Names can contain quotes and angle brackets. | `security/identity_assertion.hpp` | Whoever writes them to a log or a page, by escaping them |

## Explicit Non-Authorization

Neither this record nor a later PASS authorizes an authentication mechanism, a credential or token format, signatures, key management, secure transport, a revocation service, an authorization policy or a consumer's implementation. Mock verifiers and test vectors are not evidence of any of them.

## Decision

| Item | Result |
|---|---|
| Security Architecture Review: reviewer | not yet recorded |
| Security Architecture Review: decision | not yet recorded |
| Security Owner review (D-032) | not yet recorded |
| Reviewed commit | not yet recorded |

Owner approval under kritva-program D-047 is not independent review.
