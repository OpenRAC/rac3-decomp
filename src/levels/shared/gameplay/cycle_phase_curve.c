#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0034B440 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_wrap_front(f32);

/* Evaluates a repeating curve: the phase (time mod period) / period, reversed when invert is 1,
   is passed through a shape (0 linear, 1 cosine ease, 2 quadratic ease, 3 to 5 other sine and
   quadratic curves) and then an output mapping (0 as is, 3 to -1..1, 1 and 2 through
   `angle_wrap_front` over a full or quarter turn). */
f32 cycle_phase_curve(s32 invert, s32 mode, s32 shape, f32 t, f32 period) {
    f32 phase;
    f32 shaped;
    f32 result;

    phase = (f32)((s32)t % (s32)period) / period;
    if (invert == 1) {
        phase = 1.0f - phase;
    }
    switch (shape) {
    case 0:
        shaped = phase;
        break;
    case 1:
        shaped = 0.5f - fast_cos(phase * 3.1415927f) * 0.5f;
        break;
    case 2:
        if (phase < 0.5f) {
            shaped = (phase + phase) * phase;
        } else {
            shaped = (phase + phase) * (2.0f - phase) - 1.0f;
        }
        break;
    case 3:
        if (phase < 0.5f) {
            shaped = fast_sin(phase * 3.1415927f) * 0.5f;
        } else {
            shaped = 1.0f - fast_sin((1.0f - phase) * 3.1415927f) * 0.5f;
        }
        break;
    case 4:
        if (phase < 0.5f) {
            shaped = (phase + phase) * (1.0f - phase);
        } else {
            shaped = (phase + phase) * (phase - 1.0f) + 1.0f;
        }
        break;
    case 5:
        shaped = (fast_cos(phase * 6.2831855f) + 1.0f) * 0.5f;
        break;
    }
    switch (mode) {
    case 0:
        result = shaped;
        break;
    case 3:
        result = (shaped + shaped) - 1.0f;
        break;
    case 1:
        result = angle_wrap_front(shaped * 6.2831855f);
        break;
    case 2:
        result = angle_wrap_front(shaped * 1.5707964f);
        break;
    }
    return result;
}
/* localdecomp:end func_L03_0034B440 */

