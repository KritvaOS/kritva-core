<!--
//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : README.md
// Description : Repository overview and navigation map (Kritva README standard)
//
// Component   : Kritva Core
// Module      : Documentation
// Layer       : Core Foundation
//
// Requirements: CORE-DOC-001
// API         : CORE-API-README
//
// Author      : KritvaOS Core Team
// Created     : 26-09-2026
//==============================================================================
-->

# Kritva Core

> Platform-independent runtime foundation for the Kritva Open Robotic Computing Platform: an API-first C++ library of types, lifecycle, status, health, errors, events, capabilities, configuration and runtime and platform contracts. The visibility class of this repository is PUBLIC (D-063).

| Property | Value |
|---|---|
| Project | KritvaOS |
| Repository | `KritvaOS/kritva-core` |
| Repository Type | Library |
| Visibility Class | PUBLIC (owner decision D-063 in kritva-program; it is an exception to the D-039 recommendation of PRIVATE, and no release review is recorded) |
| GitHub Setting | PUBLIC, the same as the class (D-063 in kritva-program keeps this repository public and takes it out of the return-to-private plan); OWNER-ATTESTED: no independent check of the setting and no verification date is recorded here |
| Lifecycle Status | ACTIVE |
| Repository Owner | Project owner (role; see section 15) |
| Security Owner | Security Owner role ([SECURITY.md](SECURITY.md)) |
| Architecture | [ARCHITECTURE.md](ARCHITECTURE.md) and [docs/architecture/](docs/architecture/) |
| Milestones | [planning/MILESTONE.md](planning/MILESTONE.md) and [planning/MILESTONE_STATUS.md](planning/MILESTONE_STATUS.md) |
| Tasks | [planning/TASKS.md](planning/TASKS.md) and [planning/MASTER_TRACKER.md](planning/MASTER_TRACKER.md) |
| Acceptance Criteria | Per milestone, under [planning/milestones/](planning/milestones/) (each milestone folder holds its own acceptance criteria) |
| Status Reporting | [status/README.md](status/README.md) and [status/status.json](status/status.json) (generated) Generated progress view: [status/STATUS.md](status/STATUS.md) (see section 10). |
| License | [LICENSE](LICENSE) (Apache License 2.0) |

