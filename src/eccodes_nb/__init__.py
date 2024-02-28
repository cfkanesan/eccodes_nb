import os
from collections.abc import Iterator
from pathlib import Path

from ._eccodes_nb import *


def from_file(infile: Path) -> Iterator[Field]:
    reader = Reader(infile)

    if defs := os.environ.get("ECCODES_DEFINITIONS_PATH"):
        reader.set_definitions_path(defs)

    while (field := reader.next()) is not None:
        yield field
