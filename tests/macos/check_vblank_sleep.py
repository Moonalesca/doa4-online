"""Compare the actual macOS vblank helper with a single POSIX sleep."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
source = (sdk / "src/gpu/xenos/xenos_graphics_driver_base.cpp").read_text()
start = source.index("void SleepToMacVblank(")
helper = source[start:source.index("#endif", start)]
bench = """
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <mach/mach_time.h>
#include <thread>
#include <time.h>
""" + helper + """
int main() {
  std::thread worker([] {
    using namespace std::chrono;
    constexpr auto period = nanoseconds(16666666);
    double late[2][120] = {};
    for (int i = 0; i < 120; ++i) {
      for (int j = 0; j < 2; ++j) {
        int mode = (i + j) % 2;
        auto start = steady_clock::now();
        if (mode) {
          SleepToMacVblank(period);
        } else {
          timespec request{0,16666000};
          nanosleep(&request, nullptr);
        }
        late[mode][i] = duration<double,std::micro>(steady_clock::now() - start - period).count();
      }
    }
    for (int i=0; i<2; ++i) {
      std::sort(late[i], late[i]+120);
      printf("%s overshoot in us: median %.1f p95 %.1f max %.1f\\n",
             i ? "staged" : "single", late[i][59], late[i][113], late[i][119]);
    }
  });
  worker.join();
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "vblank"
    subprocess.run(["clang++", "-std=c++20", "-O2", "-x", "c++", "-", "-o", exe],
                   input=bench, text=True, check=True)
    subprocess.run([exe], check=True)
