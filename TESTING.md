# Kritva Core Testing

## 1. Purpose

Testing validates that Kritva Core implements documented requirements and public contracts.

## 2. Test Levels

```text
Unit Test → Contract Test → Integration Test → System Validation
```

R0.2 focused on unit and contract testing. R0.3 adds runtime integration tests (`tests/integration/`) that exercise Component, ComponentRegistry, DependencyGraph and RuntimeManager together through public APIs, and an install-and-consume test (`tests/install/`). R0.6 adds component context tests (`tests/unit/component_context_*_test.cpp`, `reference_context_test.cpp`), the Runtime/component context integration test (`tests/integration/component_context_integration_test.cpp`) and a test-only context harness (`tests/runtime/`, `tests/platform/context_conformance.hpp`). R0.5 adds platform integration tests (`tests/unit/platform_context_test.cpp`, `platform_requirements_test.cpp`, `platform_service_test.cpp`, `runtime_platform_lifecycle_test.cpp`, `reference_platform_test.cpp`), the Runtime/platform integration test (`tests/integration/runtime_platform_integration_test.cpp`), a test-only reference platform and a production-isolation CTest. R0.4 adds platform contract tests (`tests/unit/*_contract_test.cpp`, `tests/unit/platform_adapter_test.cpp`) built on reference test doubles (`tests/contract/reference_*.hpp`), the reusable platform conformance suite (`tests/platform/`, see below) and the Runtime-platform differential test (`tests/integration/runtime_platform_test.cpp`).

## 3. Unit Tests

Validate individual Core types and behaviors: IDs, versions, time, lifecycle, status, health, statistics, errors, Result, events, capabilities, and configuration.

## 4. Contract Tests

Contract tests consume public headers from `include/kritva/core/` and verify documented behavior rather than implementation details.

### Platform conformance suite (R0.4)

`tests/platform/` is a reusable, header-only conformance suite for platform adapters (CORE-PLAT-009). A future external adapter includes `tests/platform/adapter_conformance.hpp` (or one service header), builds an `Environment` whose `let_time_pass` sleeps or advances its fake clock, constructs a fresh service or adapter, and runs `check_scheduler`, `check_clock`, `check_timer`, `check_watchdog` or `check_platform_adapter`; failures are collected in a `Report`. The suite uses only public Core headers and the standard library, needs no hardware, network or vendor SDK, and checks only mandatory Core semantics: choices the contracts leave to the adapter are accepted in every permitted form and a feature an adapter cannot provide is a recorded skip, not a failure. It cannot observe a hardware watchdog's expiry action or timing accuracy. `tests/unit/platform_conformance_test.cpp` validates the suite itself: it must pass for the reference adapters under different adapter policies and reject deliberately faulty scheduler, timer, watchdog, clock and adapter doubles. The reference doubles in `tests/contract/` are intentionally not `final`: conformance and mutation tests derive faulty variants from them to inject contract-violating or adapter-defined behavior. Each check must be given a fresh service or adapter, so state left by one service's checks cannot contaminate the next. The suite's own mutation analysis has two levels: level 1 (deliberately faulty doubles are rejected) is the contract evidence; level 2 (neutralizing each individual check) is a known strictness gap, because many checks overlap, and the suite is not claimed to be 100% mutation complete.

### Reference platform and isolation (R0.5)

`tests/platform/reference_platform.hpp` is a test-only, hardware-free reference platform (CORE-PLAT-016). `ReferencePlatform` implements only the public `IPlatformAdapter`, `IScheduler`, `time::IClock`, `time::ITimer` and `IWatchdog` contracts on top of the doubles in `tests/contract/`, and adds controls a real platform never offers: selectable services and capabilities (fixed at construction), deterministic fault injection per service method (the Nth call or every call, atomic, counted and logged), an ordered log of service calls, timer callbacks and task entries, a count of queries made to the adapter, a controllable clock, explicit time advancement (nothing advances by itself: no thread, no loop, no real time), a `LifetimeProbe`, and a conformance `Environment`. It is test support only and is never compiled into, or installed with, the production library: the repository audit and the CTest `kritva_core_test_isolation` (production code includes nothing from `tests/`, every production translation unit compiles with only `include/` on the include path, the production target lists no test source, no `install()` rule installs test support) enforce this.

### Runtime and platform integration tests (R0.5)

