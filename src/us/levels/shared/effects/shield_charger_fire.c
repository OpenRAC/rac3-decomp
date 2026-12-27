#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00340DD0 */
__asm__(".extern D_L01_001DD2D8_00340DD0, 4");
extern s32 D_L01_001DD2D8_00340DD0;
__asm__(".extern D_L01_001DD2A0, 4");
extern f32 shield_trail_radius_us;
__asm__(".extern D_L01_001E1A54, 4");
extern f32 shield_arc_alpha_scale_us;
extern u8 D_L01_001FE6AC[];
extern s32 moby_class_table_us[];
extern vu0_q hero_position_us;
extern s32 shield_trail_point_counts_us[] __attribute__((section(".sdata")));
extern s32 shield_sparkle_particles_us[] __attribute__((section(".sdata")));
extern s16 D_L01_001E1A10_00340DD0[] __attribute__((section(".sdata")));
extern vu0_v4 shield_trail_offsets_us[][20];
extern vu0_v4 shield_trail_axes_us[] __attribute__((section(".sdata")));
/* Raises the shield: if none is up and a round of ammo can be taken, spawns the shield moby
   (class 0x1192 from level 4, else 0xA5C), initializes its arcs, trails and points, and returns
   it. With a shield already up, or no ammo, plays a refusal sound and returns 0. */
struct Moby *shield_charger_fire_us(s32 kind) {
    extern s32 ammo_use(s32, s32);
    extern void sound_start_us(void *, s32, s32, void *, s32);
    extern struct Moby *moby_spawn_us(s32, s32);
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void shield_charger_points(s32);
    extern f32 func_L01_004C5828_00340DD0(void);
    extern void moby_play_sound_us(s32, s32, void *);
    struct Moby *obj;
    struct ShieldChargerFireVars *p;
    s32 i;
    s32 j, k, n, t;
    void *y, *z;
    vu0_v4 *vectors, *sum;
    s16 *small;
    s32 *counts;
    s32 class_id;
    if (D_L01_001DD2D8_00340DD0) {
        sound_start_us(*(u8 **)&((struct Moby *)moby_class_table_us[D_L01_001FE6AC[0]])->next + 0x80, 0, 0, &hero_position_us, 0x400);
        return 0;
    } else if (!ammo_use(0x16, 1)) {
        sound_start_us(((struct Moby *)moby_class_table_us[D_L01_001FE6AC[0]])->next, 0, 0, &hero_position_us, 0x400);
        return 0;
    }
    class_id = (kind >= 4) ? 0x1192 : 0xA5C;
    obj = moby_spawn_us(class_id, 0x80);
    if (obj) {
        vu0_v4 *dst = &shield_trail_axes_us[1];

        p = obj->pvar;
        D_L01_001DD2D8_00340DD0 = (s32)obj;
        obj->mode_flags |= 0x41;
        obj->update_dist = 0xFF;
        obj->state = 1;
        mat3_from_euler_vu0_us(obj->matrix, &obj->rotation);
        z = &obj->matrix[2];
        y = &obj->matrix[1];
        for (i = 3; i >= 0; i--) shield_trail_point_counts_us[i] = 0;
        vectors = &shield_trail_offsets_us[0][0];
        sum = vectors + 60;
        small = (s16 *)((u8 *)p + 0x18);
        vec_set_length_us(vectors, obj->matrix, shield_trail_radius_us);
        counts = (s32 *)((u8 *)p + 0x20);
        shield_trail_axes_us[0] = obj->matrix[2];
        vec_set_length_us(vectors + 20, y, shield_trail_radius_us);
        *(vu0_q *)dst = *(vu0_q *)&obj->matrix[0];
        vec_set_length_us(vectors + 40, z, shield_trail_radius_us);
        shield_trail_axes_us[2] = obj->matrix[1];
        vec_add_ba(sum, obj->matrix, &obj->matrix[2]);
        vec_set_length_us(sum, sum, shield_trail_radius_us);
        vec3_cross_us(&shield_trail_axes_us[3], sum, y);
        for (j=7; j>=0; j--) shield_sparkle_particles_us[j] = 0;
        for (k=4; k>=0; k--) D_L01_001E1A10_00340DD0[k] = 0;
        shield_arc_alpha_scale_us = 1.0f;
        shield_charger_points(kind);
        p->unk_00 = func_L01_004C5828_00340DD0();
        *(vu0_q *)&obj->position = hero_position_us;
        p->unk_0C = -1;
        p->unk_10 = 0;
        p->unk_14 = 0x1E;
        for (n=3; n>=0; n--) small[n] = 0;
        for (t=3; t>=0; t--) counts[t] = 0;
        moby_play_sound_us(1, 0, obj);
    }
    return obj;
}
/* localdecomp:end func_L01_00340DD0 */
