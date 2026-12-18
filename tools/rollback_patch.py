"""Writes the store-checked copy of the generated recompiled code for the rollback target (rollback savestate core,
Stage 3, T10a; ledger R94; plan rulings R-2, R-3, R-4).

  py -3 -I tools/rollback_patch.py <generated dir> <out dir>

Reads the 90 files of <generated dir> (86 dead_or_alive_4_recomp.<n>.cpp, dead_or_alive_4_init.h,
dead_or_alive_4_init.cpp, dead_or_alive_4_register.cpp, sources.cmake) and writes into <out dir> a copy in which every
guest store of the recompiled code is preceded by the store-map test ("scratch mode 1": every store tested, stack
stores included):
  - each raw store line of the recomp files (stvx, dcbz, dcbzl, stwcx, stdcx; classed by its whole line form after one
    leading TAB) gets REX_STORE_CHECK_ALIGNED(ea, <N>); right after its TAB; nothing else in those files changes;
  - in dead_or_alive_4_init.h the four scalar store macros and the four MMIO store macros are replaced by checked
    forms, with the test functions and the declaration of rex_savestate_miss (the SDK's, savestate.h) before them;
  - the other three files are copied byte for byte.
The store test's form is carried from tarball/doa4-recomp (runtime/ppc_overrides.h, GPL-3.0).

Text inside a /* */ comment, a // comment (with its backslash continuations), a string or a character literal is never
a site and never counted: each file is first masked (those bytes become spaces, line breaks kept) and every count and
line class is taken on the masked text.

Everything is counted against fixed expectations (EXPECT) and built in memory and asserted before anything is written;
each file is then written to a sibling temp file in <out dir> and renamed over its target, and a file whose bytes
already equal the target's is not rewritten. Last, on success only, <out dir>/rollback_patch.stamp gets the counts line.
Exit 0 with a last line "patch ok: <counts>", or exit 2 with "patch REFUSED: <why>"; exit 1 is an unexpected exception.
ROLLBACK_PATCH_EXPECT=<json file> replaces EXPECT (tests only; the first line printed then names it).
"""
import concurrent.futures
import json
import os
import pickle
import re
import sys

LF = bytes([10])
CR = bytes([13])
TAB = bytes([9])
CRLF = CR + LF
STAMP = "rollback_patch.stamp"
TMP_SUFFIX = ".rbp-tmp"
HEADER = "dead_or_alive_4_pch.h"
OTHERS = ["dead_or_alive_4_init.h", "dead_or_alive_4_init.cpp", "dead_or_alive_4_register.cpp", "sources.cmake"]
FUNCS_HEADER = "dead_or_alive_4_funcs.h"
FUNCS_RE = re.compile(r"^dead_or_alive_4_funcs\.(0|[1-9][0-9]*)\.h$")
IGNORED_META = {"codegen.build.stamp", "codegen.mmio.json", "codegen.partition.json", "codegen.stamp"}
RECOMP = re.compile(r"^dead_or_alive_4_recomp\.(0|[1-9][0-9]*)\.cpp$")

# The census of the ReXGlue v0.13.0 base (wt-rbk-rx13). Row names are the ones refusals print.
EXPECT = {
    "recomp files": 168,
    "REX_STORE_U8(": 14094, "REX_STORE_U16(": 7682, "REX_STORE_U32(": 115465, "REX_STORE_U64(": 9029,
    "REX_STACK_STORE_U8(": 4995, "REX_STACK_STORE_U16(": 2582, "REX_STACK_STORE_U32(": 121081, "REX_STACK_STORE_U64(": 16006,
    "REX_MM_STORE_U8(": 0, "REX_MM_STORE_U16(": 0, "REX_MM_STORE_U32(": 2, "REX_MM_STORE_U64(": 0,
    "REX_STORE_CHECK_ALIGNED(": 0, "REX_STORE_STACK_U": 0,
    "REX_RAW_ADDR( lines": 103939,
    "store stvx": 32697, "store dcbz": 0, "store dcbzl": 71, "store stwcx": 63, "store stdcx": 4,
    "store stvlx": 221, "store stvrx": 53, "store stvp": 11,
    "load vector": 70768, "load reserved u32": 49, "load reserved u64": 2,
}
SCALAR_ROWS = [
    "REX_STORE_U8(", "REX_STORE_U16(", "REX_STORE_U32(", "REX_STORE_U64(",
    "REX_STACK_STORE_U8(", "REX_STACK_STORE_U16(", "REX_STACK_STORE_U32(", "REX_STACK_STORE_U64(",
    "REX_MM_STORE_U8(", "REX_MM_STORE_U16(", "REX_MM_STORE_U32(", "REX_MM_STORE_U64(",
    "REX_STORE_CHECK_ALIGNED(", "REX_STORE_STACK_U",
]
NOT_IDENT = rb"(?<![A-Za-z0-9_])"
ROW_RE = {r: re.compile(NOT_IDENT + re.escape(r.encode())) for r in SCALAR_ROWS}
RAW_RE = re.compile(NOT_IDENT + re.escape(b"REX_RAW_ADDR("))
INLINE_CALL_RE = re.compile(
    rb"^\t__(?:save|rest)(?:(?:gprlr|fpr)_(?:1[4-9]|2[0-9]|3[01])|vmx_(?:1[4-9]|2[0-9]|3[01]|6[4-9]|[7-9][0-9]|1[01][0-9]|12[0-7]))\(ctx, base\);\r?$"
)
INLINE_CALL_PREFIX = b"rb_inline::"
_R1_DERIVED_RE = re.compile(rb"^\tctx\.(r\d+)\.s64 = ctx\.(r\d+)\.s64 \+ (-?\d+);\r?$")
_R1_COPY_RE = re.compile(rb"^\tctx\.(r\d+)\.u64 = ctx\.(r\d+)\.u64;\r?$")
_REG_IMM_RE = re.compile(rb"^\tctx\.(r\d+)\.s64 = (-?\d+);\r?$")
_REG_WRITE_RE = re.compile(rb"^\tctx\.(r\d+)\.")
_EA_ONE_RE = re.compile(rb"^\tea = \(ctx\.(r\d+)\.u32\) & ~0xF;\r?$")
_EA_TWO_RE = re.compile(rb"^\tea = \(ctx\.(r\d+)\.u32 \+ ctx\.(r\d+)\.u32\) & ~0xF;\r?$")
_CALL_LINE_RE = re.compile(rb"^\t(?:sub_|__imp__|rb_inline::|__save|__rest|REX_CALL_|REX_TAIL_)")
_DIRECT_SUB_CALL_RE = re.compile(rb"^\t(sub_[0-9A-Fa-f]{8})\(ctx, base\);\r?$")
_TAIL_SUB_CALL_RE = re.compile(rb"^\tREX_MUSTTAIL return (sub_[0-9A-Fa-f]{8})\(ctx, base\);\r?$")
_LABEL_RE = re.compile(rb"^(loc_[0-9A-Fa-f]+):")
_GOTO_RE = re.compile(rb"goto (loc_[0-9A-Fa-f]+);")
_SPIN_CALL_RE = re.compile(rb"\b(?:sub_[0-9A-Fa-f]+|__imp__|REX_CALL_|REX_TAIL_|__save|__rest|ppc_|rex::)")
_SPIN_LOAD_RE = re.compile(rb"REX_(?:MM_)?LOAD_U\d+\(([^)]+)\)")
_SPIN_REG_USE_RE = re.compile(rb"ctx\.(r\d+)\.")
_SPIN_FENCE_PREFIX = b"{ std::atomic_signal_fence(std::memory_order_acq_rel); "
_VSCR_WRITE_RE = re.compile(rb"\bvscr\.(?:Write|nj\s*=)")
_SET_FLUSH_NJ_RE = re.compile(rb"^\tctx\.fpscr\.SetFlushMode\(ctx\.vscr\.nj\);(\r?)$")
_DIS_FLUSH_RE = re.compile(rb"^\tctx\.fpscr\.DisableFlushMode(?:Unconditional)?\(\);(\r?)$")
_LFS_CONV_RE = re.compile(rb"^\t((?:ctx\.)?f\d+)\.f64 = f64\(([A-Za-z0-9_.]+)\.f32\);(\r?)$")
_STFS_CONV_RE = re.compile(rb"^\t([A-Za-z0-9_.]+)\.f32 = f32\(((?:ctx\.)?f\d+)\.f64\);(\r?)$")
_FMR_RE = re.compile(rb"^\t(?:ctx\.)?f\d+\.f64 = (?:ctx\.)?f\d+\.f64;\r?$")
_FCFID_RE = re.compile(rb"^\t(?:ctx\.)?f\d+\.f64 = f64\((?:ctx\.)?f\d+\.s64\);\r?$")
_FLUSH_CALL_RE = re.compile(rb"\(ctx, base\)|REX_CALL_|REX_TAIL_")
_HOOK_SKIP_COPY_FILES = {"doa4_doa2u_copies.cpp", "doa4_stage_tiers_copies.cpp", "doa4_ultrawide_copies.cpp", "rp_gap.cpp"}
_SRC_SUB_ANY_RE = re.compile(r"\b(sub_[0-9A-Fa-f]{8})\b")
_SRC_HOOK_MACRO_RE = re.compile(
    r"\b(?:REX_HOOK(?:_RAW|_STUB)?|REX_EXPORT|DEFINE_REX_FUNC|[A-Z0-9_]+_HOOK|NP_TRACE_CALL)\s*\(\s*(sub_[0-9A-Fa-f]{8})\b"
)
_SRC_IMP_SUB_RE = re.compile(r"\b__imp__(sub_[0-9A-Fa-f]{8})\b")
_SRC_VOID_SUB_RE = re.compile(r"\bvoid\s+(sub_[0-9A-Fa-f]{8})\s*\(")

