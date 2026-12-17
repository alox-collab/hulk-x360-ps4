# Architecture Proposal: Hulk X360 PS4 Tool

**Status:** Proposed architecture; not an implementation commitment  
**Game:** The Incredible Hulk (2008), Xbox 360  
**Target test environment:** PlayStation 4 Fat CUH-11xx, firmware 9.00, GoldHEN  
**Development host:** Windows 10 on an older HP EliteBook 2540p-class system

## 1. Executive Summary

Build a standalone desktop application that manages user-provided Xbox 360 ISO images and extracted game dumps. The first deliverable is a read-only inspection and validation tool with a portable C++20 core and command-line interface. A graphical interface should follow only after the core interfaces are stable and the selected framework has been tested on the actual development machine.

PS4 compatibility is a separate research track. ReXGlue-based ports mentioned in ps4-kit documentation are useful leads, not proof that this game can be ported or that those examples run. Direct execution of an Xbox 360 ISO or XEX on PS4 is not assumed.

## 2. Reference-Project Findings

These points reflect the research summary provided for this project. Verify exact upstream revisions, licenses, and claims before adopting code or asserting compatibility.

### 2.1 TekRantGaming/incredible-hulk-recompiled

- Described as a PC recompilation project using ReXGlue.
- Useful for understanding game-specific recompilation work.
- It is not a PS4 port and does not establish PS4 compatibility.
- The reported MIT license must be checked against the exact revision and bundled dependencies.
- ReXGlue licensing and provenance must be established independently before depending on it.

### 2.2 the-drk/ps4-kit

- Described as an OpenOrbis-oriented PS4 homebrew toolchain/runtime.
- Its documentation reportedly lists ReXGlue-based Xbox 360 game ports as examples or precedents.
- This is the most relevant lead for the PS4 feasibility track.
- Documentation claims must be distinguished from independently reproduced results.
- It is not a turnkey Xbox 360 compatibility layer and does not translate this game's executable, graphics, audio, input, memory, or operating-system assumptions automatically.

### 2.3 the-drk/mw3-recomp

- Treat as an architectural reference only until the exact license and relevant code paths are reviewed.
- The research notes identify GPL-3.0 and an XEX utility that decrypts files using a retail key.
- Do not copy, adapt, invoke, or depend on that decryption utility. Decryption and protected-key handling are outside this project's scope.
- Any proposed GPL source requires an explicit maintainer decision after reviewing the obligations.

### 2.4 the-drk/waw-ps4

- Treat as a design reference, not evidence that the target game can run.
- The research notes indicate that its PS4 build/boot status is unverified.
- Verify current upstream documentation and license before drawing further conclusions.

### 2.5 Required follow-up verification

Before adopting external implementation:
1. Pin the exact upstream commit or release.
2. Read the license at that revision.
3. Review submodules, vendored code, generated files, and dependency licenses.
4. Identify whether relevant code performs decryption, circumvention, or other excluded behavior.
5. Record whether each build/boot claim is documented, independently reproduced, or unknown.

## 3. Product Scope

### Initial scope

- Register an ISO as an input source without modifying it.
- Register an extracted directory as an input source without modifying it.
- Maintain multiple local input versions.
- Recursively inventory accessible files.
- Calculate streaming SHA-256 hashes; offer SHA-1 only if a concrete legacy need is established.
- Inspect supported XEX structural metadata without decrypting, decompressing, or extracting executable content.
- Identify and inventory archive candidates without extraction or modification.
- Generate JSON and Markdown reports from one shared report model.
- Provide structured logs and clear error statuses.

### Explicitly out of scope

- Running Xbox 360 executables directly on PS4.
- Implementing an Xbox 360 emulator or compatibility layer.
- Recompiling the game in the initial milestones.
- Decrypting XEX files or extracting protected keys.
- Bypassing DRM, firmware restrictions, or console security.
- Modifying firmware or exploiting the console.
- Extracting or redistributing copyrighted game assets.
- Claiming an ISO is bootable on PS4.

## 4. Desktop Application Architecture

Use a layered design with a reusable core library independent of the user interface.

### Recommended sequence

1. Core library: C++20, CMake, no GUI dependency.
2. CLI application: exercises the same public core interfaces and supports repeatable tests.
3. GUI evaluation: compare frameworks with a small prototype on the actual Windows 10 laptop.
4. GUI implementation: only after core data models and workflows are stable.

Qt 6 is capable but may impose substantial installation and build costs on an older machine. wxWidgets is a reasonable alternative. Select based on a local prototype measuring build time, memory use, deployment complexity, and licensing—not preference alone.

