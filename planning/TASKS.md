# Kritva Core — Master Task Register

R0.2 through R0.9 are recorded as released historical milestones. R1.0 is released as well (`kritva-core-r1.0`).

## KF-CORE-M0 — V2-M0 Governance Task

Baselined in kritva-program v11 (D-117). No credit until owner acceptance, a central approval and CI evidence.

| ID | Task | Primary Area | Status | Primary Commit |
|---|---|---|---|---|
| KF-CORE-M0-001 | Core engineering contract and version pin | docs/development | ACCEPTED (owner accepted 2026-11-08; contract and pin merged, D-113; contract-pin-check PASS on `0b30a99`; central approval pending) | n/a (docs and CI already merged) |

## KF-CORE-R05 — Platform Runtime Integration Foundation

| ID | Task | Primary Area | Status | Primary Commit |
|---|---|---|---|---|
| KF-CORE-R05-001 | Platform Context & Service Access Model | platform/context | ACCEPTED | `feat(core): add platform context` |
| KF-CORE-R05-002 | Platform Service Requirement Model | platform/requirements | ACCEPTED | `feat(core): define platform service requirements` |
| KF-CORE-R05-003 | Explicit Platform Service Consumption | platform/services | ACCEPTED | `feat(core): define explicit platform service consumption` |
| KF-CORE-R05-004 | Runtime–Platform Lifecycle Boundary | runtime/platform | ACCEPTED | `feat(core): preserve runtime platform lifecycle boundary` |
| KF-CORE-R05-005 | Reference Platform Integration | tests/platform | ACCEPTED | `test(core): add platform integration reference harness` |
| KF-CORE-R05-006 | Platform Integration & Runtime Tests | tests/integration | ACCEPTED | `test(core): add platform runtime integration tests` |
| KF-CORE-R05-007 | Full R0.5 Validation | integration/validation | ACCEPTED | `test(core): complete R0.5 validation` |

## R05 Dependency Graph

```text
R05-001
   ↓
R05-002
   ↓
R05-003
   ↓
R05-004
   ↓
R05 Platform API Review
   ↓
R05-005
   ↓
R05-006
   ↓
R05 Platform Integration Freeze
   ↓
R05-007
   ↓
R05 Release Gate
```

## KF-CORE-R06 — Component Execution Context

| ID | Task | Primary Area | Status | Est. Effort |
|---|---|---|---|---:|
| KF-CORE-R06-001 | Component Execution Context & Ownership Model | context | ACCEPTED | 3–4 ED |
| KF-CORE-R06-002 | Operational Context Services & Access Policy | context/services | ACCEPTED | 3–4 ED |
| KF-CORE-R06-003 | Context Injection Without Runtime Lifecycle Change | runtime/component | ACCEPTED | 3–4 ED |
| KF-CORE-R06-004 | Context Requirements & Capability Binding | context/requirements | ACCEPTED | 2–3 ED |
| R06 Component API Review | Freeze public context/API | architecture | PASS / FROZEN | 1 ED |
| KF-CORE-R06-005 | Reference Context Harness & Contract Tests | tests/context | ACCEPTED | 3–4 ED |
| KF-CORE-R06-006 | Runtime/Component Context Integration Tests | tests/integration | ACCEPTED | 3–4 ED |
| R06 Integration Freeze | Freeze production behavior | architecture | PASS / HONORED | 0.5 ED |
| KF-CORE-R06-007 | Full R0.6 Validation | integration/validation | ACCEPTED | 2–3 ED |
| R06 Release Gate | Release 0.6.0 | release | PASS / RELEASED | 1 ED |

## R06 Dependency Graph

```text
R06-001
   ↓
R06-002
   ↓
R06-003
   ↓
R06-004
   ↓
R06 Component API Review
   ↓
R06-005
   ↓
R06-006
   ↓
R06 Integration Freeze
   ↓
R06-007
   ↓
R06 Release Gate
```


## KF-CORE-R07 — Component Operational Foundation (Architecture Confirmed)

