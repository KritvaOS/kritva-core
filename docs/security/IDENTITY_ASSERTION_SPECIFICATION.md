# Identity Assertion Specification

**Format version:** 0.1.0 (preview). **Requirement:** `CORE-SECIF-007`. **Schema:** `docs/security/schema/identity-assertion.schema.json`. **Test vectors:** `tests/security/vectors/identity-assertion-vectors.json`.

This is the language-neutral form of the Core security contract, for consumers and bindings that do not use the C++ headers. JSON is its only encoding. The specification, the schema and the vectors are released together with Core, and a consumer pins them by the Core release tag. MUST, MUST NOT and SHOULD are used as in RFC 2119.

## 1. What it is and is not

An identity assertion is a set of claims a caller presents about who it is.

- **Valid does not mean trusted.** Anyone can write a document that satisfies the schema. A document that is valid under this specification proves nothing about its sender. Only a verifier that has checked the proof establishes an identity.
- **It is not a credential.** It carries no signature, token, key or secret, and holding one gives no access. A sender MUST NOT put proof material in any field.
- **The proof travels beside it.** How the proof is carried is defined by the binding, which hands it straight to the verifier.
- **A verified identity is not an authorized one.** Each consumer makes its own authorization decision.

## 2. Document

One JSON object (RFC 8259, UTF-8) with these members:

| Member | Required | Type | Rule |
|---|---|---|---|
| `format_version` | yes | string | `0.1.PATCH`, where PATCH has no leading zero and at most 9 digits; section 5 |
| `issuer` | yes | string | A name: who vouches for the subject |
| `subject` | yes | string | A name: who the caller claims to be, unique only within its issuer |
| `audience` | no | array | 1 to 16 names, none twice: whom the assertion is meant for |
| `issued_at` | yes | string | A time: when it was made, for audit only |
| `not_before` | no | string | A time: not valid before it |
| `expires_at` | yes | string | A time: not valid at or after it |
| `assertion_id` | yes | string | An identifier, for audit and replay detection |

- **Name:** 1 to 255 visible ASCII characters (0x21 to 0x7E). It is opaque: compared as a whole, case-sensitive and without normalization.
- **Identifier:** 1 to 128 characters from `A-Z a-z 0-9 . _ : -`.
- **Time:** an RFC 3339 date-time in UTC, written `YYYY-MM-DDThh:mm:ssZ`, with an optional fraction of 1 to 9 digits. `T` and `Z` are upper case. A numeric offset, `+00:00` included, and a leap second (`:60`) are not accepted. The year is 1970 to 2261, so that every time fits a signed 64-bit count of nanoseconds since 1970-01-01T00:00:00Z.

A receiver MUST treat the document as malformed when a member is missing, unknown, repeated, `null` or of the wrong type, or breaks a rule above. An absent optional claim is left out; it is never written as `null` or as an empty array.

Three rules are not expressible in the schema, and a receiver MUST check them as well:

1. No member name appears twice.
2. Every time is a real calendar date.
3. `issued_at` and, when present, `not_before` are earlier than `expires_at`.

Example:

```json
{
  "format_version": "0.1.0",
  "issuer": "https://issuer.example/robots",
  "subject": "arm-controller@cell-7",
  "audience": ["motion"],
  "issued_at": "2026-12-31T10:00:00Z",
  "expires_at": "2026-12-31T10:05:00Z",
  "assertion_id": "a-0001"
}
```

## 3. Verification

A verifier takes the assertion, the proof and a context: the current UTC time, optionally the audience the consumer expects, whether an assertion without an audience is acceptable, and whether any audience is acceptable when the consumer names none (neither is, unless the consumer says so). It gives exactly one of three answers.

1. **Verified:** a principal, made of the assertion's `issuer` and `subject` and a kind the verifier determined.
2. **Rejected:** one of the outcomes below, and no principal.
3. **Could not decide:** an operational failure, such as a key store that is unreachable. It is not an outcome. A consumer MUST treat it as "not verified".

