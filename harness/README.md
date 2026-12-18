# N64 Feedback Harness

The harness is the agent-facing boundary for runtime feedback. It does not know about ECS or game code; it builds or runs a configured consumer, captures evidence, performs OCR, and returns a useful exit code.

Host checks:

```bash
./harness/n64-feedback host
```

N64 emulator checks require a diagnostic ROM, emulator, and screenshot command:

```bash
N64_ROM=path/to/diagnostic.z64 \
N64_EMULATOR=ares \
N64_SCREENSHOT_COMMAND='screencapture -x "{output}"' \
./harness/n64-feedback n64
```

The OCR contract is a stable marker such as `RESULT: PASS`. Screenshots, OCR text, and emulator logs are written under the ignored `harness/artifacts/` directory.
