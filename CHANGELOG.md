# Changelog

## Unreleased

- **R11: a verifier states whether it detects replay (KF-CORE-R11-001).** `security::VerifierDeclaration` gains
  `detects_replay`, false by default, so a verifier that says nothing counts as one that accepts a used assertion again
  until it expires (CORE-SECIF-003, SD-R11-12). Core still detects no replay itself. The headers are `experimental` and
  unreleased. The R11 review records follow; they still hold no verdict.
- **R11 audience rule: a consumer that does not name itself is refused (KF-CORE-R11-001).** `evaluate_claims()` used to
  accept an assertion meant for another consumer when the context set no `expected_audience`. It now rejects an
  assertion that carries audiences with `INVALID` in that case (CORE-SECIF-005, SD-R11-07). The new
  `VerificationContext::allow_any_audience`, false by default, accepts any audience explicitly; it has no effect when
  an expected audience is set. The specification and the test vectors (now 84) follow. The headers are `experimental`
  and unreleased. The R11 review records list the Owner's choices and the accepted limits; they still hold no verdict.
- **R11 security decisions and review records (KF-CORE-R11-004, KF-CORE-R11-005).** `docs/security/` gains the decisions
  SD-R11-01 to SD-R11-11, the identity verifier boundary, the R11 threat notes and the R11 classification
  (CORE-SEC-002), and `check_security_docs.py` audits them, with seven new self-test defects.
  `R11_API_COMPATIBILITY_REVIEW.md` and `R11_SECURITY_REVIEW.md` are prepared for the reviewers and hold no verdict. No
  header, source or behavior changes.
- **R11 specification, JSON Schema and test vectors (KF-CORE-R11-002, KF-CORE-R11-003).** For consumers that do not use
  the C++ headers, `docs/security/IDENTITY_ASSERTION_SPECIFICATION.md` defines the JSON form of the identity assertion,
  the outcomes and the verification rules (format 0.1.0), with a Draft 2020-12 schema and 81 positive and negative
  vectors (CORE-SECIF-007). A valid document is not trusted and is not a credential. A new contract test runs every
  vector against the C++ types with a test-only JSON reader, and `scripts/audit/check_security_vectors.py` checks the
  vectors against the schema in `make preflight` and the `status-report` workflow. Core production code gains no JSON
  dependency; no header changes.
- **R11 verified identity and verifier interface (KF-CORE-R11-001, part 2).** Three new `experimental` headers under
  `include/kritva/core/security/`. `principal.hpp` defines `security::Principal`, an identity only a verifier can
  create (CORE-SECIF-001). `verification.hpp` defines the seven typed rejections, `VerificationResult`,
  `VerificationContext` and `evaluate_claims()`, the shared expiry, start-time and audience rules (CORE-SECIF-004,
  CORE-SECIF-005). `identity_verifier.hpp` defines `IIdentityVerifier`, the platform service the integrator implements
  (CORE-SECIF-003); Core ships no implementation. A verifier that cannot decide returns an `Error`, never a success. A
  verified identity is not an authorized one. `ErrorCode`, `IPlatformAdapter` and `PlatformContext` are unchanged and no
  dependency is added. Compatible MINOR addition.
- **R11 identity claim and permission name (KF-CORE-R11-001, part 1).** Two new public headers under
  `include/kritva/core/security/`, both `experimental`: `identity_assertion.hpp` defines `security::IdentityAssertion`,
  the claims a caller presents about who it is, with a structural `validate()` (CORE-SECIF-002), and `permission_id.hpp`
  defines `security::PermissionId`, a checked permission name (CORE-SECIF-006). A well-formed claim is not trusted and
  carries no proof, and a permission name grants nothing. No existing declaration changes and no dependency is added;
  the umbrella header includes both. Compatible MINOR addition under `docs/compatibility/VERSIONING_POLICY.md`
  section 3. `check_api_inventory.py --self-test` no longer hard-codes the number of headers.
- **R11 records follow the preview versioning (KCI-X-04).** The KF-CORE-R11 planning records named the release
  `1.1.0` and `kritva-core-r1.1`, which section 2A of `docs/compatibility/VERSIONING_POLICY.md` (Owner decision of
  2026-12-24) rules out while Core is in its preview line. `MILESTONE.md`, `R11_DESIGN_CONSULT.md` (Q14) and
  `TASK_MANIFEST.md` now say R11 is released as the next Core preview, with the version set by the Owner in `VERSION`
  and the tag `v` + that version, and its additions classified MINOR under section 3. The milestone's release label
  `R1.1` becomes `R11` in those records, `README.md` and `REQUIREMENTS_PROPOSAL.md`. Wording only: the records stay
  PROPOSED, and no criterion, proposed decision or code changes.

