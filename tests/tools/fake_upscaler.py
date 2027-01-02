"""Stands in for realesrgan-ncnn-vulkan in test_stage_upscale.py. What it prints and returns was seen from the real program (v0.2.5.0,
Windows): everything goes to stderr, and it ends with 0 also when single pictures could not be read or written.

It takes the real program's arguments, and its orders from the folder that the environment variable FAKE_UPSCALER names:
  orders.json   {"starts": [what the first start does, the second, ...], "pictures": {SHA-256 of a picture's RGB points: [its first
                answer, its second, ...]}, "order": "backwards" to finish the last file first}
  starts.jsonl  written here: one line for each start, with what it was given
The last of a list counts for all that follow; without an order everything goes well. An answer is each point four times as wide and
high, so nothing is lost and the test can tell whose answer it is.
"""
import hashlib
import json
import os
import signal
import sys
import time

from PIL import Image

CHIPS = ("[0 Fake Chip 5070]  queueC=2[8]  queueG=0[16]  queueT=1[2]\n[0 Fake Chip 5070]  bugsbn1=0  bugbilz=0  bugcopc=0  bugihfa=0\n"
         "[1 Fake(TM) Graphics]  queueC=1[2]  queueG=0[1]  queueT=2[1]\n[1 Fake(TM) Graphics]  bugsbn1=0  bugbilz=0  bugcopc=0  bugihfa=0\n")


def say(text):
    sys.stderr.write(text)
    sys.stderr.flush()


def end(code):
    """Ends at once with an exit code as Windows gives it, which has 32 bits; elsewhere 8 of them are left."""
    if os.name == "nt":
        import ctypes
        kernel = ctypes.WinDLL("kernel32")
        kernel.TerminateProcess.argtypes = [ctypes.c_void_p, ctypes.c_uint]
        kernel.GetCurrentProcess.restype = ctypes.c_void_p
        kernel.TerminateProcess(kernel.GetCurrentProcess(), code)
    os._exit(code & 0xFF)


def about_the_start():
    found = {"argv": sys.argv[1:], "cwd": os.getcwd(), "pid": os.getpid(), "files": sorted(os.listdir("in"))}
    if os.name == "nt":
        import ctypes
        kernel = ctypes.WinDLL("kernel32")
        kernel.GetCurrentProcess.restype = ctypes.c_void_p
        kernel.GetPriorityClass.argtypes = [ctypes.c_void_p]
        found["error_mode"] = kernel.GetErrorMode()
        found["priority"] = kernel.GetPriorityClass(kernel.GetCurrentProcess())
        found["window"] = kernel.GetConsoleWindow()
    else:
        found["priority"] = os.getpriority(os.PRIO_PROCESS, 0)
    return found


def missing_library(name="libvulkan.so.1", why="cannot open shared object file: No such file or directory"):
    if os.name != "nt":
        say("%s: error while loading shared libraries: %s: %s\n" % (sys.argv[0], name, why))
        end(127)
    end(0xC0000135)             # Windows says nothing here


def fits_the_code_page(folder):
    """The real program for Windows dies when it writes its first picture and the whole path of the output does not fit the PC's ANSI
    code page. Where it lies itself, and where the originals lie, does not matter. A junction counts by its own name."""
    try:
        folder.encode("mbcs" if os.name == "nt" else "utf-8", "strict")
        return True
    except UnicodeEncodeError:
        return False


def write_answer(picture, what, path):
    if what == "none":
        return say("encode image %s failed\n" % path)
    big = picture.resize((picture.width * 4, picture.height * 4), Image.NEAREST)
    if what == "black":
        big = Image.new("RGB", big.size)
    elif what == "one colour":
        big = big.resize((1, 1), Image.BOX).resize(big.size)
    elif what == "small":
        big = big.resize((big.width // 2, big.height // 2), Image.NEAREST)
    big.save(path)
    if what in ("cut", "empty"):
        os.truncate(path, os.path.getsize(path) // 2 if what == "cut" else 0)
    if what == "damaged":                       # the last bytes never came to the disk; its points can still be read
        with open(path, "rb+") as f:
            f.seek(-14, os.SEEK_END)
            f.write(bytes(14))


def main():
    home = os.environ["FAKE_UPSCALER"]
    given = dict(zip(sys.argv[1::2], sys.argv[2::2]))
    with open(os.path.join(home, "orders.json"), encoding="utf-8") as f:
        orders = json.load(f)
    log = os.path.join(home, "starts.jsonl")
    before = []
    if os.path.exists(log):
        with open(log, encoding="utf-8") as f:
            before = [json.loads(line) for line in f]
    pictures = {}
    for file in sorted(os.listdir(given["-i"])):
        with Image.open(os.path.join(given["-i"], file)) as im:
            pictures[file] = im.convert("RGB")
    keys = {file: hashlib.sha256(picture.tobytes()).hexdigest() for file, picture in pictures.items()}
    with open(log, "a", encoding="utf-8") as f:
        f.write(json.dumps({**about_the_start(), "pictures": sorted(keys.values())}) + "\n")

    starts = orders.get("starts") or ["good"]
    start = starts[min(len(before), len(starts) - 1)]
    if start == "missing library":
        missing_library()
    if start == "no libgomp":
        missing_library("libgomp.so.1")
    if start.startswith("library "):
        missing_library(*start[len("library "):].split(": ", 1))
    if start == "no driver":
        say("vkCreateInstance failed -9\n" * 3 + "invalid gpu device\n")
        end(0xFFFFFFFF)
    if start == "no models":
        say("unknown model dir type\n")
        end(0xFFFFFFFF)
    if start == "cut model":
        say("ModelBin read float16_weights failed 97344\nlayer load_model 272 Conv_319 failed\n")
        end(0xC0000005)
    say(CHIPS)
    if start == "no such chip":
        say("invalid gpu device\n")
        end(0xFFFFFFFF)
    good_before_the_end = int(start.split()[-1]) if start.startswith(("crash after", "wait after")) else None
    for n, file in enumerate(sorted(pictures, reverse=orders.get("order") == "backwards")):
        if n == good_before_the_end:
            with open(os.path.join(given["-o"], file), "wb"):       # the real one leaves the file it is writing with 0 bytes
                pass
            if start.startswith("wait"):
                with open(os.path.join(home, "waiting"), "w") as f:
                    f.write(str(os.getpid()))
                signal.signal(signal.SIGINT, signal.SIG_IGN)
                time.sleep(100)
            end(0xC0000005)
        say("0.00%\n")
        if not fits_the_code_page(os.path.abspath(given["-o"])):
            end(0xC0000409)
        answers = orders.get("pictures", {}).get(keys[file]) or orders.get("every", ["good"])
        tried = sum(keys[file] in one["pictures"] for one in before)
        answer = answers[min(tried, len(answers) - 1)]
        if answer == "fatal":                   # the program dies at this picture, wherever it comes
            with open(os.path.join(given["-o"], file), "wb"):
                end(0xC0000005)
        write_answer(pictures[file], answer, os.path.join(given["-o"], file))


if __name__ == "__main__":
    main()