# Every line holding REX_RAW_ADDR( is one of these, by its text after exactly one leading TAB:
# (class name, prefix, inserted check bytes or None, expected REX_RAW_ADDR( uses on the line).
CLASSES = [
    ("store stvx", b"simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), ",
     b"REX_STORE_CHECK_ALIGNED(ea, 16); ", 1),
    ("store dcbz", b"memset((void*)REX_RAW_ADDR(ea), 0, 32);",
     b"REX_STORE_CHECK_ALIGNED(ea, 32); ", 1),
    ("store dcbzl", b"memset((void*)REX_RAW_ADDR(ea), 0, 128);",
     b"REX_STORE_CHECK_ALIGNED(ea, 128); ", 1),
    ("store stwcx", b"cr0.eq = reinterpret_cast<std::atomic<u32>*>(REX_RAW_ADDR(ea))->compare_exchange_strong(",
     b"REX_STORE_CHECK_ALIGNED(ea, 4); ", 1),
    ("store stdcx", b"cr0.eq = reinterpret_cast<std::atomic<u64>*>(REX_RAW_ADDR(ea))->compare_exchange_strong(",
     b"REX_STORE_CHECK_ALIGNED(ea, 8); ", 1),
    ("store stvlx", b"rex::ppc::simd::StoreVectorLeft(REX_RAW_ADDR(ea), ",
     b"REX_STORE_CHECK_ALIGNED(ea, 16); ", 1),
    ("store stvrx", b"rex::ppc::simd::StoreVectorRight(REX_RAW_ADDR(ea & ~0xF), ",
     b"REX_STORE_CHECK_ALIGNED(ea & ~0xF, 16); ", 1),
    ("store stvp", b"rex::ppc::simd::StoreVectorPair(REX_RAW_ADDR(ea), ea, REX_RAW_ADDR(temp.u32 & ~0xF), ",
     b"REX_STORE_CHECK_ALIGNED(ea, 16); REX_STORE_CHECK_ALIGNED(temp.u32 & ~0xF, 16); ", 2),
    ("load vector", b"simde_mm_store_si128((simde__m128i*)ctx.v", None, 1),
    ("load reserved u32", b"reserved.u32 = *(u32*)REX_RAW_ADDR(ea);", None, 1),
    ("load reserved u64", b"reserved.u64 = *(u64*)REX_RAW_ADDR(ea);", None, 1),
]
INSERT = {k: ins for k, _, ins, _ in CLASSES if ins}
PREFIX = {k: p for k, p, _, _ in CLASSES}
USES = {k: u for k, _, _, u in CLASSES}

# Comments, strings and character literals; the last three alternatives match only an unterminated one.
TOKEN = re.compile(
    rb"/\*.*?\*/"
    rb"|//(?:\\\r?\n|[^\n])*"
    rb'|"(?:\\(?:\r?\n|.)|[^"\\\r\n])*"'
    rb"|'(?:\\(?:\r?\n|.)|[^'\\\r\n])*'"
    rb"|/\*|\"|'",
    re.S)
MASK = bytes(b if b in (10, 13) else 32 for b in range(256))

# ---- the header: anchors (the input's text) and their checked replacements (the scratch header's mode 1 forms)


def macro(lines, width=None):
    """A multi-line macro: every line but the last ends in a backslash, padded to width or after one space."""
    out = []
    for n, x in enumerate(lines):
        if n == len(lines) - 1:
            out.append(x)
        elif width:
            out.append(x.ljust(width) + chr(92))
        else:
            out.append(x + " " + chr(92))
    return out


ANCHOR_SCALAR = [
    "#define REX_STORE_U8(x, y) \\",
    "  (*reinterpret_cast<volatile u8*>(base + static_cast<u32>(x) + REX_PHYS_HOST_OFFSET(x)) = (y))",
    "#define REX_STORE_U16(x, y) \\",
    "  (*reinterpret_cast<volatile u16*>(base + static_cast<u32>(x) + REX_PHYS_HOST_OFFSET(x)) = __builtin_bswap16(y))",
    "#define REX_STORE_U32(x, y) \\",
    "  (*reinterpret_cast<volatile u32*>(base + static_cast<u32>(x) + REX_PHYS_HOST_OFFSET(x)) = __builtin_bswap32(y))",
    "#define REX_STORE_U64(x, y) \\",
    "  (*reinterpret_cast<volatile u64*>(base + static_cast<u32>(x) + REX_PHYS_HOST_OFFSET(x)) = __builtin_bswap64(y))",
]
ANCHOR_STACK = [
    "#define REX_STACK_STORE_U8(x, y) (*reinterpret_cast<volatile u8*>(REX_STACK_ADDR(x)) = (y))",
    "#define REX_STACK_STORE_U16(x, y) (*reinterpret_cast<volatile u16*>(REX_STACK_ADDR(x)) = __builtin_bswap16(y))",
    "#define REX_STACK_STORE_U32(x, y) (*reinterpret_cast<volatile u32*>(REX_STACK_ADDR(x)) = __builtin_bswap32(y))",
    "#define REX_STACK_STORE_U64(x, y) (*reinterpret_cast<volatile u64*>(REX_STACK_ADDR(x)) = __builtin_bswap64(y))",
]
_MM_IF = "    if (rex::ppc::IsMMIOBlockAddress(_mmio_addr)) {" + " " * 58 + "\\"
ANCHOR_MMIO = (
    [
        "#define REX_MM_STORE_U8(addr, val)".ljust(104) + "\\",
        "  do {".ljust(104) + "\\",
        "    u32 _mmio_addr = (addr);".ljust(104) + "\\",
        _MM_IF,
        "      rex::ppc::MMIONarrowStore(_mmio_addr, 1);".ljust(104) + "\\",
        "    } else {".ljust(104) + "\\",
        "      *reinterpret_cast<volatile u8*>(base + _mmio_addr + REX_PHYS_HOST_OFFSET(_mmio_addr)) = (val);".ljust(104) + "\\",
        "    }".ljust(104) + "\\",
        "  } while (0)",
        "",
        "#define REX_MM_STORE_U16(addr, val)".ljust(104) + "\\",
        "  do {".ljust(104) + "\\",
        "    u32 _mmio_addr = (addr);".ljust(104) + "\\",
        _MM_IF,
        "      rex::ppc::MMIONarrowStore(_mmio_addr, 2);".ljust(104) + "\\",
        "    } else {".ljust(104) + "\\",
        "      *reinterpret_cast<volatile u16*>(base + _mmio_addr + REX_PHYS_HOST_OFFSET(_mmio_addr)) =".ljust(104) + "\\",
        "          __builtin_bswap16(val);".ljust(104) + "\\",
        "    }".ljust(104) + "\\",
        "  } while (0)",
        "",
        "#define REX_MM_STORE_U32(addr, val)".ljust(104) + "\\",
        "  do {".ljust(104) + "\\",
        "    u32 _mmio_addr = (addr);".ljust(104) + "\\",
        _MM_IF,
        "      rex::ppc::MMIOStore32(_mmio_addr, static_cast<u32>(val));".ljust(104) + "\\",
        "    } else {".ljust(104) + "\\",
        "      *reinterpret_cast<volatile u32*>(base + _mmio_addr + REX_PHYS_HOST_OFFSET(_mmio_addr)) =".ljust(104) + "\\",
        "          __builtin_bswap32(val);".ljust(104) + "\\",
        "    }".ljust(104) + "\\",
        "  } while (0)",
        "",
        "#define REX_MM_STORE_U64(addr, val)".ljust(104) + "\\",
        "  do {".ljust(104) + "\\",
        "    u32 _mmio_addr = (addr);".ljust(104) + "\\",
        _MM_IF,
        "      u64 _mmio_value = static_cast<u64>(val);".ljust(104) + "\\",
        "      rex::ppc::MMIOStore32(_mmio_addr, static_cast<u32>(_mmio_value >> 32));".ljust(104) + "\\",
        "      rex::ppc::MMIOStore32(_mmio_addr + 4, static_cast<u32>(_mmio_value));".ljust(104) + "\\",
        "    } else {".ljust(104) + "\\",
        "      *reinterpret_cast<volatile u64*>(base + _mmio_addr + REX_PHYS_HOST_OFFSET(_mmio_addr)) =".ljust(104) + "\\",
        "          __builtin_bswap64(val);".ljust(104) + "\\",
        "    }".ljust(104) + "\\",
        "  } while (0)",
    ]
)