`tests/integration/runtime_platform_integration_test.cpp` (CORE-PLAT-017) drives the Runtime with integrator-written components that use scheduler, clock, timer and watchdog services through a `PlatformContext` on the test-only reference platform, through public APIs only. Its central proof is equivalence: a platform failure injected at any service method, on any attempt and with any code must look to the Runtime exactly like a plain component failure in the same place. It also covers service availability for every combination, requirement gating, a seeded differential model with and without a platform (every platform method failing), fault/reset/recovery, statistics, watchdog expiry and callback independence, attachment rules and lifetime. `tests/integration/runtime_scenarios.hpp` provides the seeded scenarios.

### Component context harness (R0.6)

`tests/runtime/reference_context_component.hpp` and `tests/platform/context_conformance.hpp` (CORE-CTX-005) are test-only support for `ComponentContext`. `ReferenceContextComponent` is a conforming Component that holds a context built from its own identity and runs scripted per-operation plans of steps through it (typed service queries, service use, requirement checks, capability queries), records every executed step, and observes its own destruction; `check_component_context()` verifies the context contract (identity, platform view, typed queries, identity-only capability matching, attribution, requirement binding equal to R0.5, determinism) for one context over its adapter and is reusable for any context. Fault injection, call logs, adapter-query counts and lifetime probes come from the R0.5 reference platform. The harness never enters production code: the audit and `kritva_core_test_isolation` fail on any production include of it. Structural contract facts (shape, immutability, the closed access surface, no Runtime or Component members) are enforced by the unit tests of each task, and mutation testing of the production header is run against both.

R0.7 adds operational contract tests (`tests/unit/component_observation_test.cpp`, `component_status_health_test.cpp`, `component_events_test.cpp`, `component_statistics_test.cpp`) and a test-only operational harness (CORE-OPS-009): `tests/runtime/reference_operational.hpp` (`RecordingEventSink`, `ReferenceStatisticsProvider`, `ReferenceOperationalComponent` with scripted Status/Health/statistics/events at exact lifecycle points, `RecordingObserver`, `RuntimeProbe`) and the reusable checks `status_health_conformance.hpp`, `statistics_conformance.hpp` and `operational_conformance.hpp` (`check_status_health_independence`, `check_statistics_provider`, `check_event_reporter`), each shown to fail for deliberately broken variants (`tests/unit/reference_operational_test.cpp`). The harness never enters production code; the audit and `kritva_core_test_isolation` fail on any production include of it. The Runtime/operational integration test (`tests/integration/component_operational_integration_test.cpp`, CORE-OPS-007) replays seeded Runtime scenarios with and without observation, reporting, worst/best Status, Health and statistics and a failing sink, and requires identical results, states, faults, statistics and traces.

R0.8 adds configuration contract tests (`tests/unit/component_configuration_test.cpp`, `configuration_ownership_test.cpp`, `configuration_validation_test.cpp`) and a test-only configuration harness (CORE-CFG-012): `tests/runtime/reference_configuration.hpp` (`ReferenceConfigurableComponent` with staged all-or-nothing application, one-shot failure injection at three stages, test-only applied-state observation and a call log, plus a menu of deliberately broken `Defect`s) and `tests/runtime/configuration_conformance.hpp` (`check_configuration_contract`, `check_runtime_forwarding`), each shown to fail for every broken variant by the clause written for it (`tests/unit/reference_configuration_test.cpp`). The harness never enters production code; the audit and `kritva_core_test_isolation` fail on any production include of it. The Runtime/configuration integration test (`tests/integration/component_configuration_integration_test.cpp`, CORE-CFG-009 and CORE-CFG-010) replays seeded Runtime scenarios with plain and with configuration-aware components and checks, for every configure step, the forwarding order, exactly-once delivery of the caller's own object, stop at the first failure, no retry and no rollback, together with failure isolation from the Runtime state, Status, Health, ComponentContext and the platform. A compile-time snapshot of the frozen boundary (`tests/unit/configuration_boundary_test.cpp`, CORE-CFG-013) pins every signature, enumerator value and shape the configuration contract governs and detects any reconfiguration or revision member by name; the install consumer exercises the configuration contract against the installed package.

