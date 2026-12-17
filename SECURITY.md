# Security Policy

## Scope

This project reads user-provided Xbox 360 ISO images and extracted directories. Such inputs are untrusted binary data and may be malformed or intentionally hostile.

## Reporting a vulnerability

Do not publish proprietary game files, credentials, private logs, or personal data in a public issue. For sensitive reports, contact the repository maintainer through a private GitHub security advisory if that feature is enabled for this repository.

## Engineering expectations

- Validate all offsets, lengths, counts, and arithmetic before reading.
- Avoid unbounded allocation based on input-controlled values.
- Prevent path traversal and symlink escape from selected input roots.
- Keep original input files read-only.
- Use synthetic malformed fixtures in automated tests.
- Do not upload game data, local absolute paths, or credentials to CI or remote services.

## Explicit exclusions

This project does not implement decryption, protected-key extraction, DRM circumvention, firmware modification, exploitation, or security bypasses. Reports of vulnerabilities in third-party tools should be directed to their respective maintainers.
