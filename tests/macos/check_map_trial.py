"""Run the renderer's effect-map timing decisions without a Metal device."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
header = (sdk / "include/rex/graphics/metal/metal_command_processor.h").read_text()
code = "#include <cstdint>\n#include <cassert>\n#include <initializer_list>\n"
code += header[header.index("  struct MapLeadTrial {"):header.index("} doa4_map_trial_;")]
code += """
};
""" + header[header.index("  struct PaddingTrial :"):header.index("} doa4_padding_trial_;")] + """
};
""" + header[header.index("  struct StripTrial :"):header.index("  StripTrial doa4_strip_trial_")] + """
int main() {
  StripTrial right_regular{{false}}, right_heavy;
  for(unsigned n=0;n<64;n++) {
    right_regular.Choose();
    right_heavy.Choose();
    assert(right_regular.Complete(1180,18,false)==(n==63));
    assert(right_heavy.Complete(1440,18,true)==(n==63));
  }
  assert(!right_regular.Choose() && right_heavy.Choose());
  StripTrial compact{{false}};
  for(unsigned draws : {799u,896u,1440u}) {
    compact.Choose();
    assert(!compact.Complete(draws,18,false,true) && !compact.first);
  }
  for(unsigned i=0;i<64;++i) {
    bool split=compact.Choose();
    assert(compact.Complete(i%2 ? 844 : 859,split ? 17.5 : 19,false,true)==(i==63));
  }
  assert(compact.Choose() && compact.hold==600);
  StripTrial regular, heavy;
  for (unsigned n=0;n<64;++n) {
    bool a=regular.Choose(), b=heavy.Choose();
    assert(regular.Measuring() && heavy.Measuring());
    assert(regular.Complete(1439,a ? 19 : 18,false)==(n==63));
    assert(heavy.Complete(1440,b ? 18 : 19,true)==(n==63));
  }
  assert(!regular.Choose() && !regular.Measuring());
  assert(heavy.Choose() && !heavy.Measuring());
  assert(!regular.Complete(1300,18,false) && regular.hold==599);
  assert(!heavy.Complete(1500,18,true) && heavy.hold==599);
  StripTrial changing;
  for(unsigned n=0;n<192;++n) {
    changing.Choose();
    assert(changing.Complete(n%2 ? 1440 : 1439,18,false)==(n==191));
  }
  assert(!changing.pairs && changing.Choose() && !changing.Measuring());
  assert(!changing.Complete(1179,18,false) && changing.hold==600);
  for(unsigned n=0;n<600;++n) {
    assert(changing.Choose());
    assert(!changing.Complete(1180,18,false));
  }
  assert(changing.Choose() && changing.Measuring());
  auto warm = [](PaddingTrial& p, int columns) {
    for (int i=0;i<4;++i) {
      for (int j=0;j<columns;++j) assert(!p.Save(true));
      assert(!p.Complete(1350,18));
    }
    assert(p.stable==4);
  };
  for (int mode=0; mode<3; ++mode) {
    PaddingTrial p;
    assert(!p.Save(false) && !p.Save(true) && !p.Complete(1300,18));
    warm(p,1);
    assert(p.Save(true) && !p.Complete(1350,18) && p.first);
    assert(!p.Save(true) && !p.Save(true) && !p.Complete(1350,18) && !p.first);
    assert(!p.pairs);
    assert(!p.Save(true) && !p.Save(true) && !p.Complete(1179,18) && !p.first);
    warm(p,2);
    for(unsigned i=0;i<64;++i) {
      bool native = i%4==0 || i%4==3;
      assert(p.Save(true)==native && p.Save(false)==native);
      assert(p.Complete(1350,native ? 18 : 18+mode-1)==(i==63));
    }
    for(unsigned i=0;i<1200;++i) {
      assert(p.Save(true)==(mode==2) && p.Save(true)==(mode==2));
      assert(!p.Complete(1350,18) && p.hold==600 && p.pairs==32);
    }
  }
  PaddingTrial mixed;
  for (unsigned i=0;i<400;++i) {
    assert(!mixed.Save(true));
    if (i%2) assert(!mixed.Save(true));
    assert(!mixed.Complete(1300,18));
  }
  for (unsigned i=0;i<400;++i) {
    assert(!mixed.Save(true));
    assert(!mixed.Complete(i%2 ? 1450 : 1300,18));
  }
  assert(!mixed.attempts && !mixed.hold);
  assert(!mixed.Complete(0,0));
  for (unsigned i=0;i<96;++i) {
    warm(mixed,1);
    assert(mixed.Save(true) && !mixed.Complete(1350,18));
    assert(!mixed.Save(true) && mixed.Complete(1350,35)==(i==95));
  }
  assert(mixed.timing==96);
  assert(!mixed.pairs && !mixed.Save(true) && !mixed.sampled);
  PaddingTrial one;
  warm(one,1);
  assert(one.Save(true) && !one.Complete(1300,18) && !one.first);
  assert(!one.Complete(0,0));
  warm(one,1);
  for(unsigned i=0;i<64;++i) {
    bool native=one.Save(true);
    assert(one.Complete(1350,native ? 18 : 19)==(i==63));
  }
  assert(one.enabled && one.pairs==32);
  MapLeadTrial t;
  auto frame = [&](double ms, unsigned draws=1700) {
    t.sampled = true;
    return t.Finish(draws,ms);
  };
  assert(!frame(18) && t.first);
  assert(!t.Finish(1700,19) && !t.first);
  for(unsigned n=0;n<100;n++) {
    frame(19); frame(18,1749);
    frame(19); frame(50);
    frame(19); frame(18,1200);
  }
  assert(t.pairs==0 && !t.first);
  auto compare = [&](double early, double batched, bool choice, bool confirm=false) {
    for(unsigned n=0;n<64;n++) {
      bool lead = (n%4 == 0 || n%4 == 3);
      assert(t.UseLead()==lead);
      assert(frame(lead ? early : batched, 1700+n%2*48)==(n==63));
    }
    assert(t.hold==(confirm ? 96u : 600u) && t.reversal==confirm && t.pairs==32);
    const unsigned hold=t.hold;
    for(unsigned i=0;i<hold;i++) {
      assert(t.UseLead()==choice);
      assert(!frame(18));
    }
    assert(!t.pairs && !t.hold && !t.first && !t.votes);
  };
  t = MapLeadTrial{false};
  compare(19,19,false); // No extra submission without evidence.
  compare(18,21,true);
  t = MapLeadTrial{};
  compare(19,19,true);
  compare(21,18,false);
  compare(18,18.1,false);
  compare(18,21,false,true);
  compare(19,19,false); // A tie clears the pending reversal.
  compare(18,21,false,true);
  compare(18,21,true);
  for(unsigned i=0;i<64;i++) frame(i==0 ? 29 : 18);
  assert(t.UseLead()); // A single stall cannot change the winner.
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "check_map_trial"
    subprocess.run(["clang++", "-std=c++17", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("Effect map comparisons, rejection, hysteresis and retesting passed")
