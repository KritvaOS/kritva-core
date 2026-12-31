# Identity Verifier, Principal and Verification Result

Contract of `security::IIdentityVerifier`, `Principal`, `VerificationResult` and `evaluate_claims()` (KF-CORE-R11, `CORE-SECIF-001`, `CORE-SECIF-003`, `CORE-SECIF-004`, `CORE-SECIF-005`). The normative text is the comment blocks in the three headers of section 13. This page documents them and may not add semantics the headers do not state.

## 1. Purpose

To let a consumer ask one question, "does this identity assertion hold?", of a service the platform supplies, and to make the answer hard to misuse. Core defines the question and the shape of the answer. It contains no mechanism that finds the answer.

## 2. API surface

| Item | Header |
|---|---|
| `IIdentityVerifier::verify(assertion, proof, context)`, `declaration()`, protected `establish()` | `security/identity_verifier.hpp` |
| `VerifierDeclaration`, `RevocationDeclaration` | `security/identity_verifier.hpp` |
| `VerificationOutcome`, `VerificationRejection`, `VerificationResult` | `security/verification.hpp` |
| `VerificationContext`, `ClaimsEvaluation`, `evaluate_claims()` | `security/verification.hpp` |
| `Principal`, `PrincipalKind { SERVICE, OPERATOR, DEVICE }` | `security/principal.hpp` |

## 3. Semantics and invariants

**One of three answers.** `verify()` returns `Result<VerificationResult>`:

| Answer | `Result` | `is_verified()` | Carries |
|---|---|---|---|
| Verified | value | `true` | a `Principal` |
| Rejected | value | `false` | a `VerificationRejection` |
| Could not decide | error | not available | an `Error`, for example `RESOURCE_UNAVAILABLE` or `TIMEOUT` |

A caller has an identity only in the first row. The `bool` of the `Result` alone is not enough: it only says that the verifier reached a decision.

**Outcomes.** Every `VerificationOutcome` is a rejection, and none of them is an `ErrorCode`.

| Outcome | Value | Meaning |
|---|---:|---|
| `MALFORMED` | 1 | The assertion fails structural validation. |
| `UNAUTHENTICATED` | 2 | The proof does not establish the claims. |
| `EXPIRED` | 3 | Now is at or after `expires_at`. |
| `NOT_YET_VALID` | 4 | Now is before `not_before`. |
| `AUDIENCE_MISMATCH` | 5 | The expected audience is not among the assertion's audiences. |
| `INVALID` | 6 | Well-formed, but not acceptable to this verifier for another stated reason. |
| `REVOKED` | 7 | The verifier's revocation source reports it revoked. |

**Principal.** Only a verifier implementation can create one, through `establish()`, which takes issuer and subject from the assertion. A principal is always complete. Issuer and subject mean something only together. The kind is the verifier's finding, not a claim of the caller.

**Proof.** It travels beside the assertion and goes straight to the verifier. Core never reads, copies or stores it.

**Time and audience.** `evaluate_claims()` holds the shared rules, so every verifier applies them the same way. It reads the context clock once. Expiry is exclusive and `not_before` is inclusive. Allowed clock skew is the verifier's own configuration, which it declares; a caller cannot widen it.

| Audience in the assertion | Expected audience set | Result |
|---|---|---|
| contains the expected one | yes | acceptable |
| does not contain it | yes | `AUDIENCE_MISMATCH` |
| some, and the context allows any | no | acceptable: audiences are not compared |
| some, and the context does not allow any | no | `INVALID` |
| none, and the context allows that | yes or no | acceptable |
| none, and the context does not allow that | yes | `AUDIENCE_MISMATCH` |
| none, and the context does not allow that | no | `INVALID` |

**Order.** A malformed assertion is always `MALFORMED`. When several other rejections apply, which one is reported is up to the implementation.

**Declaration.** `declaration()` states the skew and the revocation source with its freshness bound. `REVOKED` promises only what that source reported at the time. A consumer that needs a tighter bound checks the declaration.

