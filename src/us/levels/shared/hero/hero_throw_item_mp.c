#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"

/*
 * NTSC-U version of `hero_throw_item_mp` in src/levels/shared/hero/hero_aim_at_camera_target_mp.c.
 * Constants changed from PAL to NTSC-U: 18 -> 21; 0.46 -> 0.383333; 0.4 -> 0.333333; 4 -> 5.
 */
extern u8 hero_value_decode_table_us[];
#include "vu0.h"
#include "structs/hero_types.h"
extern void dir_from_angles_us(void *, f32, f32, f32);

/* localdecomp:start func_L39_006391F8 */
#include "vu0.h"


extern void hero_drop_flag_mp_us(void *arg0, s32 arg1);
extern s32 hero_aim_at_camera_target_mp(struct MpHero *);
extern f32 angle_add_us(f32, f32);
extern s32 hero_moby_is_wrench_mp();
extern void hero_add_forward_mp(void *, void *, void *, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern void initialize_moby_transform_history(void *, char *);
extern void moby_trail_add(void *, int, int, float);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* reads an obfuscated 32-bit state stored as an index byte at q */
static __inline__ u32 get_state_0063BA40(u8 *q) {
    ThrowScrambleBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Throws the held item if it is of class 0x18AB (probably the wrench): sets its flight state,
   direction (from the camera aim or the hero's facing) and orientation, starts its trail and
   animation. If +0x251C is set it closes that instead. */
void hero_throw_item_mp_us(struct MpHero *o) {
    s32 flag;
    struct Moby *m;
    struct HeroThrowItemVars *p;
    u8 *q;

    if (o->thrown != 0) {
        return;
    }
    o->unk_24A0 = 0;
    if (o->unk_251C != 0) {
        hero_drop_flag_mp_us(o, 0);
        return;
    }
    flag = o->look_cam_mode == 2;
    if ((get_state_0063BA40(&o->state) ^ 1) == 0 || (get_state_0063BA40(&o->state) ^ 0x1D) == 0 ||
        o->unk_24FE != 0) {
        flag = o->state_timer >= 21;
    }
    if (flag && hero_aim_at_camera_target_mp(o) == 0) {
        o->aim_yaw = o->look_angles.z;
        o->aim_pitch = angle_add_us(-o->look_angles.y, DEG_TO_RAD(7.0f));
    }
    m = o->item_moby;
    if (hero_moby_is_wrench_mp(o, m) != 0) {
        vu0_v4 v;
        ThrowRotationMatrix a;
        ThrowRotationMatrix b;

        o->thrown = 1;
        m->state = 10;
        m->state_time = 0;
        p = m->pvar;
        if (o->wall_probe_distance < 1.2f && DEG_TO_RAD(38.0f) < o->wall_normal_pitch && o->wall_is_crate == 0) {
            p->unk_76 = 1;
        }
        q = &p->unk_00[64];
        qzero(q);
        if (!flag) {
            hero_add_forward_mp(o, q, q, 1.0f);
        } else {
            dir_from_angles_us(q, 1.0f, o->aim_yaw, o->aim_pitch);
        }
        qzero(&v);
        mat3_from_euler_vu0_us(&a, &v);
        if (flag) {
            v.x = o->look_angles.x;
            v.y = o->look_angles.y;
            v.z = o->look_angles.z;
            mat3_from_euler_vu0_us(&b, &v);
            matrix_multiply_us(&a, &b, &a);
        } else {
            matrix_multiply_us(&a, o->body_moby->matrix, &a);
        }
        matrix_to_angles_us(&a, &m->rotation);
        m->mode_flags &= ~0x100;
        p->unk_60 = 0.383333355f;
        p->unk_64 = 0;
        if (o->unk_1B4 < 0.333333343f) {
            initialize_moby_transform_history(m, o->item_trail);
            moby_trail_add(o->item_trail, 0x30, 3, 0.0f);
            moby_trail_add(o->item_trail, 0x17, 5, 0.0f);
        }
        moby_anim_blend_us(m, 6, 0, 5);
    }
}
/* localdecomp:end func_L39_006391F8 */
