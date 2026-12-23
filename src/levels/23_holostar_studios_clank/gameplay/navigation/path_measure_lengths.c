#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { s32 count; s32 pad[3]; V4 points[1]; } Path;
typedef struct {
    u8 pad0[0x30]; u8 a30[0x3C]; s32 w6C; f32 f70; s32 w74; s32 w78; u8 pad7C[4]; V4 pos80;
} BobbingPlatformVars;
typedef struct { u8 pad0[0x10]; s32 w10; u8 pad14[0x44 - 0x14]; u16 h44; } BobbingPlatformClass;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 b20; u8 pad21[3]; BobbingPlatformClass *p24; u8 pad28[0xC]; u16 h34;
    u8 pad36[0x68 - 0x36]; BobbingPlatformVars *vars; u8 pad6C[0x98 - 0x6C]; s32 w98; u8 pad9C[0xF0 - 0x9C]; u8 aF0[0x10];
} BobbingPlatformMoby;
typedef struct {
    u8 pad0[0x30];
    u8 x30[0x3C];
    s32 x6C;
    f32 x70;
    s32 x74;
    s32 x78;
    u8 pad7C[4];
    V4 x80;
} Vars_3B7730;
typedef struct {
    s32 path; s32 rev; f32 x8; f32 xC; f32 x10; f32 x14; s32 x18; u8 pad1C[4];
    V4 vel; f32 x30; f32 x34; f32 x38;
} PathSliderVars;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 b20; u8 pad21[0xB]; f32 scale; u8 b30; u8 pad31[0x37]; PathSliderVars *vars; u8 pad6C[0x84]; f32 rot[3];
} PathSliderMoby;
typedef struct {
    s32 id;
    s32 x4;
    f32 x8;
    f32 xC;
    f32 x10;
    f32 x14;
    s32 x18;
    u8 pad1C[4];
    V4 x20;
    f32 x30;
    f32 x34;
    f32 x38;
} Vars_3B8008;
typedef struct {
    u8 pad0[0x10];
    V4 pos;
    u8 x20;
    u8 pad21[0xB];
    f32 scale;
    u8 x30;
    u8 pad31[0x37];
    Vars_3B8008 *vars;
    u8 pad6C[0xF0 - 0x6C];
    f32 xF0;
    f32 xF4;
    f32 xF8;
} Moby_3B8008;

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
    V4 old_pos;
    V4 new_pos;
    V4 movement;

    if (game_mode_current == 2) {
        moby->w98 = 0;
        moby->h34 = (moby->h34 | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    } else {
        moby->h34 &= ~0x41;
        moby->h34 |= moby->p24->h44 & 0x1000;
        moby->w98 = moby->p24->w10;
    }
    if (moby->b20 == 0) {
        if (pvars->w74 < 10) {
            pvars->w74 = pvars->w74 * 50.0f;
        } else {
            pvars->w74 = (pvars->w74 * 5 + 2) / 6;
        }
        if (pvars->w78 < 10) {
            pvars->w78 = pvars->w78 * 50.0f;
        } else {
            pvars->w78 = (pvars->w78 * 5 + 2) / 6;
        }
        pvars->pos80 = moby->pos;
        pvars->w6C |= 1;
        moby->b20 = 1;
    }
    old_pos = moby->pos;
    new_pos = pvars->pos80;
    new_pos.z += fast_sin(angle_wrap_front((f32)((frame_counter + pvars->w78) % pvars->w74) / (f32)pvars->w74 * 6.2831855f)) * pvars->f70;
    moby->pos = new_pos;
    vec_sub_ab(&movement, &new_pos, &old_pos);
    moby_record_motion(pvars->a30, &movement, moby->aF0, moby->aF0);
}
/* localdecomp:end func_L23_003B7530 */

/* localdecomp:start func_L23_003B7730 */
#include "vu0.h"
extern s32 game_mode_current;
__asm__(".extern D_L23_001D6694, 16");
extern s32 frame_counter;
__asm__(".extern D_L23_001DEC40, 16");
extern void moby_sounds_stop(void *, s32);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Updates a bobbing platform: it rides a sine wave around its starting height and carries
   whatever stands on it. On the first frame converts the period and phase at pvars+0x74 and
   +0x78 into frames (values under 10 are seconds). */