- **VERSION corrected to 0.1.0 and checked against release tags (KCI-CORE-04).** `VERSION` and the CMake project
  version said 1.0.0 while the preview tag `v0.1.0` (D-212, "not a stable release") marks the current line. By Owner
  decision of 2026-12-22 both are now 0.1.0; the README version statement, its `find_package(kritva_core 0.1 ...)`
  example and the install consumer's default request (`tests/install/consumer/CMakeLists.txt`, now 0.1) follow it.
  New `scripts/release/check_version_tag.py` (stdlib only, with a self-test) checks that `VERSION`, the CMake project
  version and the README agree and, given a tag, that a tag starting with `v` is exactly `v` + `VERSION`; other tags,
  such as the `kritva-core-r0.2` to `kritva-core-r1.0` history tags, are reported and not checked. The new
  `version-check` workflow runs it on every push (tag pushes included) and pull request; `make version-check` runs it
  locally and in `make preflight`. It is not a required check. No tag is created, moved or deleted; the 1.0.0 section
  below and the R1.0 planning records are history and are unchanged. `docs/compatibility/VERSIONING_POLICY.md` still
  names 1.0.0 as the first release it governs; how it applies to 0.1.0 is an open Owner decision.
- **Progress check fails on a stale snapshot (KCI-X-10).** `scripts/progress_report.py` is again a byte-identical copy
  of the kritva-program template `tools/repo-templates/progress_report.py` (kritva-program PR #314). The stale limit
  is the program's documented 60 days (D-165) instead of 14, and `make progress-check` and the `progress-check`
  workflow now fail (exit 1) instead of warning when `status/program_snapshot.json` is more than 60 days old or its
  `generated_at` cannot be read; `--write` still only warns. README updated. The snapshot is not refreshed here.
- **GitHub Actions pinned by commit SHA (KCI-X-15).** The ten `uses:` references that named a tag (`actions/checkout@v5`,
  `actions/setup-python@v6`) in `readme-check`, `secret-scan`, `source-header-check`, `commit-message-check`,
  `status-report` and `contract-pin-check` now name the full commit SHA with the tag as a comment
  (`@<sha> # v5.1.0`, `# v6.3.0`), the same SHAs kritva-sense, kritva-sim and kritva-standard pin. A ratchet at zero
  keeps it that way: `commit-message-check` runs the self-test of `scripts/vendor/check_action_pins.py` and the
  checker over `.github`, which fails on any `uses:` that is not a full SHA with a version comment (local `./`
  actions and `docker://` digests pass). `make preflight` runs the same check as `action-pins`.
- **Coverage floor and make targets (KCI-CORE-07).** `COVERAGE_MIN_LINE` was 0, so `make coverage-check` could not
  fail. It is now 97, a ratchet set from the lower of today's measurements (637 of 651 production lines, 97.8 %, in
  CI; 627 of 632, 99.2 %, with GCC 13.3, which counts fewer lines), and the new
  `kritva-core-coverage` job in `Kritva Core CI` runs `make coverage-check` (gcovr 8.9 in a temporary virtual
  environment). `make test-unit` and `make test-integration` now build and run the CTests labelled `unit` (53) and
  `integration` (7); `CMakeLists.txt` labels every test from its directory (also `contract`, `audit`, `install`) and
  stops the configure for a compiled test it cannot label. `make docs-check` runs the README, API, compatibility and
  security documentation checks. `make format` and `make format-check`, which printed a to-do and passed, are removed
  (no formatter is configured); `make lint` now fails with `NOT_IMPLEMENTED` (recipe exit 3) instead of passing, and `make check` no
  longer runs either. `make test-regression` and `make acceptance` still exit 3: no regression or acceptance suite
  exists yet. README section 11 describes the targets and the new CI job.
- **Messaging headers provisional (KCI-CORE-05).** `docs/compatibility/API_INVENTORY.md` now classes
  `messaging/message.hpp` and `messaging/topic.hpp` as `experimental` (provisional, decision D-INV-7) instead of
  `stable`: no transport and no second consumer exists, and the slice transport is an open program decision
  (KCI-X-06). Both headers say so in a `// Stability: experimental` comment; behavior and signatures are unchanged.
  `scripts/audit/check_api_inventory.py` now fails when a header's stability comment and its inventory class disagree
  (two new self-test cases). `API.md` and `REQUIREMENTS.md` (CORE-MSG-001, CORE-MSG-002, CORE-COMPAT-001) are updated.
  The reclassification is a proposal under the evolution review of `docs/compatibility/VERSIONING_POLICY.md` section 5.
- **Result and Runtime preconditions checked in every build (KCI-CORE-03).** `Result<T>::value()`, `error()` and
  `failure(Error)` (and the `Result<void>` equivalents) used `assert()`, so with `NDEBUG` (every Release build) a
  violated precondition was undefined behavior. They now end the process with `std::abort()` in every build. The
  internal invariant checks in `RuntimeManager` (`transition()`, `call()`) and `DependencyGraph::order()` do the same.
  `Result<T>` and `Result<void>` are now `[[nodiscard]]` (a Review-required change under
  `docs/compatibility/VERSIONING_POLICY.md`; API surface snapshot regenerated). Four test lines that ignored a returned
  Result now cast it to `void`. New tests: `kritva_core_result_release_contract` (death checks compiled with `NDEBUG`)
  and `kritva_core_library_preconditions` (no `assert()` in `include/` or `src/`; ignoring a Result fails with
  `-Werror=unused-result`). `CORE-ERR-004`, `API.md` and `docs/api/error/ERROR_CODES.md` describe the new behavior.
  `VERSION` is unchanged: the version number is an owner decision.
