import os
from collections.abc import Iterator
from pathlib import Path

import httpx

from ._eccodes_nb import *
from .ring_buffer import RingBuffer


def from_file(infile: Path) -> Iterator[Field]:
    reader = Reader(infile)

    if defs := os.environ.get("ECCODES_DEFINITIONS_PATH"):
        reader.set_definitions_path(defs)

    while (field := reader.next()) is not None:
        yield field


def from_url(
    url: str,
    buffer_size: int = 256 * 1024**2,
    chunk_size: int = 1024**2,
) -> Iterator[Field]:
    buf = RingBuffer(buffer_size)

    with httpx.stream("GET", url) as resp:
        for data in resp.iter_bytes(chunk_size):
            if buf.write(data) != len(data):
                raise RuntimeError("ring buffer too small")
            while True:
                length = int.from_bytes(buf.peek(16)[12:], "big")
                if length > len(buf):
                    break
                yield make_field(buf.read(length))
