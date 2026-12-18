# Architecture

## Design boundary

The project is an inspection toolchain first. It must not silently evolve into a game loader, emulator, decryption utility, or console exploit tool.

## Proposed layers

1. **Input registration** — identify an ISO file or extracted directory; retain the original path only in local configuration.
2. **Read-only filesystem view** — enumerate regular files, skip symlinks, normalize relative paths, and reject traversal.
3. **Inventory model** — path, byte size, extension, and optional file classification.
4. **Hash service** — streaming hash calculation with bounded memory use.
5. **Format inspection** — bounded parsers for explicitly supported XEX metadata and archive signatures.
6. **Validation engine** — report `PASS`, `FAIL`, `WARNING`, or `UNKNOWN`, with evidence and parser version.
7. **Report writers** — JSON and Markdown generated from the same data model.
8. **CLI** — stable command interface over the core library.
9. **Future desktop UI** — only after core APIs and error handling stabilize.
10. **PS4 feasibility research** — isolated from the desktop inspection executable.

## Parser requirements

- Validate every offset and length before reading.
- Use checked arithmetic for offset-plus-length calculations.
- Apply configurable file-size and entry-count limits.
- Never trust archive names or embedded paths.
- Return `UNKNOWN` for unsupported metadata instead of guessing.
- Fuzz parsers with synthetic inputs and malformed fixtures.

## Data flow

`User input -> registration -> read-only scan -> inventory model -> optional parsers/hashes -> validation results -> JSON/Markdown report`

No stage should modify the original ISO or dump.
