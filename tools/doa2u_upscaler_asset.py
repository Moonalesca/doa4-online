"""Makes the upscaler asset: the zip with the upscaling program that the game downloads when the player chooses upscaled
textures for the DOA2U stages, and the pin that names it.

  py -3 -I tools/doa2u_upscaler_asset.py --platform windows|linux --archive <zip> --out <new or empty folder>
  py -3 -I tools/doa2u_upscaler_asset.py --platform windows|linux --check-pin <file>

The first form reads the official archive of Real-ESRGAN v0.2.5.0 (ARCHIVES below says where it comes from; this tool
downloads nothing) and the licence texts in tools/doa2u_upscaler_licenses, and writes into <out>:
  DOA2U-upscaler-[linux-]<content_id[:12]>.zip   the program, the files it cannot start without, the x4plus model and the
                                                 licence texts as upscaler/<path>, then upscaler/upscaler.json (the marker);
                                                 entries as tools/doa2u_asset.py writes them, so two runs give the same bytes
  doa2u_upscaler_pin.txt, doa2u_upscaler_pin_linux.txt   the pin: the importer's seven lines, library_version always 1
Refused (exit 1, nothing written): an archive that is not the listed one (size and SHA-256); a file in it, or in the
licence folder, that is not on the lists below; a listed file that is missing or not the listed bytes; an <out> that is
not a new or empty folder; the content the repository's pin names in other zip bytes (another zlib build packs
differently): the file that pin names is then the one to upload.
The second form checks a pin file by the importer's rules (tools/doa2u_asset.py) and that its name is this platform's.
"""
import argparse
import hashlib
import io
import os
import sys
import zipfile
import zlib

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I leaves the script's folder off the path
import doa2u_asset as asset  # noqa: E402
from doa2u_asset import Refused  # noqa: E402

FOLDER = "upscaler"  # src/doa4_doa2u_importer_get.h kUpscalerPackage
MARKER = "upscaler.json"
STEM = "DOA2U-upscaler"
LICENCES = "licenses"
LICENCE_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "doa2u_upscaler_licenses")
REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PIN_FILE = {"windows": "doa2u_upscaler_pin.txt", "linux": "doa2u_upscaler_pin_linux.txt"}

MODEL = {
    "models/realesrgan-x4plus.param": (116029, "35330ececcea33b6c397a72548e788d5d53becee4734c50b7fada36e89f10a86"),
    "models/realesrgan-x4plus.bin": (33424520, "713ee713b0353afaa27976f0563a64a5043bd70b9bd8936c2e26e25ebcdbcddf"),
}
# In both archives and not passed on: the other models and the samples.
NOT_TAKEN = ("input.jpg", "input2.jpg", "onepiece_demo.mp4", "models/realesr-animevideov3-x2.bin", "models/realesr-animevideov3-x2.param",
             "models/realesr-animevideov3-x3.bin", "models/realesr-animevideov3-x3.param", "models/realesr-animevideov3-x4.bin",
             "models/realesr-animevideov3-x4.param", "models/realesrgan-x4plus-anime.bin", "models/realesrgan-x4plus-anime.param")