_MISS1 = 'extern "C" REX_SAVESTATE_API __attribute__((preserve_all, cold, noinline)) void rex_savestate_miss(uint32_t guest_address,'
_MISS2 = " " * 82 + "uint32_t length);"  # byte for byte savestate.h (82 spaces), so a unit that sees both compiles
CHECKED_SCALAR = [
    "// The store map test, in the form of tarball/doa4-recomp (runtime/ppc_overrides.h, GPL-3.0): one byte per 4 KB",
    "// guest page, 1 MB below the guest base; a set byte calls the miss function. Rollback target only: this block is",
    "// written by tools/rollback_patch.py; never edit by hand.",
    "#if defined(__AVX__)",
    '#error "rollback target: rex_savestate_miss saves only xmm0-xmm5 (preserve_all); build it with -march=x86-64-v2"',
    "#endif",
    _MISS1,
    _MISS2,
    "static inline __attribute__((always_inline)) void RexStoreCheck(const u8* base, u32 address, u32 size) {",
    "  const u8* map = base - 0x100000;",
    "  if (__builtin_expect((map[address >> 12] | map[(address + (size - 1)) >> 12]) != 0, 0))",
    "    rex_savestate_miss(address, size);",
    "}",
    "static inline __attribute__((always_inline)) void RexStoreCheckAligned(const u8* base, u32 address, u32 size) {",
    "  if (__builtin_expect((base - 0x100000)[address >> 12] != 0, 0))",
    "    rex_savestate_miss(address, size);",
    "}",
    "#define REX_STORE_CHECK(x, n) RexStoreCheck(base, static_cast<u32>(x), (n))",
    "#define REX_STORE_CHECK_ALIGNED(x, n) RexStoreCheckAligned(base, static_cast<u32>(x), (n))",
    "// Non-volatile scalar guest loads/stores (compiled with -fno-strict-aliasing; call-free spin-wait loops carry",
    "// std::atomic_signal_fence barriers; MMIO macros remain volatile) so LLVM can LICM/CSE/forward/vectorize.",
    "#undef REX_LOAD_U8",
    "#undef REX_LOAD_U16",
    "#undef REX_LOAD_U32",
    "#undef REX_LOAD_U64",
    "#define REX_LOAD_U8(x) (*reinterpret_cast<const u8*>(base + static_cast<u32>(x) + REX_PHYS_HOST_OFFSET(x)))",
    "#define REX_LOAD_U16(x) __builtin_bswap16(*reinterpret_cast<const u16*>(base + static_cast<u32>(x) + REX_PHYS_HOST_OFFSET(x)))",
    "#define REX_LOAD_U32(x) __builtin_bswap32(*reinterpret_cast<const u32*>(base + static_cast<u32>(x) + REX_PHYS_HOST_OFFSET(x)))",
    "#define REX_LOAD_U64(x) __builtin_bswap64(*reinterpret_cast<const u64*>(base + static_cast<u32>(x) + REX_PHYS_HOST_OFFSET(x)))",
    "#define REX_STORE_U8(x, y) do { const u32 _sa = static_cast<u32>(x); REX_STORE_CHECK_ALIGNED(_sa, 1); *reinterpret_cast<u8*>(base + _sa + REX_PHYS_HOST_OFFSET(_sa)) = (y); } while (0)",
    "#define REX_STORE_U16(x, y) do { const u32 _sa = static_cast<u32>(x); REX_STORE_CHECK(_sa, 2); *reinterpret_cast<u16*>(base + _sa + REX_PHYS_HOST_OFFSET(_sa)) = __builtin_bswap16(y); } while (0)",
    "#define REX_STORE_U32(x, y) do { const u32 _sa = static_cast<u32>(x); REX_STORE_CHECK(_sa, 4); *reinterpret_cast<u32*>(base + _sa + REX_PHYS_HOST_OFFSET(_sa)) = __builtin_bswap32(y); } while (0)",
    "#define REX_STORE_U64(x, y) do { const u32 _sa = static_cast<u32>(x); REX_STORE_CHECK(_sa, 8); *reinterpret_cast<u64*>(base + _sa + REX_PHYS_HOST_OFFSET(_sa)) = __builtin_bswap64(y); } while (0)",
]
def _build_inline_save_rest():
    """Inline Mode-2 stack prologue/epilogue helpers (__savegprlr/__restgprlr/__savefpr/__restfpr 14..31).

    In DOA4, all 18+18 GPR/LR and 18+18 FPR save/restore helpers write/read exclusively on the guest stack
    (792/792 __savefpr_* call sites pass an r1-derived pointer in r12), and account for ~1.60B cross-TU calls
    across 4 fights. Providing COMDAT inline copies in namespace rb_inline lets Clang/PGO inline hot call sites
    without modifying the real DEFINE_REX_FUNC symbols needed for indirect dispatch and host C++ callers.
    """
    out = [
        "#ifdef __cplusplus",
        "namespace rb_inline {",
    ]
    for n in range(14, 32):
        stmts = [f"REX_STACK_STORE_U64(ctx.r1.u32 + {-8 * (32 - r) - 8}, ctx.r{r}.u64);" for r in range(n, 32)]
        stmts.append("REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);")
        out.append(f"inline void __savegprlr_{n}(PPCContext& __restrict ctx, u8* base) {{ REX_FUNC_PROLOGUE(); "
                   + " ".join(stmts) + " }")
    for n in range(14, 32):
        stmts = [f"ctx.r{r}.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + {-8 * (32 - r) - 8});" for r in range(n, 32)]
        stmts.append("ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8); ctx.lr = ctx.r12.u64;")
        out.append(f"inline void __restgprlr_{n}(PPCContext& __restrict ctx, u8* base) {{ REX_FUNC_PROLOGUE(); "
                   + " ".join(stmts) + " }")
    for n in range(14, 32):
        stmts = [f"REX_STACK_STORE_U64(ctx.r12.u32 + {-8 * (32 - r)}, ctx.f{r}.u64);" for r in range(n, 32)]
        out.append(f"inline void __savefpr_{n}(PPCContext& __restrict ctx, u8* base) {{ REX_FUNC_PROLOGUE(); "
                   + " ".join(stmts) + " }")
    for n in range(14, 32):
        stmts = [f"ctx.f{r}.u64 = REX_STACK_LOAD_U64(ctx.r12.u32 + {-8 * (32 - r)});" for r in range(n, 32)]
        out.append(f"inline void __restfpr_{n}(PPCContext& __restrict ctx, u8* base) {{ REX_FUNC_PROLOGUE(); "
                   + " ".join(stmts) + " }")
    for lo, hi in ((14, 32), (64, 128)):
        for n in range(lo, hi):
            s_stmts = [
                f"simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR((ctx.r12.u32 + {-16 * (hi - r)}) & ~0xFu), "
                f"simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v{r}.u8), "
                f"simde_mm_load_si128((simde__m128i*)kVectorMaskL)));"
                for r in range(n, hi)
            ]
            s_stmts.append("ctx.r11.s64 = -16;")
            out.append(f"inline void __savevmx_{n}(PPCContext& __restrict ctx, u8* base) {{ REX_FUNC_PROLOGUE(); "
                       + " ".join(s_stmts) + " }")
            r_stmts = [
                f"simde_mm_store_si128((simde__m128i*)ctx.v{r}.u8, "
                f"simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR((ctx.r12.u32 + {-16 * (hi - r)}) & ~0xFu)), "
                f"simde_mm_load_si128((simde__m128i*)kVectorMaskL)));"
                for r in range(n, hi)
            ]
            r_stmts.append("ctx.r11.s64 = -16;")
            out.append(f"inline void __restvmx_{n}(PPCContext& __restrict ctx, u8* base) {{ REX_FUNC_PROLOGUE(); "
                       + " ".join(r_stmts) + " }")
    out += [
        "inline double lfs_f32_to_f64(u32 bits) noexcept {",
        "  if (__builtin_expect(((bits & 0x7FFFFFFFu) - 1u) >= 0x007FFFFFu, 1)) {",
        "    float f;",
        "    __builtin_memcpy(&f, &bits, sizeof(f));",
        "    return static_cast<double>(f);",
        "  }",
        "  const u32 m = bits & 0x007FFFFFu;",
        "  const u32 k = 31u - static_cast<u32>(__builtin_clz(m));",
        "  const u64 o = (static_cast<u64>(bits & 0x80000000u) << 32) |",
        "                (static_cast<u64>(874u + k) << 52) |",
        "                ((static_cast<u64>(m) << (52u - k)) & 0x000FFFFFFFFFFFFFull);",
        "  double d;",
        "  __builtin_memcpy(&d, &o, sizeof(d));",
        "  return d;",
        "}",
        "inline float stfs_f64_to_f32(PPCContext& ctx, double d) noexcept {",
        "  u64 bits;",
        "  __builtin_memcpy(&bits, &d, sizeof(bits));",
        "  if (__builtin_expect(((bits & 0x7FFFFFFFFFFFFFFFull) - 1ull) >= 0x3810000000000000ull, 1)) {",
        "    return static_cast<float>(d);",
        "  }",
        "  if ((ctx.fpscr.csr & PPCFPSCRRegister::kFlushMask) != 0) {",
        "    ctx.fpscr.DisableFlushMode();",
        "    const float f = static_cast<float>(d);",
        "    ctx.fpscr.EnableFlushMode();",
        "    return f;",
        "  }",
        "  return static_cast<float>(d);",
        "}",
        "}  // namespace rb_inline",
        "#endif",
    ]
    return out