- **Conflict-marker check (KCI-X-12).** `commit-message-check` now fails a pull request whose added, modified or
  renamed files contain merge-conflict marker lines. The checker and its self-test are the program-wide shared copies,
  kept byte-identical under `scripts/vendor/`; `make commit-tests` and `make preflight-commits` run them locally.
- **Test build fix (KCI-CORE-02).** `tests/unit/component_context_test.cpp` no longer applies `std::move` to a
  temporary (`-Wpessimizing-move`), which failed a `-Werror` build. The test now moves from a named context, so it still
  exercises the move constructor. No header, source or behavior change.
- **CI build variants (KCI-CORE-01, code part).** `Kritva Core CI` now also builds and tests Release, ASan+UBSan and
  the strict `-Werror` warning set, alongside the existing Debug job. Actions are pinned by commit SHA and the workflow
  has read-only permissions. Making these jobs required checks is an owner setting and is not part of this change.
- **Docs drift (KCI-CORE-06).** `API.md` section 23 no longer says that `FAULT` lasts "until recovery is defined":
  every operation except `reset()` fails there, and `reset()` (section 24) is the way out. README section 11 now says CI
  runs eight workflows (it said six) and lists `contract-pin-check` and `progress-check`. New
  `scripts/check_readme_workflows.py` (run by `readme-check` and `make check-readme`, tests in `tests/readme_check/`)
  fails when the stated count differs from the files in `.github/workflows` or a workflow is not named.
  `docs/development/ENGINEERING_CONTRACT.md` section 1.3 still cites `.github/kritva-gate.json`, which this repository
  does not have: that file is pinned and changing it needs the owner's approval and a new pin (its section 9).

## 1.0.0 — Core 1.0 API Maturity & Compatibility Foundation (KF-CORE-R10)

Kritva Core 1.0.0 is the first release governed by an explicit compatibility and evolution contract. It adds **no
production type, signature or behavior** to the functional foundation of R0.2-R0.9: the headers and sources are
byte-identical to `kritva-core-r0.9`. The single production-side change is the installed CMake package version
selection (same MAJOR, installed >= requested). The release defines how the foundation may evolve:

- source and semantic compatibility classes, release impact (Semantic Versioning) and an evolution review;
- an explicit decision that **no ABI or binary compatibility is promised**;
- a deprecation and migration lifecycle (no item is deprecated at 1.0.0);
- an inventory of all 49 installed public headers, a public declaration surface snapshot and a compile-time boundary
  test that detect accidental changes;
- security decisions SD-R10-01..07 (compatibility, package selection and release boundaries; no security mechanism);
- maintained API pages for `ERROR_CODES`, `COMPONENT`, `PLATFORM_ADAPTER` and `RUNTIME`.

Per-task detail:

- **R10-001 — Public API inventory (CORE-COMPAT-001).** `docs/compatibility/API_INVENTORY.md` lists and classifies all 49
  installed public headers (every one `stable`; sensitivity flags; owning documentation and status), with the
  documentation decisions recorded. `scripts/audit/check_api_inventory.py` audits it against `include/kritva/core/`
  (`make check`, two CTests). No header, source or behavior change; no ABI or compatibility rule is defined by the
  inventory itself.
- **R10-002 — Source and semantic compatibility policy (CORE-COMPAT-002, CORE-COMPAT-003).**
  `docs/compatibility/COMPATIBILITY_POLICY.md` fixes the contract sources and precedence and classifies source-level and
  semantic changes to stable items as Compatible, Review-required or Incompatible (review-required is treated as
  incompatible until the evolution process of R10-004 exists). `scripts/audit/check_compat_policy.py` audits its
  structure and references (`make check`, two CTests). No header, source or behavior change; no ABI, version-number,
  deprecation or package rule is defined.
- **R10-003 — ABI / binary compatibility policy (CORE-COMPAT-004).** `docs/compatibility/ABI_POLICY.md` decides that
  Core 1.x promises no ABI or binary compatibility (with the rationale, what is not promised, what clients may rely on
  and the conditions for any future promise). The policy audit now also fails if ABI machinery (SOVERSION, visibility,
  export header, shared library) appears in `CMakeLists.txt`. No ABI mechanism, header, source or behavior change.
- **R10-004 — Versioning and API evolution policy (CORE-COMPAT-005..007).** `docs/compatibility/VERSIONING_POLICY.md`
  maps the compatibility classes to MAJOR/MINOR/PATCH release impact, fixes the evolution rules for enumerations,
  `ErrorCode`, virtual interfaces and constants, defines the API evolution review and states the installed-package
  version-selection rule for 1.x (same MAJOR, installed >= requested). The audit checks the release-impact table for
  consistency with the compatibility classes and the package examples against the rule. No header, source, CMake build
  or version change (R10-007 implements the package rule; R10-009 sets 1.0.0).
