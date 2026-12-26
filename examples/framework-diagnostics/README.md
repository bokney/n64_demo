# Framework Diagnostics

This is the N64-side diagnostic consumer for the feedback harness. It renders a stable, OCR-friendly page and remains on-screen indefinitely.

The harness expects the final marker:

```text
RESULT: PASS
```

Build it with the N64 toolchain:

```bash
make -C examples/framework-diagnostics
```