/* localdecomp:start func_L03_0034B6C0 */
/* from the NTSC-U draft of func_L03_0034AB00 (nonmatching/levels/`container_update`.c), PAL names */
typedef int Q_0034B6C0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0034B6C0;
extern s32 level_chunk_is_current_at(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_class_bangles(void *, u16 *, s32 *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 enemy_take_hit_from_pvars(void *, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
void container_release_contents(void *arg0);
extern void moby_remove(void *);
long vec3_nearly_equal(f32 *a, f32 *b);
extern f32 rand_range(f32, f32);
extern u8 moby_class_slot_table[];
typedef struct { u8 pad[0x18]; u8 *f18; } ContainerGroundHit;
typedef struct { u8 pad[0x20]; f32 f20; s32 f24; s32 f28; s32 f2C; } G24C0_0034B6C0;
extern ContainerGroundHit container_coll_line_result;
extern G24C0_0034B6C0 game_camera_position;

/* Updates a breakable container that stands on the ground or on a moby below it. When its hit
   points (pvars +0x30) run out it throws debris, releases its contents and is removed; if its
   support goes away it falls to the ground. */
void container_update(u8 *moby) {
    V_0034B6C0 bottom, top;
    u16 bangle_mask;
    s32 bangle_count;
    u8 *pvars;
    s32 i;
    s32 j;
    s32 *content_ids;
    V_0034B6C0 *line_end;
    u16 old_bangles;
    f32 ground_height;

    if (!level_chunk_is_current_at(moby + 0x10)) return;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x100;
        *(u16 *)(pvars + 0x152) = 0;
        for (i = 0; i < 2; i++) {
            if (((s32 *)(pvars + 0x154))[i] != -1) (*(u16 *)(pvars + 0x152))++;
        }
        content_ids = (s32 *)(pvars + 0x154);
        for (j = 0; j < 2; j++) {
            if (moby_class_slot_table[content_ids[j]] == 255) *(u16 *)(pvars + 0x152) = 0;
        }
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        moby_class_bangles(moby, &bangle_mask, &bangle_count);
        *(Q_0034B6C0 *)&bottom = *(Q_0034B6C0 *)(moby + 0x10);
        *(Q_0034B6C0 *)&top = *(Q_0034B6C0 *)(moby + 0x10);
        top.z += 0.5f;
        bottom.z -= 1.0f;
        *(u16 *)(moby + 0x7C) = bangle_mask;
        line_end = &bottom;
        if (coll_line(&top, line_end, 0, moby, 0)) {
            if (container_coll_line_result.f18) {
                u8 *other;
                *(u16 *)(pvars + 0x152) = 0;
                other = container_coll_line_result.f18;
                *(u8 **)(pvars + 0x15C) = other;
                *(Q_0034B6C0 *)(moby + 0xF0) = *(Q_0034B6C0 *)(other + 0x10);
            }
        }
        /* Bit 0x80 of pvars +0x152 marks it as resting; the low bits count its contents. */
        *(u16 *)(pvars + 0x152) |= 0x80;
        if (*(f32 *)(pvars + 0x30) <= 0.0f) *(f32 *)(pvars + 0x30) = 30.0f;
        if (*(s16 *)(pvars + 0x34) <= 0) *(f32 *)(pvars + 0x30) = 30.0f;
        moby_set_state(moby, 1, -1);
    /* State 0 runs on into this case. */
    case 1:
        old_bangles = *(u16 *)(moby + 0x7C);
        if (enemy_take_hit_from_pvars(moby, 0, 0, 0)) *(u16 *)(pvars + 0x36) = *(u16 *)(pvars + 0x150);
        if (old_bangles != *(u16 *)(moby + 0x7C) && !moby[0xBC]) {
            moby_play_sound(0, 0, moby);
            moby[0xBC] = 17;
        }
        if (moby[0xBC]) moby[0xBC]--;
        if (*(f32 *)(pvars + 0x30) <= 0.0f) {
            V_0034B6C0 *p = &bottom;
            *(Q_0034B6C0 *)p = *(Q_0034B6C0 *)(moby + 0xE0);
            vec_set_length(p, p, 0.0400000028f);
            func_L01_00451FE0(moby, 65535, p, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
            moby_play_sound(0, 0, moby);
            container_release_contents(moby);
            moby_remove(moby);
            return;
        }
        if (*(u8 **)(pvars + 0x15C)) {
            u8 *other = *(u8 **)(pvars + 0x15C);
            if (other[0x20] == 254 || (*(u8 **)(pvars + 0x15C))[0x20] == 253) {
                *(u8 **)(pvars + 0x15C) = 0;
                *(u16 *)(pvars + 0x152) &= 0xFF7F;
            }
        }
        if ((*(u8 **)(pvars + 0x15C) == 0 || vec3_nearly_equal((f32 *)(*(u8 **)(pvars + 0x15C) + 0x10), (f32 *)(moby + 0xF0))) && (*(u16 *)(pvars + 0x152) & 0x80)) return;
        *(u16 *)(pvars + 0x152) &= 0xFF7F;
        ground_height = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        if (ground_height < *(f32 *)(moby + 0x18)) {
            *(f32 *)(moby + 0x18) -= 0.0980000123f;
            if (*(f32 *)(moby + 0x18) < ground_height) {
                game_camera_position.f20 = rand_range(0.0f, 0.25f);
                game_camera_position.f28 = 17;
                game_camera_position.f2C = 0;
                *(f32 *)(moby + 0x18) = ground_height;
                *(u16 *)(pvars + 0x152) |= 0x80;
            }
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L03_0034B6C0 */

/* localdecomp:start func_L03_0034BAF0 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 moby_class_slot_table[];
extern u8 *moby_spawn(s32 a, s32 b);
extern void moby_update_bounds(u8 *m);

/* Spawns a moby of the given class at the source's position, rotation and tint, remembering the
   source at +0xB8. Returns 0 when the class is 0, not loaded, or no moby is free. */
u8 *moby_l03_spawn_at_moby(u8 *source, s32 class_id) {
    u8 *moby;

    if (moby_class_slot_table[class_id] == 255) {
        return 0;
    }
    if (class_id == 0) {
        return 0;
    }
    moby = moby_spawn(class_id, 128);
    if (moby != 0) {
        *(u128_t *)(moby + 16) = *(u128_t *)(source + 16);
        *(u128_t *)(moby + 240) = *(u128_t *)(source + 240);
        *(long *)(moby + 56) = *(long *)(source + 56);
        *(u8 *)(moby + 48) = *(u8 *)(source + 48);
        *(s16 *)(moby + 50) = *(u8 *)(source + 48);
        *(u8 **)(moby + 184) = source;
        *(u8 *)(moby + 49) = 1;
        if (*(s32 *)(moby + 36) != 0) {
            moby_update_bounds(moby);
        }
        return moby;
    }
    return 0;
}
/* localdecomp:end func_L03_0034BAF0 */

/* localdecomp:start func_L03_0034BBA0 */
extern s32 rand_below(s32);
u8 *moby_l03_spawn_at_moby(u8 *a0, s32 a1);

/* from rac4-decomp's func_L01_004BE460, renamed, constants adapted */
void container_release_contents(void *moby) {
    char *pvars = *(char **)((char *)moby + 0x68);
    u16 flags;
    s32 first_class;
    s32 second_class;
    flags = *(u16 *)(pvars + 0x152) & 0xFF7F;
    *(u16 *)(pvars + 0x152) = flags;
    if (flags == 0)
        return;
    first_class = *(s32 *)(pvars + 0x154);
    second_class = *(s32 *)(pvars + 0x158);
    if (first_class != -1 && second_class != -1) {
        switch (rand_below(3)) {
        case 0:
            moby_l03_spawn_at_moby(moby, *(s32 *)(pvars + 0x154));
            break;
        case 2:
            moby_l03_spawn_at_moby(moby, *(s32 *)(pvars + 0x154));
        case 1:
            moby_l03_spawn_at_moby(moby, *(s32 *)(pvars + 0x158));
            break;
        }
    } else if (first_class != -1 && first_class != second_class) {
        moby_l03_spawn_at_moby(moby, first_class);
    } else if (second_class != -1) {
        moby_l03_spawn_at_moby(moby, second_class);
    }
}
/* localdecomp:end func_L03_0034BBA0 */

/* localdecomp:start func_L03_0034BC80 */
extern s32 float_within(f32, f32, f32);

/* Returns 1 when the x, y and z of two vectors are each equal to within 0.001, otherwise 0. */
long vec3_nearly_equal(f32 *a, f32 *b) {
    long equal = 0;
    if (float_within(a[0], b[0], 0.001f) && float_within(a[1], b[1], 0.001f)) {
        s32 t = float_within(a[2], b[2], 0.001f) != 0;
        equal = t;
    }
    return equal;
}
/* localdecomp:end func_L03_0034BC80 */
