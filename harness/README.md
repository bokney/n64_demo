# N64 Feedback Harness

The harness is the agent-facing boundary for runtime feedback. It builds a configured consumer, runs it in an emulator, captures evidence, performs OCR, and returns a useful exit code. The implementation is a small Python pipeline; the shell command remains a stable entry point.

Host checks:

```bash
./harness/n64-feedback host
```

N64 emulator checks require a diagnostic ROM, emulator, and screenshot command:

```bash
N64_ROM=path/to/diagnostic.z64 \
N64_EMULATOR=ares \
N64_SCREENSHOT_COMMAND='screencapture -x {output}' \
./harness/n64-feedback n64
```

The default ROM build uses the repository's libdragon workflow:

```bash
cd examples/framework-diagnostics
libdragon make clean
libdragon make
```

By default Ares is launched in a normal window with `--no-file-prompt`, brought to the foreground, and asked to save its own framebuffer screenshot using its Capture Screenshot hotkey. This avoids desktop/window capture and macOS Screen Recording permissions. The OCR contract is a stable marker such as `RESULT: PASS`. Screenshots, OCR text, and emulator logs are written under the ignored `harness/artifacts/` directory.

The native screenshot is preserved unchanged. Before OCR, the harness creates `ocr-input.png` at 3× scale with nearest-neighbor resampling so small console text has more pixels without introducing smoothing artifacts.

On macOS, the terminal or Codex host running the harness must have Accessibility permission. The harness invokes Ares's `Tools > Capture Screenshot` action through System Events; without that permission macOS returns `-1719` and no screenshot can be created.

Set `N64_EMULATOR_ARGS` or `N64_SCREENSHOT_COMMAND` when using a different emulator or capture backend. Capture commands may contain `{output}` and `{rom}` placeholders.
