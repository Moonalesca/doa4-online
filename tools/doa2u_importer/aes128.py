"""Pure-Python AES-128 (FIPS-197) on one 16-byte block. decrypt_block is what the XEX reader uses; encrypt_block exists
for the test fixtures. The S-box is computed at import time from its definition (GF(2^8) inverse + affine map)."""


def _rotl8(x, s):
    return ((x << s) | (x >> (8 - s))) & 0xFF


def _make_sbox():
    sbox = [0] * 256
    p = q = 1
    while True:
        p = p ^ ((p << 1) & 0xFF) ^ (0x1B if p & 0x80 else 0)  # p * 3
        q ^= q << 1  # q / 3
        q ^= q << 2
        q ^= q << 4
        q &= 0xFF
        if q & 0x80:
            q ^= 0x09
        sbox[p] = (q ^ _rotl8(q, 1) ^ _rotl8(q, 2) ^ _rotl8(q, 3) ^ _rotl8(q, 4) ^ 0x63) & 0xFF
        if p == 1:
            break
    sbox[0] = 0x63
    return sbox


def _gmul(a, b):
    r = 0
    while b:
        if b & 1:
            r ^= a
        a = ((a << 1) ^ (0x1B if a & 0x80 else 0)) & 0xFF
        b >>= 1
    return r


SBOX = _make_sbox()
INV_SBOX = [0] * 256
for _i, _v in enumerate(SBOX):
    INV_SBOX[_v] = _i
_M = {n: [_gmul(i, n) for i in range(256)] for n in (2, 3, 9, 11, 13, 14)}
M2, M3, M9, M11, M13, M14 = _M[2], _M[3], _M[9], _M[11], _M[13], _M[14]
_RCON = [0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36]
# State index i = row + 4 * column (column-major, as FIPS-197 lays out the input bytes).
_SHIFT = [(i % 4) + 4 * (((i // 4) + (i % 4)) % 4) for i in range(16)]      # new[i] = old[_SHIFT[i]]
_INV_SHIFT = [(i % 4) + 4 * (((i // 4) - (i % 4)) % 4) for i in range(16)]


def _expand(key):
    if len(key) != 16:
        raise ValueError("AES-128 key must be 16 bytes")
    w = [list(key[4 * i:4 * i + 4]) for i in range(4)]
    for i in range(4, 44):
        t = list(w[i - 1])
        if i % 4 == 0:
            t = t[1:] + t[:1]
            t = [SBOX[b] for b in t]
            t[0] ^= _RCON[i // 4 - 1]
        w.append([a ^ b for a, b in zip(w[i - 4], t)])
    return [sum(w[4 * r:4 * r + 4], []) for r in range(11)]


class AES128:
    def __init__(self, key):
        self._rk = _expand(bytes(key))

    def encrypt_block(self, block):
        if len(block) != 16:
            raise ValueError("AES block must be 16 bytes")
        rk = self._rk
        s = [b ^ k for b, k in zip(block, rk[0])]
        for r in range(1, 11):
            s = [SBOX[s[j]] for j in _SHIFT]
            if r != 10:
                t = []
                for c in range(0, 16, 4):
                    a0, a1, a2, a3 = s[c], s[c + 1], s[c + 2], s[c + 3]
                    t += [M2[a0] ^ M3[a1] ^ a2 ^ a3, a0 ^ M2[a1] ^ M3[a2] ^ a3,
                          a0 ^ a1 ^ M2[a2] ^ M3[a3], M3[a0] ^ a1 ^ a2 ^ M2[a3]]
                s = t
            s = [b ^ k for b, k in zip(s, rk[r])]
        return bytes(s)

    def decrypt_block(self, block):
        if len(block) != 16:
            raise ValueError("AES block must be 16 bytes")
        rk = self._rk
        s = [b ^ k for b, k in zip(block, rk[10])]
        for r in range(9, -1, -1):
            s = [INV_SBOX[s[j]] for j in _INV_SHIFT]
            s = [b ^ k for b, k in zip(s, rk[r])]
            if r != 0:
                t = []
                for c in range(0, 16, 4):
                    a0, a1, a2, a3 = s[c], s[c + 1], s[c + 2], s[c + 3]
                    t += [M14[a0] ^ M11[a1] ^ M13[a2] ^ M9[a3], M9[a0] ^ M14[a1] ^ M11[a2] ^ M13[a3],
                          M13[a0] ^ M9[a1] ^ M14[a2] ^ M11[a3], M11[a0] ^ M13[a1] ^ M9[a2] ^ M14[a3]]
                s = t
        return bytes(s)


def encrypt_block(key, block):
    return AES128(key).encrypt_block(block)


def decrypt_block(key, block):
    return AES128(key).decrypt_block(block)
