#!/usr/bin/env python3
"""Lightweight checks for the public platform contract documentation."""
from pathlib import Path
import re
import sys
import unittest


ROOT = Path(__file__).resolve().parents[2]
if len(sys.argv) > 2 and sys.argv[1] == "--root":
    ROOT = Path(sys.argv[2])
    del sys.argv[1:3]


def doc(name):
    return (ROOT / "docs" / "integration" / name).read_text(encoding="utf-8")


class PublicPlatformDocs(unittest.TestCase):
    def test_public_sources_not_private_chat_or_inventory(self):
        for name in ("PLATFORM_API.md", "ASSET_SETS.md", "PLATFORM_TARGETS.md"):
            with self.subTest(name=name):
                text = doc(name)
                patterns = (
                    r"(?m)^\s*>\s*[\"“]",
                    r"(?i)owner(?:'s|’s)? (?:wants|input|pointer|second pointer|machine|supplies)",
                    r"`resources/[^\x60]+`",
                )
                self.assertFalse(any(re.search(pattern, text) for pattern in patterns),
                                 "private provenance or a local media path in public docs")

    def test_close_contract(self):
        text = doc("PLATFORM_API.md")
        self.assertFalse("makes a save durable or queues that, without blocking" in text,
                         "legacy nonblocking durability promise remains")
        self.assertTrue(all(term in text for term in (
            "PR_CLOSE_COMPLETE", "PR_CLOSE_QUEUED", "late flush failure", "may\nblock for local I/O"
        )), "close results, blocking scope and error delivery must all be documented")

    def test_headless_uses_stdio(self):
        row = next(line for line in doc("PLATFORM_API.md").splitlines() if line.startswith("| Headless test |"))
        self.assertIn("stdio files in caller-supplied directories", row)
        self.assertNotIn("in memory", row)


if __name__ == "__main__":
    unittest.main()
