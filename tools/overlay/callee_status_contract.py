"""Generate exhaustive raw-CPU call shim status adapters from C API enums."""
import re


# Wrapper contract: success continues to the generated CS:IP continuation check;
# nested transfer/exit/runtime-error propagate; other callee refusals stop as
# CALLEE while preserving the exact status and stopping-call site.
_CLASS = {
    "OK": "OK", "RETURN": "OK", "RETURNED": "OK",
    "TRANSFER": "TRANSFER", "EXIT": "EXIT", "RUNERROR": "RUNERROR",
    "ARGUMENT": "CALLEE", "CALLEE": "CALLEE", "CODE": "CALLEE",
    "LIMIT": "CALLEE", "OPERAND_LIMIT": "CALLEE", "STRING_LIMIT": "CALLEE",
    "PORT": "CALLEE",
}
# Bind each insertion to its enclosing shim so adapters cannot be swapped.
_MARKER = re.compile(r"^static int (call_\w+)\([^\n]*\)\n\{\n(?:    [^\n]*\n)*?    CALLEE_STATUS(?=\n\})", re.M)
_U25 = {
    "call_loader_0000": ("overlay_u25_loader_0000.h", "pr_u25_0000_status", "PR_U25_0000_"),
    # 06AF returns the same API enum as 0000; handle it in full even though
    # the current leaf only returns OK or ARGUMENT.
    "call_word_06af": ("overlay_u25_loader_0000.h", "pr_u25_0000_status", "PR_U25_0000_"),
    "call_slot_0136": ("overlay_u25_slot_value_0136.h", "pr_u25_slot_value_status", "PR_U25_SLOT_VALUE_"),
    "call_store_0c77": ("overlay_u25_store_word_0c77_cpu.h", "pr_u25_0c77_status", "PR_U25_0C77_"),
    "call_load_0e0c": ("overlay_u25_load_word_0e0c.h", "pr_u25_load_word_status", "PR_U25_LOAD_WORD_"),
    "call_compare_18eb": ("overlay_u25_compare_words_18eb_cpu.h", "pr_u25_18eb_status", "PR_U25_18EB_"),
}


def _enum(text, typedef, prefix):
    """Read the named project's status typedef; reject unfamiliar syntax."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
    match = re.search(r"\btypedef\s+enum\s*\{([^{}]*)\}\s*" + re.escape(typedef) + r"\s*;", text)
    if not match:
        raise ValueError(f"missing status typedef {typedef}")
    members = {}
    value = -1
    for member in match[1].strip().rstrip(",").split(","):
        parsed = re.fullmatch(r"(" + re.escape(prefix) + r"[A-Z0-9_]+)(?:\s*=\s*([0-9]+))?", member.strip())
        if not parsed:
            raise ValueError(f"{typedef}: unsupported status declaration {member.strip()!r}")
        name, literal = parsed.groups()
        value = int(literal) if literal is not None else value + 1
        if name in members or value in members.values():
            raise ValueError(f"{typedef}: duplicate status name/value {name}={value}")
        members[name] = value
    return members


def render_call_statuses(source, header, wrapper_typedef, wrapper_prefix, calls, include_dir):
    """Require exactly one adapter for each composed shim; emit all enum cases."""
    names = set(calls.values())
    markers = _MARKER.findall(source)
    if (names != set(markers) or len(markers) != len(names) or names - _U25.keys()
            or source.count("CALLEE_STATUS") != len(markers)):
        raise ValueError(f"incomplete or unknown call status adapters: calls={sorted(names)}, markers={markers}")
    wrapper = _enum(header, wrapper_typedef, wrapper_prefix)
    if wrapper.get(wrapper_prefix + "OK") != 0 or wrapper.get(wrapper_prefix + "TRANSFER") != 3:
        raise ValueError(f"{wrapper_typedef}: wrapper must expose OK(0) and TRANSFER(3)")
    if wrapper_prefix + "CALLEE" not in wrapper:
        raise ValueError(f"{wrapper_typedef}: missing CALLEE fallback")

    def render(marker):
        shim = marker[1]
        filename, typedef, prefix = _U25[shim]
        path = include_dir / filename
        members = _enum(path.read_text(), typedef, prefix)
        groups = {}
        for name in members:
            result = _CLASS.get(name.removeprefix(prefix))
            if result is None or wrapper_prefix + result not in wrapper:
                raise ValueError(f"{shim}: {name} has no status mapping in {wrapper_typedef}")
            groups.setdefault(result, []).append(name)
        if len(groups.get("OK", ())) != 1:
            raise ValueError(f"{shim}: expected one successful return status")
        lines = ["    switch (s) {"]
        for result, statuses in groups.items():
            lines.extend(f"    case {name}:" for name in statuses)
            if result != "CALLEE":
                stop = "0" if result == "OK" else f"stop(r, s, STATUS({result}))"
                lines.append(f"        return {stop};")
            else:
                lines.append("        break;")
        lines += ["    }", "    return stop(r, s, STATUS(CALLEE));"]
        return marker[0].removesuffix("    CALLEE_STATUS") + "\n".join(lines)

    return _MARKER.sub(render, source)