### Proposed repository layout

    hulk-x360-ps4/
    ├── .github/workflows/ci.yml
    ├── docs/
    │   ├── architecture-proposal.md
    │   ├── safety-and-legal-scope.md
    │   ├── xex-format-notes.md
    │   └── testing-strategy.md
    ├── include/hulk/
    │   ├── application/ core/ input/ iso/ dump/
    │   ├── filesystem/ hashing/ xex/ arc/
    │   ├── validation/ reports/ version_manager/ logging/
    ├── src/
    │   ├── application/ input/ iso/ dump/ filesystem/
    │   ├── hashing/ xex/ arc/ validation/ reports/
    │   ├── version_manager/ logging/ cli/
    ├── tests/
    │   ├── unit/ integration/ fixtures/
    ├── CMakeLists.txt
    ├── CONTRIBUTING.md
    ├── LICENSE
    └── README.md

This is a target layout, not a claim that every directory already exists. Add modules incrementally when interfaces and tests are ready.

### Module responsibilities

| Module | Responsibility |
|---|---|
| application | Coordinates use cases; no binary-format parsing |
| core | Shared types, status values, errors, stable interfaces |
| input | Input-source abstraction and registration |
| iso | Read-only ISO container access and safe enumeration |
| dump | Read-only directory input and traversal |
| filesystem | Path normalization, bounded reads, symlink policy, metadata |
| hashing | Streaming SHA-256 |
| xex | Bounded XEX header and supported metadata parsing only |
| arc | Archive candidate identification and inventory only |
| validation | Rules and PASS/FAIL/WARNING/UNKNOWN results |
| reports | JSON and Markdown serialization from one report model |
| version_manager | Local records for multiple imported versions |
| logging | Structured, privacy-conscious logs |
| cli | Initial user interface over the core |
| gui (future) | Presentation layer; no parsing or validation logic |

Dependencies point inward: CLI and GUI depend on application/core interfaces; parsers depend on safe I/O abstractions; report writers consume the shared model. The core must not depend on Qt or wxWidgets.

## 5. ISO and Extracted-Dump Input Model

An ISO is a container, not an ordinary directory. Do not pass an ISO path to generic directory traversal and treat it as the disc contents.

Define a common read-only interface:

- InputSource: identity, display name, source kind, and read-only state.
- DirectoryInputSource: enumerates files beneath a selected root.
- IsoInputSource: enumerates entries through a reviewed ISO/container reader.
- InputEntry: normalized relative path, size, and bounded read interface.
- InputVersion: local identifier, user label, source kind, inventory, hashes, timestamps, and report references.

The first ISO milestone should be limited to opening and listing supported structures safely. If a legal and technically suitable ISO reader cannot be selected, report the limitation rather than implementing undocumented disc handling or protected-content access.

Treat all inputs as untrusted. Enforce suitable size limits, validate offsets and lengths, detect arithmetic overflow, handle unreadable or changing files, and prevent symlinks from escaping a selected dump root.

## 6. XEX Inspection Boundaries

Implement only documented, bounded metadata inspection.

- Validate expected magic and minimum header length.
- Parse fields with explicit byte readers and endian conversion.
- Check every offset, length, count, and arithmetic operation before reading.
- Report supported metadata fields individually.
- Distinguish missing metadata from malformed metadata.
- Preserve unknown optional headers as unknown; do not guess.
- Report unsupported XEX variants as unsupported/unknown rather than automatically corrupt.
- Do not decrypt, decompress, extract, or execute embedded executable content.
- Structural validation is not signature verification or proof of authenticity.

Synthetic fixtures must cover valid minimal headers, truncation, invalid offsets, duplicate or missing metadata, oversized counts, unknown optional headers, and unsupported variants. CI must not require actual game files.

## 7. Archive Inventory Boundaries

The first ARC module identifies and inventories candidate files only.

- Record relative path, size, extension, and safe identifying bytes when useful.
- Do not infer a format from extension alone.
- Do not extract, decompress, modify, or rewrite archive content.
- Mark unknown formats as unknown.
- Keep future format research separate until evidence and scope are reviewed.

## 8. Hashing, Reports, and Status Semantics

Use streaming SHA-256 to support large inputs without loading entire files into memory. Hashes identify content for comparison; they do not prove ownership, authenticity, or compatibility.

Generate JSON and Markdown from a single report model. Reports contain relative paths only and must not expose local absolute paths, usernames, credentials, or unrelated machine details.

- PASS: the specific check was performed and passed.
- FAIL: the specific check was performed and failed.
- WARNING: the check completed with a limitation or non-fatal concern.
- UNKNOWN: the field or condition could not be established.

Never mark a field PASS because it is expected from a prior report or inferred from a title ID. A missing region field remains UNKNOWN; title ID alone does not establish region freedom.

## 9. Local Version Management

Each imported source receives a unique internal identifier and user-defined label.

Store metadata such as:
- Internal ID and display name.
- Input type (ISO or extracted directory).
- Source fingerprint and file inventory.
- Hash results and validation summary.
- Import timestamp and report references.

Keep actual game data in a user-selected local storage location. A local database may store metadata but must not copy game assets into the repository or upload them to remote services. Do not put absolute paths in shareable reports.

## 10. PS4 Feasibility Track