void bobbing_platform_twin_update_holostar(u8 *moby)
{
    Vars_3B7730 *pvars = *(Vars_3B7730 **)(moby + 0x68);
    V4 old_pos;
    V4 new_pos;
    V4 movement;

    if (game_mode_current == 2) {
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    } else {
        u8 *moby_class = *(u8 **)(moby + 36);
        *(u16 *)(moby + 52) &= ~0x41;
        *(u16 *)(moby + 52) |= *(u16 *)(moby_class + 68) & 0x1000;
        *(s32 *)(moby + 152) = *(s32 *)(moby_class + 16);
    }
    if (moby[0x20] == 0) {
        if (pvars->x74 < 10)
            pvars->x74 = pvars->x74 * 50.0f;
        else
            pvars->x74 = (pvars->x74 * 5 + 2) / 6;
        if (pvars->x78 < 10)
            pvars->x78 = pvars->x78 * 50.0f;
        else
            pvars->x78 = (pvars->x78 * 5 + 2) / 6;
        pvars->x80 = *(V4 *)(moby + 0x10);
        pvars->x6C |= 1;
        moby[0x20] = 1;
    }
    old_pos = *(V4 *)(moby + 0x10);
    new_pos = pvars->x80;
    new_pos.z += fast_sin(angle_wrap_front((f32)((frame_counter + pvars->x78) % pvars->x74) / (f32)pvars->x74 * 6.2831855f)) * pvars->x70;
    *(V4 *)(moby + 0x10) = new_pos;
    vec_sub_ab(&movement, &new_pos, &old_pos);
    moby_record_motion(pvars->x30, &movement, moby + 0xF0, moby + 0xF0);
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
extern f32 fast_sin(f32);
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
void path_slider_update_holostar(PathSliderMoby *moby)
{
    PathSliderVars *pvars = moby->vars;
    V4 rear;
    V4 front;
    V4 d1;
    V4 c1;
    V4 d2;
    V4 c2;
    f32 z;

    if (moby->b20 == 0) {
        path_measure_lengths(pvars->path);
        moby->scale *= path_slider_scale_holostar;
        pvars->x18 = 0;
        pvars->x10 = pvars->x8;
        pvars->x8 = pvars->x8 + (path_slider_half_length_holostar + 0.001f);
        pvars->xC = pvars->xC + (path_total_length_holostar - 0.001f - path_slider_half_length_holostar);
        moby->b30 = 0xFE;
        moby_set_state(moby, 1, -1);
    } else if (moby->b20 == 1) {
        if (pvars->x18 == 0)
            approach_eased(&pvars->x10, &pvars->x14, pvars->xC, path_slider_acceleration_holostar, path_slider_acceleration_holostar, path_slider_max_speed_holostar);
        else
            approach_eased(&pvars->x10, &pvars->x14, pvars->x8, path_slider_acceleration_holostar, path_slider_acceleration_holostar, path_slider_max_speed_holostar);
        path_point_at_distance(&rear, pvars->path, pvars->x10 - path_slider_half_length_holostar);
        path_point_at_distance(&front, pvars->path, pvars->x10 + path_slider_half_length_holostar);
        moby->rot[2] = angle_add(fast_atan2(front.x - rear.x, front.y - rear.y), pvars->rev != 0 ? 3.1415927f : 0.0f);
        vec_add_ab(&moby->pos, &rear, &front);
        vec_scale(&moby->pos, &moby->pos, 0.5f);
        if (pvars->x18 == 0 && fabs_asm(pvars->x10 - pvars->xC) < 0.01f)
            pvars->x18 = 1;
        else if (pvars->x18 == 1 && fabs_asm(pvars->x10 - pvars->x8) < 0.01f)
            pvars->x18 = 0;
        c1 = front;
        d1 = front;
        d1.z = 0.01f;
        c1.z += 1.0f;
        if (coll_line(&c1, &d1, 0, moby, 0) == 0 || coll_hit_moby[0] == 0 ||
            (u16)(*(u16 *)(coll_hit_moby[0] + 0xAA) - 0x1C26) >= 2) {
            c2 = rear;
            d2 = rear;
            d2.z = 0.01f;
            c2.z += 1.0f;
            if (coll_line(&c2, &d2, 0, moby, 0) == 0 || coll_hit_moby[0] == 0 ||
                (u16)(*(u16 *)(coll_hit_moby[0] + 0xAA) - 0x1C26) >= 2)
                moby_set_state(moby, 2, -1);
        }
        if (damage_queue_get(moby, -1, 0) != 0)
            moby_set_state(moby, 3, -1);
    } else if (moby->b20 == 2) {
        if (moby_state_entered((u8 *)moby) != 0) {
            pvars->vel.x = fast_cos(moby->rot[2]) * pvars->x14;
            pvars->vel.y = fast_sin(moby->rot[2]) * pvars->x14;
            pvars->vel.z = 0.0f;
            z = pvars->vel.z;
            pvars->x30 = rand_range_signed(z, 0.010471976f);
            pvars->x34 = rand_range(0.010471976f, 0.020943953f);
            pvars->x38 = rand_range_signed(z, 0.010471976f);
            if (pvars->x18 == 1)
                pvars->x34 = -pvars->x34;
        }
        pvars->vel.z += -0.004f;
        vec_add_ba(&moby->pos, &moby->pos, &pvars->vel);
        moby->rot[0] = angle_add(moby->rot[0], pvars->x30);
        moby->rot[1] = angle_add(moby->rot[1], pvars->x34);
        moby->rot[2] = angle_add(moby->rot[2], pvars->x38);
        if (coll_sphere_push(&moby->pos, 0, (u8 *)moby, path_slider_half_length_holostar) != 0)
            moby_set_state(moby, 3, -1);
    } else if (moby->b20 == 3) {
        moby_play_sound(0, 0, moby);
        explosion_spawn((u8 *)&moby->pos, 1, 4, 10, 2, 10, 0x14, 4, path_slider_scale_holostar * 1.5f, 0.0f, 0.0f, 0.0f,
                          0, 1, 1, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF, 0x70303280, 0x7F004020, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L23_003B7930 */

extern Path *path_table[];
extern f32 path_segment_lengths[];
extern s32 path_last_measured_index_holostar;
__asm__(".extern D_L23_001DE510, 4");
extern f32 vec_length(void *);

/* localdecomp:start func_L23_003B7E80 */
/* Measures a path: stores each segment's length and the total. Does nothing if that path was the
   last one measured. */
void path_measure_lengths(s32 path_index)
{
    Path *path;
    V4 prev;
    V4 next;
    V4 segment;
    s32 i;
    s32 *point_count;
    f32 length;

    if (path_index == path_last_measured_index_holostar)
        return;
    path_last_measured_index_holostar = path_index;
    path_total_length_holostar = 0.0f;
    path = path_table[path_index];
    i = 1;
    prev = path->points[0];
    point_count = &path->count;
    if (i < *point_count) {
        do {
            next = path->points[i];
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
extern Path *path_table[];
extern f32 path_segment_lengths[];
extern void math_lerp_vec4(void *, void *, void *, f32);

/* Writes to out the point distance units along the path, using the measured segment lengths.
   Leaves out unchanged if distance is past the end. */
void path_point_at_distance(void *out, s32 path_index, f32 distance)
{
    Path *path = path_table[path_index];
    V4 prev = path->points[0];
    V4 next;
    s32 i;

    for (i = 1; i < path->count; i++) {
        next = path->points[i];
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
extern f32 path_total_length_holostar;
extern u8 *coll_hit_moby[];
extern void path_measure_lengths(s32);
extern void path_point_at_distance(void *out, s32 idx, f32 dist);
extern void moby_set_state(void *, s32, s32);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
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
void path_slider_flipped_update_holostar(Moby_3B8008 *moby)
{
    Vars_3B8008 *pvars = moby->vars;
    V4 rear;
    V4 front;
    V4 d;
    V4 c;
    V4 f;
    V4 e;
    f32 z;

    if (moby->x20 == 0) {
        path_measure_lengths(pvars->id);
        moby->scale *= path_slider_flipped_scale_holostar;
        pvars->x18 = 0;
        pvars->x10 = pvars->x8;
        pvars->x8 += path_slider_flipped_half_length_holostar + 0.001f;
        pvars->xC += path_total_length_holostar - 0.001f - path_slider_flipped_half_length_holostar;
        moby->x30 = 0xFE;
        moby_set_state(moby, 1, -1);
        return;
    }
    if (moby->x20 == 1) {
        if (pvars->x18 == 0) {
            approach_eased(&pvars->x10, &pvars->x14, pvars->xC, path_slider_flipped_acceleration_holostar, path_slider_flipped_acceleration_holostar, path_slider_flipped_max_speed_holostar);
        } else {
            approach_eased(&pvars->x10, &pvars->x14, pvars->x8, path_slider_flipped_acceleration_holostar, path_slider_flipped_acceleration_holostar, path_slider_flipped_max_speed_holostar);
        }
        path_point_at_distance(&rear, pvars->id, pvars->x10 - path_slider_flipped_half_length_holostar);
        path_point_at_distance(&front, pvars->id, pvars->x10 + path_slider_flipped_half_length_holostar);
        moby->xF8 = angle_add(fast_atan2(front.x - rear.x, front.y - rear.y), pvars->x4 != 0 ? 0.0f : 3.1415927f);
        vec_add_ab(&moby->pos, &rear, &front);
        vec_scale(&moby->pos, &moby->pos, 0.5f);
        if (pvars->x18 == 0 && fabs_asm(pvars->x10 - pvars->xC) < 0.01f) {
            pvars->x18 = 1;
        } else if (pvars->x18 == 1 && fabs_asm(pvars->x10 - pvars->x8) < 0.01f) {
            pvars->x18 = 0;
        }
        c = front;
        d = front;
        c.z += 1.0f;
        d.z = 0.01f;
        if (!(coll_line(&c, &d, 0, moby, 0) != 0 && coll_hit_moby[0] != 0 &&
              (*(u16 *)(coll_hit_moby[0] + 0xAA) == 0x1C26 || *(u16 *)(coll_hit_moby[0] + 0xAA) == 0x1C27))) {
            e = rear;
            f = rear;
            e.z += 1.0f;
            f.z = 0.01f;
            if (!(coll_line(&e, &f, 0, moby, 0) != 0 && coll_hit_moby[0] != 0 &&
                  (*(u16 *)(coll_hit_moby[0] + 0xAA) == 0x1C26 || *(u16 *)(coll_hit_moby[0] + 0xAA) == 0x1C27))) {
                moby_set_state(moby, 2, -1);
            }
        }
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 3, -1);
        }
    } else if (moby->x20 == 2) {
        if (moby_state_entered((u8 *)moby) != 0) {
            pvars->x20.x = fast_cos(moby->xF8) * pvars->x14;
            pvars->x20.y = fast_sin(moby->xF8) * pvars->x14;
            pvars->x20.z = 0.0f;
            z = pvars->x20.z;
            pvars->x30 = rand_range_signed(z, 0.010471976f);
            pvars->x34 = rand_range(0.010471976f, 0.020943953f);
            pvars->x38 = rand_range_signed(z, 0.010471976f);
            if (pvars->x18 == 1) {
                pvars->x34 = -pvars->x34;
            }
        }
        pvars->x20.z += -0.004f;
        vec_add_ba(&moby->pos, &moby->pos, &pvars->x20);
        moby->xF0 = angle_add(moby->xF0, pvars->x30);
        moby->xF4 = angle_add(moby->xF4, pvars->x34);
        moby->xF8 = angle_add(moby->xF8, pvars->x38);
        if (coll_sphere_push(&moby->pos, 0, (u8 *)moby, path_slider_flipped_half_length_holostar) != 0) {
            moby_set_state(moby, 3, -1);
        }
    } else if (moby->x20 == 3) {
        moby_play_sound(0, 0, moby);
        explosion_spawn((u8 *)&moby->pos, 1, 4, 10, 2, 10, 20, 4, path_slider_flipped_scale_holostar + path_slider_flipped_scale_holostar, 0.0f, 0.0f, 0.0f,
                          0, 1, 1, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF, 0x70303280,
                          0x7F004020, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L23_003B8008 */
