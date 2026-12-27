#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/save_types.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `holo_shield_spawn` in src/levels/shared/save/rift_slot_add.c. Constants
 * changed from PAL to NTSC-U: 25 -> 30; 37 -> 45; 150 -> 180.
 */
extern f32 rand_angle_us(void);
extern struct Moby *moby_spawn_us(s32, s32);
extern void vec_set_length_us(f32, void *, void *);
extern s32 projectile_curve_acquire(void *, f32, f32, f32, s32);
extern struct Hero hero_us;

/* localdecomp:start func_L01_00376960 */


extern s32 shield_frames_per_second_us;
extern s32 level_current_us;
extern f32 challenge_damage_scales_us[];
extern u8 item_weapon_rows_us[];
extern struct Hero hero_us; /* the hero, as rift_spawn above declares it */


/* Make the shield (class 0x186D) as it leaves the glove. */
HoloShieldMoby *holo_shield_spawn_us(void *owner, vu0_q *pos, vu0_q *dir, f32 size) {
    struct Moby *m = moby_spawn_us(0x186D, 0x900);
    HoloShieldSpawnVars *p;
    vu0_q *up;

    if (m != 0) {
        m->state = 0;
        m->draw_dist = 0xFF;
        m->update_dist = 0xFF;
        p = m->pvar;
        *(vu0_q *)&m->position = *pos;
        p->dir_pos = *dir;
        p->angle = rand_angle_us();
        p->unk_28 = -1;
        p->size = size;
        p->unk_30 = 30;
        p->unk_14 = 0;
        p->width = 0.05f;
        p->height = 0.05f;
        if (item_weapon_rows_us[0xD2] != 0) {
            p->life = (s16)((f32)shield_frames_per_second_us * 0.75f * challenge_damage_scales_us[level_current_us]);
        } else {
            p->life = (s16)((f32)shield_frames_per_second_us * 0.75f);
        }
        p->unk_54 = 1;
        if (p->life == 0) {
            p->life = 4;
        }
        p->owner = owner;
        p->unk_20 = 0x2D;
        p->unk_64 = 180;
        p->unk_24 = 0;
        up = &m->matrix[2];
        m->scale = ((HoloShieldMobyClass *)m->pclass)->scale * 3.25f;
        m->opacity = 0x14;
        m->mode_flags |= 0x100;
        *(vu0_q *)&m->rotation = *(vu0_q *)&((struct Moby *)hero_us.body_moby)->rotation;
        *(vu0_q *)&m->matrix[0] = *(vu0_q *)&((struct Moby *)hero_us.body_moby)->matrix;
        *(vu0_q *)&m->matrix[1] = *(vu0_q *)&((struct Moby *)hero_us.body_moby)->matrix[1];
        *(vu0_q *)&m->matrix[2] = *(vu0_q *)&((struct Moby *)hero_us.body_moby)->matrix[2];
        vec_set_length_us(p->width, &m->matrix[1], &m->matrix[1]);
        vec_set_length_us(p->height, up, up);
        p->curve = projectile_curve_acquire(m, 1.0f, 1.0f, 1.0f, 0);
        m->collision = 0;
        m->mode_flags |= 4;
    }
    return m;
}
/* localdecomp:end func_L01_00376960 */
