# Security and data handling

## Protected inputs

Game ISO files, extracted dumps, proprietary assets, firmware files, console keys, credentials, and personal machine paths must not be committed.

## Read-only guarantee

Inspection commands should never modify source inputs. Tests should verify timestamps and hashes before and after scans where practical.

## Parser hardening

- Check bounds before every read.
- Reject integer overflow and invalid lengths.
- Limit recursion, entry counts, and decompressed sizes.
- Treat filenames and metadata as untrusted.
- Avoid automatic extraction.
- Keep temporary files in a dedicated user-controlled directory and clean them safely.

## Reporting and privacy

- Prefer relative paths in reports.
- Redact usernames and absolute paths from logs intended for publication.
- Do not upload user files automatically.
- Make network access opt-in and clearly documented.

## Out of scope

DRM circumvention, unauthorized decryption, protected-key extraction, firmware modification, exploitation, and security-bypass features are not project goals.