This README follows the Kritva README standard ([`common/readme/README_STANDARD.md`](https://github.com/KritvaOS/kritva-standard/blob/main/common/readme/README_STANDARD.md) in [kritva-standard](https://github.com/KritvaOS/kritva-standard)). It is a navigation map; the documents it links own the detail.

## 1. Purpose and Scope

Core is an API-first, platform-independent library. Platform implementations are supplied by the parent `kritvaos-community` repository.

**Core owns** types, lifecycle, status, health, errors, events, capabilities, configuration, runtime contracts, messaging contracts, time abstractions and platform contracts.

**Core does not own** Linux/PREEMPT_RT, FreeRTOS, STM32/TI BSPs, ROS 2/DDS, EtherCAT, vendor drivers or robot algorithms. Do not add them here; propose the boundary first ([AGENTS.md](AGENTS.md)).

**Implementation state.** IMPLEMENTED: the library at version 0.1.0 (see [VERSION](VERSION)): 54 public headers under `include/kritva/core/` (inventoried in [docs/compatibility/API_INVENTORY.md](docs/compatibility/API_INVENTORY.md)), twelve source files under `src/`, and unit, contract, integration, platform-conformance, install and compatibility tests under `tests/`. PROPOSED or planning-only: the later phases listed as P1 and beyond in [REQUIREMENTS.md](REQUIREMENTS.md). NOT IMPLEMENTED as real checks: source formatting (no target) and static analysis (`make lint` fails with NOT_IMPLEMENTED); `make test-regression` and `make acceptance` also fail with NOT_IMPLEMENTED (see section 11). A published tag or a "RELEASED" line in the planning records is the repository's own record; it is not central acceptance by kritva-program and does not make the library safe or fit for any robot (see section 13).

## 2. Position in the KritvaOS Ecosystem

Core is the foundation layer that other Kritva repositories build on. Its documented layering (from [ARCHITECTURE.md](ARCHITECTURE.md)) is Application, SDK, Skill, Mind and Motion, Sense, Core, hardware abstraction, then the Nexus and Edge. Core defines reusable software contracts and does not own physical hardware implementation. It may be integrated into KritvaOS as a Git submodule; the parent references a deliberate Core commit or tag, and this repository never changes the parent's pointer. The roster and order of repositories are owned by kritva-program (`v2/planning/repo-pipeline.json`), not by this README.

## 3. Architecture

The architecture, requirements and public API are defined in [ARCHITECTURE.md](ARCHITECTURE.md), [REQUIREMENTS.md](REQUIREMENTS.md) and [API.md](API.md), with the maintained pages under [docs/](docs/). The foundation covers identity, version, timestamp, duration and metadata; lifecycle; status and health; statistics; error and result; events; capabilities; configuration; and the runtime, messaging, time and platform contracts. Public headers belong under `include/kritva/core/`, implementation under `src/`, tests under `tests/`. The compatibility contract for Core 1.x (source and semantic compatibility, versioning, deprecation) is under [docs/compatibility/](docs/compatibility/). That contract states that **no ABI or binary compatibility is promised** ([docs/compatibility/ABI_POLICY.md](docs/compatibility/ABI_POLICY.md)). Security architecture, trust boundaries and the threat model are under [docs/security/](docs/security/).

## 4. Documents to Read First

Role first, then the status the document declares. A label is a role, not an approval; where a document does not declare a status in its header, none is shown here.

| # | Document | Label, status | What it answers |
|---|---|---|---|
| 1 | [AGENTS.md](AGENTS.md) | AUTHORITATIVE for contributor and agent rules; in force | How to work in this repository: authority order, boundaries, API-first sequence, governance rules |
| 2 | [ARCHITECTURE.md](ARCHITECTURE.md) | AUTHORITATIVE for the architecture; status per the file | The architectural role and the foundation domains |
| 3 | [REQUIREMENTS.md](REQUIREMENTS.md) | AUTHORITATIVE for the requirements (R1.0); later phases are not yet implemented | What Core must do |
| 4 | [API.md](API.md) and [docs/api/](docs/api/) | AUTHORITATIVE for the public API contract (the reviewed headers and the maintained pages) | The public API |
| 5 | [TESTING.md](TESTING.md) | AUTHORITATIVE for the test levels and strategy | What is tested and how |
| 6 | [docs/README.md](docs/README.md) | REFERENCE | The documentation layers and which is authoritative |
| 7 | [docs/compatibility/](docs/compatibility/) | AUTHORITATIVE for the Core 1.x compatibility contract; "defined by" the R10 tasks and normative once the R10 gate is accepted (read each page's own status line) | What stays compatible |
| 8 | [docs/security/](docs/security/) | AUTHORITATIVE for security architecture and decisions; status per file | Trust boundaries, threat model, security decisions |
| 9 | [planning/README.md](planning/README.md) | AUTHORITATIVE for planning and execution control (per its own header) | How milestones and tasks are run |
| 10 | [planning/MASTER_TRACKER.md](planning/MASTER_TRACKER.md) | REFERENCE: a consolidated view; it states that it is not an acceptance authority | Milestone and task progress |
| 11 | [CHANGELOG.md](CHANGELOG.md) | REFERENCE | What changed in each release |
| 12 | [status/README.md](status/README.md) | REFERENCE | How the status report is generated and what it means |
| 13 | [implementation.md](implementation.md) | REFERENCE (a hand-off note; may lag the repository) | A handoff summary of the repository |

## 5. Repository Structure and File Responsibilities

Labels: INPUT is edited by hand and read by a tool or review; GENERATED is written by a tool and never edited; EVIDENCE supports a claim; AUTHORITATIVE owns a rule; REFERENCE governs nothing. A label is a role, not an approval.

| Path | Content | Label, status | Notes |
|---|---|---|---|
| [include/kritva/core/](include/kritva/core/) | The public headers | AUTHORITATIVE for the public API; IMPLEMENTED | Changes need the compatibility process |
| [src/](src/) | Implementation | INPUT; IMPLEMENTED | |
| [tests/](tests/) | Unit, contract, integration, platform conformance, install, compatibility, audit and commit-checker tests | EVIDENCE; IMPLEMENTED | `tests/compat/api_surface.snapshot` is a snapshot of the public declaration surface |
| [docs/](docs/) | Architecture, API, compatibility, security and development documentation | MIXED: AUTHORITATIVE and REFERENCE per document | `docs/architecture/archive/` is historical |
| [planning/](planning/) | Milestones, tasks, review checklists, change logs | MIXED: planning records and views | Governs execution and acceptance of milestones |
| [scripts/](scripts/) | Source-header lint, audit checkers, status generator, commit checkers | INPUT; IMPLEMENTED | `scripts/audit/` checks the docs, inventory, compatibility and security records |
| [status/](status/) | Status report, vendored schema, evidence file | GENERATED (`status.json`); SNAPSHOT (schema) | Never hand-edit `status.json` |
| [cmake/](cmake/), [CMakeLists.txt](CMakeLists.txt), [CMakePresets.json](CMakePresets.json) | Build and install package configuration | INPUT; IMPLEMENTED | |
| [config/](config/) | Source-header lint configuration | INPUT | |
| [examples/](examples/) | Examples | NOT YET IMPLEMENTED (empty) | |
| [Makefile](Makefile) | Local commands (`make help`) | INPUT | Unimplemented gates exit 3 (section 11) |
| `.github/` | CODEOWNERS, pull request template, workflows | AUTHORITATIVE | |
| [VERSION](VERSION), [CHANGELOG.md](CHANGELOG.md), [LICENSE](LICENSE), [SECURITY.md](SECURITY.md), [AGENTS.md](AGENTS.md) | Version, release notes, licence, security policy, agent rules | AUTHORITATIVE | |

## 6. Toolchain and Development Workflow

| Tool | Purpose | Version | Check |
|---|---|---|---|
| CMake | Configure, build, test, install | 3.24 or later | `cmake --version` |
| A C++ compiler | Build the library and tests | one supported by `CMakeLists.txt`; CI uses the default compiler of an `ubuntu-latest` runner | `c++ --version` |
| Python 3 | Lint, audit and status scripts | 3.12 in CI | `python3 --version` |
| GNU make | Convenience wrapper | any | `make --version` |
| gcov-based coverage tools | `make coverage` | see the Makefile | not applicable unless you run coverage |

Run `make help` for the commands. Development follows the API-first sequence in [AGENTS.md](AGENTS.md): identify the requirement and owning domain, define the API, behaviour and error behaviour, define the tests, implement, verify. Any API intended for real-time use documents allocation, blocking, synchronisation, complexity, thread-safety and failure behaviour.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

### Install and use as a library

```bash
cmake -S . -B build
cmake --build build
cmake --install build --prefix <prefix>      # or: make install PREFIX=<prefix>
```

Downstream CMake projects consume the installed package:

```cmake
find_package(kritva_core 0.1 CONFIG REQUIRED)   # add <prefix> to CMAKE_PREFIX_PATH
target_link_libraries(my_target PRIVATE kritva_core::kritva_core)
```

The installed package provides the `kritva_core` library and the public headers under `include/kritva/core/`. It has no third-party dependencies. A requested version is accepted only when it has the same major version as the installed package and the installed version is greater than or equal to the requested one (`docs/compatibility/VERSIONING_POLICY.md`); a newer minor or patch and a different major are refused. In a source tree that embeds Core with `add_subdirectory`, the same `kritva_core::kritva_core` target is available.

## 7. Dependencies and Interfaces

| Dependency | Direction | Kind | Contract | State |
|---|---|---|---|---|
| kritvaos-community | downstream | platform implementations of the platform contracts | `include/kritva/core/platform/` and the platform conformance suite in `tests/platform/` | The contracts are IMPLEMENTED here; the adapters are supplied by that repository and are not verified here |
| Third-party libraries | upstream | none | none | The installed package has no third-party dependencies |
| kritva-program | upstream | governance and status | status schema 2.0 ([status/README.md](status/README.md)) | planning-only reporting; no program credit |
| Other Kritva repositories (sense, motion, mind, skill, raas, actuator) | downstream consumers | library use | the public API and compatibility contract | PLANNED or PROPOSED in the program's repository plan; no consumer is verified here |

Five kinds of relationship are kept apart: program ordering, Git submodule, source or build dependency, runtime integration, and governance or status reporting. A PROPOSED or PLANNED dependency is not an integration that exists.

## 8. Milestones and Implementation Plan

Work is organised in milestones KF-CORE-R01 to KF-CORE-R10, each with a folder under [planning/milestones/](planning/milestones/). The consolidated view is [planning/MILESTONE_STATUS.md](planning/MILESTONE_STATUS.md); the plan is [planning/MILESTONE.md](planning/MILESTONE.md). Those records are the repository's own planning records. A milestone listed as released there is the repository's own statement: central acceptance and baseline membership are decided in kritva-program, and dates in these records are planning information, not delivery commitments.

## 9. Tasks and Acceptance Criteria

- **Where tasks live.** [planning/TASKS.md](planning/TASKS.md) and each milestone's folder; [planning/MASTER_TRACKER.md](planning/MASTER_TRACKER.md) is a consolidated view and states that it is not an acceptance authority.
- **Acceptance.** Task acceptance is governed by the task's own acceptance criteria and an independent reviewer decision, recorded in the milestone folder; [planning/REVIEW_CHECKLIST.md](planning/REVIEW_CHECKLIST.md) is the review list.
- Work is not accepted because code compiles, a commit or a merged pull request exists, or a test passes locally. Public API compatibility changes, architectural boundary changes, safety and security behaviour, real-time guarantees and major dependency changes need human review ([AGENTS.md](AGENTS.md)).

## 10. Status Reporting and Program Integration

**Progress view.** [status/STATUS.md](status/STATUS.md) is a generated progress view: a bar of accepted weight, with execution, evidence, acceptance and release readiness kept apart. `scripts/progress_report.py` renders it from the pinned snapshot `status/program_snapshot.json`, which kritva-program writes (`tools/publish_repo_progress.py`, decision D-120). The `progress-check` workflow runs on pull requests and on pushes to main, runs `python3 scripts/progress_report.py --check` (read-only), and fails when the report and the snapshot differ or when the snapshot is more than 60 days old (kritva-program D-165). The view is a derived snapshot of the program and can lag it; it records no acceptance, and its figures are not repeated in this README (README standard, rule 4).

`status/status.json` (schema 2.0) is generated by `scripts/status/gen_status.py`; never edit it by hand. Its scope is the nine KF-CORE-R10 tasks; earlier milestones are not reported, and including them in the program baseline is a central decision ([status/README.md](status/README.md)). This repository reports facts only and earns no program credit.

| Dimension | Source record | Authority |
|---|---|---|
| Execution | the planning records, reported in `status/status.json` (`COMPLETE` means the planning records list the task as accepted or released) | The task owner records it |
| Evidence | [status/evidence.json](status/evidence.json) and the milestone evidence in `planning/milestones/`; each report entry carries a criteria reference with no commit, CI run or hash, so it is never proof | The author records it; a reviewer other than the author checks it |
| Acceptance | the milestone's acceptance criteria and the independent reviewer decision | The independent reviewer, never a status report |
| Release readiness | the release gate in the milestone records and the release tags (`v` + `VERSION`; the `kritva-core-r*` tags are the R0.2 to R1.0 history, see `docs/compatibility/VERSIONING_POLICY.md` section 2A) | The owner, through the release gate |

Evidence has types that are not interchangeable (a software test result, an audit script result, a review decision). A generated view is a snapshot that can lag its inputs, cannot approve its own work, and does not establish program credit.

## 11. Build, Test, Regression and Validation

CI runs nine separate workflows (below). `make check` is the local pre-PR command; it is not the same as CI.

| Workflow | Trigger | What it runs |
|---|---|---|
| `Kritva Core CI` (`kritva-core-ci.yml`) | every push; pull requests | four jobs, each a CMake configure, build and `ctest --output-on-failure`: Debug (`kritva-core-test`), Release (`kritva-core-release`), ASan+UBSan (`kritva-core-asan-ubsan`) and the strict `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Werror` set (`kritva-core-werror`); a fifth job (`kritva-core-coverage`) runs `make coverage-check` (installs `gcovr` 8.9 and its packages, pinned with hashes in [scripts/ci/requirements-coverage.txt](scripts/ci/requirements-coverage.txt), into a temporary virtual environment) and fails below the line-coverage floor. All five jobs are required checks on `main` (the `protect-main` ruleset, read from the GitHub API on 2026-12-21) |
| `source-header-check` | every push; pull requests | `python3 scripts/lint/check_source_headers.py --mode tracked --strict` |
| `status-report` | every push; pull requests | five distinct steps: the status generator tests, `gen_status.py --check-facts`, the vendored schema checksum, validation of `status/status.json` against schema 2.0 (installs `jsonschema` with hashes from [scripts/ci/requirements-status.txt](scripts/ci/requirements-status.txt)), and `scripts/audit/check_security_vectors.py` (the identity-assertion JSON Schema and its test vectors agree) |
| `commit-message-check` | pull requests | the unit tests of both commit checkers, then `check_commit_messages.py` on the commits in the pull request (rejects session trailers and links) and `check_commit_format.py` on the same commits (the D-053 form; blocking since D-061); then the self-test of `scripts/vendor/check_conflict_markers.py` and that checker over the files the pull request adds, modifies or renames (fails on merge-conflict marker lines); then the self-test of `scripts/vendor/check_action_pins.py` and that checker over `.github` (fails on any `uses:` not pinned to a full commit SHA with a version comment) |
| `readme-check` | pull requests; push to `main` | the README checker's unit tests, then `python3 scripts/check_readme.py README.md` (structure, metadata and local links only; not a required check yet, D-067) |
| `secret-scan` | push to `main`; pull requests; manual dispatch | gitleaks over the git history |
| `contract-pin-check` | every push; pull requests | `python3 scripts/contract/check_contract_pin.py --verify-git` (the engineering contract matches its pin) |
| `progress-check` | pull requests; push to `main` | `python3 scripts/progress_report.py --check` (the progress report matches its snapshot, and the snapshot is at most 60 days old) |
| `version-check` | every push, including tag pushes; pull requests | the self-test of `scripts/release/check_version_tag.py`, then that check: [VERSION](VERSION), the CMake project version and the README version statement and `find_package` example agree; on a tag push, a tag starting with `v` must be exactly `v` + `VERSION` (other tags, such as the `kritva-core-r*` history tags, are reported and not checked). Not a required check |

| Command | Effect | Notes |
|---|---|---|
| `make build`, `make test`, `make test-verbose` | generate (writes `build/`) | configure, build and run the CTest suite |
| `make test-unit`, `make test-integration` | generate (writes `build/`) | build, then run only the CTests labelled `unit` (`tests/unit`) or `integration` (`tests/integration`); an empty selection fails. Labels are set in `CMakeLists.txt` (also `contract`, `audit`, `install`) |
| `make header-check` | check | source-header lint |
| `make check-readme` | check | structural check of this README only (metadata, topics, relative links, placeholders) and the workflow-count check (section 11 names every file in `.github/workflows` and states their number); a PASS does not show the content is accurate; not part of `make check` or CI |
| `make traceability-check`, `make api-docs-check`, `make api-inventory-check`, `make compat-policy-check`, `make api-surface-check`, `make security-docs-check` | check | audit scripts over the requirements, API pages, inventory, compatibility pages, the API surface snapshot and the security records |
| `make docs-check` | check | `check-readme`, `api-docs-check`, `compat-policy-check` and `security-docs-check`: documentation structure and references, not content accuracy |
| `make lint`, `make test-regression`, `make acceptance` | not implemented | print `NOT_IMPLEMENTED` and fail (the recipe exits 3; `make` reports `Error 3`), never a pass (no clang-tidy or cppcheck configuration, no regression or acceptance suite yet); there is no formatting target |
| `make check` | check | runs the header and audit targets; it does not run CTest, formatting or static analysis |
| `make preflight` | generate (writes `build/`) | the CI checks that run on this machine, locally: the header and audit checks (`make check`), the README check and its tests, the commit checker tests and the commit checks over your branch commits, the version check (`make version-check`; `TAG=vX.Y.Z` also checks a tag), the contract pin check, the progress report check, the status generator tests, the status facts check, the status schema check and the CMake build with CTest (`make test`); lists every failure; run `git fetch origin` first; it does not run `secret-scan` and does not replace CI |
| `make hooks-install`, `make preflight-hook-off` | modify | `hooks-install` makes `git push` run `make preflight` in this clone; `preflight-hook-off` turns that off (`git push --no-verify` skips it once) |
| `make coverage`, `make coverage-check` | generate (writes a coverage build and report) | `coverage-check` fails below `COVERAGE_MIN_LINE` (97 % of production lines, a ratchet set from the lower of today's measurements: 97.8 % in CI, 99.2 % with GCC 13.3; raise it, never lower it); CI runs it (`kritva-core-coverage`) |
| `make api-surface-update` | modify (regenerates the API surface snapshot) | a deliberate change; needs an evolution review |
| `make clean`, `make coverage-clean`, `make rebuild` | modify (deletes build artefacts) | local only |
| `make install` | modify (writes to the install prefix) | `PREFIX=<dir>` overrides the prefix |

`make check` runs the header lint and the audit scripts and nothing else: it does not run CTest, so a passing `make check` does not show that any test passes (run `make test` or the CMake and `ctest` sequence in section 6 for that), and it checks neither formatting nor static analysis, because no such check exists yet. A passing audit shows that the repository's documents, inventory and records agree with each other. It does not show that a design is right, that a gate is closed or that the library is fit for a robot. `make test` and CI run on the host compiler only: there is no hardware or real-time test here.

## 12. Git Workflow and Review

Controlling statement ([AGENTS.md](AGENTS.md) section 15, the D-053 form): `type(scope): summary` (types feat, fix, docs, refactor, test, build, ci, chore, perf, revert, security) with one `Task:` or `Tasks:` footer; `Tasks: None (reason)` is allowed only on a docs or chore commit that implements no task; small logical commits; merge by merge commit. The owner adopted the Kritva commit standard in this repository (D-061, the core part of PD-019): the `commit-message-check` workflow runs `scripts/security/check_commit_format.py` on every commit in a pull request, together with the `Claude-Session:` trailer and session-link check. Work on a branch and open a pull request; do not push to `main`, force-push a shared branch or rewrite history without the owner's explicit approval. `main` is protected by a ruleset that requires `secret-scan`, `commit-message-check` and Code Owner review (owner statement, D-040; not independently verified); with one owner the PR author cannot self-approve, so use the owner bypass or a second reviewer. Human review is required for the items listed in section 9.

## 13. Safety and Security

Core is a software library with no actuators or hardware. It is not a safety-certified component and no safety case is made for it: its tests are host tests, and passing them does not show that a robot using Core is safe. Safety and security behaviour changes need human review. Real-time guarantees are documented per API and are not verified by any hardware or real-time test here.

**Reporting a vulnerability:** follow [SECURITY.md](SECURITY.md). It names GitHub private vulnerability reporting as the first route and gives a direct-contact fallback. The Security Owner reports having tested the reporting route on 18 October 2026 (D-068); that is ATTESTED, not independently verified, and nothing here promises a response time. Never put details of an unfixed vulnerability in a public issue, pull request or commit message.

- Never commit secrets, private keys, tokens, passwords or production data. Use obviously fake values and mark them as fake. The `secret-scan` workflow runs on every push and pull request; do not add allowlist entries to silence it.
- If a secret is committed by mistake, tell the Security Owner at once; removing it in a later commit does not make it safe.

## 14. Release and Versioning

The version is in [VERSION](VERSION) and the release notes in [CHANGELOG.md](CHANGELOG.md). Versioning, compatibility and deprecation rules are in [docs/compatibility/VERSIONING_POLICY.md](docs/compatibility/VERSIONING_POLICY.md), as amended by its section 2A on 2026-12-24, and the related policy pages. `VERSION` was corrected from 1.0.0 to 0.1.0 by Owner decision of 2026-12-22 (audit finding KCI-CORE-04). Under section 2A, 0.1.0 is a preview and carries no stable compatibility promise; the R1.0 release records and the tags `kritva-core-r0.2` to `kritva-core-r1.0` are unchanged, and no new `kritva-core-r*` tag is created; release tags are annotated `v` + `VERSION`; the existing `v0.1.0` tag marks an older commit and is not reused; and the first governed release is 2.0.0, tagged `v2.0.0`. Pre-release and milestone `v` tags are previews. The `version-check` workflow (section 11) reports a failure for a `v*` tag that is not `v` + `VERSION`; it runs after the tag is pushed and does not stop the push. A release is complete only when the milestone's release gate is met, not when code is merged. This README records no release state beyond pointing to those records.

## 15. Ownership and Escalation

| Role | Responsibility |
|---|---|
| Repository owner (Dinesh; `.github/CODEOWNERS`) | Directs the work, decides, approves and merges |
| Security Owner | Handles vulnerability reports and committed secrets |
| Independent reviewer | Reviews and accepts tasks against the milestone acceptance criteria |
| Implementers (people and agents) | Implement approved scope, write tests, record evidence and follow `AGENTS.md` |

## 16. Related Repositories and References

| Repository | Relationship |
|---|---|
| [kritva-program](https://github.com/KritvaOS/kritva-program) | Program plan, baseline, decisions, status consolidation, README standard |
| [kritvaos-community](https://github.com/KritvaOS/kritvaos-community) | Supplies platform implementations of the platform contracts |

## 17. License

Apache License 2.0. Copyright (c) 2026 Kritva Robotics Private Limited. See [LICENSE](LICENSE). The owner confirmed Apache-2.0 as the licence of this repository (program decision D-064).
