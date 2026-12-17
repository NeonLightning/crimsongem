"""Round-trip a user-supplied ISO through CSO v1 with mixed plain and compressed sectors."""
from array import array
from pathlib import Path
import hashlib
import struct
import subprocess
import tempfile
import sys
import zlib

source = Path(sys.argv[1])
unpack = Path(__file__).resolve().parents[1] / "build/linux/.support/bin/unpack-cso"
size = source.stat().st_size
block = 2048
assert size == 878641152
with tempfile.TemporaryDirectory() as temp:
    target = Path(temp) / "US test.CSO"
    result = Path(temp) / "disc.iso"
    with source.open('rb') as disc, target.open('xb') as out:
        out.write(struct.pack('<4sI Q I BBH', b'CISO', 24, size, block, 1, 2, 0))
        index = array('I')
        out.seek(24 + 4 * (size // block + 1))
        while data := disc.read(block):
            packed = zlib.compress(data, level=1, wbits=-15)
            plain = len(packed) >= block or len(index) % 100 == 0
            index.append((out.tell() >> 2) | (int(plain) << 31))
            out.write(data if plain else packed)
            out.write(bytes(-out.tell() % 4))
        index.append(out.tell() >> 2)
        if sys.byteorder != 'little':
            index.byteswap()
        out.seek(24)
        index.tofile(out)

    command = [unpack, target, result]
    subprocess.run(command, check=True)
    with source.open("rb") as original, result.open("rb") as expanded:
        assert hashlib.file_digest(original, "sha256").digest() == hashlib.file_digest(expanded, "sha256").digest()
    result.unlink()
    with target.open("r+b") as f:
        f.seek(24)
        f.write(bytes(4))  # First block cannot overlap the header.
    assert subprocess.run(command).returncode == 3
    assert not result.exists()
    target.write_bytes(b"CISO")
    assert subprocess.run(command).returncode == 3
    assert not result.exists()
    print("CSO round trip and invalid image checks passed")