- **R10-005 — Deprecation and migration policy (CORE-COMPAT-008).** `docs/compatibility/DEPRECATION_POLICY.md` defines
  the lifecycle (stable, deprecated, removable, removed in a MAJOR release), the requirements for deprecating an item,
  the compatibility window and migration guidance, and `docs/compatibility/DEPRECATIONS.md` is the register (empty:
  no stable item is deprecated at 1.0.0). The audit checks the register against the public headers. No header, source
  or behavior change.
- **R10 API / Compatibility Review corrections.** Four cross-document inconsistencies found by the review are closed:
  the most severe class applies where a change matches several rows (removing a documented `noexcept` is
  incompatible); a stable item is removed only after it has been published as deprecated; the inventory class
  `deprecated` applies to a whole header only, item-level deprecation living in the register; patch releases are tagged
  `kritva-core-rMAJOR.MINOR.PATCH` (`MAJOR.MINOR.0` releases keep `kritva-core-rMAJOR.MINOR`). The compatibility audit
  checks each rule mechanically. No header, source or behavior change.
- **R10-006 — Compatibility and boundary validation harness (CORE-COMPAT-009).** `tests/compat/api_surface.snapshot` and
  `scripts/audit/check_api_surface.py` detect any change to the public declaration surface and classify it as an
  Incompatible, Review-required or Compatible candidate (`make check`, two CTests, 14 self-test cases);
  `tests/unit/api_compat_boundary_test.cpp` pins enumeration values, stable value-type properties and the shape of every
  client-implemented virtual interface at compile time. Tests and tooling only: no header, source or behavior change.
- **R10-007 — Package / install compatibility (CORE-COMPAT-010).** The CMake package version file now uses the
  same-MAJOR mode (`SameMajorVersion`) instead of the pre-1.0 same-MINOR mode: a request is accepted only for the same
  MAJOR with installed >= requested, a newer MINOR/PATCH or another MAJOR is rejected, and EXACT only accepts the
  installed version string. Validated by the installed-consumer test and by a find_package version matrix over several
  installed versions (which also detects the old mode). Build change only; no header, source or API change; the project
  version is unchanged until the release candidate. Review finding F5 (architecture-review exception to the frozen
  policy text): `EXACT` is accepted only when the requested version string equals the installed version string, as
  CMake's `EXACT` is textual; the policy example table and the audit model now say so.
- **R10-008 — Documentation, security and traceability validation (CORE-SEC-001, CORE-REL-001).** Security decisions
  SD-R10-01..07, trust-boundary, threat-model and architecture updates and the R1.0 security review record
  (`SECURITY IMPACT: DOCUMENTATION ONLY`), audited by `scripts/audit/check_security_docs.py`. Four stub API pages are
  promoted to full maintained pages written from the existing header contracts: `ERROR_CODES`, `COMPONENT`,
  `PLATFORM_ADAPTER` and `RUNTIME` (API index: 15 documents, 10 maintained, 5 stubs; decision D-INV-6: the other stubs
  and the headers without a page stay header-contract-authoritative). `API.md` sections 52-55 and `docs/README.md`
  describe the R1.0 contract. No header, source, build or behavior change.

## 0.9.0 — Capability Contract & Readiness Boundary (KF-CORE-R09)

A precise, generic contract around the existing capability mechanisms (`Capability`, `CapabilityId`, `CapabilitySet`,
provider snapshots, `PlatformRequirements` and the context binding) and their boundary with Component dependency
ordering, lifecycle, readiness and health. R0.9 adds **no production type, signature or behavior**: the production change
is the normative contract text in three capability headers. It introduces no service registry, locator, resolver,
dependency injection, discovery, readiness state, capability credential or security mechanism.

### Contract
- **Capability** is descriptive metadata about a contract (identity, name, provided-contract version), not a credential,
  token, proof of trust, state or health signal. `CapabilityId` is the only identity; the name is metadata. A
  declaration is the provider's claim; providers publish by-value snapshots.
- **CapabilitySet** is an ownership-safe value and snapshot, not a registry: at most one entry per identity, replacement
  in place (latest wins, no history), first-insertion order, identity-only lookup, only grows. An entry with an invalid
  identity is storable data, not an authoritative capability, and can never satisfy a requirement.
- **Capability version** is the version of the provided capability contract; Core never compares, orders or ranges it.
- **Provision is not requirement; matching is identity-only.** Names, versions, provider information and lookalikes are
  never consulted; evaluation is explicit, side-effect free and takes at most one snapshot; the Runtime never evaluates,
  resolves, binds, retries or recovers because of a capability.
