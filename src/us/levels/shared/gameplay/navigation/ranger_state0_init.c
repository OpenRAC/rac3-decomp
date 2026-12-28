#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"

/*
 * NTSC-U version of `ranger_state0_init` in
 * src/levels/shared/gameplay/navigation/ranger_legs_update.c. Constants changed from PAL to
 * NTSC-U: 0.00392 -> 0.00272222; 0.0024 -> 0.00166667; 0.12 -> 0.1; 0.0100531 -> 0.00698132;
 * 0.502655 -> 0.418879.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
extern void moby_point_position_us(u8 *m, s32 a1, void *pos);
extern void ranger_anim_blend_both(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 ranger_state0_init_us(struct Moby *m);

/* localdecomp:start func_L40_0040C3B8 */
__asm__(".extern D_L40_002412A0, 16");
extern s32 *D_L40_002412A0;
extern s32 moby_get_colour_packed(u8 *m);
extern void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern u8 *moby_spawn_us(s32 cls, s32 a1);
extern void moby_follow_parent(u8 *torso, u8 *m);
extern void moby_set_state(u8 *m, s32 a1, s32 a2);

/* The Ranger legs' state-0 init: home position, movement and turn settings, the torso (spawned
   again if it is gone), and the sparks of its arrival. */
s32 ranger_state0_init_us(struct Moby *m) {
    struct RangerVars *v = m->pvar;
    struct Moby *t;

    v->position2 = m->position;
    v->position2.x = m->position.x;
    v->position2.y = m->position.y;
    v->position2.z = m->position.z;
    v->unk_2A4 = 0;
    v->unk_2A8 = moby_get_colour_packed(m);
    v->unk_170 = 4;
    v->unk_19C = 0.15f;
    v->unk_1A8 = 1;
    v->unk_1D7 = 1;
    v->pulse.to[0] = 0x80;
    v->pulse.fade_in_frames = 4;
    v->pulse.fade_out_frames = 0xF;
    v->unk_190 = 0.5f;
    v->unk_194 = 0.5f;
    v->unk_1DC = -1;
    v->pulse.to[1] = 0;
    v->pulse.to[2] = 0;
    if (v->damage.max_health == 0) {
        v->damage.max_health = 20;
        v->damage.health = 20.0f;
    }
    v->damage.aim_height = 2.0f;
    v->rotation_z = m->rotation.z;
    v->unk_70 = 0.7f;
    v->unk_74 = 0.5f;
    v->unk_78 = 1.0f;
    v->unk_7C = 1.0f;
    v->unk_80 = 1.9f;
    v->unk_A0 = DEG_TO_RAD(20.0f);
    v->unk_9C = 0.00272222236f;
    v->unk_AC = -1;
    v->unk_A4 = 0.05f;
    walker_set_params(m, 0.00166666671f, 0.100000009f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
    m->update_dist = 0xFF;
    m->draw_dist = 0xFF;
    t = v->torso;
    if (t == 0 || t->oclass != 0x109E || t->state == 0xFE || t->state == 0xFF) {
        v->torso = moby_spawn_us(0x109E, 0x80);
        moby_follow_parent(v->torso, m);
    }
    moby_point_position_us(m, 0, (u8 *)v->torso + 0x10);
    if (*D_L40_002412A0 >= 2) {
        m->lod_dist = 1;
        ((struct Moby *)v->torso)->lod_dist = 1;
    }
    ((struct Moby *)v->torso)->update_dist = 0xFF;
    ((struct Moby *)v->torso)->draw_dist = 0xFF;
    v->unk_298 = 0;
    v->unk_294 = 0x10001;
    v->unk_340 = -1;
    moby_set_state(m, 1, 0);
    ranger_anim_blend_both(m, 0, 0, 0);
    v->angle_a = -10.0f;
    m->mode_flags &= 0xFFBE;
    m->mode_flags |= m->pclass->mode_flags & 0x1000;
    m->collision = m->pclass->collision;
    if (v->torso != 0) {
        ((struct Moby *)v->torso)->mode_flags &= 0xFFBE;
        ((struct Moby *)v->torso)->mode_flags |= ((struct RangerState0Record *)((struct Moby *)v->torso)->pclass)->unk_44 & 0x1000;
        ((struct Moby *)v->torso)->collision = ((struct RangerState0Record *)((struct Moby *)v->torso)->pclass)->collision;
    }
    ranger_arrival_sparks_us((&m->position));
    return 0;
}
/* localdecomp:end func_L40_0040C3B8 */
