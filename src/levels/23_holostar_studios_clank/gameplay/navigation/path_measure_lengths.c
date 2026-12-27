#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_system.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ u8 unk_30[0x3C];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 pad7C[4];
    /* 0x80 */ vu0_v4 pos80;
} BobbingPlatformVars;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ BobbingPlatformClass *pclass;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 pad36[0x68 - 0x36];
    /* 0x68 */ BobbingPlatformVars *vars;
    /* 0x6C */ u8 pad6C[0x98 - 0x6C];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 pad9C[0xF0 - 0x9C];
    /* 0xF0 */ u8 rot[0x10];
} BobbingPlatformMoby;
typedef struct {
    /* 0x00 */ s32 path;
    /* 0x04 */ s32 rev;
    /* 0x08 */ f32 target;
    /* 0x0C */ f32 target2;
    /* 0x10 */ f32 pos_x;
    /* 0x14 */ f32 vel_x;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad1C[4];
    /* 0x20 */ vu0_v4 vel;
    /* 0x30 */ f32 angle;
    /* 0x34 */ f32 angle2;
    /* 0x38 */ f32 angle3;
} PathSliderVars;
typedef struct {
    s32 path_index;
    s32 unk_04;
    f32 target;
    f32 target2;
    f32 pos_x;
    f32 vel_x;
    s32 unk_18;
    u8 pad1C[4];
    vu0_v4 unk_20;
    f32 angle;
    f32 angle2;
    f32 angle3;
} Vars;

/* localdecomp:start func_L23_003B7530 */
#include "vu0.h"
extern s32 game_mode_current;
__asm__(".extern D_L23_001D6694, 16");
extern s32 frame_counter;
extern void moby_sounds_stop(void *, s32);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Updates a bobbing platform: it rides a sine wave around its starting height and carries
   whatever stands on it. On the first frame converts the period and phase at pvars+0x74 and
   +0x78 into frames (values under 10 are seconds). */
void bobbing_platform_update_holostar(BobbingPlatformMoby *moby)
{
    BobbingPlatformVars *pvars = moby->vars;
    vu0_v4 old_pos;
    vu0_v4 new_pos;
    vu0_v4 movement;

    if (game_mode_current == 2) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    } else {
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= moby->pclass->unk_44 & 0x1000;
        moby->collision = moby->pclass->collision;
    }
    if (moby->state == 0) {
        if (pvars->unk_74 < 10) {
            pvars->unk_74 = pvars->unk_74 * 50.0f;
        } else {
            pvars->unk_74 = (pvars->unk_74 * 5 + 2) / 6;
        }
        if (pvars->unk_78 < 10) {
            pvars->unk_78 = pvars->unk_78 * 50.0f;
        } else {
            pvars->unk_78 = (pvars->unk_78 * 5 + 2) / 6;
        }
        pvars->pos80 = moby->pos;
        pvars->unk_6C |= 1;
        moby->state = 1;
    }
    old_pos = moby->pos;
    new_pos = pvars->pos80;
    new_pos.z += fast_sin(angle_wrap_front((f32)((frame_counter + pvars->unk_78) % pvars->unk_74) / (f32)pvars->unk_74 * 6.2831855f)) * pvars->unk_70;
    moby->pos = new_pos;
    vec_sub_ab(&movement, &new_pos, &old_pos);
    moby_record_motion(pvars->unk_30, &movement, moby->rot, moby->rot);
}
/* localdecomp:end func_L23_003B7530 */

/* localdecomp:start func_L23_003B7730 */
#include "vu0.h"
__asm__(".extern D_L23_001D6694, 16");
__asm__(".extern D_L23_001DEC40, 16");

/* Updates a bobbing platform: it rides a sine wave around its starting height and carries
   whatever stands on it. On the first frame converts the period and phase at pvars+0x74 and
   +0x78 into frames (values under 10 are seconds). */
void bobbing_platform_twin_update_holostar(struct Moby *moby)
{
    struct BobbingPlatformTwinUpdateHolostarVars *pvars = moby->pvar;
    vu0_v4 old_pos;
    vu0_v4 new_pos;
    vu0_v4 movement;

    if (game_mode_current == 2) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    } else {
        struct MobyClass *moby_class = moby->pclass;
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= moby_class->mode_flags & 0x1000;
        moby->collision = moby_class->collision;
    }
    if (moby->state == 0) {
        if (pvars->unk_74 < 10)
            pvars->unk_74 = pvars->unk_74 * 50.0f;
        else
            pvars->unk_74 = (pvars->unk_74 * 5 + 2) / 6;
        if (pvars->unk_78 < 10)
            pvars->unk_78 = pvars->unk_78 * 50.0f;
        else
            pvars->unk_78 = (pvars->unk_78 * 5 + 2) / 6;
        *(vu0_v4 *)&pvars->new_pos = *(vu0_v4 *)&moby->position;
        pvars->unk_6C |= 1;
        moby->state = 1;
    }
    old_pos = *(vu0_v4 *)&moby->position;
    new_pos = *(vu0_v4 *)&pvars->new_pos;
    new_pos.z += fast_sin(angle_wrap_front((f32)((frame_counter + pvars->unk_78) % pvars->unk_74) / (f32)pvars->unk_74 * 6.2831855f)) * pvars->unk_70;
    *(vu0_v4 *)&moby->position = new_pos;
    vec_sub_ab(&movement, &new_pos, &old_pos);
    moby_record_motion(&pvars->unk_00[48], &movement, &moby->rotation, &moby->rotation);
}
/* localdecomp:end func_L23_003B7730 */

