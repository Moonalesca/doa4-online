"""Prove specialized index remapping matches the original uint32 operations."""
import random

MASK = 0xFFFFFF
rng = random.Random(319)

def original(i, offset, lo, hi, close):
    index = 0 if i == close else i
    return min(max(((index + offset) & 0xFFFFFFFF) & MASK, lo), hi)

def specialized(i, offset, lo, hi, close):
    flags = int(offset == 0) | (int(lo == 0) << 1) | (int(hi >= MASK) << 2) | (int(close == 0) << 3)
    index = i if flags & 8 or i != close else 0
    if not flags & 1:
        index = (index + offset) & 0xFFFFFFFF
    index &= MASK
    if not flags & 2:
        index = max(index, lo)
    if not flags & 4:
        index = min(index, hi)
    return index

for _ in range(100000):
    i = rng.getrandbits(32)
    offset = rng.choice([0, rng.getrandbits(32)])
    lo = rng.choice([0, rng.randrange(MASK + 1)])
    hi = rng.choice([MASK, rng.randrange(lo, MASK + 1)])
    close = rng.choice([0, i, rng.getrandbits(32)])
    assert original(i, offset, lo, hi, close) == specialized(i, offset, lo, hi, close)
print("100,000 vertex-index range and line-loop cases matched")
