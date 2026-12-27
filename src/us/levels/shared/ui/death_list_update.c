#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
/* localdecomp:start func_L01_00313E28 */
extern struct DeathList death_list_us[];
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
extern void approach_float_us(f32 *, f32, f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void death_sparks_spawn_us(void *, DeathColorPair *, s32, f32, s32);
extern u8 **moby_linked_moby_ref(struct DeathListRecord *);
extern void moby_set_colour(struct DeathListRecord *, s32, s32, s32);
extern void death_flames_spawn_us(struct DeathListRecord *, DeathColorPair *, f32);
extern void freeze_puffs_spawn_l01_us(u8 *);
extern void freeze_puffs_spawn_us(u8 *);
extern void death_entry_apply_fade(s32, s32);
extern void moby_remove_us(struct DeathListRecord *);
/* the effect on obj is over: hand obj back to the effect's callback (restoring its colour and
   flag 2) or destroy it, then move the last entry into slot i */
static __inline__ void finish_00314158(s32 i, struct DeathListRecord *obj) {
    if (*(void (**)(u8 *))death_list_us[i].unk_10 != 0) {
        s32 c = death_list_us[i].color;
        moby_set_colour(obj, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF);
        obj->unk_23 = 0x80;
        obj->unk_34 &= ~2;
        (*(void (**)(u8 *))death_list_us[i].unk_10)(obj);
    } else {
        moby_remove_us(obj);
    }
    {
        s32 n = death_list_count_us;
        death_list_count_us = n - 1;
        death_list_us[i] = *(death_list_us + n - 1);
    }
}

/* Updates every entry of the death list: counts its value down from 1, tints and draws the dying
   moby according to the entry's kind (0-7) each frame, and once the value reaches 0 passes the
   moby to the entry's callback or removes it. */
void death_list_update_us(void) {
    s32 i;
    struct DeathListRecord *obj;
    f32 *phase;
    DeathColorPair *colors;
    vu0_v4 sphere;
    u8 **twin;

    for (i = 0; i < death_list_count_us; i++) {
        switch (death_list_us[i].kind) {
        case 0: case 1: case 2: case 6: case 7:
            obj = death_list_us[i].obj;
            if (death_list_us[i].unk_0C != 0.0f) {
                colors = 0;
                approach_float_us(&death_list_us[i].unk_0C, 0.0f, death_list_fade_rate_us * 0.0166666675f /* 0x3CA3D70B */);
                sphere = *(vu0_v4 *)&obj->bounds;
                sphere.w = 5.0f;
                switch (death_list_us[i].kind) {
                case 0: colors = &death_colors_kind_0_us; break;
                case 1: colors = &death_colors_kind_1_us; break;
                case 2: colors = &death_colors_kind_2_us; break;
                case 6: colors = &death_colors_kind_6_us; break;
                case 7: colors = &death_colors_kind_7_us; break;
                }
                if (sphere_in_view(&sphere, 0, 96.0f) >= 0) {
                    death_sparks_spawn_us(obj, colors, 0, death_list_us[i].unk_0C, death_list_us[i].kind);
                    twin = moby_linked_moby_ref(obj);
                    if (twin != 0 && *twin != 0) {
                        death_sparks_spawn_us(*twin, colors, 0, death_list_us[i].unk_0C, death_list_us[i].kind);
                    }
                }
                death_entry_apply_fade(i, colors[1].first);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 3:
            obj = death_list_us[i].obj;
            phase = &death_list_us[i].unk_0C;
            if (*phase != 0.0f) {
                approach_float_us(phase, 0.0f, death_list_fade_rate_us * 0.0166666675f);
                death_flames_spawn_us(obj, &death_colors_kind_1_us, *phase);
                death_entry_apply_fade(i, death_colors_kind_1_us.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 4:
            obj = death_list_us[i].obj;
            phase = &death_list_us[i].unk_0C;
            if (*phase != 0.0f) {
                approach_float_us(phase, 0.0f, death_list_fade_rate_us * 0.0166666675f);
                if (0.9f <= *phase) {
                    ((void (*)(u8 *, DeathColorPair *, f32))freeze_puffs_spawn_l01_us)(obj, &death_colors_kind_1_us, *phase);
                    twin = moby_linked_moby_ref(obj);
                    if (twin != 0 && *twin != 0) {
                        ((void (*)(u8 *, DeathColorPair *, f32))freeze_puffs_spawn_l01_us)(*twin, &death_colors_kind_1_us, *phase);
                    }
                }
                death_entry_apply_fade(i, death_colors_kind_1_us.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 5:
            obj = death_list_us[i].obj;
            phase = &death_list_us[i].unk_0C;
            if (*phase != 0.0f) {
                approach_float_us(phase, 0.0f, death_list_fade_rate_us * 0.0166666675f);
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