# Mode 2: stack stores (100% r1-relative in DOA4) skip the store-map test; live thread & fiber stacks are saved and
# restored directly in HostBlock by rb_driver, and stack pages are not watched in rb_list. Stack memory is thread-local
# so non-volatile loads/stores allow Clang to optimize/forward/DSE stack spills while external calls remain barriers.
CHECKED_STACK = [
    "// Mode 2: REX_STACK_STORE_U* exempt from store-map test (live guest stacks saved directly in HostBlock).",
    "#undef REX_STACK_LOAD_U8",
    "#undef REX_STACK_LOAD_U16",
    "#undef REX_STACK_LOAD_U32",
    "#undef REX_STACK_LOAD_U64",
    "#define REX_STACK_LOAD_U8(x) (*reinterpret_cast<const u8*>(REX_STACK_ADDR(x)))",
    "#define REX_STACK_LOAD_U16(x) __builtin_bswap16(*reinterpret_cast<const u16*>(REX_STACK_ADDR(x)))",
    "#define REX_STACK_LOAD_U32(x) __builtin_bswap32(*reinterpret_cast<const u32*>(REX_STACK_ADDR(x)))",
    "#define REX_STACK_LOAD_U64(x) __builtin_bswap64(*reinterpret_cast<const u64*>(REX_STACK_ADDR(x)))",
    "#define REX_STACK_STORE_U8(x, y) (*reinterpret_cast<u8*>(REX_STACK_ADDR(x)) = (y))",
    "#define REX_STACK_STORE_U16(x, y) (*reinterpret_cast<u16*>(REX_STACK_ADDR(x)) = __builtin_bswap16(y))",
    "#define REX_STACK_STORE_U32(x, y) (*reinterpret_cast<u32*>(REX_STACK_ADDR(x)) = __builtin_bswap32(y))",
    "#define REX_STACK_STORE_U64(x, y) (*reinterpret_cast<u64*>(REX_STACK_ADDR(x)) = __builtin_bswap64(y))",
] + _build_inline_save_rest()
CHECKED_MMIO = (
    macro(["#define REX_MM_STORE_U8(addr, val)", "  do {", "    u32 _mmio_addr = (addr);",
           "    if (rex::ppc::IsMMIOBlockAddress(_mmio_addr)) {",
           "      rex::ppc::MMIONarrowStore(_mmio_addr, 1);",
           "    } else {", "      REX_STORE_CHECK_ALIGNED(_mmio_addr, 1);",
           "      *reinterpret_cast<volatile u8*>(base + _mmio_addr + REX_PHYS_HOST_OFFSET(_mmio_addr)) = (val);",
           "    }", "  } while (0)"]) + [""]
    + macro(["#define REX_MM_STORE_U16(addr, val)", "  do {", "    u32 _mmio_addr = (addr);",
             "    if (rex::ppc::IsMMIOBlockAddress(_mmio_addr)) {",
             "      rex::ppc::MMIONarrowStore(_mmio_addr, 2);",
             "    } else {", "      REX_STORE_CHECK(_mmio_addr, 2);",
             "      *reinterpret_cast<volatile u16*>(base + _mmio_addr + REX_PHYS_HOST_OFFSET(_mmio_addr)) =",
             "          __builtin_bswap16(val);", "    }", "  } while (0)"]) + [""]
    + macro(["#define REX_MM_STORE_U32(addr, val)", "  do {", "    u32 _mmio_addr = (addr);",
             "    if (rex::ppc::IsMMIOBlockAddress(_mmio_addr)) {",
             "      rex::ppc::MMIOStore32(_mmio_addr, static_cast<u32>(val));",
             "    } else {", "      REX_STORE_CHECK(_mmio_addr, 4);",
             "      *reinterpret_cast<volatile u32*>(base + _mmio_addr + REX_PHYS_HOST_OFFSET(_mmio_addr)) =",
             "          __builtin_bswap32(val);", "    }", "  } while (0)"]) + [""]
    + macro(["#define REX_MM_STORE_U64(addr, val)", "  do {", "    u32 _mmio_addr = (addr);",
             "    if (rex::ppc::IsMMIOBlockAddress(_mmio_addr)) {",
             "      u64 _mmio_value = static_cast<u64>(val);",
             "      rex::ppc::MMIOStore32(_mmio_addr, static_cast<u32>(_mmio_value >> 32));",
             "      rex::ppc::MMIOStore32(_mmio_addr + 4, static_cast<u32>(_mmio_value));",
             "    } else {", "      REX_STORE_CHECK(_mmio_addr, 8);",
             "      *reinterpret_cast<volatile u64*>(base + _mmio_addr + REX_PHYS_HOST_OFFSET(_mmio_addr)) =",
             "          __builtin_bswap64(val);", "    }", "  } while (0)"])
)
ANCHORS = [
    ("REX_STORE_U8..U64", ANCHOR_SCALAR, CHECKED_SCALAR),
    ("REX_STACK_STORE_U8..U64", ANCHOR_STACK, CHECKED_STACK),
    ("REX_MM_STORE_U8..U64", ANCHOR_MMIO, CHECKED_MMIO),
]


class Refuse(Exception):
    pass


def key(path):
    return os.path.normcase(os.path.realpath(path))


def inside(a, b):
    """True when path a (resolved, case-folded) lies inside path b."""
    try:
        return a != b and os.path.commonpath([a, b]) == b
    except ValueError:
        return False


def check_paths(gen, out):
    g, o = key(gen), key(out)
    if o == g:
        raise Refuse(f"out dir is the generated dir ({out})")
    if inside(o, g):
        raise Refuse(f"out dir is inside the generated dir ({out})")
    if inside(g, o):
        raise Refuse(f"generated dir is inside the out dir ({gen})")
    return g, o


def load_expect():
    path = os.environ.get("ROLLBACK_PATCH_EXPECT")
    if not path:
        return dict(EXPECT)
    print(f"expect override: {path}", flush=True)
    try:
        with open(path, "r", encoding="utf-8") as f:
            e = json.load(f)
    except (OSError, ValueError) as err:
        raise Refuse(f"expect override {path}: cannot be read: {err}")
    if not isinstance(e, dict) or set(e) != set(EXPECT):
        got = set(e) if isinstance(e, dict) else set()
        raise Refuse(f"expect override {path}: rows differ from the tool's: missing {sorted(set(EXPECT) - got)}, "
                     f"unknown {sorted(got - set(EXPECT))}")
    for k, v in e.items():
        if type(v) is not int or v < 0:
            raise Refuse(f"expect override {path}: row \"{k}\" is not a count: {v!r}")
    return {k: e[k] for k in EXPECT}


