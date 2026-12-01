import re
import shutil
import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIRS = ("server", "client", "gfx", "common")
ACCESS_LABEL = re.compile(r"(?m)^([ \t]*)(private|protected|public):(?=[ \t]*$)")
RECORD_DECLARATION = re.compile(r"^[ \t]*(?:class|struct|union)\b")
ACCESS_SECTION = re.compile(r"^[ \t]*(?:private|protected|public)\s*:")
RAW_STRING_START = re.compile(r'(?:u8|u|U|L)?R"([^ ()\\\t\r\n]{0,16})\(')
INDENT_WIDTH = 4


def GetCppFiles():
    vFiles = []
    for vSourceDir in SOURCE_DIRS:
        for vPath in (ROOT / vSourceDir).rglob("*"):
            if vPath.suffix in {".cpp", ".hpp"} and "build" not in vPath.parts:
                vFiles.append(vPath)
    return sorted(vFiles)


def GetCodeLine(aLine, aInBlockComment, aRawStringEnd):
    vCode = []
    vIndex = 0
    while vIndex < len(aLine):
        if aRawStringEnd is not None:
            vEnd = aLine.find(aRawStringEnd, vIndex)
            if vEnd == -1:
                return "".join(vCode), aInBlockComment, aRawStringEnd
            vIndex = vEnd + len(aRawStringEnd)
            aRawStringEnd = None
            continue

        if aInBlockComment:
            vEnd = aLine.find("*/", vIndex)
            if vEnd == -1:
                return "".join(vCode), True, None
            vIndex = vEnd + 2
            aInBlockComment = False
            continue

        if aLine.startswith("//", vIndex):
            break
        if aLine.startswith("/*", vIndex):
            aInBlockComment = True
            vIndex += 2
            continue

        vRawString = RAW_STRING_START.match(aLine, vIndex)
        if vRawString is not None:
            aRawStringEnd = f"){vRawString.group(1)}\""
            vIndex = vRawString.end()
            continue

        if aLine[vIndex] in {'"', "'"}:
            vQuote = aLine[vIndex]
            vIndex += 1
            while vIndex < len(aLine):
                if aLine[vIndex] == "\\":
                    vIndex += 2
                elif aLine[vIndex] == vQuote:
                    vIndex += 1
                    break
                else:
                    vIndex += 1
            continue

        vCode.append(aLine[vIndex])
        vIndex += 1

    return "".join(vCode), aInBlockComment, aRawStringEnd


def FixNestedRecordIndent(aText):
    vLines = aText.splitlines(keepends=True)
    vScopes = []
    vRecords = []
    vPendingRecord = False
    vInBlockComment = False
    vRawStringEnd = None

    for vLineIndex, vLine in enumerate(vLines):
        vCode, vInBlockComment, vRawStringEnd = GetCodeLine(
            vLine,
            vInBlockComment,
            vRawStringEnd,
        )
        if RECORD_DECLARATION.match(vCode):
            vPendingRecord = True
        if ACCESS_SECTION.match(vCode) and vScopes and vScopes[-1] is not None:
            vScopes[-1]["has_access_section"] = True

        for vCharacter in vCode:
            if vCharacter == "{":
                vRecord = None
                if vPendingRecord:
                    vRecord = {
                        "nested": any(vScope is not None for vScope in vScopes),
                        "has_access_section": False,
                        "open_line": vLineIndex,
                    }
                    vRecords.append(vRecord)
                    vPendingRecord = False
                vScopes.append(vRecord)
            elif vCharacter == "}" and vScopes:
                vRecord = vScopes.pop()
                if vRecord is not None:
                    vRecord["close_line"] = vLineIndex

        if vPendingRecord and ";" in vCode:
            vPendingRecord = False

    vIndentChanges = [0] * (len(vLines) + 1)
    for vRecord in vRecords:
        if (
            not vRecord["nested"]
            or vRecord["has_access_section"]
            or "close_line" not in vRecord
        ):
            continue
        vIndentChanges[vRecord["open_line"] + 1] += 1
        vIndentChanges[vRecord["close_line"]] -= 1

    vIndentLevel = 0
    for vLineIndex, vLine in enumerate(vLines):
        vIndentLevel += vIndentChanges[vLineIndex]
        if vIndentLevel == 0 or not vLine.strip():
            continue
        vIndent = len(vLine) - len(vLine.lstrip(" "))
        vLines[vLineIndex] = vLine[min(vIndent, vIndentLevel * INDENT_WIDTH) :]

    return "".join(vLines)


def GetFormattedText(aClangFormat, aPath):
    vResult = subprocess.run(
        [aClangFormat, "--style=file", str(aPath)],
        cwd=ROOT,
        check=True,
        capture_output=True,
        text=True,
    )
    vFormattedText = FixNestedRecordIndent(vResult.stdout)
    return ACCESS_LABEL.sub(r"\1\2 :", vFormattedText)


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
