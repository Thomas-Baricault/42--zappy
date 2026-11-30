import re
import shutil
import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIRS = ("server", "client", "gfx", "common")
ACCESS_LABEL = re.compile(r"(?m)^([ \t]*)(private|protected|public):(?=[ \t]*$)")


def GetCppFiles():
    vFiles = []
    for vSourceDir in SOURCE_DIRS:
        for vPath in (ROOT / vSourceDir).rglob("*"):
            if vPath.suffix in {".cpp", ".hpp"} and "build" not in vPath.parts:
                vFiles.append(vPath)
    return sorted(vFiles)


def GetFormattedText(aClangFormat, aPath):
    vResult = subprocess.run(
        [aClangFormat, "--style=file", str(aPath)],
        cwd=ROOT,
        check=True,
        capture_output=True,
        text=True,
    )
    return ACCESS_LABEL.sub(r"\1\2 :", vResult.stdout)


def Main():
    if len(sys.argv) != 2 or sys.argv[1] not in {"format", "check"}:
        print("Usage: format_cpp.py <format|check>", file=sys.stderr)
        return 2

    vClangFormat = shutil.which("clang-format")
    if vClangFormat is None:
        print("clang-format was not found on PATH", file=sys.stderr)
        return 1

    vChangedFiles = []
    for vPath in GetCppFiles():
        vFormattedText = GetFormattedText(vClangFormat, vPath)
        vOriginalText = vPath.read_text(encoding="utf-8")
        if vOriginalText == vFormattedText:
            continue
        if sys.argv[1] == "format":
            vPath.write_text(vFormattedText, encoding="utf-8")
        else:
            vChangedFiles.append(vPath.relative_to(ROOT))

    if vChangedFiles:
        print("Formatting required:")
        for vPath in vChangedFiles:
            print(f"  {vPath}")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(Main())