# https://github.com/xinntao/Real-ESRGAN/releases/download/v0.2.5.0/<name>
ARCHIVES = {
    "windows": {
        "name": "realesrgan-ncnn-vulkan-20220424-windows.zip",
        "size": 45474481,
        "sha256": "abc02804e17982a3be33675e4d471e91ea374e65b70167abc09e31acb412802d",
        "program": "realesrgan-ncnn-vulkan.exe",
        "taken": {
            "realesrgan-ncnn-vulkan.exe": (6161408, "07e49f7cbb4ede01ae4dd4c399d3a7e5846e3d2085c3128eff881e55cb7b1a0c"),
            "vcomp140.dll": (182704, "8f72ef2e483465444b2059fc6744d6cb22cd8d8a27f6fa56befd2a42dcd0f78b"),
            **MODEL,
        },
        # vcomp140d.dll: Microsoft's debug runtime, which may not be passed on; the program does not load it
        "not_taken": NOT_TAKEN + ("README_windows.md", "vcomp140d.dll"),
    },
    "linux": {
        "name": "realesrgan-ncnn-vulkan-20220424-ubuntu.zip",
        "size": 46931474,
        "sha256": "e5aa6eb131234b87c0c51f82b89390f5e3e642b7b70f2b9bbe95b6a285a40c96",
        "program": "realesrgan-ncnn-vulkan",
        "taken": {
            "realesrgan-ncnn-vulkan": (11399776, "22c2296a39b40cc43ac92615c827ab6d4b60b7142e8cee59f718e3f8e2cdbda9"),
            **MODEL,
        },
        "not_taken": NOT_TAKEN + ("README_ubuntu.md",),
    },
}
# tools/doa2u_upscaler_licenses: README.txt says where each text is from.
LICENCE_FILES = {
    "README.txt": (2764, "7d23f42339ddfb58d731c7457ca8a29383f8c2084747b43b0c496df173043cb9"),
    "Real-ESRGAN.txt": (1519, "4a699ec4863d96a91fc265948a0c90033f7e8735d515524dcf3444736406e0c2"),
    "Real-ESRGAN-ncnn-vulkan.txt": (2228, "5abb941454de437b0e90d78dcb72e3688f74e14bcd4e24393273cb5cd0e9c937"),
    "dirent.txt": (1083, "2f414f6c48e8c25ffb5d03cddd6043b3b613187f758d0a6964ca2ad7ed749e50"),
    "glslang.txt": (21644, "130b2e98901db02a83e5e83c132b22d22d9279155feb53c49d6471b75af3c352"),
    "libwebp.txt": (1496, "5aec868f669e384a22372a4e8a1a6cd7d44c64cd451f960ca69cc170d1e13acf"),
    "libwebp-patents.txt": (1436, "cc3273e0694ea5896145e0677699b53471b03ea43021ddc50e7923fbb9f5023c"),
    "ncnn.txt": (6502, "6495f972a09ad7f64ccd953e79adba91a93d862edc7135e6d95210bbf4002a01"),
    "stb.txt": (2668, "9407f57d550d1d36974de15c7aad3dbf21e59c4b3312fc762157f05fdea6ff41"),
}


def check_bytes(what, data, size, sha256):
    got = hashlib.sha256(data).hexdigest()
    if len(data) != size or got != sha256:
        raise Refused(f"{what}: {len(data)} bytes, SHA-256 {got}; the list says {size} bytes, {sha256}")


def archive_files(path, archive):
    """{name: bytes} of the archive's taken files."""
    try:
        with open(path, "rb") as f:
            whole = f.read()
    except OSError as e:
        raise Refused(f"--archive {path}: cannot be read ({e})")
    check_bytes(f"--archive {path}: not {archive['name']}", whole, archive["size"], archive["sha256"])
    files = {}
    try:
        with zipfile.ZipFile(io.BytesIO(whole)) as z:
            for info in z.infolist():
                if info.is_dir() or info.filename in archive["not_taken"]:
                    continue
                if info.filename not in archive["taken"]:
                    raise Refused(f"{info.filename}: in the archive, but not on the list")
                files[info.filename] = z.read(info)
    except (ValueError, zipfile.BadZipFile, zlib.error, RuntimeError, NotImplementedError, EOFError) as e:
        raise Refused(f"--archive {path}: not a readable zip ({type(e).__name__}: {e})")
    for name, listed in archive["taken"].items():
        if name not in files:
            raise Refused(f"{name}: not in the archive")
        check_bytes(name, files[name], *listed)
    return files


def licence_files(folder, listed):
    """{name: bytes} of the licence folder, which holds the listed files and nothing else."""
    try:
        names = sorted(os.listdir(folder))
        for name in names:
            if name not in listed:
                raise Refused(f"{name}: in {folder}, but not on the list")
        files = {}
        for name, (size, sha256) in listed.items():
            if name not in names:
                raise Refused(f"{name}: not in {folder}")
            with open(os.path.join(folder, name), "rb") as f:
                files[name] = f.read()
            check_bytes(name, files[name], size, sha256)
    except OSError as e:
        raise Refused(f"{folder}: cannot be read ({e})")
    return files