R0.9 adds capability contract tests (`tests/unit/capability_contract_test.cpp`, `capability_set_contract_test.cpp`, `capability_requirement_boundary_test.cpp`) and a test-only capability harness (CORE-CAP-010): `tests/runtime/reference_capability.hpp` (abstract set, provider and requirement fixtures; the real implementations wrapped; a conforming `ReferenceCapabilityProvider`; independent deliberately defective implementations) and the reusable checks in `tests/runtime/capability_conformance.hpp` (`check_set_contract`, `check_provider_contract`, `check_requirement_contract` against an independent identity oracle), each shown to fail for every defect by the clause written for it (`tests/unit/reference_capability_test.cpp`). The harness needs no platform-specific code and never enters production code; the audit and `kritva_core_test_isolation` fail on any production include of it. The capability readiness integration test (`tests/integration/capability_readiness_integration_test.cpp`, CORE-CAP-009) runs consumer components that check their own prerequisite inside a lifecycle operation through a seeded model (200 seeds, with a vacuity guard) and proves that the Runtime never evaluates, resolves, retries or recovers because of a capability and that capability presence never changes the dependency order. R09-006 adds the API documentation audit (`scripts/audit/check_api_docs.py`, run by `make check` and by the CTests `kritva_core_api_docs_audit` and `kritva_core_api_docs_audit_self_test`, the latter proving the audit detects ten deliberate defects) and the compile-time capability boundary snapshot (`tests/unit/capability_boundary_test.cpp`, CORE-CAP-011).

### Component context integration tests (R0.6)

`tests/integration/component_context_integration_test.cpp` (CORE-CTX-006) drives the Runtime with reference components that run scripted plans through their `ComponentContext` on the test-only reference platform, through public APIs only. Its central proof is equivalence: a platform failure injected at any service method, on any attempt and with any code, reaching the Runtime through a component's context, must look to the Runtime exactly like a plain component failure in the same place, with the failing component as the source. It also covers availability for every service combination, requirement gating through contexts against an independent oracle, a seeded differential model with and without components that use their context (every platform method failing), fault/reset/recovery, statistics, source attribution in every chain position, watchdog and callback independence, and ownership.

## 5. Required Categories

Each applicable API should test normal behavior, boundary conditions, invalid input, failure behavior, recovery behavior, compatibility assumptions, and thread-safety assumptions where applicable.

## 6. Real-Time Testing

Where an API may be used in real-time paths, explicitly consider allocation, blocking, synchronization, latency, bounded execution, and lock contention. Functional tests alone do not establish hard real-time suitability.

## 7. Build Validation

```bash
cmake --preset debug
cmake --build --preset debug
ctest --test-dir build/debug --output-on-failure
```

## 8. Formatting

Use the repository `.clang-format`. Limit formatting changes to affected code unless a dedicated formatting change is intended.

## 9. Traceability

Map test cases to requirement IDs where practical. `make traceability-check` audits the chain (REQUIREMENTS.md → header → implementation → test) and fails on undefined, duplicate, untraced, or dangling requirement IDs.

Example:

```text
CORE-LIF-001
    ↓
lifecycle_state.hpp
    ↓
lifecycle_test.cpp
```

## 9a. Public API Inventory Audit (R1.0)

`scripts/audit/check_api_inventory.py` (run by `make check` and the CTests `kritva_core_api_inventory_audit` and `kritva_core_api_inventory_audit_self_test`) checks `docs/compatibility/API_INVENTORY.md` against the installed headers: every installed header listed exactly once, every listed header present, valid stability classes and flags, documentation references resolving to pages listed in `docs/api/API_INDEX.md` with the stated status, the Enum, Virt and Thr flags consistent with the header text, and a header whose class is not `stable` saying so in a `// Stability: <class>` comment that matches its inventory class (CORE-COMPAT-001). The self-test injects eighteen deliberate defects and requires each to be reported. The audit checks structure and references only; it does not judge what a stability class means.

## 9b. Compatibility Policy Audit (R1.0)

`scripts/audit/check_compat_policy.py` (run by `make check` and the CTests `kritva_core_compat_policy_audit` and `kritva_core_compat_policy_audit_self_test`) checks the pages under `docs/compatibility/`: required sections present, every header, document and requirement identifier named in backticks exists, each classification table holds only valid classes with every class present in the source and semantic sections, and the policy is linked from `docs/api/README.md` and `docs/api/API_GUIDELINES.md` (CORE-COMPAT-002, CORE-COMPAT-003). The audit also covers `ABI_POLICY.md` (CORE-COMPAT-004) and fails if `CMakeLists.txt` introduces ABI machinery (`SOVERSION`, visibility settings, an export-header generator or a shared library target). It also covers `VERSIONING_POLICY.md` (CORE-COMPAT-005..007): the release-impact table must be consistent with the compatibility classes (no incompatible change below MAJOR, no review-required change as PATCH, no compatible change as MAJOR) and the package version-selection examples must agree with the stated rule. It also covers `DEPRECATION_POLICY.md` and the deprecation register `DEPRECATIONS.md` (CORE-COMPAT-008): every `[[deprecated]]` in the public headers must be registered, every registered item deprecated in its header, rows complete and the earliest removal a later MAJOR release. The self-test injects deprecated markers into a copy of the headers and injects thirty-six deliberate defects in all, including the cross-policy rules frozen by the R1.0 API / Compatibility Review (most severe class applies, removal only after deprecation, header-level versus item-level deprecation, MAJOR.MINOR.0 versus patch tag naming). The audit checks structure and references only; whether a classification is right is architecture review.

