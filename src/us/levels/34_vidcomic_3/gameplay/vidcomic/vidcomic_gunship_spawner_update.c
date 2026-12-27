#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/vidcomic_3_records.h"

/* NTSC-U version of `vidcomic_gunship_spawner_update`: with 60 Hz spawn timing. */
/* localdecomp:start func_L34_003B0F90 */

typedef struct {
    f32 f[2];
    u8 pad08[8];
    f32 tbl[2][3];
    u8 pad28[0x18];
    u8 *e[2];
    u8 pad48[0x18];
    s32 count;
    u8 pad64[4];
    s32 spline_index;
    s32 moby_index;
    s32 cuboid;
    s32 timer;
    s32 timer2;
} Vars;


extern struct Hero hero_us;
__asm__(".extern D_L34_001DF828, 4");
__asm__(".extern D_L34_001DF81C, 4");
extern u8 *D_L34_001DF828;
extern u8 *D_L34_001DF81C;

extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern f32 rand_range_us(f32, f32);
extern void vidcomic_weapon_pickup_spawn(void *, s32, s32, s32, s32);
extern s32 vidcomic_gunship_spawn(s32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void moby_update_bounds_us(void *);
extern void vidcomic_gunship_strafe_init_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(u8 *, s32);

/* Update of a spawner of flying craft: once the hero is in its cuboid it keeps up to two of them
   in the air until its supply runs out, then triggers a linked moby when the last is gone. While
   fighting it may also drop a class 0x1677 moby from above, probably a health pickup, when the
   hero is low. */
void vidcomic_gunship_spawner_update_us(struct Moby *a0) {
    Vars *v = a0->pvar;
    s32 i;
    s32 idx;
    s32 n;
    s32 k;
    struct Moby *e;
    struct VarsRecord *m;
    vu0_v4 pos;

    switch (a0->state) {
    case 0:
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (point_in_cuboid_us(&hero_us.pos, v->cuboid, 0)) {
            if (__builtin_fabsf(a0->position.x - hero_us.pos.x) > 2.5f) {
                moby_set_state(a0, 2, -1);
            }
        }
        break;
    case 2:
        idx = -1;
        for (i = 0; i < 2 && v->f[i] != 0.0f; i++) {
            struct Moby *o = v->e[i];
            if (o == 0 || o->state == 0xFE || o->state == 0xFD || o->oclass != 0x16F5) {
                idx = i;
                break;
            }
        }
        if (timer_tick_us(&v->timer2) && hero_us.vidcomic_ammo < 5) {
            s32 busy = 0;
            struct VidcomicGunshipSpawnerRecord *q;
            for (q = D_L34_001DF828; q != 0; q = q->next) {
                if (q->oclass == 0x15D5 || q->oclass == 0x1677) {
                    busy = 1;
                    break;
                }
            }
            if (!busy) {
                v->timer2 = 0x28;
                pos = *(vu0_v4 *)&a0->position;
                pos.y = hero_us.pos.y;
                pos.z = 132.5f;
                pos.x = rand_range_us(290.0f, 303.0f);
                vidcomic_weapon_pickup_spawn(&pos, 1, 0x14, 1, -1);
            }
        }
        if (idx != -1 && timer_tick_us(&v->timer)) {
            e = (struct Moby *)vidcomic_gunship_spawn((s32)a0);
            if (e != 0) {
                s32 slot;

                v->e[idx] = e;
                v->timer = rand_int_us(0x32, 0x78);
                n = 0;
                for (slot = 0; v->tbl[idx][slot] != 0.0f && slot < 3; slot++) {
                    n++;
                }
                if (n != 0) {
                    k = 1;
                    if (n != 1) {
                        k = rand_below_us(n);
                    }
                    *(vu0_v4 *)&e->position = *(vu0_v4 *)&a0->position;
                    e->position.x = v->tbl[idx][k];
                    moby_update_bounds_us(e);
                }
                m = e->pvar;
                m->unk_140 = v->spline_index;
                vidcomic_gunship_strafe_init_us(e);
                e->state = 1;
                m->unk_16C = v->f[idx];
                if (--v->count <= 0) {
                    moby_set_state(a0, 3, -1);
                }
            }
        }
        break;
    case 3: {
        s32 j;
        s32 done = 1;
        for (j = 0; j < 2 && v->f[j] != 0.0f; j++) {
            struct Moby *o = v->e[j];
            if (o != 0 && o->state != 0xFE && o->state != 0xFD && o->oclass == 0x16F5) {
                done = 0;
            }
        }
        if (done && v->moby_index != -1) {
            moby_set_triggered(D_L34_001DF81C + (v->moby_index << 8), 1);
        }
        break;
    }
    }
}
/* localdecomp:end func_L34_003B0F90 */
