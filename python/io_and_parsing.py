# io_and_parsing.py — sys.stdin.read token reader, clean delimiter splitter,
# and fast integer line parser for TCS CodeVita competitive programming.
# Time: O(N) per parse  Space: O(N) for token storage

import re
import sys
from collections.abc import Iterator


def read_tokens() -> list[str]:
    """Read all whitespace-separated tokens from stdin at once."""
    return sys.stdin.read().split()


def token_reader() -> Iterator[str]:
    """Generator yielding tokens one at a time from stdin (lazy, memory-efficient)."""
    for line in sys.stdin:
        yield from line.split()


class FastReader:
    """Buffered token reader: call next_int(), next_str(), next_float()."""

    def __init__(self) -> None:
        self._data = sys.stdin.buffer.read().decode()
        self._tokens = iter(self._data.split())

    def next_str(self) -> str:
        return next(self._tokens)

    def next_int(self) -> int:
        return int(next(self._tokens))

    def next_float(self) -> float:
        return float(next(self._tokens))


def split_delim(s: str, delim: str = ",") -> list[str]:
    """Split string by delimiter and strip whitespace from each token."""
    return [tok.strip() for tok in s.split(delim) if tok.strip()]


def parse_ints(line: str) -> list[int]:
    """Extract all integers from a string with mixed delimiters."""
    return list(map(int, re.findall(r'-?\d+', line)))


def read_int_lines(n: int) -> list[list[int]]:
    """Read n lines, each containing space-separated integers."""
    return [list(map(int, input().split())) for _ in range(n)]


def read_grid(rows: int) -> list[list[int]]:
    """Read a grid of integers (rows x cols), one row per line."""
    return [list(map(int, input().split())) for _ in range(rows)]


def read_char_grid(rows: int) -> list[list[str]]:
    """Read a character grid (rows x cols), one row per line (no spaces)."""
    return [list(input()) for _ in range(rows)]
