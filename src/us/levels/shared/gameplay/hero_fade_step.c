#include "common.h"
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
/* Adds d to the byte at offset 0x23 of the hero's current object and of every entry pointed to by
 * the 7 (skipping index 3) records of three slots, wrapping below 0 to 0x7F and raising values
 * under 12 to 12. */
void hero_fade_step_us(s32 d) {
    s32 i;
    struct Hero *e;
    A *h = &D_001A4BE0_003187D0h;
    *(s8 *)&h->q->opacity += d;
    if (*(s8 *)&h->q->opacity < 0) *(s8 *)&h->q->opacity = 0x7F;
    else if ((u8)*(s8 *)&h->q->opacity < 12) *(s8 *)&h->q->opacity = 12;
    e = &D_001A4BE0_003187D0;
    for (i = 0; i < 7; i++, e = (struct Hero *)(e->unk_50)) {
        struct Moby *p;
        if (i == 3) continue;
        p = (struct Moby *)e->item_slots[0].moby;
        if (p != 0) {
            *(s8 *)&p->opacity += d;
            p = (struct Moby *)e->item_slots[0].moby;
            if (*(s8 *)&p->opacity < 0) *(s8 *)&p->opacity = 0x7F;
            else if ((u8)*(s8 *)&p->opacity < 12) *(s8 *)&p->opacity = 12;
        }
        p = (struct Moby *)e->item_slots[0].moby2;
        if (p != 0) {
            *(s8 *)&p->opacity += d;
            p = (struct Moby *)e->item_slots[0].moby2;
            if (*(s8 *)&p->opacity < 0) *(s8 *)&p->opacity = 0x7F;
            else if ((u8)*(s8 *)&p->opacity < 12) *(s8 *)&p->opacity = 12;
        }
        p = (struct Moby *)e->item_slots[0].moby3;
        if (p != 0) {
            *(s8 *)&p->opacity += d;
            p = (struct Moby *)e->item_slots[0].moby3;
            if (*(s8 *)&p->opacity < 0) *(s8 *)&p->opacity = 0x7F;
            else if ((u8)*(s8 *)&p->opacity < 12) *(s8 *)&p->opacity = 12;
        }
    }
}
/* localdecomp:end func_L02_003187D0 */