- **Capability requirements are not Component dependencies**; capability presence never changes the dependency order.
- **Readiness** is calculated by no one in Core: a Component decides whether a prerequisite is sufficient for one of its
  own lifecycle operations and fails it with an existing error; the lifecycle keeps its eight states.

### Documentation and security
- Markdown API documentation under `docs/api/` (maintained pages for capability, platform requirements, lifecycle and the
  dependency graph; labelled stubs for unchanged domains) with a mechanical audit (`scripts/audit/check_api_docs.py`).
- Security assessment recorded: **SECURITY IMPACT: DOCUMENTATION ONLY** (decisions SD-R09-01..07 under `docs/security/`).

### Build and validation
- New requirements `CORE-CAP-004` to `CORE-CAP-011`, traced.
- A test-only capability harness (set, provider and requirement fixtures with 45 deliberately defective variants and
  reusable conformance checks), a seeded Runtime/Component readiness model, and a compile-time snapshot of the frozen
  capability/requirement/readiness boundary.
- Validated from a fresh clone with ASan/UBSan, TSan, strict warnings, GCC `-fanalyzer` and coverage.

### Known follow-ups
- clang-tidy / cppcheck / clang-format are not configured (`make lint` and `make format-check` are placeholders).
- The scheduler CPU affinity mask is 32 bits; widening it would be a separately reviewed change.
- The conformance suite's single-check mutation strictness is documented as a known gap (see R04-006).
- Nine API documentation pages for unchanged domains are labelled stubs and are replaced when their contract next changes.
- References from `CapabilitySet`, a context, reporter or provider must not outlive what they refer to (documented
  undefined behavior; non-owning by design).

## 0.8.0 — Component Configuration Foundation (KF-CORE-R08)

A precise, platform-independent contract around the existing configuration path: `Configuration`,
`ConfigurationVersion`, `Component::configure(const Configuration&)` and `RuntimeManager::configure()`. R0.8 adds no
dynamic reconfiguration, no parameter server, persistence, event or background activity, no new lifecycle state, no
new `ErrorCode` and no change to `Component`, `RuntimeManager` or `ComponentContext`. R0.8 adds **no production type,
signature or behavior**: the production change is the normative contract text in two configuration headers.

### Contract
- **Lifecycle eligibility:** `configure()` is valid only from `UNKNOWN` and `STOPPED`; from `READY`, `RUNNING` and `FAULT`
  it fails with `INVALID_STATE` and has no other effect. A successful or rejected `configure()` never changes the
  lifecycle state; `RuntimeManager::configure()` follows the same rule and never enters `FAULT`. There is no
  `CONFIGURED`/`RECONFIGURING` state and no `reconfigure()`, `set_parameter()`, `get_parameter()` or `configuration()`.
- **Ownership:** the caller owns the `Configuration` (const reference, valid only for the call); a conforming component
  copies what it keeps and retains no address, reference or pointer into it; Core stores and caches nothing and the
  Runtime forwards the caller's own object.
- **Atomic application:** all-or-nothing; on any failure the previously accepted configuration (or the initial state) is
  unchanged and the lifecycle state is unchanged. There is no cross-component transaction or Runtime rollback.
- **Validation boundary:** Core owns structural validation (`Configuration::validate()`, one invariant enforced at
  `set()`); the component owns semantic validation. Errors use the existing codes: `INVALID_STATE`, `INVALID_ARGUMENT`,
  `CONFIGURATION_ERROR`, returned unchanged by the Runtime.
- **`ConfigurationVersion`** is the schema/contract compatibility version (an alias of `Version`), not a revision,
  counter, transaction id or history; compatibility is the component's policy.
- **Runtime forwarding:** the same caller object reaches every component exactly once in dependency order, stopping at
  the first failure with that component's `Error` unchanged, no retry and no rollback, whether or not the topology is
  fixed; configuration is independent of Status, Health, `FAULT`, `ComponentContext` and the platform.

### Build and validation
- New requirements `CORE-CFG-004` to `CORE-CFG-013`, traced.
- A test-only configuration harness (a contract-following component with 22 deliberately broken variants, reusable
  contract and Runtime-forwarding checks), a seeded Runtime differential (200 seeds) and a compile-time snapshot of the
  frozen configuration boundary that detects any signature, enumerator or reconfiguration/revision drift.
- Validated from a fresh clone with ASan/UBSan, TSan, strict warnings, GCC `-fanalyzer` and coverage.

### Known follow-ups
- clang-tidy / cppcheck / clang-format are not configured (`make lint` and `make format-check` are placeholders).
- The scheduler CPU affinity mask is 32 bits; widening it would be a separately reviewed change.
- The conformance suite's single-check mutation strictness is documented as a known gap (see R04-006).
- A context, reporter, statistics provider or retained configuration pointer must not outlive what it refers to
  (documented undefined behavior; they are non-owning by design).

## 0.7.0 — Component Operational Foundation (KF-CORE-R07)

