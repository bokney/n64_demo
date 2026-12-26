#!/usr/bin/env python3
"""Build, run, capture, and check an N64 diagnostic ROM."""

from __future__ import annotations

import os
import shlex
import signal
import shutil
import subprocess
import sys
import time
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def env(name: str, default: str) -> str:
    return os.environ.get(name, default)


def run(command: list[str], *, output: Path | None = None) -> bool:
    stream = output.open("w") if output else None
    try:
        return subprocess.run(command, cwd=ROOT, stdout=stream, stderr=subprocess.STDOUT).returncode == 0
    finally:
        if stream:
            stream.close()


def shell(command: str, output: Path) -> bool:
    with output.open("w") as stream:
        return subprocess.run(command, cwd=ROOT, shell=True, stdout=stream, stderr=subprocess.STDOUT).returncode == 0


def activate_emulator() -> None:
    if sys.platform != "darwin":
        return
    trigger = subprocess.run(
        ["open", "-a", "/Applications/ares.app"],
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        check=False,
    )
    if trigger.returncode != 0:
        return False
    subprocess.run(
        ["osascript", "-e", 'tell application "Ares" to activate'],
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        check=False,
    )


def capture(output: Path, rom: Path) -> bool:
    command = os.environ.get("N64_SCREENSHOT_COMMAND")
    if command:
        command = command.replace("{output}", shlex.quote(str(output)))
        command = command.replace("{rom}", shlex.quote(str(rom)))
        return shell(command, output.with_suffix(".capture.log"))

    return ares_screenshot(output)


def ares_screenshot(output: Path) -> bool:
    """Ask Ares for a framebuffer screenshot and return its newest PNG."""
    activate_emulator()
    before = {path: path.stat().st_mtime_ns for path in screenshot_files()}
    subprocess.run(
        [
            "osascript", "-e",
            'tell application "System Events" to tell process "ares" to click menu item "Capture Screenshot" of menu "Tools" of menu bar 1',
        ],
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        check=False,
    )
    deadline = time.monotonic() + 5
    while time.monotonic() < deadline:
        candidates = [
            path for path in screenshot_files()
            if path.stat().st_mtime_ns > before.get(path, 0)
        ]
        if candidates:
            shutil.copy2(max(candidates, key=lambda path: path.stat().st_mtime_ns), output)
            return True
        time.sleep(0.1)
    return False


def prepare_ocr_image(source: Path, output: Path) -> Path:
    """Upscale the native framebuffer without changing its pixel geometry."""
    try:
        from PIL import Image

        image = Image.open(source)
        enlarged = image.resize((image.width * 3, image.height * 3), Image.Resampling.NEAREST)
        enlarged.save(output)
        return output
    except (ImportError, OSError):
        return source


def screenshot_files() -> list[Path]:
    roots = [
        Path.home() / "Library/Application Support/ares",
        Path.home() / "Library/Application Support/Ares",
        Path.home() / "Pictures",
        ROOT,
    ]
    return [
        path for root in roots if root.exists()
        for path in root.rglob("*.png")
        if path.is_file()
    ]


def main() -> int:
    if len(sys.argv) != 2 or sys.argv[1] not in {"host", "n64"}:
        print(f"usage: {sys.argv[0]} [host|n64]", file=sys.stderr)
        return 6
    if sys.argv[1] == "host":
        return subprocess.run(["make", "feedback"], cwd=ROOT).returncode

    artifact = Path(env("HARNESS_ARTIFACT_DIR", str(ROOT / "harness" / "artifacts" / time.strftime("%Y%m%d-%H%M%S"))))
    artifact.mkdir(parents=True, exist_ok=True)
    rom = Path(env("N64_ROM", str(ROOT / "examples/framework-diagnostics/framework-diagnostics.z64")))
    build = env("N64_BUILD_COMMAND", "cd examples/framework-diagnostics && libdragon make clean && libdragon make")
    emulator = env("N64_EMULATOR", "/Applications/ares.app/Contents/MacOS/ares")
    emulator_args = shlex.split(env("N64_EMULATOR_ARGS", "--no-file-prompt"))
    ocr = env("N64_OCR", "tesseract")
    wait = float(env("N64_WAIT_SECONDS", "3"))
    expected = env("N64_EXPECT", "RESULT: PASS")

    if not shell(build, artifact / "build.log"):
        print("feedback: FAIL (diagnostic ROM build)", file=sys.stderr)
        return 2
    print("[PASS] diagnostic ROM build")

    if not Path(emulator).exists() and not shutil_which(emulator):
        print(f"feedback: UNAVAILABLE (emulator not found: {emulator})", file=sys.stderr)
        return 3
    if not shutil_which(ocr):
        print(f"feedback: UNAVAILABLE (OCR not found: {ocr})", file=sys.stderr)
        return 5
    print("[PASS] configuration")

    screenshot = artifact / "screenshot.png"
    ocr_text = artifact / "ocr.txt"
    with (artifact / "emulator.log").open("w") as log:
        process = subprocess.Popen([emulator, *emulator_args, str(rom)], stdout=log, stderr=subprocess.STDOUT)
    try:
        time.sleep(wait)
        if not capture(screenshot, rom) or not screenshot.stat().st_size:
            print("feedback: FAIL (screenshot capture)", file=sys.stderr)
            return 4
        print("[PASS] screenshot")
        ocr_image = prepare_ocr_image(screenshot, artifact / "ocr-input.png")
        result = subprocess.run([ocr, str(ocr_image), str(artifact / "ocr")], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        if result.returncode != 0:
            print("feedback: FAIL (OCR)", file=sys.stderr)
            return 5
        generated = artifact / "ocr.txt"
        ocr_text.write_text(generated.read_text())
        print(ocr_text.read_text(), end="")
        if expected in ocr_text.read_text() and "RESULT: FAIL" not in ocr_text.read_text():
            print("feedback: PASS")
            return 0
        print("feedback: FAIL (diagnostic marker missing or failed)", file=sys.stderr)
        return 1
    finally:
        process.send_signal(signal.SIGTERM)
        try:
            process.wait(timeout=2)
        except subprocess.TimeoutExpired:
            process.kill()


def shutil_which(command: str) -> str | None:
    if "/" in command:
        return command if os.access(command, os.X_OK) else None
    for directory in os.environ.get("PATH", "").split(os.pathsep):
        candidate = Path(directory) / command
        if candidate.is_file() and os.access(candidate, os.X_OK):
            return str(candidate)
    return None


if __name__ == "__main__":
    raise SystemExit(main())
