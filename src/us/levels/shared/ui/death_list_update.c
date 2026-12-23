#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00314158 (src/levels/shared/L01_00314158.c). */
#include "common.h"
typedef struct {
    u8 *obj;
    s32 col;
    s32 pad8;
    f32 t;
    u8 pad10[16];
} Ent_003153D8;
/* localdecomp:start func_L01_00313E28 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00314158;
typedef struct { s32 first, second; } DeathColorPair; /* two colours (0x00BBGGRR) */
extern Ent_003153D8 death_list_us[];
extern s32 death_list_count_us;
extern f32 death_list_fade_rate_us;
__asm__(".extern D_L01_001DC7B8, 4");
extern DeathColorPair death_colors_kind_7_us;
__asm__(".extern D_L01_001DC790, 8");
extern DeathColorPair death_colors_kind_1_us;
__asm__(".extern D_L01_001DC798, 8");
extern DeathColorPair death_colors_kind_0_us;
__asm__(".extern D_L01_001DC7A0, 8");
extern DeathColorPair death_colors_kind_2_us;
__asm__(".extern D_L01_001DC7A8, 8");
extern DeathColorPair death_colors_kind_6_us;
__asm__(".extern D_L01_001DC7B0, 8");
extern void func_003BEBF8(f32 *, f32, f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void death_sparks_spawn(u8 *, DeathColorPair *, s32, f32, s32);
extern u8 **moby_linked_moby_ref(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void death_flames_spawn(u8 *, DeathColorPair *, f32);
extern void func_L01_00314F28(u8 *);
extern void freeze_puffs_spawn_us(u8 *);
extern void death_entry_apply_fade(s32, s32);
extern void func_003BD360(u8 *);
/* the effect on obj is over: hand obj back to the effect's callback (restoring its colour and
   flag 2) or destroy it, then move the last entry into slot i */
static __inline__ void finish_00314158(s32 i, u8 *obj) {
    if (*(void (**)(u8 *))death_list_us[i].pad10 != 0) {
        s32 c = death_list_us[i].col;
        moby_set_colour(obj, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF);
        obj[0x23] = 0x80;
        *(u16 *)(obj + 0x34) &= ~2;
        (*(void (**)(u8 *))death_list_us[i].pad10)(obj);
    } else {
        func_003BD360(obj);
    }
    {
        s32 n = death_list_count_us;
        death_list_count_us = n - 1;
        death_list_us[i] = *(death_list_us + n - 1);
    }
}

void death_list_update_us(void) {
    s32 i;
    u8 *obj;
    f32 *phase;
    DeathColorPair *colors;
    V_00314158 sphere;
    u8 **twin;

    for (i = 0; i < death_list_count_us; i++) {
        switch (death_list_us[i].pad8) {
        case 0: case 1: case 2: case 6: case 7:
            obj = death_list_us[i].obj;
            if (death_list_us[i].t != 0.0f) {
                colors = 0;
                func_003BEBF8(&death_list_us[i].t, 0.0f, death_list_fade_rate_us * 0.0166666675f /* 0x3CA3D70B */);
                sphere = *(V_00314158 *)(obj + 0x10);
                sphere.w = 5.0f;
                switch (death_list_us[i].pad8) {
                case 0: colors = &death_colors_kind_0_us; break;
                case 1: colors = &death_colors_kind_1_us; break;
                case 2: colors = &death_colors_kind_2_us; break;
                case 6: colors = &death_colors_kind_6_us; break;
                case 7: colors = &death_colors_kind_7_us; break;
                }
                if (sphere_in_view(&sphere, 0, 96.0f) >= 0) {
                    death_sparks_spawn(obj, colors, 0, death_list_us[i].t, death_list_us[i].pad8);
                    twin = moby_linked_moby_ref(obj);
                    if (twin != 0 && *twin != 0) {
                        death_sparks_spawn(*twin, colors, 0, death_list_us[i].t, death_list_us[i].pad8);
                    }
                }
                death_entry_apply_fade(i, colors[1].first);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 3:
            obj = death_list_us[i].obj;
            phase = &death_list_us[i].t;
            if (*phase != 0.0f) {
                func_003BEBF8(phase, 0.0f, death_list_fade_rate_us * 0.0166666675f);
                death_flames_spawn(obj, &death_colors_kind_1_us, *phase);
                death_entry_apply_fade(i, death_colors_kind_1_us.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 4:
            obj = death_list_us[i].obj;
            phase = &death_list_us[i].t;
            if (*phase != 0.0f) {
                func_003BEBF8(phase, 0.0f, death_list_fade_rate_us * 0.0166666675f);
                if (0.9f <= *phase) {
                    ((void (*)(u8 *, DeathColorPair *, f32))func_L01_00314F28)(obj, &death_colors_kind_1_us, *phase);
                    twin = moby_linked_moby_ref(obj);
                    if (twin != 0 && *twin != 0) {
                        ((void (*)(u8 *, DeathColorPair *, f32))func_L01_00314F28)(*twin, &death_colors_kind_1_us, *phase);
                    }
                }
                death_entry_apply_fade(i, death_colors_kind_1_us.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 5:
            obj = death_list_us[i].obj;
            phase = &death_list_us[i].t;
            if (*phase != 0.0f) {
                func_003BEBF8(phase, 0.0f, death_list_fade_rate_us * 0.0166666675f);
                if (0.9f <= *phase) {
                    ((void (*)(u8 *, DeathColorPair *, f32))freeze_puffs_spawn_us)(obj, &death_colors_kind_1_us, *phase);
                    twin = moby_linked_moby_ref(obj);
                    if (twin != 0 && *twin != 0) {
                        ((void (*)(u8 *, DeathColorPair *, f32))freeze_puffs_spawn_us)(*twin, &death_colors_kind_1_us, *phase);
                    }
                }
                death_entry_apply_fade(i, death_colors_kind_1_us.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        }
    }
}
/* localdecomp:end func_L01_00313E28 */
