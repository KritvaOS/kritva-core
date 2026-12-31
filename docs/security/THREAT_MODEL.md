# Threat Model

R0.9 keeps the threat model lightweight and architectural.

Initial concerns to track:

- spoofed or incorrect capability claims;
- configuration supplied by an unauthorized caller;
- lifetime misuse across non-owning boundaries;
- malformed inputs to public contracts;
- accidental privilege or trust expansion through future API additions.

No security implementation is implied by this document.

## R0.9 notes

| Concern | Status in R0.9 |
|---|---|
| Spoofed or incorrect capability claims | Documented as untrusted descriptive metadata; matching by identity establishes only that an id was declared (`SD-R09-01`..`03`). No verification is provided. |
| Malformed capability metadata (empty or very long names, invalid ids, repeated names) | Plain values compared by identity only; an invalid-identity entry is storable but never satisfies a requirement; covered by tests. |
| Lifetime misuse of returned references | `CapabilitySet` references (`find()`, `all()`) are valid only until the next `add()`; snapshots are returned by value. Documented, ASan-tested. |
| Trust or privilege expansion through future API additions | The compile-time boundary snapshot fails the build on any resolver, registry, discovery, readiness or credential member. |

## R1.0 notes (compatibility, package and release boundaries)

| Concern | Status in R1.0 |
|---|---|
| Package or version substitution (a different package that satisfies the requested version) | Out of Core's control: package selection is a version rule, not a trust decision; the integrator controls the search path and artifact provenance (`SD-R10-01`, `SD-R10-02`, `SD-R10-05`). No signing or verification is provided. |
| Use of an unexpected compatible-looking version | The selection rule (same MAJOR, installed >= requested, EXACT textual) is documented and tested against `find_package` by a version matrix; a newer or different-MAJOR request is rejected (`docs/compatibility/VERSIONING_POLICY.md`). |
| Stale or misleading compatibility metadata (inventory, policy, snapshot or register drifting from the headers) | Mechanically audited: the inventory, compatibility-policy, API-surface and deprecation-register audits fail on drift, and the compile-time boundary test pins enumerations, type properties and virtual-interface shape. |
| Lifetime or ownership regressions hidden behind source-compatible signatures | Semantic compatibility protects ownership, lifetime and thread-safety guarantees (`docs/compatibility/COMPATIBILITY_POLICY.md`); existing contract tests and sanitizer runs cover behavior (`SD-R10-03`). |
| Deprecated API migration crossing a trust boundary | Deprecation never relaxes validation or authority; a replacement must not weaken a security property (`SD-R10-04`). |
| Downstream assumption that compatibility implies security | Stated as a non-guarantee in every compatibility policy page (`SD-R10-01`, `SD-R10-03`). |
| Future remote or IPC consumers of a stable API | A stable C++ API is not a wire or serialization contract; no such compatibility is implied (`SD-R10-07`). |
| Mixed-toolchain binaries | No ABI promise; unsupported and unverified, not a security boundary (`SD-R10-06`). |

## R11 notes (platform security contract)

| Concern | Status in KF-CORE-R11 |
|---|---|
| A principal made without verification (from a `ComponentId`, a capability or a caller field) | `Principal` has no public constructor and is created only through the protected `establish()` of a verifier; compile-time tests (`SD-R11-04`). Hostile code in the same process is not covered. |
| An assertion that satisfies the schema treated as authenticated | Stated as not trusted in the header, the specification and the schema; `validate()` returns no identity (`SD-R11-02`). |
| An operational verifier failure treated as success | A failure is an `Error` and carries no result; tested for each path (`SD-R11-05`). |
| A rejection mistaken for success, because `Result` holds a value | `VerificationResult` has no conversion to `bool`, and asking a rejection for its principal ends the process; tested (`SD-R11-05`). |
| A partial principal beside a rejection | A result holds one or the other, never both; tested (`SD-R11-05`). |
| Expiry judged on the wrong clock, or skew silently widened | A clock that is not `REALTIME` is an error; one clock reading per check; skew comes from the verifier and is declared; boundary and overflow tests (`SD-R11-06`). Core cannot detect a wall clock that is wrong. |
| Revocation assumed instant or universal | The verifier declares its source and freshness, or that it has none (`SD-R11-08`). |
| Audience omitted where the consumer needs it | A missing audience is refused by default. So is an assertion that names audiences when the consumer forgets to name its own; accepting any audience takes an explicit setting (`SD-R11-07`). Tested. |
| The assertion used as a bearer credential | It has no field for a proof, unknown members are rejected, and holding one gives no access (`SD-R11-02`, `SD-R11-03`). |
| The proof leaking through logs or errors | Messages never contain input values; Core never handles the proof (`SD-R11-03`). The verifier implementation and the binding must keep to the same rule. |
| Replay of a valid assertion | Not prevented by Core. `assertion_id` and a short validity allow a verifier to detect it, which reports `INVALID`. Each verifier declares whether it does, and one that says nothing counts as not detecting it (`SD-R11-12`); tested. Core cannot check that a declaration is true. |
| A permission identifier treated as a grant | The type checks syntax only and converts to nothing (`SD-R11-09`). |
| Existing consumers broken by reaching the verifier through `IPlatformAdapter` | The adapter and the context are unchanged; the surface snapshot shows additions only (`SD-R11-10`). |
| Core gaining a mechanism or background work through this contract | No implementation is shipped; the production audits reject threading, network and third-party headers (`SD-R11-01`, `SD-R11-10`). |
| Test vectors or schema that diverge from the C++ types | A contract test runs every vector against the C++ types and compares the schema's names and limits with the headers (`SD-R11-11`). |
| Oversized or hostile input documents | Every field and list is bounded. Limiting the size of a raw document is the binding's work, before parsing. |
