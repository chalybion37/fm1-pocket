/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
/* Pocket uses one core. On pi32v2 the panel and render IRQ share aligned
 * words. Keep the read/modify/write inside a brief saved interrupt mask.
 * The host implementation exercises the same operations using C11. */
#ifdef PLAT_HOST
#include <stdatomic.h>
typedef atomic_uint PocketWord;
#define get_word(p) atomic_load(p)
#define set_word(p,v) atomic_store(p,v)
#define take_word(p) atomic_exchange(p,0)
#define add_hits(p,v) atomic_fetch_or(p,v)
#else
typedef volatile uint32_t PocketWord;
static inline unsigned get_word(PocketWord *p){return *p;}
static inline void set_word(PocketWord *p,unsigned v){*p=v;}
static inline unsigned take_word(PocketWord *p){
    uint32_t flags=irq_save();
    unsigned v=*p;*p=0;
    irq_restore(flags);
    return v;
}
static inline void add_hits(PocketWord *p,unsigned bits){
    uint32_t flags=irq_save();
    *p |= bits;
    irq_restore(flags);
}
#endif