def mask(name, data):
    """data with every comment, string and character literal blanked (line breaks kept); refuses an unterminated one."""
    parts = []
    pos = 0
    for m in TOKEN.finditer(data):
        t = m.group()
        if t in (b"/*", b'"', b"'"):
            line = data.count(LF, 0, m.start()) + 1
            raise Refuse(f"{name}:{line}: unterminated comment or literal ({t.decode()})")
        parts.append(data[pos:m.start()])
        parts.append(t.translate(MASK))
        pos = m.end()
    parts.append(data[pos:])
    out = b"".join(parts)
    assert len(out) == len(data)
    return out


def read_inputs(gen, expect):
    if not os.path.isdir(gen):
        raise Refuse(f"generated dir not found: {gen}")
    names = sorted(os.listdir(gen))
    recomp = [n for n in names if RECOMP.match(n)]
    print(f"recomp files: expected {expect['recomp files']}, found {len(recomp)}")
    if len(recomp) != expect["recomp files"]:
        raise Refuse(f"census row \"recomp files\": expected {expect['recomp files']}, found {len(recomp)}")
    want = [f"dead_or_alive_4_recomp.{i}.cpp" for i in range(expect["recomp files"])]
    funcs_present = [n for n in names if n == FUNCS_HEADER or FUNCS_RE.match(n)]
    copy_extra = list(OTHERS)
    if funcs_present:
        want_funcs = [FUNCS_HEADER] + [f"dead_or_alive_4_funcs.{i}.h" for i in range(expect["recomp files"])]
        copy_extra.extend(want_funcs)
    missing = [n for n in want + [HEADER] + copy_extra if n not in names]
    if missing:
        raise Refuse(f"missing input file(s): {missing}")
    allowed = set(want + [HEADER] + copy_extra) | IGNORED_META
    extra = [n for n in names if n not in allowed]
    if extra:
        raise Refuse(f"unexpected file(s) in the generated dir: {extra}")
    data = {}
    for n in want + [HEADER] + copy_extra:
        p = os.path.join(gen, n)
        if not os.path.isfile(p):
            raise Refuse(f"input is not a file: {n}")
        with open(p, "rb") as f:
            data[n] = f.read()
    return want, copy_extra, data


def scan_hooked_subs(src_dir):
    """Conservatively collects every sub_XXXXXXXX symbol that may be hooked/defined in src_dir.

    Every non-comment sub_XXXXXXXX reference in host sources (and hook macros / __imp__ / definitions in copied-recomp
    files) is treated as hooked so direct calls to those symbols stay on the weak symbol, while all other ~23,400
    unhooked guest functions can be called directly via strong inlineable __imp__sub_XXXXXXXX.
    """
    if not os.path.isdir(src_dir):
        raise Refuse(f"hooks src dir not found: {src_dir}")
    hooked = set()
    for dirpath, _, filenames in os.walk(src_dir):
        for fn in filenames:
            if not fn.endswith((".cpp", ".h", ".hpp", ".c")):
                continue
            p = os.path.join(dirpath, fn)
            try:
                with open(p, "rb") as f:
                    raw = f.read()
            except OSError as err:
                raise Refuse(f"cannot read host source {p}: {err}")
            txt = mask(fn, raw).decode("latin-1")
            if fn in _HOOK_SKIP_COPY_FILES:
                for pat in (_SRC_HOOK_MACRO_RE, _SRC_IMP_SUB_RE, _SRC_VOID_SUB_RE):
                    for m in pat.finditer(txt):
                        hooked.add(m.group(1).encode("ascii"))
            else:
                for m in _SRC_SUB_ANY_RE.finditer(txt):
                    hooked.add(m.group(1).encode("ascii"))
    return hooked


def _elide_disable_flush(mlines, olines, marks):
    """Elides DisableFlushMode[Unconditional]() calls when exact intra-function CFG reachability proves no scalar FP
    instruction other than lfs/stfs/fmr/fneg/fabs/fnabs/fcfid/lfd/stfd is reachable before the next FlushMode reset,
    call, or return. Rewrites any lfs/stfs conversions reached on those paths to subnormal-safe rb_inline helpers.
    """
    elided = 0
    fn_starts = [i for i, ml in enumerate(mlines) if ml.startswith(b"DEFINE_REX_FUNC(")]
    if not fn_starts:
        return 0
    for idx, f0 in enumerate(fn_starts):
        f1 = fn_starts[idx + 1] if idx + 1 < len(fn_starts) else len(mlines)
        dis_lines = [i for i in range(f0, f1) if _DIS_FLUSH_RE.match(mlines[i])]
        if not dis_lines:
            continue
        lbl_map = {}
        for i in range(f0, f1):
            lm = _LABEL_RE.match(mlines[i])
            if lm:
                lbl_map[lm.group(1)] = i
        for di in dis_lines:
            visited = set()
            stack = [di + 1]
            unsafe = False
            lfs_hit = []
            stfs_hit = []
            while stack and not unsafe:
                cur = stack.pop()
                while cur < f1:
                    if cur in visited:
                        break
                    visited.add(cur)
                    ml = mlines[cur]
                    s = ml.strip()
                    if (
                        b"FlushMode" in ml
                        or s == b"return;"
                        or s == b"}"
                        or _FLUSH_CALL_RE.search(ml)
                    ):
                        break
                    if b"switch" in ml:
                        unsafe = True
                        break
                    if _LFS_CONV_RE.match(ml):
                        lfs_hit.append(cur)
                    elif _STFS_CONV_RE.match(ml):
                        stfs_hit.append(cur)
                    elif _FMR_RE.match(ml) or _FCFID_RE.match(ml):
                        pass
                    elif (
                        b".f64" in ml
                        or b".f32" in ml
                        or b"ctx.fpscr." in ml
                    ):
                        unsafe = True
                        break
                    gm = _GOTO_RE.search(ml)
                    if gm:
                        tgt = lbl_map.get(gm.group(1))
                        if tgt is None:
                            unsafe = True
                            break
                        stack.append(tgt)
                        if s.startswith(b"goto "):
                            break
                    cur += 1
            if unsafe:
                continue
            dm = _DIS_FLUSH_RE.match(olines[di])
            if not dm:
                continue
            olines[di] = b"\t/* flush-elided */" + dm.group(1)
            marks[di] = "elide flush"
            elided += 1
            for li in lfs_hit:
                if li in marks:
                    continue
                lm2 = _LFS_CONV_RE.match(olines[li])
                if lm2:
                    olines[li] = b"\t" + lm2.group(1) + b".f64 = rb_inline::lfs_f32_to_f64(" + lm2.group(2) + b".u32);" + lm2.group(3)
                    marks[li] = "lfs conv"
            for si in stfs_hit:
                if si in marks:
                    continue
                sm2 = _STFS_CONV_RE.match(olines[si])
                if sm2:
                    olines[si] = b"\t" + sm2.group(1) + b".f32 = rb_inline::stfs_f64_to_f32(ctx, " + sm2.group(2) + b".f64);" + sm2.group(3)
                    marks[si] = "stfs conv"
    return elided


