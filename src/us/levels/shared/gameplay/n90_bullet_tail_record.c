#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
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
extern void vec_copy_unless_flag(void *, void *);
extern void projectile_curve_release(s32);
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
extern void projectile_curve_release(int);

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
} N90BulletTailVars;

__asm__(".extern D_L01_001DDDD4, 4");
extern f32 shock_cannon_ribbon_end_width;
extern u128_385EE0 **entity_slot_data(s32 a, s32 b);
extern void projectile_curve_release(s32);
extern void func_003BD360(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void n90_bullet_tail_draw(void *points, s32 a1, s32 a2, s32 count, s32 colour_end, s32 colour_start, f32 f0, f32 f1, f32 scroll);

/* n90_bullet_tail_record: keeps where the N90 bullet was over its last 20 frames, for its tail */
void n90_bullet_tail_record_us(struct Moby *m) {
    N90BulletTailVars *b;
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
    table = entity_slot_data(b->key_a, b->key_b);
    if (table == 0) {
        projectile_curve_release(b->glow);
        func_003BD360(m);
        return;
    }
    for (i = 0; i < b->points; i++) {
        vec_copy_unless_flag(table[slot] + i, table[slot] + i);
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
    scroll = shock_cannon_ribbon_end_width - 0.1f;
    shock_cannon_ribbon_end_width = scroll;
    if (scroll <= -7.0f) {
        shock_cannon_ribbon_end_width = scroll + 7.0f;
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
    n90_bullet_tail_draw(table[slot], 0x17, 0xE, count, (head << 24) | 0xFFFFFF, (tail << 24) | 0x707070, 0.0f, 4.0f, shock_cannon_ribbon_end_width);
}
/* localdecomp:end func_L01_00384CF0 */
