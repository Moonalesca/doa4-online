"""Evaluate the emitted per-lane DXBC against the four Xbox byte orders."""
from pathlib import Path
import random
import re

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
src = (sdk / "src/gpu/xenos/pipeline/shader/dxbc_translator_fetch.cpp").read_text()
ops = src.split("void DXBCShaderTranslator::EmitMetalByteOrderSelect(", 1)[1].split("PopSystemTemp(2)", 1)[0]
ops = re.sub(r"dxbc::Src::LU\((\w+)\)", r"\1", ops)
targets = {"swap_temp_dest": "swap_temp_src", "test_dest": "test_src",
           "work_dest": "work_src", "swap_result_dest": "result_src"}
impl = {"IAdd": "({0}+{1})", "And": "({0}&{1})", "UShR": "({0}>>{1})",
        "UMAd": "({0}*{1}+{2})", "MovC": "({1} if {0} else {2})",
        "BFI": "(({2}<<{1}) | ({3}&((1<<{1})-1)))"}
body = ["def run(result_src, endian_src):"]
for op, args in re.findall(r"a_\.Op(\w+)\(([^;]+)\);", ops):
    dest, *values = args.split(", ")
    if op == "BFI":
        assert values[:2] == ["16", "16"]
    body.append(f"    {targets[dest]} = {impl[op].format(*values)} & 0xffffffff")
assert len(body) == 12
exec("\n".join(body + ["    return result_src"]))
rng = random.Random(4)
words = [0, 0xffffffff, 0x12345678] + [1 << i for i in range(32)]
words.extend(range(65536))
words.extend(rng.getrandbits(32) for _ in range(32768))
for mode, order in enumerate(((0,1,2,3), (1,0,3,2), (3,2,1,0), (2,3,0,1))):
    for word in words:
        b = word.to_bytes(4, "little")
        assert run(word, mode) == int.from_bytes(bytes(b[i] for i in order), "little")
print(f"{4*len(words)} vertex byte-order cases passed")
