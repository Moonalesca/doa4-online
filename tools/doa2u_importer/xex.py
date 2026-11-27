"""XEX2 range reader: bytes of the executable image at given guest addresses, read from an encrypted, basic-compressed
XEX2 (the recipe of doax2_work/tools/xexdump.py, ported to the standard library).

Header: magic 'XEX2'; pe_off = u32 at +0x8; security info offset = u32 at +0x10; optional header count = u32 at +0x14,
table of (key, value) at +0x18. Key 0x3FF = file format info: info size u32, encryption u16, compression u16, then
(data_size, zero_size) basic blocks. Image base = security info +0x110. Encryption 1: the body from pe_off is ONE
AES-128-CBC stream (zero IV) under the session key = AES-ECB-decrypt(retail key, security info +0x150..+0x160).
The image is the basic blocks expanded: data_size bytes of plaintext body, then zero_size zero bytes.

Only the AES blocks that cover a requested range are decrypted: P_i = D(C_i) xor C_(i-1), C_(-1) = 16 zero bytes.
"""
import os
import struct

from . import ImportRefused
from .aes128 import AES128

# The Xbox 360 retail XEX key (a platform constant, not bytes of a game file).
RETAIL_KEY = bytes.fromhex("20B185A59D28FDC340583FBB0896BF91")
FILE_FORMAT_INFO = 0x3FF


class XexImage:
    """The parsed header of one XEX2 file and the map from image offsets to body offsets."""

    def __init__(self, path, retail_key=RETAIL_KEY):
        self.path = str(path)
        with open(path, "rb") as f:
            head = f.read(0x18)
            if head[:4] != b"XEX2":
                raise ImportRefused(path, "not an XEX2 file (magic %r)" % head[:4])
            if len(head) < 0x18:
                raise ImportRefused(path, "too short for an XEX2 header (%d bytes)" % len(head))
            self.pe_off, sec_off, nopt = struct.unpack_from(">I4xII", head, 8)
            f.seek(0, os.SEEK_END)
            file_size = f.tell()
            if self.pe_off > file_size:  # never read a length the file grants itself past its own end
                raise ImportRefused(path, "XEX2 header truncated (PE offset 0x%X, file 0x%X bytes)"
                                    % (self.pe_off, file_size))
            f.seek(0)
            hdr = f.read(self.pe_off)
            self.body_len = (file_size - self.pe_off) // 16 * 16
        try:
            ffi = None
            for i in range(nopt):
                key, value = struct.unpack_from(">II", hdr, 0x18 + 8 * i)
                if key == FILE_FORMAT_INFO:
                    ffi = value
            if ffi is None:
                raise ImportRefused(path, "no file format info header (0x3FF)")
            info_size, self.encryption, compression = struct.unpack_from(">IHH", hdr, ffi)
            if self.encryption not in (0, 1):
                raise ImportRefused(path, "encryption %d is not supported" % self.encryption)
            if compression == 2:
                raise ImportRefused(path, "compression 2 (LZX) is not supported")
            if compression != 1:
                raise ImportRefused(path, "compression %d is not supported" % compression)
            blocks = [struct.unpack_from(">II", hdr, ffi + 8 + 8 * n) for n in range((info_size - 8) // 8)]
            self.base = struct.unpack_from(">I", hdr, sec_off + 0x110)[0]
            wrapped = hdr[sec_off + 0x150:sec_off + 0x160]
        except struct.error:
            raise ImportRefused(path, "XEX2 header truncated")
        if self.encryption == 1 and len(wrapped) != 16:
            raise ImportRefused(path, "session key truncated (security info +0x150 lies past the header)")
        self.session = AES128(AES128(retail_key).decrypt_block(wrapped)) if self.encryption == 1 else None
        # segments: (image offset, data size, zero size, body offset)
        self.segments = []
        img = body = 0
        for data_size, zero_size in blocks:
            self.segments.append((img, data_size, zero_size, body))
            img += data_size + zero_size
            body += data_size
        self.image_size = img

    def _body(self, f, start, end):
        """Plaintext body bytes [start, end)."""
        if end > self.body_len:
            raise ImportRefused(self.path, "body truncated (needs 0x%X bytes, holds 0x%X)" % (end, self.body_len))
        if self.encryption == 0:
            f.seek(self.pe_off + start)
            return f.read(end - start)
        first, last = start // 16, (end - 1) // 16
        read_from = max(first - 1, 0)
        f.seek(self.pe_off + 16 * read_from)
        cipher = f.read(16 * (last + 1 - read_from))
        out = bytearray()
        for i in range(first, last + 1):
            c = cipher[16 * (i - read_from):16 * (i - read_from) + 16]
            prev = cipher[16 * (i - 1 - read_from):16 * (i - read_from)] if i > 0 else bytes(16)
            out += bytes(a ^ b for a, b in zip(self.session.decrypt_block(c), prev))
        return bytes(out[start - 16 * first:end - 16 * first])

    def read(self, f, address, size):
        off = address - self.base
        if address < self.base or off + size > self.image_size:
            raise ImportRefused(self.path, "range 0x%08X+0x%X is outside the image (0x%08X-0x%08X)"
                                % (address, size, self.base, self.base + self.image_size))
        out = bytearray()
        end = off + size
        for img, data_size, zero_size, body in self.segments:
            seg_end = img + data_size + zero_size
            if seg_end <= off or img >= end:
                continue
            a, b = max(off, img), min(end, img + data_size)
            if a < b:
                out += self._body(f, body + a - img, body + b - img)
            za, zb = max(off, img + data_size), min(end, seg_end)
            if za < zb:
                out += bytes(zb - za)
        return bytes(out)


def read_ranges(xex_path, ranges, retail_key=RETAIL_KEY):
    """bytes of the image at each (address, size), in order."""
    image = XexImage(xex_path, retail_key)
    with open(xex_path, "rb") as f:
        return [image.read(f, address, size) for address, size in ranges]
