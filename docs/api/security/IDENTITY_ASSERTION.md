# Identity Assertion

Contract of `security::IdentityAssertion` (KF-CORE-R11, `CORE-SECIF-002`). The normative text is the comment block in `security/identity_assertion.hpp`. This page documents it and may not add semantics the header does not state.

## 1. Purpose

To define one shape for the claims a caller presents about who it is, so that every capability receives them in the same form.

## 2. API surface

| Item | Meaning |
|---|---|
| `struct IdentityAssertion` | The claims (table below). |
| `Result<void> IdentityAssertion::validate() const` | The structural check. |
| `identity_assertion_format_version` | The format version this release defines, 0.1.0. |
| `max_identity_name_length`, `max_assertion_id_length`, `max_audience_count` | 255, 128, 16. |

| Field | Required | Meaning |
|---|---|---|
| `format_version` | yes | Version of the envelope format. |
| `issuer` | yes | Who vouches for the subject. |
| `subject` | yes | Who the caller claims to be; unique only within its issuer. |
| `audience` | no | The parties the assertion is meant for. Empty means the claim is absent. |
| `issued_at` | yes | When it was made. For audit only. |
| `not_before` | no | Not valid before this time. |
| `expires_at` | yes | Not valid at or after this time. |
| `assertion_id` | yes | Names this assertion, for audit and replay detection. |

## 3. Semantics and invariants

- **Claims, not facts.** Anyone can fill in the struct. A well-formed assertion is not a trusted one and is not an authenticated identity.
- **Not a credential.** There is no field for a signature, token or secret. The binding hands the proof to the verifier separately, so Core never holds it.
- **Opaque names.** Core never interprets `issuer`, `subject` or `audience`; it compares them only as whole strings, case-sensitive and without normalization. The identity is the pair of issuer and subject.
- **Structure.** `validate()` requires a supported format version; names of 1 to 255 visible ASCII characters; at most 16 audience entries with none repeated; an `assertion_id` of 1 to 128 characters from `A-Z a-z 0-9 . _ : -`; UTC times from 1970 on; and `issued_at` and `not_before` earlier than `expires_at`.
- **Time.** A time is a `REALTIME` timestamp that counts nanoseconds since 1970-01-01T00:00:00Z. `validate()` reads no clock, so an expired assertion can be structurally valid.
- **Format version.** While the format is 0.x, only the same MAJOR and MINOR are supported, with any PATCH.

## 4. Ownership and lifetime

A plain value that owns its strings. Copies are independent.

## 5. Lifecycle interaction

None.

## 6. Error behavior

`validate()` fails with `INVALID_ARGUMENT`. The message names the field at fault and never repeats its value. The first problem found is reported.

## 7. Thread safety

Concurrent reads are safe. Concurrent changes need external synchronization.

## 8. Allocation, blocking and real time

Copying and a failing `validate()` may allocate. Nothing blocks. The work is bounded by the length limits once they hold. No real-time claim.

## 9. Compatibility

Classed `experimental` in `docs/compatibility/API_INVENTORY.md` until the KF-CORE-R11 API / Compatibility Review freezes it. The addition itself is a MINOR change under `docs/compatibility/VERSIONING_POLICY.md`.

## 10. Security considerations

Treat every field as untrusted input until a verifier has accepted the assertion, including when it is logged. Do not authorize on an assertion. `ComponentId` and capability claims are not identities either (`docs/security/SECURITY_DECISIONS.md`, SD-R09-01 to SD-R09-05).

## 11. Examples

```cpp
security::IdentityAssertion claim;
claim.issuer = "https://issuer.example";
claim.subject = "arm-controller";
claim.issued_at = issued;         // REALTIME timestamps
claim.expires_at = expires;
claim.assertion_id = "a-0001";
if (const auto ok = claim.validate(); !ok) { /* malformed: do not go on */ }
```

## 12. Requirements traceability

`CORE-SECIF-002`.

The JSON form of these claims is `docs/security/IDENTITY_ASSERTION_SPECIFICATION.md` (`CORE-SECIF-007`).

## 13. Related headers

`security/identity_assertion.hpp`, `types/timestamp.hpp`, `types/version.hpp`, `error/result.hpp`.

## 14. Related tests

`tests/unit/identity_assertion_test.cpp`, `tests/contract/identity_vectors_test.cpp`.

## 15. Explicit exclusions

No proof format, credential, issuance, storage or replay cache. No JSON parser or serializer. No transport or header binding.