def package_zip(files, program, *, platform):
    """(zip bytes, content_id, unpacked bytes) of the package that holds files ({path: bytes}) and its marker."""
    paths = sorted(files, key=lambda p: p.encode("utf-8"))
    seen = set()
    for path in paths + [MARKER]:
        why = asset.entry_name_problem(f"{FOLDER}/{path}", seen, prefix=FOLDER + "/")
        if why:
            raise Refused(f"{FOLDER}/{path}: {why}")
    cid = asset.content_id([(p, len(files[p]), hashlib.sha256(files[p]).hexdigest()) for p in paths])
    marker = asset.marker_bytes(cid, 1)
    out = io.BytesIO()
    with zipfile.ZipFile(out, "w") as z:
        for path, data in [(p, files[p]) for p in paths] + [(MARKER, marker)]:
            info = asset.zip_info(f"{FOLDER}/{path}", executable=platform == "linux" and path == program)
            z.writestr(info, data, compress_type=zipfile.ZIP_DEFLATED, compresslevel=9)
    return out.getvalue(), cid, sum(len(d) for d in files.values()) + len(marker)


def stem(platform):
    return STEM + ("-linux" if platform == "linux" else "")


def pin_text(platform, data, cid, unpacked, count):
    values = (f"{stem(platform)}-{cid[:12]}.zip", hashlib.sha256(data).hexdigest(), len(data), unpacked, count, cid, 1)
    return "".join(f"{k}={v}\n" for k, v in zip(asset.PIN_KEYS, values))


def pin_values(path):
    try:
        with open(path, encoding="utf-8") as f:
            return dict(line.rstrip("\r\n").split("=", 1) for line in f if "=" in line)
    except OSError:
        return {}


def make_asset(platform, archive_path, out, *, archive=None, licence_dir=LICENCE_DIR, licences=None, pin_dir=REPO):
    archive = archive or ARCHIVES[platform]
    if os.path.exists(out) and (not os.path.isdir(out) or os.listdir(out)):
        raise Refused(f"--out {out}: not a new or empty folder")
    files = archive_files(archive_path, archive)
    for name, data in licence_files(licence_dir, licences or LICENCE_FILES).items():
        files[f"{LICENCES}/{name}"] = data
    data, cid, unpacked = package_zip(files, archive["program"], platform=platform)
    text = pin_text(platform, data, cid, unpacked, len(files) + 1)
    pinned = pin_values(os.path.join(pin_dir, PIN_FILE[platform]))
    if pinned.get("content_id") == cid and pinned.get("sha256") != hashlib.sha256(data).hexdigest():
        raise Refused(f"the same content as {pinned.get('name')}, which {PIN_FILE[platform]} names, in other bytes: use that file")
    os.makedirs(out, exist_ok=True)
    name = text.split("\n", 1)[0][len("name="):]
    with open(os.path.join(out, name), "wb") as f:
        f.write(data)
    with open(os.path.join(out, PIN_FILE[platform]), "w", encoding="ascii", newline="\n") as f:
        f.write(text)
    for path in sorted(files):
        print(f"{FOLDER}/{path}  {len(files[path])}  {hashlib.sha256(files[path]).hexdigest()}")
    print(text, end="")
    print(f"doa2u_upscaler_asset: {name} and {PIN_FILE[platform]} written in {out}")


def pin_problem(path, platform):
    """None when the pin file is well formed and this platform's, else why."""
    problem = asset.pin_problem(path, STEM)
    if problem:
        return problem
    values = pin_values(path)
    want = f"{stem(platform)}-{values['content_id'][:12]}.zip"
    if values["name"] != want:
        return f"name {values['name']!r} is not {want}, the {platform} file's"
    if values["library_version"] != "1":
        return f"library_version {values['library_version']!r} is not 1"
    return None


def main(argv=None):
    sys.stdout.reconfigure(errors="backslashreplace")
    ap = argparse.ArgumentParser(description="Makes the upscaler asset and its pin, or checks a pin file.")
    ap.add_argument("--platform", choices=asset.PLATFORMS, required=True)
    ap.add_argument("--archive", help="the official archive for the platform")
    ap.add_argument("--out", help="the folder the zip and the pin go to (new or empty)")
    ap.add_argument("--check-pin", metavar="FILE", help="check a pin file and do nothing else")
    a = ap.parse_args(argv)
    if (a.check_pin is None) != (a.archive is not None and a.out is not None) or (a.check_pin is not None and (a.archive or a.out)):
        ap.error("give --archive and --out, or --check-pin alone")
    if a.check_pin is not None:
        problem = pin_problem(a.check_pin, a.platform)
        print(f"doa2u_upscaler_asset: pin refused: {problem}" if problem else f"doa2u_upscaler_asset: pin ok: {a.check_pin}")
        return 1 if problem else 0
    try:
        make_asset(a.platform, a.archive, a.out)
    except Refused as e:
        print(f"doa2u_upscaler_asset: {e.kind}: {e}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