| ID | Task | Primary Area | Status | Est. Effort |
|---|---|---|---|---:|
| R07 Design Consult | Operational model and architectural boundary | architecture | APPROVED | 2–3 ED |
| R07 Scope Confirmation | Confirm milestone scope and exclusions | architecture | APPROVED | 1 ED |
| KF-CORE-R07-001 | Component Operational Observation Contract | runtime/observation | ACCEPTED (6849a73) | 3–4 ED |
| KF-CORE-R07-002 | Component Status & Health Reporting Contract | status/health | ACCEPTED (61e0067) | 2–3 ED |
| KF-CORE-R07-003 | Component Operational Event Contract | event | ACCEPTED (56ff226) | 3–4 ED |
| KF-CORE-R07-004 | Component Statistics Ownership & Observation Contract | statistics | ACCEPTED (16654e9) | 2–3 ED |
| R07 Component Operational API Review | Freeze public operational API | architecture | PASS / FROZEN (`6b1296f`) | 1 ED |
| KF-CORE-R07-005 | Reference Operational Harness & Contract Tests | tests/operational | ACCEPTED (0b1bd1d) | 3–4 ED |
| KF-CORE-R07-006 | Runtime/Component Operational Integration | tests/integration | ACCEPTED (3f524cd) | 3–4 ED |
| R07 Integration Freeze | Freeze production operational behavior | architecture | PASS / HONORED (`142a32e`) | 0.5 ED |
| KF-CORE-R07-007 | Full R0.7 Validation | integration/validation | ACCEPTED `86dfcb9` (candidate d83e1ba) | 2–3 ED |
| R07 Release Gate | Release 0.7.0 | release | PASS / RELEASED (`424984f`) | 1 ED |

## R07 Dependency Graph

```text
R07 Design Consult
        ↓
R07 Scope Confirmation
        ↓
R07-001 Component Operational Observation Contract
        ↓
R07-002 Component Status & Health Reporting Contract
        ↓
R07-003 Component Operational Event Contract
        ↓
R07-004 Component Statistics Ownership & Observation Contract
        ↓
R07 Component Operational API Review
        ↓
R07-005 Reference Operational Harness & Contract Tests
        ↓
R07-006 Runtime/Component Operational Integration
        ↓
R07 Integration Freeze
        ↓
R07-007 Full R0.7 Validation
        ↓
R07 Release Gate
```

### R0.7 Scope Decision

R0.7 establishes a narrow, platform-independent Component operational observation/reporting contract using existing Core concepts. It does not introduce a new operational state machine, Core EventBus, telemetry backend, logging backend, background worker, automatic recovery, or platform-specific operational framework. Component operational data remains Component-owned; Runtime remains lifecycle authority; integrator code owns observation sinks, telemetry and policy.

R0.7 does not add `statistics()` to the mandatory `runtime::Component` base interface by default. Component statistics are an optional operational contract defined by R07-004.

## KF-CORE-R08 — Component Configuration Foundation (Architecture Confirmed)

| ID | Task | Primary Area | Status | Est. Effort |
|---|---|---|---|---:|
| R08 Design Consult | Configuration model and architectural boundary | architecture | APPROVED | 2–3 ED |
| R08 Scope Confirmation | Confirm milestone scope and exclusions | architecture | APPROVED | 1 ED |
| KF-CORE-R08-001 | Component Configuration Contract & Lifecycle Semantics | runtime/component | ACCEPTED (605516b) | 2–3 ED |
| KF-CORE-R08-002 | Configuration Ownership & Atomic Application | configuration/runtime/component | ACCEPTED (6efeaac) | 2–3 ED |
| KF-CORE-R08-003 | Configuration Version & Validation Contract | configuration | ACCEPTED (bdb4b93) | 2–3 ED |
| R08 Configuration API Review | Freeze public configuration semantics | architecture | PASS / FROZEN (`0a73b5a`) | 1 ED |
| KF-CORE-R08-004 | Reference Configuration Harness & Contract Tests | tests/configuration | ACCEPTED (f4b6de4) | 3–4 ED |
| KF-CORE-R08-005 | Runtime/Component Configuration Integration | tests/integration | ACCEPTED (a5dfbc1) | 3–4 ED |
| R08 Integration Freeze | Freeze production configuration behavior | architecture | PASS / HONORED (`e1051a0`) | 0.5 ED |
| KF-CORE-R08-006 | Configuration Boundary & Regression Validation | integration/validation | ACCEPTED (94fad8e) | 2–3 ED |
| KF-CORE-R08-007 | Full R0.8 Validation & Release Candidate | integration/validation/release | ACCEPTED `1aa3611` (candidate 1e7ba2b) | 2–3 ED |
| R08 Release Gate | Release 0.8.0 | release | RELEASED (`cbbec81`) | 1 ED |

## R08 Dependency Graph

```text
R08 Design Consult
        ↓
R08 Scope Confirmation
        ↓
R08-001 Configuration Contract
        ↓
R08-002 Ownership & Atomic Application
        ↓
R08-003 Version & Validation
        ↓
R08 Configuration API Review
        ↓
R08-004 Reference Harness
        ↓
R08-005 Runtime Integration
        ↓
R08 Integration Freeze
        ↓
R08-006 Boundary & Regression Validation
        ↓
R08-007 Full Validation / Release Candidate
        ↓
R08 Release Gate
```

