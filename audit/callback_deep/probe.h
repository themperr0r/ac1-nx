#pragma once
// Force-include only for the pinned units in diagnostic.patch.
#include "ac1_pch.h"
#include <rex/perf/path_profile.h>
#include <exception>
#if !REX_PATH_PROFILE || (defined(REXGLUE_PROFILE_GUEST_FUNCTIONS) && defined(REXGLUE_ENABLE_PROFILING))
#error Requires the non-Tracy path profiling build
#endif

namespace cbtrace {
using U = uint32_t;
constexpr U first = 0x82202098, control = 0x822020C0;
inline std::atomic<U> count[3]{}, serial{}, lastNode[2]{}, lastHandle[2]{};
constexpr auto relaxed = std::memory_order_relaxed;
inline bool tracked(U x, std::atomic<U> (&pair)[2]) {
  return x && (x == pair[0].load(relaxed) || x == pair[1].load(relaxed));
}
// Separate budgets so repeated writes cannot consume the delivery budget.
inline void event(U group, const char* what, U id, U a=0, U b=0, U c=0, U d=0) {
  if (count[group].load(relaxed) > 64) return;
  U n = count[group].fetch_add(1, relaxed);
  if (n == 64) REXLOG_ERROR("CB truncated group={}", group);
  if (n >= 64) return;
  REXLOG_ERROR("CB {} tick={} tid={} id={} a={:08X} b={:08X} c={:08X} d={:08X}",
               what, rex_path::now(), rex_path::tid(), id, a, b, c, d);
}
consteval U key(std::string_view s) {
  if (!s.starts_with("__imp__sub_") || s.size()!=19) return 0;
  U n=0;
  for (char c : s.substr(11)) n=n*16+(c<='9'?c-'0':c-'A'+10);
  return n;
}
static_assert(key("__imp__sub_8279E900")==0x8279E900);
struct Frame {
  Frame* prev;
  U fn, lr, self, id, detail;
};
inline thread_local Frame* top{};
inline Frame* find(U fn) {
  for (auto* p=top; p; p=p->prev) if (p->fn==fn) return p;
  return nullptr;
}
constexpr bool scoped(U f) {
  switch(f) {
    case 0x826C2598: case 0x8216DC40: case 0x82857E10: case 0x82174CF0:
    case 0x821771C0: case 0x82173550: case 0x8287CE10: case 0x8216CAE8:
    case 0x8213D888: case 0x8279E900: return true;
    default: return false;
  }
}
template<U F> struct Scope {
  Frame frame;
  explicit Scope(PPCContext& x) {
    if constexpr (scoped(F)) {
      frame={top,F,U(x.lr),x.r3.u32,0,0};
      top=&frame;
    }
    if constexpr (F==0x826C2598) {
      if (x.lr==0x82201218 || x.lr==0x8220123C) {
        frame.id=1+serial.fetch_add(1,relaxed);
        frame.detail=U(x.lr==0x8220123C);
        event(0,"setup",frame.id,x.r3.u32,x.r4.u32,x.r5.u32,x.r6.u32);
      }
    }
    if constexpr (F==control)
      event(1,"control-enter",top && top->fn==0x8279E900 ? top->id : 0,x.r3.u32,U(x.lr));
    if constexpr (F==0x82201298) event(0,"owner-exit",0,x.r3.u32,U(x.lr));
    if constexpr (F==0x8244CEC0)
      if (tracked(x.r3.u32,lastNode)) event(0,"node-exit",0,x.r3.u32,U(x.lr),x.r4.u32);
    if constexpr (F==0x821A5A50 || F==0x826C5E40 || F==0x82454EB0)
      if (tracked(x.r3.u32,lastHandle)) event(0,"handle-op",0,F,x.r3.u32,U(x.lr));
  }
  ~Scope() {
    if constexpr (F==0x8279E900)
      if (frame.id && !std::uncaught_exceptions()) event(1,"returned",frame.id,frame.self);
    if constexpr (scoped(F)) top=frame.prev;
  }
};
inline void prologue(uint8_t* base) { REX_FUNC_PROLOGUE(); }
template<U F, int L> inline void store(uint8_t* base, U addr, U val, PPCContext& x) {
  REX_STORE_U32(addr,val);
  if constexpr (F==0x826C2598) {
    if (!top->id) return;
    if constexpr (L==17949) {
      lastNode[top->detail].store(x.r3.u32,relaxed);
      event(0,"init",top->id,x.r3.u32,x.r28.u32,x.r29.u32,val);
    }
    if constexpr (L==18018) {
      lastHandle[top->detail].store(val,relaxed);
      event(0,"bind",top->id,addr,val,x.r30.u32,x.r25.u32);
    }
  }
  if constexpr (F==0x82454DC0 && L==11062) {
    auto* p=find(0x826C2598);
    if (p && p->id && x.lr==0x826C26B8)
      event(0,"linked",p->id,x.r3.u32,x.r4.u32,x.r11.u32,addr);
  }
}
template<U F, int L> inline void byteStore(uint8_t* base, U addr, uint8_t val) {
  REX_STORE_U8(addr,val);
  if constexpr ((F==0x82638F80 && L==16461) || (F==0x8265C130 && L==17496) ||
                (F==0x826B1DD0 && L==18089) || (F==0x826B1E90 && L==17540) ||
                (F==0x824C8CF8 && L==11368) || (F==0x82174CF0 && L==1970))
    event(2,"flag",0,F,addr-177,val);
}
template<U F, int L> inline U load(uint8_t* base, U addr, PPCContext& x) {
  U v=REX_LOAD_U32(addr);
  if constexpr (F==0x826C2598 && L==17878)
    if (top->id) event(0,"existing",top->id,addr,v);
  if constexpr (F==0x82857E10 && L==23431)
    event(2,"field8",0,top->self,v);
  if constexpr (F==0x8279E900 && L==20719) {
    if (v==first || v==control || tracked(top->self,lastNode)) {
      U id=top->id=1+serial.fetch_add(1,relaxed);
      event(1,"select",id,top->self,v,x.r3.u32,x.r31.u32);
      unsigned depth=0;
      for (auto* p=top; p && depth<12; p=p->prev,++depth)
        event(1,"frame",id,p->fn,p->lr,p->self,depth);
    }
  }
  return v;
}
template<U F, int L> inline uint8_t byteLoad(uint8_t* base, U addr) {
  uint8_t v=REX_LOAD_U8(addr);
  if constexpr (F==0x82857E10 && (L==23400 || L==23437 || L==23444))
    if (L!=23400 || v) event(2,"flag-read",0,top->self,addr-top->self,v,L);
  return v;
}
} // namespace cbtrace

#undef REX_FUNC_PROLOGUE
#undef REX_STORE_U32
#undef REX_STORE_U8
#undef REX_LOAD_U32
#undef REX_LOAD_U8
#define CB_KEY cbtrace::key(__func__)
#define REX_FUNC_PROLOGUE() cbtrace::prologue(base); cbtrace::Scope<CB_KEY> cb_scope(ctx)
#define REX_STORE_U32(a,v) cbtrace::store<CB_KEY,__LINE__>(base,(a),(v),ctx)
#define REX_STORE_U8(a,v) cbtrace::byteStore<CB_KEY,__LINE__>(base,(a),(v))
#define REX_LOAD_U32(a) cbtrace::load<CB_KEY,__LINE__>(base,(a),ctx)
#define REX_LOAD_U8(a) cbtrace::byteLoad<CB_KEY,__LINE__>(base,(a))