`detects_replay` states whether the verifier refuses an assertion it has already verified, which it reports as `INVALID`. It is `false` unless the verifier says otherwise, so a verifier that says nothing counts as one that does not detect it. `true` promises this for as long as the assertion could still be accepted, also after a restart, and for this verifier only.

## 4. Ownership and lifetime

The integrator owns the verifier and passes a non-owning reference; the verifier outlives every such reference. The context refers to its clock and does not own it. Results, rejections and principals are independent values. The proof view is valid only for the call.

## 5. Lifecycle interaction

None. The Runtime does not know the verifier, and the verifier is not reached through `IPlatformAdapter` or `PlatformContext`.

## 6. Error behavior

- `verify()` fails with an `Error` only when it could not decide.
- `evaluate_claims()` fails with `INVALID_ARGUMENT` when the clock is not a `REALTIME` clock, the skew is negative or the expected audience is malformed.
- `establish()` fails with `INVALID_ARGUMENT` for a malformed assertion or an undefined kind.
- `principal()` on a rejection and `rejection()` on a verified result violate a precondition and end the process with `std::abort()` in every build, as `Result` does.
- No reason or message may contain the proof.

## 7. Thread safety

`verify()` runs on the caller's thread. Whether it may be called concurrently is implementation-defined and must be documented. Concurrent reads of the value types are safe.

## 8. Allocation, blocking and real time

Core adds no thread, timer, cache, retry or background work. Whether `verify()` may block, and for how long, is implementation-defined and must be documented. `evaluate_claims()` allocates only for a rejection or an error. No real-time claim.

## 9. Compatibility

Classed `experimental` in `docs/compatibility/API_INVENTORY.md` until the KF-CORE-R11 API / Compatibility Review freezes it. After that the enumerator values, the pure virtual members and the call contract follow section 4 of `docs/compatibility/VERSIONING_POLICY.md`. The addition itself is a MINOR change.

## 10. Security considerations

- **A verified identity is not an authorized one.** The consumer decides what a principal may do. Core decides nothing (`docs/security/SECURITY_DECISIONS.md`, SD-R09-05).
- **Treat "could not decide" as "not verified".** Never retry it into a success or fall back to trusting the assertion.
- A `Principal` records a past check. It does not expire and does not notice a later revocation, so verify again where that matters.
- A consumer that must not act twice on one assertion checks `declaration().detects_replay` before it relies on the verifier for that. If it is `false`, a captured assertion and its proof can be used again until they expire. Core cannot check that the declaration is true.
- The private constructor guards against mistakes. It does not protect against hostile code in the same process.
- Set `expected_audience` to the consumer's own name. Without it, an assertion that names audiences is refused, because it may be meant for another consumer. `allow_any_audience` gives that protection up: use it only where every consumer of the issuer may act on every assertion.

## 11. Examples

A consumer:

```cpp
const security::VerificationContext context{utc_clock, "motion"};
const auto answer = verifier.verify(assertion, proof, context);
if (!answer) { /* could not decide: not verified */ return; }
if (!answer.value().is_verified()) { /* rejected: answer.value().rejection().outcome says why */ return; }
const security::Principal& who = answer.value().principal();
// Now the consumer's own authorization decision for `who`.
```

`tests/security/reference_verifier.hpp` shows an implementation that follows the contract. It is test-only and is not a security mechanism.

## 12. Requirements traceability

`CORE-SECIF-001` (principal), `CORE-SECIF-003` (verifier interface), `CORE-SECIF-004` (outcomes and result), `CORE-SECIF-005` (time and audience).

## 13. Related headers

`security/identity_verifier.hpp`, `security/verification.hpp`, `security/principal.hpp`, `security/identity_assertion.hpp`, `time/clock.hpp`, `error/result.hpp`.

## 14. Related tests

`tests/unit/identity_verifier_test.cpp`, `tests/unit/verification_test.cpp`, `tests/security/reference_verifier.hpp`.

## 15. Explicit exclusions

No authentication mechanism, signature check, key, credential or token format. No revocation service or replay cache. No authorization decision, role or policy. No access through the platform adapter or the Runtime.
