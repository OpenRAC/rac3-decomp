#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_43.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L43_0041EED8 */
#include "vu0.h"
extern struct Moby *D_001DCCCC_sda_0041EED8;
extern u8 mp_sound_state_us_l43[];
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_lerp_cosine_eased(void *, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);

typedef struct {
    u8 pad00[0x80];
    s32 unk_80;
    u8 pad84[4];
    f32 unk_88;
    s32 unk_8C;
    vu0_q unk_90;
    vu0_q unk_A0;
    f32 unk_B0;
    f32 unk_B4;
    f32 unk_B8;
    f32 unk_BC;
    s32 unk_C0;
} CrankPlatformVars;


/*
 * Update of a moving platform driven by a crank: state 0 sets its two end points (its start, and a
 * point pVar +0xBC away along its heading, turned 90 or 270 degrees) and the starting fraction
 * from the crank moby's progress (the crank's pVar +0x4); state 1 moves it with limited
 * acceleration, speed and a stopping distance test (quadratic_solve) towards the target fraction
 * of the crank, plays its moving sound while it travels and stops it at rest.
 * @param moby the platform.
 */
void crank_platform_update_us(struct Moby *a0) {
    struct CrankPlatformVars *obj = a0->pvar;
    vu0_v4 v;
    f32 r0;
    f32 r1;
    f32 ang;
    f32 target;
    f32 step;
    f32 a;
    f32 b;
    f32 ratio;
    s32 i;
    s32 idx;
    u8 *pos;
    u8 *dst;
    u8 *prev;

    switch (a0->state) {
    case 0:
        obj->velocity = 0.0f;
        obj->sound = -1;
        dst = (u8 *)&obj->start_point;
        pos = &a0->position;
        *(vu0_q *)dst = *(vu0_q *)pos;
        ang = angle_add_us(a0->rotation.z, obj->turn_left != 0 ? DEG_TO_RAD(270.0f) : DEG_TO_RAD(90.0f));
        v.x = fast_cos_us(ang) * obj->length;
        v.y = fast_sin_us(ang) * obj->length;
        v.z = 0.0f;
        prev = (u8 *)&obj->from;
        vec_add_ab(&a0->position, &a0->position, &v);
        *(vu0_q *)prev = *(vu0_q *)&a0->position;
        obj->max_speed = obj->max_speed * NTSC_FRAME_TIME;
        obj->acceleration = obj->acceleration * NTSC_FRAME_TIME;
        a0->update_dist = 0xFF;
        obj->travel = 0.0f;
        if (obj->crank_index >= 0) {
            obj->travel = ((CrankMobyRefUnk68 *)*(u8 **)&D_001DCCCC_sda_0041EED8[obj->crank_index].pvar)->unk_04 * obj->length;
        }
        vec_lerp_cosine_eased(pos, prev, dst, obj->travel / obj->length);
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (obj->crank_index == -1) {
            break;
        }
        target = ((CrankMobyRefUnk68 *)*(u8 **)&D_001DCCCC_sda_0041EED8[obj->crank_index].pvar)->unk_04 * obj->length;
        if (obj->travel != target) {
        {
        s32 snd = obj->sound;
        if (snd == -1 || ((struct SoundSlot *)(mp_sound_state_us_l43 + (snd << 7)))->owner != a0 || ((struct SoundSlot *)(mp_sound_state_us_l43 + (snd << 7)))->state == 0) {
            obj->sound = moby_play_sound_mp(0, 4, a0);
        }
        }
        step = obj->acceleration;
        if (target < obj->travel) {
            step = -step;
        }
        if (obj->velocity != 0.0f) {
            a = fabs_asm(target - obj->travel);
            b = fabs_asm(obj->velocity);
            ratio = a / b;
            r0 = 0.0f;
            r1 = 0.0f;
            if (quadratic_solve(&r0, &r1, obj->acceleration * -0.5f, b, -a) > 0) {
                if (r0 > 0.0f && ratio < r0) {
                    step = -step;
                }
            }
        }
        obj->velocity = obj->velocity + step;
        if (obj->velocity > obj->max_speed) {
            obj->velocity = obj->max_speed;
        }
        if (obj->velocity < -obj->max_speed) {
            obj->velocity = -obj->max_speed;
        }
        obj->travel = obj->travel + obj->velocity;
        if (obj->travel > obj->length) {
            obj->travel = obj->length;
        }
        if (obj->travel < 0.0f) {
            obj->travel = 0.0f;
        }
        if ((obj->velocity < 0.0f && obj->travel < target) ||
            (obj->velocity > 0.0f && obj->travel > target)) {
            obj->travel = target;
        }
        vec_lerp_cosine_eased(&a0->position, &obj->from, &obj->start_point, obj->travel / obj->length);
        } else {
            obj->velocity = 0.0f;
            idx = obj->sound;
            if (idx != -1 && ((struct SoundSlot *)(mp_sound_state_us_l43 + (idx << 7)))->owner == a0 && ((struct SoundSlot *)(mp_sound_state_us_l43 + (idx << 7)))->state != 0) {
                sound_stop_mp(idx);
            }
            obj->sound = -1;
        }
        break;
    }
}
/* localdecomp:end func_L43_0041EED8 */
