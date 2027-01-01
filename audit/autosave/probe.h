#pragma once
// Force-include in the single observed registration translation unit only.
#include "ac1_pch.h"
#if defined(REXGLUE_PROFILE_GUEST_FUNCTIONS) && defined(REXGLUE_ENABLE_PROFILING)
#error Requires the non-Tracy critical-path configuration
#endif
inline void probe_original_prologue(uint8_t* base) { REX_FUNC_PROLOGUE(); }
extern "C" void rex_probe_setup(unsigned, unsigned, unsigned);
#undef REX_FUNC_PROLOGUE
#define REX_FUNC_PROLOGUE() do { \
  probe_original_prologue(base); \
  if constexpr (__builtin_strcmp(__func__, "__imp__sub_826C2598") == 0) { \
    if (ctx.lr == 0x82201218 || ctx.lr == 0x8220123C) \
      rex_probe_setup(ctx.lr, ctx.r6.u32, ctx.r5.u32); \
  } \
} while (0)
