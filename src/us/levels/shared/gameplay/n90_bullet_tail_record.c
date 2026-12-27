#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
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


__asm__(".extern D_L01_001DDDD4, 4");
extern f32 shock_cannon_ribbon_end_width;
extern vu0_q **entity_slot_data(s32 a, s32 b);
extern void moby_remove_us(void *);
extern void n90_bullet_tail_draw(void *points, s32 a1, s32 a2, s32 count, s32 colour_end, s32 colour_start, f32 f0, f32 f1, f32 scroll);

/* Keeps where the N90 bullet was over its last 20 frames, for its tail. */
void n90_bullet_tail_record_us(struct Moby *m) {
    struct N90BulletVars *b;
    vu0_q **table;
    vu0_q *row;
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
    if (m->state == 0xFE) return;
    if (m->state == 0xFD) return;
    if (b == 0) return;
    slot = b->slot;
    table = entity_slot_data(b->key_a, b->key_b);
    if (table == 0) {
        projectile_curve_release(b->glow);
        moby_remove_us(m);
        return;
    }
    for (i = 0; i < b->points; i++) {
        vec_copy_unless_flag(table[slot] + i, table[slot] + i);
    }
    if (m->state == 0) {
        b->points++;
        if (b->points >= 40) b->points = 40;
        for (j = b->points - 1; j > 0; j--) {
            table[slot][j] = table[slot][j - 1];
        }
        table[slot][0] = *(vu0_q *)&m->position;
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
    if (m->state == 1) {
        fade = (f32)b->unk_34 / 6.0f;
        head = (s32)(head * fade);
        tail = (s32)(tail * fade);
    }
    n90_bullet_tail_draw(table[slot], 0x17, 0xE, count, (head << 24) | 0xFFFFFF, (tail << 24) | 0x707070, 0.0f, 4.0f, shock_cannon_ribbon_end_width);
}
/* localdecomp:end func_L01_00384CF0 */
