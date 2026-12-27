#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/crash_site_records.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_L01_0032FE90_003B6680(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_L24_003B6680 */
#include "vu0.h"


extern f32 bomb_game_grid_cell_size_us;
__asm__(".extern D_L24_001DD5B8, 16");
extern u8 *D_L24_0021EFD8_003B6680[];
extern u8 D_L24_001D66B0_003B6680;
extern f32 vec_distance_xy_us(void *, void *);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void coll_line_damage_skip_hero(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/*
 * Bomb update. In state 2 it becomes solid once the owner has moved away, flashes while its fuse
 * runs down, shortened by a hit, then explodes; in state 4 it sends the blast out in four
 * directions until its timer ends, then frees the owner's bomb slot and removes itself.
 */
void bomb_game_bomb_update_us(struct Moby *a0) {
    struct BombGameBombVars *p = a0->pvar;
    struct Moby *q;
    u8 **r;
    s32 i;
    u8 t;

    switch (a0->state) {
    case 2:
        if (a0->parent != 0) {
            if (vec_distance_xy_us(&a0->position, ((u8 *)a0->parent) + 0x10) >= bomb_game_grid_cell_size_us) {
                a0->collision = a0->pclass->collision;
            }
        }
        if (a0->class_byte == 0) {
            a0->class_byte = 0x68;
            *(BombGameBombUpdateView *)p = *(BombGameBombUpdateView *)&a0->unk_38[0];
            p->unk_00 = ((BombGameBombUpdateView *)(&a0->unk_38[0]))->a;
            p->timer = 0x19;
        }
        t = a0->class_byte;
        if (t % 60 >= 41 || t < 15) {
            moby_set_colour(a0, 200, 64, 64);
        } else {
            *(BombGameBombUpdateView *)&a0->unk_38[0] = *(BombGameBombUpdateView *)p;
        }
        if (damage_queue_get(a0, -1, 0) != 0 && a0->class_byte >= 7) {
            a0->class_byte = 6;
        }
        if (a0->class_byte == 1) {
            *(BombGameBombUpdateView *)&a0->unk_38[0] = *(BombGameBombUpdateView *)(struct BombGameBombVars *)p;
            func_L01_0032FE90_003B6680(&a0->position, 0, 0x1E, 0x19, 0x19, 0x19, 0x19, 3, 1.0f, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 1, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            a0->position.z += 0.75f;
            a0->in_view = 0;
            a0->mode_flags |= 1;
            moby_set_state(a0, 4, -1);
        }
        a0->hit = 0xFF;
        a0->class_byte--;
        break;
    case 4:
        if (timer_tick_us(&p->timer) != 0) {
            s32 k;
            q = a0->parent;
            if (q->oclass == 0x1B5B) {
                r = (u8 **)(((u8 *)q->pvar) + 0x910);
                for (k = 7; k >= 0; k--, r++) if (*r == a0) *r = 0;
            }
            q = a0->parent;
            if (q->oclass == 0x1B97) {
                r = (u8 **)(((u8 *)q->pvar) + 0x940);
                for (k = 7; k >= 0; k--, r++) if (*r == a0) *r = 0;
            }
            q = a0->parent;
            if (q->oclass == 0x1B96) {
                r = (u8 **)(((u8 *)q->pvar) + 0x130);
                for (k = 7; k >= 0; k--, r++) if (*r == a0) *r = 0;
            }
            q = a0->parent;
            if (q->oclass == 0x1B9A) {
                r = (u8 **)(((u8 *)q->pvar) + 0x170);
                for (k = 7; k >= 0; k--, r++) if (*r == a0) *r = 0;
            }
            moby_remove_us(a0);
        } else {
            vu0_v4 v90;
            vu0_v4 vA0;
            vu0_v4 vB0;
            vu0_v4 vC0;
            f32 s;
            s32 j;
            struct Particle *part;

            i = 0;
            do {
                if (i == 0 || i == 1) v90 = a0->matrix[0];
                else v90 = a0->matrix[1];
                s = -1.0f;
                if (i & 1) s = 1.0f;
                vec_scale_us(&vA0, &v90, s);
                {
                s32 n2 = i + 1;
                vec_scale_us(&v90, &v90, p->blast_size * s);
                vec_add_ba(&vB0, &a0->position, &v90);
                vec_add_ab(&vA0, &a0->position, &vA0);
                if (coll_line_us(&a0->position, &vA0, 2, a0, 0) == 0) {
                    coll_line_damage_skip_hero(a0, &a0->position, &vB0, 0x110000, 0, 1, 0, 10.0f, 2.5f);
                    for (j = 0; j < 30; j++) {
                        s32 n, m;
                        vec3_lerp_us(&vC0, &a0->position, &vB0, rand_range_us(0.0f, 1.0f));
                        n = rand_int_us(5, 10);
                        /* BUG: the limits are the wrong way round, so this is always -1. */
                        m = rand_int_us(-1, -3);
                        part = particle_spawn_sprite_us(&vC0, &D_L24_001D66B0_003B6680, n, 0x204080, m, 0x50, 0, 168000.0f,
                            rand_range_us(1.4f, 1.6f) * 210000.0f, -0.00027777778450399637f, 0);
                        if (part != 0) part->texture = D_L24_0021EFD8_003B6680[0x68][rand_int_us(0, 3)];
                    }
                }
                i = n2;
                }
            } while (i < 4);
        }
        break;
    }
}
/* localdecomp:end func_L24_003B6680 */