A narrow, platform-independent way to observe a Component's operational information and to report its occurrences,
built on the existing `Status`, `Health`, `Statistics` and `Event` types and on the unchanged R0.3 runtime and R0.6
component context. R0.7 adds no operational state machine, no event bus, queue, broker or dispatcher, no telemetry or
logging backend, no Runtime polling and no health-driven recovery, retry or restart. All R0.7 production API is
additive: three new public headers and no change to `src/`.

### Observation
- `runtime::observe()` and `runtime::ComponentObservation` (`runtime/component_observation.hpp`): a read-only, detached
  value holding the component's id, lifecycle state, `Status`, `Health` and an optional `Statistics` snapshot, produced
  from the component's own accessors in a documented order. The Component is authoritative: Core keeps no mirror or
  cache. There is no cross-property atomic snapshot, and purity of the accessors is a contract on conforming
  implementations.
- `Status`, `Health` and lifecycle are independent value snapshots: any combination is legal and passed on unchanged,
  and Health is information only (never a recovery trigger and independent of a Runtime FAULT).
- `runtime::IComponentStatistics` (`runtime/component_statistics.hpp`): an **optional**, Component-owned statistics
  provider that is not a base of `Component` (no `statistics()` is added to it, no RTTI is used). Values pass through
  unchanged; the Runtime's own statistics remain distinct.

### Events
- `runtime::IEventSink` (integrator-owned) and `runtime::ComponentEventReporter` (`runtime/component_events.hpp`): a
  copyable value of two non-owning pointers, immutable after construction. `report()` stamps a zero `source_id` with the
  component's id, forwards a matching one unchanged, rejects a mismatching one with `INVALID_ARGUMENT` without calling
  the sink, calls the sink exactly once synchronously and returns its `Result` unchanged. Nothing is buffered, retried,
  queued or dispatched, and an Event never commands the Runtime. The sink must outlive every reporter.

### Runtime boundary
- The Runtime has no observation API and never reads Status, Health, a statistics provider or a sink; replaying seeded
  Runtime scenarios with and without operational activity gives identical results, states, faults, statistics and
  invocation traces.

### Build and validation
- New requirements `CORE-OPS-001` to `CORE-OPS-010`, traced.
- A test-only operational harness (recording sink, scripted operational component, statistics provider, observer and
  runtime probe) and reusable conformance checks that fail for deliberately broken implementations.
- Validated from a fresh clone with ASan/UBSan, TSan, strict warnings, GCC `-fanalyzer` and coverage.

### Known follow-ups
- clang-tidy / cppcheck / clang-format are not configured (`make lint` and `make format-check` are placeholders).
- The scheduler CPU affinity mask is 32 bits; widening it would be a separately reviewed change.
- The conformance suite's single-check mutation strictness is documented as a known gap (see R04-006).
- A context, reporter or statistics provider must not outlive what it refers to (documented undefined behavior; they
  are non-owning by design).

## 0.6.0 — Component Execution Context (KF-CORE-R06)

An explicit, deterministic, non-owning execution context for integrator-written Components, on top of the unchanged
R0.3 runtime and the R0.4/R0.5 platform contracts. R0.6 adds no service registry or locator, no automatic injection,
no Component-to-Component access, no concrete platform and no thread, executor or background execution. All R0.6
production API is additive: one new public header.

### Component context
- `runtime::ComponentContext` (`runtime/component_context.hpp`): a copyable value of exactly two non-owning
  pointers, the component's immutable `ComponentInfo` and the R0.5 `PlatformContext`. It is **immutable after
  construction** (no setter, reset or rebinding; not assignable), unbound by default, and a temporary identity or
  component is refused at compile time. It owns nothing; copying neither extends a lifetime nor transfers ownership.
- A closed, typed, side-effect-free access surface: identity, the R0.5 view by const reference, `require_scheduler()`,
  `require_clock()`, `require_timer()`, `require_watchdog()`, `supports()`, `has_capability()`, `attribute()`,
  `evaluate()` and `check_required()`. There is no generic or by-name access and no path to the Runtime, registry,
  another component, configuration, statistics, health or the raw adapter.
