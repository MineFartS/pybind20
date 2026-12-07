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

def dynamic_metadata(field: str, settings: dict[str, object] | None = None) -> str:
    assert field == "version"
    return __version__