| Outcome | Reported when |
|---|---|
| `MALFORMED` | The document breaks a rule of section 2 or its format version is not supported. |
| `UNAUTHENTICATED` | The proof does not establish the claims. |
| `EXPIRED` | The current time is at or after `expires_at`. |
| `NOT_YET_VALID` | The current time is before `not_before`. |
| `AUDIENCE_MISMATCH` | The consumer expects an audience and it is not among the assertion's audiences, or the assertion has none and that is not acceptable. |
| `INVALID` | The assertion is well-formed but not acceptable to this verifier for another reason, which it states. This includes, for a consumer that names no expected audience, an assertion without an audience when that is not acceptable, and an assertion with audiences when not any audience is acceptable. |
| `REVOKED` | The verifier's revocation source reports the assertion or its subject revoked. |

- A consumer SHOULD name the audience it expects. When it names none, an assertion that carries audiences is refused, unless the consumer accepts any audience; then the audiences are not compared. Accepting any audience has no effect when the consumer names one, and does not accept a missing one.
- A verifier MAY allow clock skew. It is the verifier's own configuration, applied to both ends: expired when `now - skew >= expires_at`, not yet valid when `now + skew < not_before`. A caller cannot set it.
- `issued_at` decides nothing.
- A malformed document is always `MALFORMED`. When several other outcomes apply, which one is reported is up to the verifier.
- A verifier MUST state whether it refuses an assertion that it has already verified, identified by `issuer` and `assertion_id`. It reports such an assertion as `INVALID`. A verifier that states nothing MUST be taken as one that does not detect it, so the assertion can be used again until it expires.
- `REVOKED` promises only what the revocation source reported at that moment, within the freshness the verifier declares.

The principal kinds are `SERVICE`, `OPERATOR` and `DEVICE`. The kind is never a member of the assertion. A binding that carries an outcome or a kind in JSON uses exactly these strings; the schema defines them under `$defs`.

## 4. Permission identifiers

A permission identifier is an identifier as in section 2, for example `motion.command.submit`. Its meaning belongs to the consumer that defines it. A well-formed permission identifier grants nothing.

## 5. Format versions

`format_version` is the version of this format, not of Core.

- While MAJOR is 0, a receiver accepts only the MAJOR and MINOR it was built for, with any PATCH. Every other version is `MALFORMED`.
- A PATCH step never changes which documents are valid.
- Unknown members are always rejected, so a new member needs a new MINOR.

## 6. Bindings

A binding maps a transport to this format. It is owned by the owner of that transport and defines where the assertion and the proof are carried. A binding MUST pass on the assertion unchanged, MUST NOT add members, and SHOULD NOT write the proof to a log.

## 7. Test vectors

Each vector gives an assertion, a context, the state of a mock verifier and the expected answer. `assertion` is a JSON value; `assertion_text` is raw text, used where the point is lost once parsed. `schema_valid` says whether the schema alone accepts the document; it is `true` for some malformed documents, because of the three rules in section 2. In a context, `allow_any_audience` is false when it is left out.

The vectors show that an implementation agrees with this specification. They are not evidence of any authentication mechanism, and passing them does not make a verifier secure. Core's own tests run every vector against the C++ types (`tests/contract/identity_vectors_test.cpp`) and the schema (`scripts/audit/check_security_vectors.py`).

## 8. Relation to the C++ headers

| Here | C++ |
|---|---|
| Assertion | `security::IdentityAssertion` in `security/identity_assertion.hpp` |
| Principal and kinds | `security::Principal`, `PrincipalKind` in `security/principal.hpp` |
| Outcomes, context and rules | `VerificationOutcome`, `VerificationContext`, `evaluate_claims()` in `security/verification.hpp` |
| Verifier | `IIdentityVerifier` in `security/identity_verifier.hpp` |
| Permission identifier | `PermissionId` in `security/permission_id.hpp` |

Core has no JSON parser or serializer. Reading a document into the C++ type is the binding's work.