## 9c. API Compatibility Boundary (R1.0)

`scripts/audit/check_api_surface.py` (`make check`, CTests `kritva_core_api_surface_audit` and `kritva_core_api_surface_audit_self_test`) compares the ordered public and protected declarations of every installed header with `tests/compat/api_surface.snapshot` and reports each difference as an Incompatible, Review-required or Compatible *candidate*; comments, function bodies, private members and whitespace are ignored. The snapshot is regenerated only deliberately (`make api-surface-update`) as part of a change that passed the evolution review of `docs/compatibility/VERSIONING_POLICY.md`, and the regenerated snapshot is part of that reviewed change. `tests/unit/api_compat_boundary_test.cpp` (CTest `kritva_core_api_compat_boundary`) pins the underlying type and value of every public enumerator (exhaustive switches fail the strict build when one is added), the type properties of the stable value types and the exact pure-virtual set of every client-implemented interface (CORE-COMPAT-009). Neither is a production component.

## 9d. Package Version Selection (R1.0)

`tests/install/run_install_test.cmake` (CTest `kritva_core_install_consumer`) installs the package and checks version requests derived from the project version against the installed package: the major, `major.0`, `major.minor` and the full version are accepted; a newer patch, a newer minor and the next and previous major are refused; `EXACT` accepts only the full installed version string. `tests/install/package_version_matrix.cmake` (CTests `kritva_core_package_version_matrix` and `kritva_core_package_version_matrix_detects_minor_mode`) generates a package prefix with the project's own compatibility mode for several installed versions, runs `find_package` for every request with and without `EXACT` and compares each result with a model of the rule in `docs/compatibility/VERSIONING_POLICY.md` (CORE-COMPAT-010); the second test proves the matrix detects the old same-minor behavior. The policy audit fails if the package mode is not `SameMajorVersion`.

## 9e. Security Documentation Audit (R1.0, extended for KF-CORE-R11)

`scripts/audit/check_security_docs.py` (`make check`, CTests `kritva_core_security_docs_audit` and `kritva_core_security_docs_audit_self_test`) checks that the four security documents exist, that the SD-R10 decisions are unique, contiguous and referenced by the threat model, that the architecture document and `planning/milestones/KF-CORE-R10/R10_SECURITY_REVIEW.md` record the R1.0 classification, and that every accepted R1.0 task record carries exactly one valid `SECURITY IMPACT` classification (CORE-SEC-001). It validates that the classification is recorded consistently, never whether the engineering judgment is right. For KF-CORE-R11 it checks the SD-R11 decisions in the same way, the R11 classification, that `planning/milestones/KF-CORE-R11/R11_SECURITY_REVIEW.md` is classified for architecture review, and that every row of the evidence table in the R11 task manifest carries exactly one classification (CORE-SEC-002). The self-test injects seventeen deliberate defects.

## 9f. Security Contract Tests and Vectors (KF-CORE-R11)

`tests/unit/permission_id_test.cpp`, `identity_assertion_test.cpp`, `verification_test.cpp` and `identity_verifier_test.cpp` test the security contract types. `tests/security/reference_verifier.hpp` is a test-only verifier that compares bytes; it is not a security mechanism.

`tests/security/vectors/identity-assertion-vectors.json` holds the language-neutral test vectors of `docs/security/IDENTITY_ASSERTION_SPECIFICATION.md` (CORE-SECIF-007). Two checks keep the specification's data and the C++ types in step. `tests/contract/identity_vectors_test.cpp` decodes every vector with a test-only JSON reader, runs it through the C++ contract, requires a vector for every outcome, every principal kind and the operational failure, and compares the schema's names, limits and version with the headers. `scripts/audit/check_security_vectors.py` (`make security-vectors-check`, in `make preflight` and the `status-report` workflow) requires the schema to be valid Draft 2020-12 and to accept or reject each vector as the vector says.

## 10. Completion Criteria

A feature is complete only after requirement coverage, API documentation, implementation, relevant tests, successful build/test, and final diff review.
