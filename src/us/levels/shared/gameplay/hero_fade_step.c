#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

typedef struct {
    /* 0x0000 */ u8 pad0[0x25C0];
    /* 0x25C0 */ struct Moby *q;
} A;
extern struct Hero D_001A4BE0_003187D0;
extern A D_001A4BE0_003187D0h;
__asm__(".extern D_001A4BE0_003187D0, 16");
__asm__(".extern D_001A4BE0_003187D0h, 16");

/* localdecomp:start func_L02_003187D0 */
#ifdef VERSION_ASIA
#define HERO_FADE_ADD(opacity, d) (opacity) = (s32)((f32)(opacity) + (d))
#else
#define HERO_FADE_ADD(opacity, d) *(s8 *)&(opacity) += (d)
#endif

#ifdef VERSION_ASIA
/* The Asian versions hold the fade as a float from 0 to 1. Adds d to it and sets the opacity of the
   hero's current object from 12 to 127 by it. */
/* BUG: the held items' opacity gets the same d of less than 1, so they do not fade with the hero. */
void hero_fade_step_us(f32 *level, f32 d) {
    s32 i;
    struct Hero *e;
    A *h;
    *level += d;
    if (*level > 1.0f) *level = 1.0f;
    else if (*level < 0.0f) *level = 0.0f;
    h = &D_001A4BE0_003187D0h;
    h->q->opacity = (s32)(*level * 115.0f) + 12;
#else
/* Adds d to the byte at offset 0x23 of the hero's current object and of every entry pointed to by
 * the 7 (skipping index 3) records of three slots, wrapping below 0 to 0x7F and raising values
 * under 12 to 12. */
void hero_fade_step_us(s32 d) {
    s32 i;
    struct Hero *e;
    A *h = &D_001A4BE0_003187D0h;
    *(s8 *)&h->q->opacity += d;
#endif
    if (*(s8 *)&h->q->opacity < 0) *(s8 *)&h->q->opacity = 0x7F;
    else if ((u8)*(s8 *)&h->q->opacity < 12) *(s8 *)&h->q->opacity = 12;
    e = &D_001A4BE0_003187D0;
    for (i = 0; i < 7; i++, e = (struct Hero *)(e->unk_50)) {
        struct Moby *p;
        if (i == 3) continue;
        p = (struct Moby *)e->item_slots[0].moby;
        if (p != 0) {
            HERO_FADE_ADD(p->opacity, d);
            p = (struct Moby *)e->item_slots[0].moby;
            if (*(s8 *)&p->opacity < 0) *(s8 *)&p->opacity = 0x7F;
            else if ((u8)*(s8 *)&p->opacity < 12) *(s8 *)&p->opacity = 12;
        }
        p = (struct Moby *)e->item_slots[0].moby2;
        if (p != 0) {
            HERO_FADE_ADD(p->opacity, d);
            p = (struct Moby *)e->item_slots[0].moby2;
            if (*(s8 *)&p->opacity < 0) *(s8 *)&p->opacity = 0x7F;
            else if ((u8)*(s8 *)&p->opacity < 12) *(s8 *)&p->opacity = 12;
        }
        p = (struct Moby *)e->item_slots[0].moby3;
        if (p != 0) {
            HERO_FADE_ADD(p->opacity, d);
            p = (struct Moby *)e->item_slots[0].moby3;
            if (*(s8 *)&p->opacity < 0) *(s8 *)&p->opacity = 0x7F;
            else if ((u8)*(s8 *)&p->opacity < 12) *(s8 *)&p->opacity = 12;
        }
    }
}
/* localdecomp:end func_L02_003187D0 */
