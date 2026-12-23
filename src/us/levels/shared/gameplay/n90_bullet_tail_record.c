/* NTSC-U counterpart of func_L01_00385EE0 (src/levels/shared/L01_0037EFC8.c). */
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern void func_L01_004C6EC8(void *, void *);
extern void func_L01_004C4AB8(s32);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
extern void func_L01_004C4AB8(int);

/* localdecomp:start func_L01_00384CF0 */
#include "structs/moby.h"

typedef int u128_385EE0 __attribute__((mode(TI)));
/* an N90 bullet's pvars: what its tail keeps */
typedef struct {
    s32 slot;                      /* 0x00: the bullet's row in the tail table */
    u8 pad_04[0x10 - 0x4];
    s32 points;                    /* 0x10: points kept, up to 40 */
    s32 key_b;                     /* 0x14 */
    s32 key_a;                     /* 0x18 */
    u8 pad_1C[0x30 - 0x1C];
    s32 glow;                      /* 0x30 */
    s32 fade;                      /* 0x34: frames left of the fade once the bullet ends */
} Bullet_385EE0;

__asm__(".extern D_L01_001DDDD4, 4");
extern f32 D_L01_001DDDD4;
extern u128_385EE0 **func_L01_00454190(s32 a, s32 b);
extern void func_L01_004C4AB8(s32);
extern void func_003BD360(void *);
extern void func_L01_004C6EC8(void *, void *);
extern void func_L01_00384F58(void *points, s32 a1, s32 a2, s32 count, s32 colour_end, s32 colour_start, f32 f0, f32 f1, f32 scroll);

/* n90_bullet_tail_record: keeps where the N90 bullet was over its last 20 frames, for its tail */
void func_L01_00384CF0(struct Moby *m) {
    Bullet_385EE0 *b;
    u128_385EE0 **table;
    u128_385EE0 *row;
    s32 slot;
    s32 i;
    s32 j;
    s32 count;
    s32 tail;
    s32 head;
    s32 pts;
    f32 scroll;
    f32 fade;

    b = m->pvar;
    if (m == 0) return;
    if ((u8)m->state == 0xFE) return;
    if ((u8)m->state == 0xFD) return;
    if (b == 0) return;
    slot = b->slot;
    table = func_L01_00454190(b->key_a, b->key_b);
    if (table == 0) {
        func_L01_004C4AB8(b->glow);
        func_003BD360(m);
        return;
    }
    for (i = 0; i < b->points; i++) {
        func_L01_004C6EC8(table[slot] + i, table[slot] + i);
    }
    if ((u8)m->state == 0) {
        b->points++;
        if (b->points >= 40) b->points = 40;
        for (j = b->points - 1; j > 0; j--) {
            table[slot][j] = table[slot][j - 1];
        }
        table[slot][0] = *(u128_385EE0 *)&m->position;
        ((f32 *)table[slot])[3] = 0.05f;
    }
    scroll = D_L01_001DDDD4 - 0.1f;
    D_L01_001DDDD4 = scroll;
    if (scroll <= -7.0f) {
        D_L01_001DDDD4 = scroll + 7.0f;
    }
    pts = b->points;
    if (pts < 2) return;
    count = 20;
    if (pts <= count - 1) {
        count = pts;
    }
    tail = 0x40;
    head = 0xFF;
    if ((u8)m->state == 1) {
        fade = (f32)b->fade / 6.0f;
        head = (s32)(head * fade);
        tail = (s32)(tail * fade);
    }
    func_L01_00384F58(table[slot], 0x17, 0xE, count, (head << 24) | 0xFFFFFF, (tail << 24) | 0x707070, 0.0f, 4.0f, D_L01_001DDDD4);
}
/* localdecomp:end func_L01_00384CF0 */
