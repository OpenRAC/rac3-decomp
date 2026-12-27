#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/hero.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `homing_l24_missile_spawn` in
 * src/levels/24_insomniac_museum/vehicles/vehicle_seat_hero.c. Constants changed from PAL to
 * NTSC-U: 208 -> 250; 0.16 -> 0.133333; 0.04 -> 0.0333333.
 */
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
extern vu0_q D_L24_001E8F60_0034FA20;
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
#include "vu0.h"
#include "vu0.h"
extern u8 *moby_damage_record_us(void *);
#include "vu0.h"
#include "vu0.h"
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 homing_l24_missile_spawn_us(u8 *, void *, s32, f32, f32, f32, f32, f32, f32, f32);
#include "vu0.h"
#include "vu0.h"
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L24_0034FA20 */
#include "vu0.h"
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern void vec_reflect(f32 *, f32 *, f32 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1E];
    /* 0x1E */ u16 unk_1E;
} HomingL24MissileSpawnData;


/* Spawns a projectile moby (class 0x15DB) from owner at pos, optionally aimed at the target tgt,
 * sets its speeds and life, and plays a sound; if a line to the hero is blocked it bursts into
 * pieces and removes itself, returning 0, else returns the moby. */
s32 homing_l24_missile_spawn_us(u8 *owner, void *pos, s32 tgt, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) {
    struct Moby *m;
    struct HomingMissileVars *s;
    HomingL24MissileSpawnData *r;
    f32 v20[4];
    f32 v30[4];
    f32 v40[4];

    m = moby_spawn_us(0x15DB, 0x80);
    if (m != 0) {
        s = m->pvar;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->in_view = 1;
        m->rotation.z = d;
        m->rotation.y = e;
        m->state = 0;
        s->owner = owner;
        *(vu0_q *)&m->position = *(vu0_q *)pos;
        s->length = f;
        s->damage = g;
        s->target_24 = 0;
        s->target_28 = 0;
        *(s32 *)&s->target_18 = tgt;
        m->scale = m->pclass->scale * 0.25f;
        if (tgt != 0) {
            s->oclass = ((struct Moby *)tgt)->oclass;
            r = moby_damage_record_us((void *)tgt);
            if (r != 0) {
                r->unk_1E |= 0x80;
            }
            s->position = ((struct Moby *)tgt)->position;
            s->target_height = c;
            s->position.z = s->position.z + c;
        }
        s->start_yaw = a;
        s->start_pitch = b;
        s->timer = 0xFA;
        moby_update_bounds_us(m);
        moby_play_sound_us(1, 0, m);
        *(vu0_q *)v40 = 0;
        v40[2] = 0.13333334f;
        *(vu0_q *)v30 = *(vu0_q *)&hero_us.body_moby->position;
        v30[2] = ((f32 *)pos)[2];
        if (coll_line_us(v30, pos, 0, s->owner, 0) != 0) {
            m->class_byte = 2;
            *(vu0_q *)&m->position = D_L24_001E8F60_0034FA20;
            dir_from_angles_us(v20, s->length, m->rotation.z, -m->rotation.y);
            vec_reflect(v40, v20, (f32 *)((u8 *)&D_L24_001E8F60_0034FA20 + 0x20));
            vec_set_length_us(v40, v40, 0.0333333351f);
            blast_pieces_spawn_us(m, v40, 0, 0.0f, 0.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 10, 3, 9, 0, 1, 1, -1, 0, 0x1010001);

            moby_remove_us(m);
            return 0;
        }
    }
    return (s32)m;
}
/* localdecomp:end func_L24_0034FA20 */
