"""Common paths for the original C models and the areas they move into."""
import re
from collections import Counter
from pathlib import Path

SOURCE_ROOTS = ("src/recovered", "src/game")
HEADER_ROOTS = ("include/poolrad/recovered", "include/poolrad/game")
SOURCE_PREFIXES = tuple(p + "/" for p in SOURCE_ROOTS)
SOURCE_PATTERN = re.compile(
    r"(?<![\w/])(?:" + "|".join(map(re.escape, SOURCE_PREFIXES)) + r")[\w./-]+\.c\b")


def is_source(name):
    """Canonical repository-relative C path, not proof that this file exists."""
    return (name.startswith(SOURCE_PREFIXES) and name.endswith(".c")
            and Path(name).as_posix() == name and ".." not in Path(name).parts)


def cmake_sources(root):
    text = re.sub(r"#[^\n]*", "", (root / "CMakeLists.txt").read_text())
    return {Path(s) for s in SOURCE_PATTERN.findall(text) if is_source(s)}


def census_files(root):
    """Yield (report key, path) for every model, independent of registration."""
    root = Path(root)
    files = []
    for folder in SOURCE_ROOTS:
        directory = root / folder
        files.extend(directory.glob("*.c") if folder == "src/recovered" else directory.rglob("*.c"))
    leaves = Counter(path.name for path in files)
    for path in sorted(files):
        key = path.name if leaves[path.name] == 1 else path.relative_to(root).as_posix()
        yield key, path


def model_files(root, *, registered=None):
    """Preserve the flat legacy census (nested batch VMs are separate evidence).
    Area sources can be at any depth. Never silently overwrite a basename in
    callers which key object files or census rows by basename.
    """
    root = Path(root)
    files = []
    for folder in SOURCE_ROOTS:
        directory = Path(root) / folder
        files.extend(directory.glob("*.c") if folder == "src/recovered" else directory.rglob("*.c"))
    seen = set()
    for path in sorted(files):
        if (registered is not None and path.parent != root / "src/recovered"
                and path.relative_to(root) not in registered):
            continue
        if path.name in seen:
            raise ValueError(f"ambiguous model basename: {path.name}")
        seen.add(path.name)
        yield path


def build_files(root):
    """Do not link an unregistered typed experiment into a whole-model build."""
    yield from model_files(root, registered=cmake_sources(root))