def _patch_one_recomp(args):
    """Per-file census, masking, and patching worker (picklable for ProcessPoolExecutor)."""
    n, old, vscr_const_nj, hooked_subs = args
    n_lf, n_crlf, n_cr = old.count(LF), old.count(CRLF), old.count(CR)
    if not ((n_lf and n_lf == n_crlf == n_cr) or n_cr == 0):
        raise Refuse(f"{n}: mixed line endings (LF {n_lf}, CRLF {n_crlf}, CR {n_cr})")
    m = mask(n, old)
    local_found = {k: 0 for k in SCALAR_ROWS + ["REX_RAW_ADDR( lines"] + [c[0] for c in CLASSES]}
    for r in SCALAR_ROWS:
        local_found[r] = len(ROW_RE[r].findall(m))
    mlines = m.split(LF)
    olines = old.split(LF)
    marks = {}
    problems = []
    exempt_stvx = 0
    devirt_calls = 0
    spin_fences = 0
    enable_flush = 0
    r1_regs = {b"r1"}
    small_imm_regs = set()
    ea_is_stack = False
    labels = {}
    for i, ml in enumerate(mlines):
        if ml.startswith(b"DEFINE_REX_FUNC("):
            r1_regs = {b"r1"}
            small_imm_regs = set()
            ea_is_stack = False
            labels = {}
        elif ml.startswith(b"loc_"):
            r1_regs = {b"r1"}
            small_imm_regs = set()
            ea_is_stack = False
            lm = _LABEL_RE.match(ml)
            if lm:
                labels[lm.group(1)] = i
        if b"REX_RAW_ADDR(" not in ml:
            if vscr_const_nj and (sfm := _SET_FLUSH_NJ_RE.match(ml)):
                olines[i] = b"\tctx.fpscr.EnableFlushMode();" + sfm.group(1)
                marks[i] = "enable flush"
                enable_flush += 1
                continue
            if INLINE_CALL_RE.match(ml):
                olines[i] = olines[i][:1] + INLINE_CALL_PREFIX + olines[i][1:]
                marks[i] = "inline save/rest"
                r1_regs = {b"r1"}
                small_imm_regs = set()
                ea_is_stack = False
            elif hooked_subs is not None and (dm := _DIRECT_SUB_CALL_RE.match(ml)):
                if dm.group(1) not in hooked_subs:
                    olines[i] = olines[i][:1] + b"__imp__" + olines[i][1:]
                    marks[i] = "devirt call"
                    devirt_calls += 1
                r1_regs = {b"r1"}
                small_imm_regs = set()
                ea_is_stack = False
            elif hooked_subs is not None and (tm := _TAIL_SUB_CALL_RE.match(ml)):
                if tm.group(1) not in hooked_subs:
                    idx = olines[i].find(tm.group(1))
                    olines[i] = olines[i][:idx] + b"__imp__" + olines[i][idx:]
                    marks[i] = "devirt tail"
                    devirt_calls += 1
                r1_regs = {b"r1"}
                small_imm_regs = set()
                ea_is_stack = False
            elif _CALL_LINE_RE.match(ml):
                r1_regs = {b"r1"}
                small_imm_regs = set()
                ea_is_stack = False
            else:
                gm = _GOTO_RE.search(ml)
                if gm and gm.group(1) in labels:
                    start = labels[gm.group(1)]
                    body_lines = mlines[start:i + 1]
                    body = LF.join(body_lines)
                    if b"--ctr.u64;" not in body and not _SPIN_CALL_RE.search(body):
                        loads = _SPIN_LOAD_RE.findall(body)
                        if loads:
                            written_regs = set()
                            for bl in body_lines:
                                wrm = _REG_WRITE_RE.match(bl)
                                if wrm:
                                    written_regs.add(wrm.group(1))
                            if any(not (set(_SPIN_REG_USE_RE.findall(expr)) & written_regs) for expr in loads):
                                g_txt = b"goto " + gm.group(1) + b";"
                                pos = olines[i].find(g_txt)
                                if pos >= 0:
                                    olines[i] = (
                                        olines[i][:pos]
                                        + _SPIN_FENCE_PREFIX
                                        + g_txt
                                        + b" }"
                                        + olines[i][pos + len(g_txt):]
                                    )
                                    marks[i] = "spin fence"
                                    spin_fences += 1
                rm = _R1_DERIVED_RE.match(ml)
                if rm:
                    dst_r, src_r, imm = rm.group(1), rm.group(2), int(rm.group(3))
                    small_imm_regs.discard(dst_r)
                    if src_r in r1_regs and -65536 <= imm <= 65536:
                        r1_regs.add(dst_r)
                    elif dst_r != b"r1":
                        r1_regs.discard(dst_r)
                else:
                    cm = _R1_COPY_RE.match(ml)
                    if cm:
                        dst_r, src_r = cm.group(1), cm.group(2)
                        if src_r in r1_regs:
                            r1_regs.add(dst_r)
                        elif dst_r != b"r1":
                            r1_regs.discard(dst_r)
                        if src_r in small_imm_regs:
                            small_imm_regs.add(dst_r)
                        else:
                            small_imm_regs.discard(dst_r)
                    else:
                        im = _REG_IMM_RE.match(ml)
                        if im:
                            dst_r, imm = im.group(1), int(im.group(2))
                            if dst_r != b"r1":
                                r1_regs.discard(dst_r)
                            if -65536 <= imm <= 65536:
                                small_imm_regs.add(dst_r)
                            else:
                                small_imm_regs.discard(dst_r)
                        else:
                            wm = _REG_WRITE_RE.match(ml)
                            if wm:
                                dst_r = wm.group(1)
                                if dst_r != b"r1":
                                    r1_regs.discard(dst_r)
                                small_imm_regs.discard(dst_r)
                            else:
                                e1 = _EA_ONE_RE.match(ml)
                                if e1:
                                    ea_is_stack = e1.group(1) in r1_regs
                                else:
                                    e2 = _EA_TWO_RE.match(ml)
                                    if e2:
                                        ra, rb = e2.group(1), e2.group(2)
                                        ea_is_stack = (ra in r1_regs and rb in small_imm_regs) or (
                                            rb in r1_regs and ra in small_imm_regs
                                        )
                                    elif ml.startswith(b"\tea = "):
                                        ea_is_stack = False
            continue
        uses = len(RAW_RE.findall(ml))
        if uses == 0:
            continue
        local_found["REX_RAW_ADDR( lines"] += 1
        if ml[:1] != TAB or ml[1:2] == TAB:
            problems.append(f"{n}:{i + 1}: REX_RAW_ADDR( line does not start with exactly one TAB")
            continue
        body = ml[1:]
        hit = [k for k, p, _, _ in CLASSES if body.startswith(p)]
        if len(hit) != 1:
            if uses != 1:
                problems.append(f"{n}:{i + 1}: line holds {uses} uses of REX_RAW_ADDR(")
            else:
                problems.append(f"{n}:{i + 1}: REX_RAW_ADDR( line matches {'no class' if not hit else hit}")
            continue
        k = hit[0]
        if uses != USES[k]:
            problems.append(f"{n}:{i + 1}: line holds {uses} uses of REX_RAW_ADDR( (class {k} expects {USES[k]})")
            continue
        local_found[k] += 1
        if k in INSERT:
            if k == "store stvx" and ea_is_stack:
                exempt_stvx += 1
            else:
                olines[i] = olines[i][:1] + INSERT[k] + olines[i][1:]
                marks[i] = k
        ea_is_stack = False
    elided_flush = _elide_disable_flush(mlines, olines, marks)
    out_bytes = LF.join(olines) if marks else old
    return (n, out_bytes, marks, local_found, problems, exempt_stvx, devirt_calls, spin_fences, enable_flush, elided_flush)


def _resolve_jobs(jobs):
    if jobs is not None:
        return max(1, int(jobs))
    env = os.environ.get("ROLLBACK_PATCH_JOBS", "").strip()
    if env.isdigit() and int(env) >= 1:
        return int(env)
    return min(8, os.cpu_count() or 1)