The intended target is a PS4 Fat CUH-11xx console with firmware 9.00 and GoldHEN. This is a target configuration, not proof of support.

Desktop tools import, inspect, validate, manage versions, and organize test artifacts. Any future PS4-side package would be a separate deliverable built with a compatible homebrew toolchain and tested in the console's supported environment.

A launcher is not a compatibility layer. It cannot make an Xbox 360 XEX executable natively understood by PS4.

A ReXGlue-based route would require game-specific reconstruction and platform adaptation, followed by validation of graphics, audio, input, memory, threading, file access, and other runtime assumptions.

For every claimed precedent, record the exact project revision, hardware, firmware, test procedure, and observed result. Documentation alone is not independent reproduction.

Do not modify firmware, exploit security, bypass restrictions, decrypt protected content, or extract protected keys. If a required step depends on excluded behavior, document it as a blocker and stop that path.

## 11. Development Host Constraints

The available Windows 10 laptop has older Intel graphics that reportedly do not support the Direct3D 12 requirement of the Hulk PC recompilation. Therefore:

- Do not make the PC recompilation build a prerequisite for the inspection tool.
- Keep the initial core CPU-only and portable.
- Prefer small dependencies; request approval before large SDK installations.
- Test the C++ core with CMake on Linux and Windows CI where runners are available.
- Evaluate GUI frameworks with a small local prototype.
- Treat PS4 toolchain build feasibility on this laptop as unknown until measured; do not assume WSL 2 or a full PS4 toolchain will work.

## 12. CI and Test Strategy

CI should build and test the core on Linux and Windows using synthetic data only.

Minimum test categories:
- Path normalization and traversal boundaries.
- Directory inventory and symlink handling.
- ISO reader malformed-container cases.
- Streaming hash known-answer tests.
- XEX parser valid and malformed fixtures.
- ARC candidate inventory.
- Report serialization and status semantics.
- Version-manager metadata persistence.
- Regression tests for every discovered parser failure.

No CI job should download, store, or require the proprietary game ISO, dump, or assets. Report actual workflow results; do not infer success from configuration files.

## 13. Licensing and Repository Hygiene

- Prefer MIT for independently authored project code if all included dependencies and contributions permit it.
- Do not copy GPL-3.0 code from reference projects without an explicit decision to accept GPL obligations.
- Do not assume ReXGlue is MIT or permissively licensed until its exact license and provenance are verified.
- Keep third-party notices and attribution accurate.
- Exclude ISO images, dumps, game assets, generated proprietary data, credentials, local absolute paths, and large test binaries from Git.
- Use small synthetic fixtures authored for tests.
- Review dependency licenses before adding them.

## 14. Milestones and Acceptance Criteria

### Milestone 1 — Repository and architecture foundation
Deliverables: README, architecture and safety documents, CI baseline, documented contribution and licensing policy.  
Acceptance: documentation matches actual repository state; no game data is present; CI configuration is reviewed.

### Milestone 2 — Input registration and inventory
Deliverables: read-only directory input, safe inventory, source metadata, initial ISO reader evaluation.  
Acceptance: synthetic directory tests pass; symlink and traversal protections are tested; ISO limitations are explicit.

### Milestone 3 — Validation and reporting
Deliverables: streaming hashes, bounded XEX metadata parser, archive candidate inventory, JSON/Markdown reports.  
Acceptance: synthetic parser and report tests pass; unavailable fields remain UNKNOWN; original inputs are unchanged.

### Milestone 4 — Desktop UI evaluation
Deliverables: small Qt/wxWidgets prototype and measured build/deployment comparison.  
Acceptance: framework selected based on the actual host; core remains UI-independent.

### Milestone 5 — PS4 feasibility research
Deliverables: pinned toolchain/reference revisions, license review, documented requirements and a test plan.  
Acceptance: claims categorized as documented, independently reproduced, or unknown; no excluded security-bypass work is introduced.

### Milestone 6 — Controlled compatibility experiment
Proceed only if Milestone 5 identifies a lawful and technically credible route. Define a narrow experiment and measurable success criteria before implementation. Do not promise a playable build.

## 15. Immediate Next Actions

1. Review and approve the proposed scope.
2. Verify exact upstream revisions and licenses for all reference projects and ReXGlue.
3. Inspect the current repository structure and CI before changing module layout.
4. Implement only the first read-only input and inventory milestone after maintainer approval.
5. Keep PS4 feasibility work separate until the inspection foundation is reliable.

## Maintainer Summary

The recommended path is a portable C++20 core plus CLI first, ISO and extracted-directory input through a shared read-only abstraction, synthetic tests, and GUI evaluation only after a local framework trial. The PS4 Fat CUH-11xx / firmware 9.00 / GoldHEN setup is recorded as the intended test target. ReXGlue and ps4-kit are important research leads, but game compatibility remains unproven. No decryption, DRM circumvention, firmware modification, exploitation, or security bypass is in scope.
