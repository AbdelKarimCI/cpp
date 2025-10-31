# Changelog

## 2025-10-30

- Migrated the toolchain to C++23 and CMake ≥ 3.28 with Ninja presets (`linux-*`, `windows-*`).
- Updated the REST and web servers to use Boost.Asio/Beast 1.88 (2025 release).
- Added a cross-platform GitHub Actions workflow (Ubuntu & Windows) running `ctest`.

## 2021-06-20

- Created the shared `invoice_core` library (entities, business service, in-memory repository).
- Added the `invoice_console`, `invoice_api`, `invoice_web`, and `invoice_desktop` applications.
- Introduced a modular CMake configuration and deterministic sample data.
- Added lightweight validation tests covering client and invoice totals.