def patch_recomp(names, data, expect, hooked_subs=None, jobs=None):
    """Census and in-memory patch of the recomp files; returns ({name: new bytes}, counts)."""
    # Fast VSCR check: mask() only replaces comments/strings with spaces, so a file without a raw _VSCR_WRITE_RE match
    # can never match after masking.
    vscr_const_nj = not any(_VSCR_WRITE_RE.search(data[n]) and _VSCR_WRITE_RE.search(mask(n, data[n])) for n in names)
    found = {k: 0 for k in expect if k != "recomp files"}
    problems = []
    new = {}
    changed = {}  # name -> {line index: class}
    exempt_stvx = 0
    devirt_calls = 0
    spin_fences = 0
    enable_flush = 0
    elided_flush = 0
    njobs = _resolve_jobs(jobs)
    work = [(n, data[n], vscr_const_nj, hooked_subs) for n in names]
    if njobs > 1 and len(names) >= 8:
        chunk = max(1, len(names) // (njobs * 4))
        try:
            with concurrent.futures.ProcessPoolExecutor(max_workers=njobs) as pool:
                results = list(pool.map(_patch_one_recomp, work, chunksize=chunk))
        except (AttributeError, ModuleNotFoundError, OSError, ValueError, pickle.PicklingError):
            with concurrent.futures.ThreadPoolExecutor(max_workers=njobs) as pool:
                results = list(pool.map(_patch_one_recomp, work))
    else:
        results = [_patch_one_recomp(w) for w in work]
    for n, out_bytes, marks, local_found, local_problems, ex, dv, sf, ef, el in results:
        new[n] = out_bytes
        changed[n] = marks
        for k, v in local_found.items():
            if k in found:
                found[k] += v
        problems.extend(local_problems)
        exempt_stvx += ex
        devirt_calls += dv
        spin_fences += sf
        enable_flush += ef
        elided_flush += el
    for r in SCALAR_ROWS + ["REX_RAW_ADDR( lines"]:
        print(f"{r}: expected {expect[r]}, found {found[r]}")
    for r in SCALAR_ROWS + ["REX_RAW_ADDR( lines"]:
        if found[r] != expect[r]:
            raise Refuse(f"census row \"{r}\": expected {expect[r]}, found {found[r]}")
    if problems:
        for p in problems[:20]:
            print(p)
        raise Refuse(f"{problems[0]} ({len(problems)} such lines)")
    for k, _, _, _ in CLASSES:
        print(f"{k}: expected {expect[k]}, found {found[k]}")
    for k, _, _, _ in CLASSES:
        if found[k] != expect[k]:
            raise Refuse(f"census row \"{k}\": expected {expect[k]}, found {found[k]}")
    verify_recomp(names, data, new, changed, expect, exempt_stvx)
    return new, found


def verify_recomp(names, data, new, changed, expect, exempt_stvx=0):
    """Rule (c), on the built bytes and before any write."""
    for ins in INSERT.values():
        assert CR not in ins and LF not in ins
    per_class = {k: 0 for k in INSERT}
    for n in names:
        a, b = data[n], new[n]
        if a.count(CR) != b.count(CR) or a.count(LF) != b.count(LF):
            raise Refuse(f"{n}: line break count changed")
        la, lb = a.split(LF), b.split(LF)
        if len(la) != len(lb):
            raise Refuse(f"{n}: line count changed")
        diff = [i for i in range(len(la)) if la[i] != lb[i]]
        if set(diff) != set(changed[n]):
            raise Refuse(f"{n}: changed lines differ from the patched sites")
        for i in diff:
            k = changed[n][i]
            if k == "inline save/rest":
                if lb[i] != la[i][:1] + INLINE_CALL_PREFIX + la[i][1:] or lb[i].count(CR) != la[i].count(CR):
                    raise Refuse(f"{n}:{i + 1}: changed line is not the old line with rb_inline:: after its TAB")
                continue
            if k == "devirt call":
                if lb[i] != la[i][:1] + b"__imp__" + la[i][1:] or lb[i].count(CR) != la[i].count(CR):
                    raise Refuse(f"{n}:{i + 1}: changed line is not the old line with __imp__ after its TAB")
                continue
            if k == "devirt tail":
                if lb[i] != la[i].replace(b"REX_MUSTTAIL return sub_", b"REX_MUSTTAIL return __imp__sub_", 1) or lb[i].count(CR) != la[i].count(CR):
                    raise Refuse(f"{n}:{i + 1}: changed line is not the old tail call with __imp__")
                continue
            if k == "spin fence":
                if _SPIN_FENCE_PREFIX not in lb[i] or lb[i].count(CR) != la[i].count(CR):
                    raise Refuse(f"{n}:{i + 1}: changed line is not a spin-fence back-goto")
                continue
            if k == "enable flush":
                if not lb[i].startswith(b"\tctx.fpscr.EnableFlushMode();") or lb[i].count(CR) != la[i].count(CR):
                    raise Refuse(f"{n}:{i + 1}: changed line is not EnableFlushMode()")
                continue
            if k == "elide flush":
                if not lb[i].startswith(b"\t/* flush-elided */") or lb[i].count(CR) != la[i].count(CR):
                    raise Refuse(f"{n}:{i + 1}: changed line is not elided DisableFlushMode()")
                continue
            if k == "lfs conv":
                if b"rb_inline::lfs_f32_to_f64(" not in lb[i] or lb[i].count(CR) != la[i].count(CR):
                    raise Refuse(f"{n}:{i + 1}: changed line is not rb_inline::lfs_f32_to_f64")
                continue
            if k == "stfs conv":
                if b"rb_inline::stfs_f64_to_f32(ctx, " not in lb[i] or lb[i].count(CR) != la[i].count(CR):
                    raise Refuse(f"{n}:{i + 1}: changed line is not rb_inline::stfs_f64_to_f32")
                continue
            if lb[i] != la[i][:1] + INSERT[k] + la[i][1:] or lb[i].count(CR) != la[i].count(CR):
                raise Refuse(f"{n}:{i + 1}: changed line is not the old line with one check after its TAB")
            per_class[k] += 1
    # A second count, by bytes: each class's 'TAB check prefix' occurrences grew by exactly the table's number
    # (less provably r1-derived Mode-2 stack stvx stores).
    for k, ins in INSERT.items():
        pat = TAB + ins + PREFIX[k]
        grew = sum(new[n].count(pat) - data[n].count(pat) for n in names)
        want = expect[k] - (exempt_stvx if k == "store stvx" else 0)
        if per_class[k] != want or grew != want:
            raise Refuse(f"insertions of class \"{k}\": expected {want}, made {per_class[k]} (byte count {grew})")


def patch_header(data):
    h = data[HEADER]
    n_lf, n_crlf, n_cr = h.count(LF), h.count(CRLF), h.count(CR)
    if n_lf and n_lf == n_crlf == n_cr:
        eol, eol_name = CRLF, "CRLF"
    elif n_cr == 0:
        eol, eol_name = LF, "LF"
    else:
        raise Refuse(f"{HEADER}: mixed line endings (LF {n_lf}, CRLF {n_crlf}, CR {n_cr})")
    m = mask(HEADER, h)
    spans = []
    for name, anchor, _ in ANCHORS:
        a = eol.join(x.encode("ascii") for x in anchor) + eol
        count = h.count(a)
        if count != 1:
            raise Refuse(f"anchor \"{name}\" in {HEADER}: found {count} times, expected once")
        p = h.find(a)
        if p > 0 and h[p - 1:p] != LF:
            raise Refuse(f"anchor \"{name}\" in {HEADER}: does not start a line")
        if m[p:p + len(a)] != a:
            raise Refuse(f"anchor \"{name}\" in {HEADER}: lies inside a comment or literal")
        spans.append((p, p + len(a)))
    (s1, e1), (s2, e2), (s3, e3) = spans
    if not (e1 <= s2 and e2 <= s3):
        raise Refuse(f"{HEADER}: anchors are out of order (expected scalar, stack, then MMIO)")
    blocks = [eol.join(x.encode("ascii") for x in rep) + eol for _, _, rep in ANCHORS]
    out = h[:s1] + blocks[0] + h[e1:s2] + blocks[1] + h[e2:s3] + blocks[2] + h[e3:]
    for b in blocks:
        assert out.count(b) == 1
    if b"DOA4_STORE_CHECK" in out:
        raise Refuse(f"{HEADER}: the copy holds DOA4_STORE_CHECK")
    if eol == CRLF:
        assert out.count(LF) == out.count(CRLF) == out.count(CR)
    else:
        assert CR not in out
    assert out.startswith(h[:s1]) and out.endswith(h[e3:])
    return out, eol_name, h.count(LF), out.count(LF)


def check_out_dir(o, targets, gen_key):
    """Refuses stale state; returns the stale temp files to remove."""
    for name in list(targets) + [STAMP]:
        assert os.sep not in name and "/" not in name
        tmp_dir = key(os.path.dirname(os.path.join(o, name + TMP_SUFFIX)))
        if tmp_dir != o or tmp_dir == gen_key or inside(tmp_dir, gen_key):
            raise Refuse(f"temp file for {name} would not land in the out dir")
    if not os.path.exists(o):
        return []
    if not os.path.isdir(o):
        raise Refuse(f"out dir is not a directory: {o}")
    allowed = set(targets) | {STAMP}
    stale, other = [], []
    for e in sorted(os.listdir(o)):
        if e in allowed:
            if not os.path.isfile(os.path.join(o, e)):
                other.append(e)
        elif e.endswith(TMP_SUFFIX) and e[:-len(TMP_SUFFIX)] in allowed and os.path.isfile(os.path.join(o, e)):
            stale.append(e)
        else:
            other.append(e)
    if other:
        raise Refuse(f"out dir holds other files (stale state): {other}")
    return stale


def write_all(o, targets, counts_line, stale):
    """The write phase: every read and remove in it refuses on an OSError (no traceback), and no stamp is left."""
    os.makedirs(o, exist_ok=True)
    stamp = os.path.join(o, STAMP)
    if os.path.exists(stamp):
        try:
            os.remove(stamp)  # a run that fails from here on leaves no stamp
        except OSError as err:
            raise Refuse(f"cannot remove old stamp {STAMP}: {err}")
    for t in stale:
        try:
            os.remove(os.path.join(o, t))
        except OSError as err:
            raise Refuse(f"cannot remove stale temp file {t}: {err}")
        print(f"removed stale temp file from an earlier run: {t}")
    written = unchanged = 0
    for name in sorted(targets):
        p = os.path.join(o, name)
        existed = os.path.isfile(p)
        if existed:
            try:
                with open(p, "rb") as f:
                    same = f.read() == targets[name]
            except OSError as err:
                raise Refuse(f"cannot read existing target {name}: {err}")
            if same:
                unchanged += 1
                continue
        write_one(p, targets[name], name, written)
        written += 1
        if existed:
            print(f"rewritten: {name} (the copy in the out dir differed)")
    write_one(stamp, (counts_line + "\n").encode("ascii"), STAMP, written)
    return written, unchanged


def write_one(p, data, name, written):
    tmp = p + TMP_SUFFIX
    try:
        with open(tmp, "wb") as f:
            f.write(data)
        os.replace(tmp, p)
    except OSError as err:
        try:
            os.remove(tmp)
        except OSError:
            pass
        raise Refuse(f"write failed at {name}: {err}; {written} files written before it; the stamp is not written")


def patch_single_src_file(src_path, out_path, exp_raw, exp_stvx):
    """Patches one uniform-EOL (CRLF or LF) C++ file containing copied recompiled guest code (e.g.
    src/doa4_doa2u_copies.cpp, src/retail/rp_gap.cpp) into out_path without modifying src_path."""
    if not os.path.isfile(src_path):
        raise Refuse(f"input file not found: {src_path}")
    if key(src_path) == key(out_path):
        raise Refuse(f"out file is the same file as input ({out_path})")
    name = os.path.basename(src_path)
    with open(src_path, "rb") as f:
        old = f.read()
    n_lf, n_crlf, n_cr = old.count(LF), old.count(CRLF), old.count(CR)
    if not ((n_lf and n_lf == n_crlf == n_cr) or n_cr == 0):
        raise Refuse(f"{name}: mixed line endings (LF {n_lf}, CRLF {n_crlf}, CR {n_cr})")
    m = mask(name, old)
    already = len(ROW_RE["REX_STORE_CHECK_ALIGNED("].findall(m))
    if already != 0:
        raise Refuse(f'{name}: census row "REX_STORE_CHECK_ALIGNED(": expected 0, found {already}')
    mlines = m.split(LF)
    olines = old.split(LF)
    found_raw = 0
    found_cls = {k: 0 for k, _, _, _ in CLASSES}
    problems = []
    marks = {}
    for i, ml in enumerate(mlines):
        if b"REX_RAW_ADDR(" not in ml:
            continue
        uses = len(RAW_RE.findall(ml))
        if uses == 0:
            continue
        found_raw += 1
        if ml[:1] == TAB and ml[1:2] != TAB:
            body = ml[1:]
            tab_indented = True
        elif ml[:2] == b"  " and ml[2:3] != b" ":
            body = ml[2:]
            tab_indented = False
        else:
            problems.append(f"{name}:{i + 1}: REX_RAW_ADDR( line does not start with exactly one TAB")
            continue
        hit = [k for k, p, _, _ in CLASSES if body.startswith(p)]
        if len(hit) != 1:
            if uses != 1:
                problems.append(f"{name}:{i + 1}: line holds {uses} uses of REX_RAW_ADDR(")
            else:
                problems.append(f"{name}:{i + 1}: REX_RAW_ADDR( line matches {'no class' if not hit else hit}")
            continue
        k = hit[0]
        if not tab_indented and k in INSERT:
            problems.append(f"{name}:{i + 1}: REX_RAW_ADDR( store line does not start with exactly one TAB")
            continue
        if uses != USES[k]:
            problems.append(f"{name}:{i + 1}: line holds {uses} uses of REX_RAW_ADDR( (class {k} expects {USES[k]})")
            continue
        found_cls[k] += 1
        if k in INSERT:
            olines[i] = olines[i][:1] + INSERT[k] + olines[i][1:]
            marks[i] = k
    if problems:
        for p in problems[:20]:
            print(p)
        raise Refuse(f"{problems[0]} ({len(problems)} such lines)")
    if found_raw != exp_raw:
        raise Refuse(f'{name}: census row "REX_RAW_ADDR( lines": expected {exp_raw}, found {found_raw}')
    if found_cls["store stvx"] != exp_stvx:
        raise Refuse(f'{name}: census row "store stvx": expected {exp_stvx}, found {found_cls["store stvx"]}')
    new_bytes = LF.join(olines) if marks else old
    if old.count(CR) != new_bytes.count(CR) or old.count(LF) != new_bytes.count(LF):
        raise Refuse(f"{name}: line break count changed")
    la, lb = old.split(LF), new_bytes.split(LF)
    if len(la) != len(lb):
        raise Refuse(f"{name}: line count changed")
    for i, k in marks.items():
        if lb[i] != la[i][:1] + INSERT[k] + la[i][1:]:
            raise Refuse(f"{name}:{i + 1}: changed line is not the old line with one check after its TAB")
    out_dir = os.path.dirname(os.path.abspath(out_path))
    if out_dir:
        os.makedirs(out_dir, exist_ok=True)
    if key(src_path) == key(out_path):
        raise Refuse(f"out file is the same file as input ({out_path})")
    written = 0
    if os.path.isfile(out_path):
        try:
            with open(out_path, "rb") as f:
                same = f.read() == new_bytes
        except OSError as err:
            raise Refuse(f"cannot read existing target {out_path}: {err}")
        if not same:
            write_one(out_path, new_bytes, name, 0)
            written = 1
    else:
        write_one(out_path, new_bytes, name, 0)
        written = 1
    print(f"patch src ok: {name}; raw {found_raw}; store stvx {found_cls['store stvx']}; written {written}")


def run(argv):
    if len(argv) >= 2 and argv[1] == "--src-file":
        if len(argv) != 6:
            raise Refuse("usage: rollback_patch.py --src-file <in cpp> <out cpp> <expected raw> <expected stvx>")
        try:
            exp_raw = int(argv[4])
            exp_stvx = int(argv[5])
        except ValueError:
            raise Refuse(f"non-integer expected counts: {argv[4]!r}, {argv[5]!r}")
        if exp_raw < 0 or exp_stvx < 0:
            raise Refuse(f"negative expected counts: {exp_raw}, {exp_stvx}")
        patch_single_src_file(argv[2], argv[3], exp_raw, exp_stvx)
        return
    expect = load_expect()
    args = list(argv[1:])
    hooks_src_dir = None
    if "--hooks-src-dir" in args:
        idx = args.index("--hooks-src-dir")
        if idx + 1 >= len(args):
            raise Refuse("--hooks-src-dir requires a directory argument")
        hooks_src_dir = args[idx + 1]
        del args[idx:idx + 2]
    if len(args) != 2:
        raise Refuse("usage: rollback_patch.py <generated dir> <out dir>")
    gen, out = args[0], args[1]
    hooked_subs = scan_hooked_subs(hooks_src_dir) if hooks_src_dir else None
    gen_key, out_key = check_paths(gen, out)
    names, copy_extra, data = read_inputs(gen, expect)
    new, found = patch_recomp(names, data, expect, hooked_subs=hooked_subs)
    header, eol_name, h_old, h_new = patch_header(data)
    targets = dict(new)
    targets[HEADER] = header
    for n in copy_extra:
        targets[n] = data[n]
    assert len(targets) == expect["recomp files"] + 1 + len(copy_extra)
    stores = sum(found[k] for k in INSERT)
    loads = sum(found[k] for k, _, ins, _ in CLASSES if not ins)
    counts_line = (f"files {len(targets)}; " + "; ".join(f"{k} {found[k]}" for k in EXPECT if k != "recomp files")
                   + f"; stores {stores}; loads {loads}; header {eol_name} {h_old} -> {h_new} lines")
    stale = check_out_dir(out_key, targets, gen_key)
    os.makedirs(out, exist_ok=True)
    gen_key, out_key2 = check_paths(gen, out)  # again, now that the out dir exists
    if out_key2 != out_key:
        raise Refuse(f"out dir resolved differently once created: {out_key} -> {out_key2}")
    written, unchanged = write_all(out_key, targets, counts_line, stale)
    print(f"files written: {written}, unchanged: {unchanged}; stamp written")
    print(f"patch ok: {counts_line}")


def main(argv):
    try:
        run(argv)
    except Refuse as why:
        print(f"patch REFUSED: {why}", flush=True)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