### R0.8 Scope Decision

R0.8 establishes a precise, platform-independent Component Configuration Contract around the existing `Configuration`, `ConfigurationVersion`, `Component::configure()` and `RuntimeManager::configure()` path. It does not introduce dynamic reconfiguration, parameter services, persistence, remote configuration, configuration transactions/rollback, configuration event infrastructure, ComponentContext expansion, Runtime lifecycle changes, automatic recovery, platform implementations or robotics-specific parameter semantics.

### R0.8 Architectural Rules

1. Configuration is a detached control-plane value supplied synchronously to `Component::configure()`.
2. Configuration is valid only in `UNKNOWN` and `STOPPED`; no dynamic reconfiguration is introduced.
3. Caller owns the supplied Configuration; Component owns its accepted/applied semantic state.
4. Failed configuration is non-partial and leaves Component lifecycle state unchanged.
5. `Configuration::validate()` remains the generic structural validation boundary; Component validates domain-specific semantics.
6. `ConfigurationVersion` means schema/contract compatibility version, not runtime revision/history.
7. Runtime forwards configuration in established dependency order and does not interpret, retry, rollback or persist it.
8. Configuration failure does not enter Runtime `FAULT` and does not automatically change Status or Health.
9. `ComponentContext` remains unchanged.
10. No configuration broker, persistence layer, event bus, background worker or concrete platform implementation enters Core.

### Acceptance Rule

A task moves to ACCEPTED only after:

1. implementation is complete;
2. required focused unit/contract tests pass;
3. required integration tests pass;
4. the complete existing regression suite passes;
5. required quality checks pass;
6. objective evidence is supplied;
7. independent review passes.

API freeze gates are mandatory.


A task moves to ACCEPTED only after:

1. implementation is complete;
2. required focused unit/contract tests pass;
3. required integration tests pass;
4. the complete existing regression suite passes;
5. required quality checks pass;
6. objective evidence is supplied;
7. independent review passes.

Passing new tests alone is not sufficient.

### Permanent Documentation Acceptance Rule

Every task must explicitly assess documentation impact. If the task changes or clarifies a public API, behavior, requirement, architecture boundary, security assumption, ownership/lifetime rule, or usage guidance, the affected authoritative documentation must be updated in the same task unless the acceptance record explicitly justifies a separate documentation task. If there is no documentation impact, the task evidence must state `Documentation impact: none`.

A task with known documentation drift is not eligible for ACCEPTED status.

API freeze gates are mandatory.


## KF-CORE-R09 — Capability Contract & Readiness Boundary (Architecture Confirmed)

| ID | Task | Primary Area | Status | Est. Effort |
|---|---|---|---|---:|
| R09 Design Consult | Capability/readiness model and architectural boundary | architecture | APPROVED | 2–3 ED |
| R09 Scope Confirmation | Confirm milestone scope and exclusions | architecture | APPROVED | 1 ED |
| KF-CORE-R09-001 | Capability Contract & Provider Semantics | capability | ACCEPTED (4081dc0) | 2–3 ED |
| KF-CORE-R09-002 | CapabilitySet Invariants & Version Semantics | capability | ACCEPTED (4bd241e) | 2–3 ED |
| KF-CORE-R09-003 | Requirement / Capability Matching Boundary | platform/requirements | ACCEPTED (e91a51f) | 2–3 ED |
| R09 Capability API Review | Freeze public capability semantics | architecture | PASS / FROZEN (`c84bb9c`) | 1 ED |
| KF-CORE-R09-004 | Reference Capability & Requirement Harness | tests/capability | ACCEPTED (2608795) | 3–4 ED |
| KF-CORE-R09-005 | Component Readiness / Lifecycle Boundary Integration | tests/integration | ACCEPTED (0f6b6c3) | 3–4 ED |
| R09 Integration Freeze | Freeze production capability behavior | architecture | PASS / HONORED (`553258b`) | 0.5 ED |
| KF-CORE-R09-006 | API Documentation, Security & Boundary Validation | integration/validation | ACCEPTED (04f0859) | 2–3 ED |
| KF-CORE-R09-007 | Full R0.9 Validation & Release Candidate | integration/validation/release | ACCEPTED `683a3ce` (candidate ef14e99) | 2–3 ED |
| R09 Release Gate | Release 0.9.0 | release | RELEASED (`d72343a`) | 1 ED |