- Error attribution: when the context is bound the Core availability error (`UNSUPPORTED`) carries the component as its
  source (code, severity, timestamp and message are R0.5's), so a component can return it directly; `attribute()`
  replaces only the `source` of an `Error`; platform service errors are never touched.
- Construction-time injection only: the Runtime never creates, stores, passes or probes a context, and `Component`
  and `RuntimeManager` are unchanged. Requirement binding applies the R0.5 identity-based requirement model; the
  context stores no requirements.

### Build and validation
- New requirements `CORE-CTX-001` to `CORE-CTX-007`, traced.
- A test-only reference context component (scripted plans through a context), reusable context contract checks, and a
  Runtime/component integration suite proving that a platform failure reaching the Runtime through a context is exactly
  an ordinary component failure (72 service-method, attempt and error-code cases, full invocation traces), and that the
  Runtime is identical whatever components do with their context.
- Validated from a fresh clone with ASan/UBSan, TSan, strict warnings, GCC `-fanalyzer` and 99% line coverage.

### Known follow-ups
- clang-tidy / cppcheck / clang-format are not configured (`make lint` and `make format-check` are placeholders).
- The scheduler CPU affinity mask is 32 bits; widening it would be a separately reviewed change.
- The conformance suite's single-check mutation strictness is documented as a known gap (see R04-006).
- A context (like `PlatformContext`) must not outlive what it refers to (documented undefined behavior; the context is
  non-owning by design).

## 0.5.0 — Platform Runtime Integration Foundation (KF-CORE-R05)

A controlled, platform-independent way for integrator-written code to consume externally owned platform services,
on top of the unchanged R0.4 contracts and R0.3 runtime. R0.5 does not implement a concrete Linux, PREEMPT_RT, RTOS,
MCU, vendor, Nexus or Edge platform, adds no service registry or locator, and adds no thread, executor or background
execution. All R0.5 production API is additive.

### Platform integration
- `platform::PlatformContext` (`platform/context.hpp`): a small, copyable, non-owning view over one
  `IPlatformAdapter` (nullable, so `RuntimeManager::platform()` can be passed directly). It owns nothing, caches
  nothing and holds one pointer; copying it neither extends the adapter's lifetime nor transfers ownership.
  Service and capability queries forward to the adapter; capability identity alone decides.
- Explicit consumption: `require_scheduler()`, `require_clock()`, `require_timer()` and `require_watchdog()` return
  the adapter-owned service or `UNSUPPORTED`; they only query. Platform service errors are never translated.
- `platform/requirements.hpp`: declarative `PlatformRequirements` (required/optional services and capabilities,
  duplicates rejected by identity, atomically), a structured `PlatformRequirementReport`, `evaluate()` and
  `check_required()`; no platform name or version is ever consulted.
- Runtime/platform lifecycle separation (contract text and tests, no behavior change): the Runtime never starts,
  stops, ticks, reads or recovers platform services and is unaffected by anything the platform does; a platform
  failure becomes a Runtime failure only through an integrator-written component, as an ordinary component failure.

### Build and validation
- New requirements `CORE-PLAT-012` to `CORE-PLAT-018`, traced. The audit also forbids test-only support in
  production sources, the production target and the install rules; a CTest compiles every production translation
  unit with only `include/` on the include path.
- A test-only reference platform (selectable services and capabilities, deterministic atomic fault injection, call
  logs, controllable time, lifetime observation) and a Runtime/platform integration suite that proves a platform
  failure is exactly an ordinary component failure for every service method, attempt and error code, and that the
  Runtime is identical with and without a platform.
- Validated from a fresh clone with ASan/UBSan, TSan, strict warnings, GCC `-fanalyzer` and 98% line coverage.

### Known follow-ups
- clang-tidy / cppcheck / clang-format are not configured (`make lint` and `make format-check` are placeholders).
- The scheduler CPU affinity mask is 32 bits; widening it would be a separately reviewed change.
- The conformance suite's single-check mutation strictness is documented as a known gap (see R04-006).
- A `PlatformContext` must not outlive its adapter (documented undefined behavior; the context is non-owning by design).

## 0.4.0 — Platform Abstraction (KF-CORE-R04)

Platform contracts and integration boundaries on top of the unchanged R0.3 runtime. R0.4 does not implement a
concrete Linux, RTOS, MCU, vendor, Nexus or Edge platform adapter, and adds no thread, executor or background
execution.

### Platform contracts
- `Callback` (`types/callback.hpp`): function plus opaque, non-owning, caller-owned context. Platform boundary
  rules (`platform/boundary.hpp`): adapters live outside Core, the integrator owns adapters and services, no
  singleton or service locator, failures through `Result`/`Error` with defined meanings, atomic failure,
  adapter-defined thread safety, no real-time guarantee.
- `platform::IScheduler` hardened (task ids, atomic creation, idempotent start and stop, no entry after stop,
  adapter-defined priority, affinity and capacity). Signatures unchanged; the 32-bit affinity mask is a
  documented limitation.
- **Breaking:** `time::ITimer::start(Duration)` is now `start(Duration period, TimerMode mode, Callback
  callback)` (`ONE_SHOT`/`PERIODIC`); synchronous idempotent `stop()`; no clock domain on timers. `time::IClock`
  remains canonical and `platform::IClock` remains an alias.
- `platform::IWatchdog` hardened (STOPPED/RUNNING, `start`, `kick`, `stop` semantics; expiry is
  adapter-defined and never triggers Runtime recovery). Signatures unchanged.
- `platform::IPlatformAdapter`, `PlatformInfo`, `PlatformService`: identity, service discovery (non-owning
  pointers, `nullptr` meaning unsupported, non-virtual `supports()`) and capability snapshot.

### Runtime
- Additive, optional `RuntimeManager::attach_platform()` and `platform()`: setup-only, non-owning, never
  replaces, never probes; the Runtime never calls the adapter, so behavior is identical with and without one
  (proven by a differential test). No R0.3 signature or semantic changed.

### Build and validation
- New requirements `CORE-PLAT-004` to `CORE-PLAT-011`, traced; the audit also forbids operating-system and
  vendor headers in production sources. Public-header self-containment is checked by the build.
- Reusable platform conformance suite in `tests/platform/` for future external adapters, validated against
  conforming adapters under different adapter policies and 69 deliberately faulty doubles.
- Validated from a fresh clone with ASan/UBSan, TSan, strict warnings, GCC `-fanalyzer` and 98% line coverage.

### Known follow-ups
- clang-tidy / cppcheck / clang-format are not configured (`make lint` and `make format-check` are
  placeholders).
- The scheduler CPU affinity mask is 32 bits; widening it would be a separately reviewed change.
- The conformance suite's single-check mutation strictness is documented as a known gap (see R04-006).

## 0.3.0 — Runtime Foundation (KF-CORE-R03)

Platform-independent, synchronous runtime foundation on top of the R0.2 contracts. No scheduler, executor,
threads, platform implementation or logging backend was added.

### Runtime
- `runtime::Component` now has an immutable identity and metadata (`ComponentId`, `ComponentInfo`), a
  documented lifecycle contract reusing the Core lifecycle table, attributable errors and a non-owning
  ownership model. **Breaking:** a component must be constructed with a `ComponentInfo`.
- `ComponentRegistry`: deterministic, non-owning registry keyed by `ComponentId`; duplicates rejected;
  enumeration in ascending `ComponentId` order.
- `DependencyGraph`: dependencies by `ComponentId`; self, duplicate and cycle-closing edges rejected so the
  graph is always acyclic; deterministic dependency order with a lowest-`ComponentId` tie-break.
- `RuntimeManager`: concrete implementation of the unchanged `runtime::Runtime` interface. Topology is
  validated and fixed by the first successful `initialize()`. `configure`, `initialize` and `start` run in
  dependency order, `stop` and `shutdown` in reverse; the first failing component ends the sequence and its
  own error is returned unchanged; a failed initialize, start or stop moves the runtime to `FAULT`;
  `reset()` is the only, explicit, caller-driven recovery (two reverse-order cleanup passes, ends in
  `STOPPED`, never retries the failed operation); the runtime tracks per-component progress itself and owns a
  `Statistics`. No automatic retry, health-driven recovery or background activity.

### Build and validation
- The library installs as a CMake package (`find_package(kritva_core 0.3)`, `kritva_core::kritva_core`).
- New requirements `CORE-RT-003` to `CORE-RT-010`, traced; the traceability audit now also checks version
  consistency and the absence of threading/logging headers in production sources.
- New unit, contract and integration tests, including a seeded model-based test; validated from a fresh clone
  with ASan/UBSan, TSan, strict warnings, GCC `-fanalyzer` and 98% line coverage.

### Known follow-ups
- clang-tidy / cppcheck / clang-format are not configured (`make lint` and `make format-check` are
  placeholders).

## 0.2.0 — Core Contract Hardening (KF-CORE-R02)

Contract-hardening release of the Kritva Core foundation. No Runtime Manager,
platform implementation, or new top-level domain was added.

### Contracts
- `Result<T>` / `Result<void>`: explicit success/failure semantics, documented
  copy/move behavior, and a `failure()` precondition (`ErrorCode::NONE` is
  rejected; asserted in debug builds).
- `Status` / `StatusCode`: self-contained headers with documented construction,
  mutability, allocation, and thread-safety.
- Statistics: `Counter` (wraps modulo 2^64), `Gauge` (stored as-is), and the
  `Statistics` aggregate documented, including field meanings and units.
- Scheduler (`platform::IScheduler`): `TaskConfig` field semantics, entry and
  context lifetime, create/start/stop behavior, `TaskId` rules, and error
  mapping. Contract only; adapters own platform policy.
- Clock: `time::IClock` is the canonical clock contract with fixed clock
  domains; `Timestamp` has no ordering or subtraction across domains.
  `platform::IClock` remains a compatibility alias of the same type.

### Quality
- Requirement/API/test traceability closed: all referenced IDs defined, process
  requirements traced, and `make traceability-check` added to `make check`.
- New `kritva_core_foundation_contract` test, including an exhaustive 8x8
  lifecycle transition matrix; reusable `IScheduler` conformance checks.
- Validated from a fresh clone: ASan/UBSan, TSan, strict warnings, GCC
  `-fanalyzer`, 98% line coverage, 17/17 tests.

### Documentation and build
- Lifecycle transition table documented in `ARCHITECTURE.md`.
- `make coverage` now works from a fresh clone.

### Known follow-ups
- clang-tidy / cppcheck / clang-format are not configured (`make lint` and
  `make format-check` are placeholders).

## 0.2.0-proposed
- Freeze Core/platform boundary.
- Add runtime, messaging, time and platform contracts.
- Replace header-only CMake target with compiled library.
- Add lifecycle validation and initial contract tests.
- Add machine-readable architecture manifest.
