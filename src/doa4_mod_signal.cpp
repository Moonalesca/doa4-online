// Exported C-ABI entry points for external mod bridges (e.g. doa4mods winmm.dll).
// Kept intentionally tiny and DllMain-safe: see src/doa4_mod_signal.h.
#include "doa4_mod_signal.h"

#if defined(_WIN32)
#define DOA4_MOD_SIGNAL_EXPORT __declspec(dllexport)
#elif defined(__GNUC__) || defined(__clang__)
#define DOA4_MOD_SIGNAL_EXPORT __attribute__((visibility("default")))
#else
#define DOA4_MOD_SIGNAL_EXPORT
#endif

extern "C" {

DOA4_MOD_SIGNAL_EXPORT uint32_t doa4_recomp_online_flags(void) {
  return doa4::mod_signal::QueryOnlineFlags();
}

DOA4_MOD_SIGNAL_EXPORT void doa4_recomp_set_external_mod_active(uint32_t active) {
  doa4::mod_signal::SetExternalModActive(active != 0u);
}

}  // extern "C"
