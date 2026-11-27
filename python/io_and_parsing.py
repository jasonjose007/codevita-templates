# io_and_parsing.py — sys.stdin.read token reader, clean delimiter splitter,
# and fast integer line parser for TCS CodeVita competitive programming.
# Time: O(N) per parse  Space: O(N) for token storage

import sys
from typing import List, Iterator


def read_tokens() -> List[str]:
    """Read all whitespace-separated tokens from stdin at once."""
    return sys.stdin.read().split()


def token_reader() -> Iterator[str]:
    """Generator yielding tokens one at a time from stdin (lazy, memory-efficient)."""
    for line in sys.stdin:
        yield from line.split()


class FastReader:
    """Buffered token reader: call next_int(), next_str(), next_line()."""
    def __init__(self) -> None:
        self._data = sys.stdin.buffer.read().decode()
        self._tokens = iter(self._data.split())

    def next_str(self) -> str:
        return next(self._tokens)

    def next_int(self) -> int:
        return int(next(self._tokens))

    def next_float(self) -> float:
        return float(next(self._tokens))


def split_delim(s: str, delim: str = ",") -> List[str]:
    """Split string by delimiter and strip whitespace from each token.
    Skips empty tokens. Works with multi-char delimiters.
    Example: split_delim('1, 2,  3', ',') -> ['1', '2', '3']
    """
    return [tok.strip() for tok in s.split(delim) if tok.strip()]


def parse_ints(line: str) -> List[int]:
    """Extract all integers from a string with mixed delimiters.
    Works on lines like '3 5; 7,  2\\t8' -> [3, 5, 7, 2, 8].
    Handles negative numbers.
    """
    import re
    return list(map(int, re.findall(r'-?\d+', line)))


def read_int_lines(n: int) -> List[List[int]]:
    """Read n lines, each containing space-separated integers.
    Returns a list of lists of ints.
    """
    return [list(map(int, input().split())) for _ in range(n)]


def read_grid(rows: int) -> List[List[int]]:
    """Read a grid of integers (rows x cols), one row per line."""
    return [list(map(int, input().split())) for _ in range(rows)]


def read_char_grid(rows: int) -> List[List[str]]:
    """Read a character grid (rows x cols), one row per line (no spaces)."""
    return [list(input()) for _ in range(rows)]
