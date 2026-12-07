# This file will be replaced in the wheel with a hard-coded version. This only
# exists to allow running directly from source without installing (not
# recommended, but supported).

from __future__ import annotations

from datetime import date
from pathlib import Path

DIR = Path(__file__).parent.resolve()

__version__ = date.today().isoformat().replace('-', '.')

def _to_int(s: str) -> int | str:
    try:
        return int(s)
    except ValueError:
        return s


version_info = tuple(_to_int(s) for s in __version__.split("."))
