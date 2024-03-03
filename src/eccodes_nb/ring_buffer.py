class RingBuffer:
    def __init__(self, size: int):
        self._data = bytearray(size)
        self._head = 0
        self._tail = 0
        self._empty = True

    @property
    def size(self) -> int:
        return len(self._data)

    def __len__(self) -> int:
        if self._empty:
            return 0
        if self._head > self._tail:
            return self._head - self._tail
        return self.size - self._tail + self._head

    @property
    def free(self) -> int:
        return self.size - len(self)

    def _read(self, size: int = -1, advance: bool = True) -> bytes:
        if size < 0 or size > len(self):
            size = len(self)
        ptr = self._tail + size
        buf = self._data[self._tail : ptr]
        if ptr >= self.size:
            ptr -= self.size
            buf += self._data[:ptr]
        if advance:
            self._tail = ptr
            self._empty = self._head == self._tail
            assert self._tail <= self._head
            assert len(buf) == size
        return bytes(buf)

    def read(self, size: int = -1) -> bytes:
        return self._read(size, advance=True)

    def peek(self, size: int = -1) -> bytes:
        return self._read(size, advance=False)

    def write(self, data: bytes) -> int:
        size = min(len(data), self.free)
        ptr = min(self._head + size, self.size)
        ckpt = ptr - self._head
        self._data[self._head : ptr] = data[:ckpt]
        if ckpt < size:
            ptr = size - ckpt
            self._data[:ptr] = data[ckpt:size]
        self._head = ptr
        self._empty = False
        return size