/* localdecomp:start func_L23_003B7930 */
#include "vu0.h"
extern f32 path_slider_max_speed_holostar;
__asm__(".extern D_L23_001DE500, 4");
extern f32 path_slider_acceleration_holostar;
__asm__(".extern D_L23_001DE504, 4");
extern f32 path_slider_scale_holostar;
__asm__(".extern D_L23_001DE508, 4");
extern f32 path_slider_half_length_holostar;
__asm__(".extern D_L23_001DE50C, 4");
extern f32 path_total_length_holostar;
extern u8 *coll_hit_moby[];
void path_measure_lengths(s32);
void path_point_at_distance(void *out, s32 idx, f32 dist);
extern void moby_set_state(void *, s32, s32);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 fast_cos(f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 coll_sphere_push(void *a0, s32 a1, u8 *a2, f32 f12);
extern void moby_play_sound(s32, s32, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);

/* Updates an object that slides back and forth along a path, turning to follow it. It falls if
   neither end has a class 0x1C26 or 0x1C27 moby under it, then tumbles until it hits something;
   a hit while sliding destroys it outright. */
void path_slider_update_holostar(struct Moby *moby)
{
    PathSliderVars *pvars = moby->pvar;
    vu0_v4 rear;
    vu0_v4 front;
    vu0_v4 d1;
    vu0_v4 c1;
    vu0_v4 d2;
    vu0_v4 c2;
    f32 z;

    if (moby->state == 0) {
        path_measure_lengths(pvars->path);
        moby->scale *= path_slider_scale_holostar;
        pvars->unk_18 = 0;
        pvars->pos_x = pvars->target;
        pvars->target = pvars->target + (path_slider_half_length_holostar + 0.001f);
        pvars->target2 = pvars->target2 + (path_total_length_holostar - 0.001f - path_slider_half_length_holostar);
        moby->update_dist = 0xFE;
        moby_set_state(moby, 1, -1);
    } else if (moby->state == 1) {
        if (pvars->unk_18 == 0)
            approach_eased(&pvars->pos_x, &pvars->vel_x, pvars->target2, path_slider_acceleration_holostar, path_slider_acceleration_holostar, path_slider_max_speed_holostar);
        else
            approach_eased(&pvars->pos_x, &pvars->vel_x, pvars->target, path_slider_acceleration_holostar, path_slider_acceleration_holostar, path_slider_max_speed_holostar);
        path_point_at_distance(&rear, pvars->path, pvars->pos_x - path_slider_half_length_holostar);
        path_point_at_distance(&front, pvars->path, pvars->pos_x + path_slider_half_length_holostar);
        moby->rotation.z = angle_add(fast_atan2(front.x - rear.x, front.y - rear.y), pvars->rev != 0 ? 3.1415927f : 0.0f);
        vec_add_ab(&moby->position, &rear, &front);
        vec_scale(&moby->position, &moby->position, 0.5f);
        if (pvars->unk_18 == 0 && fabs_asm(pvars->pos_x - pvars->target2) < 0.01f)
            pvars->unk_18 = 1;
        else if (pvars->unk_18 == 1 && fabs_asm(pvars->pos_x - pvars->target) < 0.01f)
            pvars->unk_18 = 0;
        c1 = front;
        d1 = front;
        d1.z = 0.01f;
        c1.z += 1.0f;
        if (coll_line(&c1, &d1, 0, moby, 0) == 0 || coll_hit_moby[0] == 0 ||
            (u16)(((struct Moby *)coll_hit_moby[0])->oclass - 0x1C26) >= 2) {
            c2 = rear;
            d2 = rear;
            d2.z = 0.01f;
            c2.z += 1.0f;
            if (coll_line(&c2, &d2, 0, moby, 0) == 0 || coll_hit_moby[0] == 0 ||
                (u16)(((struct Moby *)coll_hit_moby[0])->oclass - 0x1C26) >= 2)
                moby_set_state(moby, 2, -1);
        }
        if (damage_queue_get(moby, -1, 0) != 0)
            moby_set_state(moby, 3, -1);
    } else if (moby->state == 2) {
        if (moby_state_entered((u8 *)moby) != 0) {
            pvars->vel.x = fast_cos(moby->rotation.z) * pvars->vel_x;
            pvars->vel.y = fast_sin(moby->rotation.z) * pvars->vel_x;
            pvars->vel.z = 0.0f;
            z = pvars->vel.z;
            pvars->angle = rand_range_signed(z, 0.010471976f);
            pvars->angle2 = rand_range(0.010471976f, 0.020943953f);
            pvars->angle3 = rand_range_signed(z, 0.010471976f);
            if (pvars->unk_18 == 1)
                pvars->angle2 = -pvars->angle2;
        }
        pvars->vel.z += -0.004f;
        vec_add_ba(&moby->position, &moby->position, &pvars->vel);
        moby->rotation.x = angle_add(moby->rotation.x, pvars->angle);
        moby->rotation.y = angle_add(moby->rotation.y, pvars->angle2);
        moby->rotation.z = angle_add(moby->rotation.z, pvars->angle3);
        if (coll_sphere_push(&moby->position, 0, (u8 *)moby, path_slider_half_length_holostar) != 0)
            moby_set_state(moby, 3, -1);
    } else if (moby->state == 3) {
        moby_play_sound(0, 0, moby);
        explosion_spawn((u8 *)&moby->position, 1, 4, 10, 2, 10, 0x14, 4, path_slider_scale_holostar * 1.5f, 0.0f, 0.0f, 0.0f,
                          0, 1, 1, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF, 0x70303280, 0x7F004020, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L23_003B7930 */

extern struct PathTable *path_table[];
extern f32 path_segment_lengths[];
extern s32 path_last_measured_index_holostar;
__asm__(".extern D_L23_001DE510, 4");
extern f32 vec_length(void *);

/* localdecomp:start func_L23_003B7E80 */
/* Measures a path: stores each segment's length and the total. Does nothing if that path was the
   last one measured. */
void path_measure_lengths(s32 path_index)
{
    struct PathTable *path;
    vu0_v4 prev;
    vu0_v4 next;
    vu0_v4 segment;
    s32 i;
    s32 *point_count;
    f32 length;

    if (path_index == path_last_measured_index_holostar)
        return;
    path_last_measured_index_holostar = path_index;
    path_total_length_holostar = 0.0f;
    path = path_table[path_index];
    i = 1;
    prev = path->pts[0];
    point_count = &path->count;
    if (i < *point_count) {
        do {
            next = path->pts[i];
            vec_sub_ab(&segment, &next, &prev);
            length = vec_length(&segment);
            path_total_length_holostar += length;
            path_segment_lengths[i - 1] = length;
            prev = next;
            i++;
        } while (i < path->count);
    }
}
/* localdecomp:end func_L23_003B7E80 */

/* localdecomp:start func_L23_003B7F60 */
extern void math_lerp_vec4(void *, void *, void *, f32);

/* Writes to out the point distance units along the path, using the measured segment lengths.
   Leaves out unchanged if distance is past the end. */
void path_point_at_distance(void *out, s32 path_index, f32 distance)
{
    struct PathTable *path = path_table[path_index];
    vu0_v4 prev = path->pts[0];
    vu0_v4 next;
    s32 i;

    for (i = 1; i < path->count; i++) {
        next = path->pts[i];
        if (distance < path_segment_lengths[i - 1]) {
            math_lerp_vec4(out, &prev, &next, distance / path_segment_lengths[i - 1]);
            return;
        }
        prev = next;
        distance -= path_segment_lengths[i - 1];
    }
}
/* localdecomp:end func_L23_003B7F60 */

/* localdecomp:start func_L23_003B8008 */
#include "vu0.h"
extern f32 path_slider_flipped_scale_holostar;
__asm__(".extern D_L23_001DE51C, 4");
extern f32 path_slider_flipped_half_length_holostar;
__asm__(".extern D_L23_001DE520, 4");
extern f32 path_slider_flipped_acceleration_holostar;
__asm__(".extern D_L23_001DE518, 4");
extern f32 path_slider_flipped_max_speed_holostar;
__asm__(".extern D_L23_001DE514, 4");
extern void path_measure_lengths(s32);
extern void path_point_at_distance(void *out, s32 idx, f32 dist);

/* Updates an object that slides back and forth along a path, turning to follow it. It falls if
   neither end has a class 0x1C26 or 0x1C27 moby under it, then tumbles until it hits something;
   a hit while sliding destroys it outright. */
void path_slider_flipped_update_holostar(struct Moby *moby)
{
    Vars *pvars = moby->pvar;
    vu0_v4 rear;
    vu0_v4 front;
    vu0_v4 d;
    vu0_v4 c;
    vu0_v4 f;
    vu0_v4 e;
    f32 z;

    if (moby->state == 0) {
        path_measure_lengths(pvars->path_index);
        moby->scale *= path_slider_flipped_scale_holostar;
        pvars->unk_18 = 0;
        pvars->pos_x = pvars->target;
        pvars->target += path_slider_flipped_half_length_holostar + 0.001f;
        pvars->target2 += path_total_length_holostar - 0.001f - path_slider_flipped_half_length_holostar;
        moby->update_dist = 0xFE;
        moby_set_state(moby, 1, -1);
        return;
    }
    if (moby->state == 1) {
        if (pvars->unk_18 == 0) {
            approach_eased(&pvars->pos_x, &pvars->vel_x, pvars->target2, path_slider_flipped_acceleration_holostar, path_slider_flipped_acceleration_holostar, path_slider_flipped_max_speed_holostar);
        } else {
            approach_eased(&pvars->pos_x, &pvars->vel_x, pvars->target, path_slider_flipped_acceleration_holostar, path_slider_flipped_acceleration_holostar, path_slider_flipped_max_speed_holostar);
        }
        path_point_at_distance(&rear, pvars->path_index, pvars->pos_x - path_slider_flipped_half_length_holostar);
        path_point_at_distance(&front, pvars->path_index, pvars->pos_x + path_slider_flipped_half_length_holostar);
        moby->rotation.z = angle_add(fast_atan2(front.x - rear.x, front.y - rear.y), pvars->unk_04 != 0 ? 0.0f : 3.1415927f);
        vec_add_ab(&moby->position, &rear, &front);
        vec_scale(&moby->position, &moby->position, 0.5f);
        if (pvars->unk_18 == 0 && fabs_asm(pvars->pos_x - pvars->target2) < 0.01f) {
            pvars->unk_18 = 1;
        } else if (pvars->unk_18 == 1 && fabs_asm(pvars->pos_x - pvars->target) < 0.01f) {
            pvars->unk_18 = 0;
        }
        c = front;
        d = front;
        c.z += 1.0f;
        d.z = 0.01f;
        if (!(coll_line(&c, &d, 0, moby, 0) != 0 && coll_hit_moby[0] != 0 &&
              (((struct Moby *)coll_hit_moby[0])->oclass == 0x1C26 || ((struct Moby *)coll_hit_moby[0])->oclass == 0x1C27))) {
            e = rear;
            f = rear;
            e.z += 1.0f;
            f.z = 0.01f;
            if (!(coll_line(&e, &f, 0, moby, 0) != 0 && coll_hit_moby[0] != 0 &&
                  (((struct Moby *)coll_hit_moby[0])->oclass == 0x1C26 || ((struct Moby *)coll_hit_moby[0])->oclass == 0x1C27))) {
                moby_set_state(moby, 2, -1);
            }
        }
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 3, -1);
        }
    } else if (moby->state == 2) {
        if (moby_state_entered((u8 *)moby) != 0) {
            pvars->unk_20.x = fast_cos(moby->rotation.z) * pvars->vel_x;
            pvars->unk_20.y = fast_sin(moby->rotation.z) * pvars->vel_x;
            pvars->unk_20.z = 0.0f;
            z = pvars->unk_20.z;
            pvars->angle = rand_range_signed(z, 0.010471976f);
            pvars->angle2 = rand_range(0.010471976f, 0.020943953f);
            pvars->angle3 = rand_range_signed(z, 0.010471976f);
            if (pvars->unk_18 == 1) {
                pvars->angle2 = -pvars->angle2;
            }
        }
        pvars->unk_20.z += -0.004f;
        vec_add_ba(&moby->position, &moby->position, &pvars->unk_20);
        moby->rotation.x = angle_add(moby->rotation.x, pvars->angle);
        moby->rotation.y = angle_add(moby->rotation.y, pvars->angle2);
        moby->rotation.z = angle_add(moby->rotation.z, pvars->angle3);
        if (coll_sphere_push(&moby->position, 0, (u8 *)moby, path_slider_flipped_half_length_holostar) != 0) {
            moby_set_state(moby, 3, -1);
        }
    } else if (moby->state == 3) {
        moby_play_sound(0, 0, moby);
        explosion_spawn((u8 *)&moby->position, 1, 4, 10, 2, 10, 20, 4, path_slider_flipped_scale_holostar + path_slider_flipped_scale_holostar, 0.0f, 0.0f, 0.0f,
                          0, 1, 1, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF, 0x70303280,
                          0x7F004020, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L23_003B8008 */
