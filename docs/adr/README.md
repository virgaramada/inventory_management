# Architecture Decision Records (ADR)

This directory contains the Architecture Decision Records (ADRs) for the **Baby Supplies Store Inventory Management System** (*Sistem Manajemen Inventory Toko Perlengkapan Bayi*).

An ADR captures a significant architectural decision made along with its context and consequences, providing a clear historical log of why the system is built the way it is.

---

## Decision Log

| ID | Title | Status | Summary |
| :--- | :--- | :--- | :--- |
| **ADR-001** | [Standard C11 & Modular Code Structure](./ADR-dan-Spesifikasi-Inventory-Bayi.md#adr-001-penggunaan-bahasa-c-standar-c11-dan-modularisasi-kode) | Accepted | Use C11 with a modular split across `inventory.h`, `inventory.c`, and `main.c` orchestrated by a `Makefile`. |
| **ADR-002** | [Pipe-Delimited Plain Text Persistence](./ADR-dan-Spesifikasi-Inventory-Bayi.md#adr-002-penyimpanan-data-persisten-berbasis-file-teks-delimited-) | Accepted | Persist inventory records in `inventory.txt` using `|` as a column delimiter (`kelompok|nama|deskripsi|harga`) to safely support spaces and commas. |
| **ADR-003** | [Zero-Dependency Cross-Platform Keyboard Input](./ADR-dan-Spesifikasi-Inventory-Bayi.md#adr-003-penanganan-input-keyboard-lintas-platform-tanpa-library-eksternal) | Accepted | Abstract arrow-key and shortcut detection via conditional compilation (`<conio.h>` on Windows, `<termios.h>` non-canonical mode on macOS/Linux). |
| **ADR-004** | [Write-Through Data Synchronization](./ADR-dan-Spesifikasi-Inventory-Bayi.md#adr-004-strategi-sinkronisasi-data-write-through) | Accepted | Load records into static memory on startup and rewrite `inventory.txt` immediately after every Create, Update, or Delete mutation. |

---

## ADR Lifecycle & Conventions

* **Proposed:** Under discussion and not yet approved for implementation.
* **Accepted:** Approved by the team and actively enforced in the codebase.
* **Deprecated / Superseded:** Replaced by a newer decision (linked to the superseding ADR).

### Adding a New ADR

1. Copy the standard template below into a new numbered file (e.g., `ADR-005-short-title.md`).
2. Fill in the **Status**, **Context**, **Decision**, and **Consequences** (both positive and negative).
3. Register the new entry in the **Decision Log** table above.

#### Standard ADR Template

```markdown
# ADR-XXX: [Short Title of Decision]

* **Status:** Proposed | Accepted | Deprecated
* **Date:** YYYY-MM-DD

## Context
[Describe the technical problem, constraints, or operational requirements driving this decision.]

## Decision
[State the architectural choice clearly and concisely.]

## Consequences
* **Positive:** [Benefits, improvements, or simplifications gained.]
* **Negative:** [Trade-offs, limitations, or maintenance overhead introduced.]
```

---

## Related Documentation

* **[Full ADR & Technical Specification](./ADR-dan-Spesifikasi-Inventory-Bayi.md)** — Complete Indonesian ADR entries alongside functional and non-functional requirements.
* **[Software Requirements Specification](./SPEC.md)** — Detailed functional matrix (`FR-01`–`FR-07`), memory structs, and file schemas.
* **[Project README](./README.md)** — Build instructions, `Makefile` targets, and CLI usage guide.
