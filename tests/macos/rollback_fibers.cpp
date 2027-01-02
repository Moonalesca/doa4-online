#include "rollback/rb_fiber.h"
#include <cassert>
#include <cfenv>
#include <cstdio>
#include <thread>

using namespace doa4::rb;
struct State {
  FlowStack* parent;
  int result = 0;
};

static void Run(void* arg) {
  auto* state = static_cast<State*>(arg);
  assert(std::fegetround() == FE_TONEAREST);
  assert(std::fesetround(FE_DOWNWARD) == 0);
  volatile int n = 0;
  for (;;) {
    n = n + 1;
    state->result = n;
    SwitchTo(state->parent);
    assert(std::fegetround() == FE_DOWNWARD);
  }
}

static void Test() {
  State state{ConvertThread()};
  assert(std::fesetround(FE_UPWARD) == 0);
  auto* child = FlowCreate(Run, &state);
  assert(child && FlowResumable(child) && (child->rsp & 15) == 0);
  SwitchTo(child);
  assert(state.result == 1 && std::fegetround() == FE_UPWARD);
  FiberSnapshot snapshot;
  assert(SaveFibers(&snapshot));
  for (int i = 2; i <= 10000; ++i) {
    SwitchTo(child);
    assert(state.result == i && std::fegetround() == FE_UPWARD);
  }
  assert(LoadFibers(snapshot));
  SwitchTo(child);
  assert(state.result == 2);
  assert(FlowRestart(child, Run, &state));
  SwitchTo(child);
  assert(state.result == 1);
  assert(FlowDelete(child));
  assert(std::fesetround(FE_TONEAREST) == 0);
}

int main() {
  Test();
  std::thread(Test).join();
  std::puts("Darwin ARM64 switch, FP control, rollback restore and restart passed");
}