## R09 Dependency Graph

```text
R09 Design Consult
        ↓
R09 Scope Confirmation
        ↓
R09-001
        ↓
R09-002
        ↓
R09-003
        ↓
R09 Capability API Review
        ↓
R09-004
        ↓
R09-005
        ↓
R09 Integration Freeze
        ↓
R09-006
        ↓
R09-007
        ↓
R09 Release Gate
```


## KF-CORE-R11 — Platform Security Contract, Interface Only (Design Approved, Implementation Authorized)

Program row `PROPOSED-NEW-CORE-004`; kritva-program D-232 authorized the design phase and D-253 approves the design record and the acceptance criteria. The Owner gave the go-ahead to build on 2026-12-31. The planning package is [planning/milestones/KF-CORE-R11/](milestones/KF-CORE-R11/README.md). Scope and order: [R11_SCOPE_CONFIRMATION.md](milestones/KF-CORE-R11/R11_SCOPE_CONFIRMATION.md). A task below changes to ACCEPTED only when the Owner accepts its evidence.

| ID | Task | Primary Area | Status | Primary Commit |
|---|---|---|---|---|
| KF-CORE-R11-001 | Security contract types and verifier interface headers | security | AUTHORIZED | n/a |
| KF-CORE-R11-002 | Language-neutral specification and JSON Schema | docs/security | AUTHORIZED | n/a |
| KF-CORE-R11-003 | Test vectors and contract tests | tests/security | AUTHORIZED | n/a |
| KF-CORE-R11-004 | API documentation, inventory, surface snapshot, compatibility and traceability | docs/api | AUTHORIZED | n/a |
| KF-CORE-R11-005 | Security architecture review and SD-R11 decisions | docs/security | AUTHORIZED | n/a |
| KF-CORE-R11-006 | Full validation and release candidate | integration/validation | AUTHORIZED | n/a |

## KF-CORE-R10 — Core 1.0 API Maturity & Compatibility Foundation (Released)

| ID | Task | Primary Area | Status | Est. Effort |
|---|---|---|---|---:|
| R10 Design Consult | Core 1.0 maturity and compatibility architecture | architecture | APPROVED | 2–3 ED |
| R10 Scope Confirmation | Confirm scope, compatibility posture and exclusions | architecture | APPROVED | 1 ED |
| KF-CORE-R10-001 | Public API Inventory & Compatibility Classification | compatibility/api | ACCEPTED (`1dba571`) | 2–3 ED |
| KF-CORE-R10-002 | Source & Semantic Compatibility Contract | compatibility/api | ACCEPTED (`bbe10b6`) | 3–4 ED |
| KF-CORE-R10-003 | ABI / Binary Compatibility Policy | compatibility/abi | ACCEPTED (`559d75f`) | 2–3 ED |
| KF-CORE-R10-004 | Versioning & API Evolution Policy | compatibility/release | ACCEPTED (`a121c24`) | 3–4 ED |
| KF-CORE-R10-005 | Deprecation & Migration Policy | compatibility/release | ACCEPTED (`2882cd2`) | 2–3 ED |
| R10 API / Compatibility Review | Freeze R1.0 compatibility semantics | architecture | PASS / FROZEN (`55e57df`) | 1 ED |
| KF-CORE-R10-006 | Compatibility & Boundary Validation Harness | tests/compatibility | ACCEPTED (`b44b14b`) | 3–4 ED |
| KF-CORE-R10-007 | Package / Install Compatibility | package/install | ACCEPTED (`f212e46`, F5 `30c461b`) | 2–3 ED |
| R10 Integration Freeze | Freeze R1.0 compatibility/package behavior | architecture | PASS / HONORED (`660e4f4`) | 0.5 ED |
| KF-CORE-R10-008 | Documentation / Security / Traceability Validation | docs/security/traceability | ACCEPTED (`c0edf1f`) | 2–3 ED |
| KF-CORE-R10-009 | Full Validation & Release Candidate | validation/release | ACCEPTED (`af16847`) | 2–3 ED |
| R10 Release Gate | Release 1.0.0 | release | RELEASED (`4acce3b`) | 1 ED |

## R10 Dependency Graph

```text
R10 Design Consult
        ↓
R10 Scope Confirmation
        ↓
R10-001
        ↓
R10-002
        ↓
R10-003
        ↓
R10-004
        ↓
R10-005
        ↓
R10 API / Compatibility Review
        ↓
R10-006
        ↓
R10-007
        ↓
R10 Integration Freeze
        ↓
R10-008
        ↓
R10-009
        ↓
R10 Release Gate
```
