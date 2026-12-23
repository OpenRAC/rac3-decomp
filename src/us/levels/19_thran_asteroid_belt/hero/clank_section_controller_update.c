#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L19_003C6708 (src/levels/19_thran_asteroid_belt/L19_003C6708.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L19_003C4758 */
typedef struct { u8 pad0[0x24]; u8 *f24; u8 pad28[0xC]; u16 f34; u8 pad36[0x32]; u8 *f68; u8 pad6C[0x2C]; s32 f98; u8 pad9C[0x64]; } ClankSectionMoby;

typedef struct { u8 pad0[0x30]; f32 x30, x34, x38; u8 pad3C[0x44]; } ClankSectionCuboid;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    struct { f32 x, y, z; } *marker;
    s16 f44;
    s16 f46;
    s32 f48;
    s32 f4C;
} V_003C6708;

extern s32 game_mode_thran_us;
extern s32 game_mode_pending_thran_us;
extern s32 D_L19_001E6470[];
extern u8 *moby_array_base_thran_us;
extern u8 *cuboid_array_thran_us;
extern u8 hero_position_us[];
extern u8 hero_us[];
extern u8 thran_clank_section_entered_us[];
extern u8 thran_clank_section_completed_us[];
extern u8 hero_body_kind_us[];
extern u32 D_00142C54[];
extern s32 D_001A8000[];
extern s32 level_current_us;
extern u8 progress_flags_us[];
extern u8 camera_position_thran_us[];
extern u16 D_L19_001DF42C[] __attribute__((section(".sdata")));
extern s16 *moby_groups_thran_us[];
extern s32 moby_group_total_thran_us;
extern f32 screen_fade_level_thran_us;
__asm__(".extern D_L19_001DEA74, 4");
__asm__(".extern D_L19_001DEA78, 4");
__asm__(".extern D_L19_001DEA7C, 4");
__asm__(".extern D_L19_001DEA80, 4");
__asm__(".extern D_L19_001DEA84, 4");
extern f32 clank_section_marker_z_us;
extern f32 clank_section_marker_y_us;
extern f32 clank_section_marker_x_us;
extern f32 D_L19_001DEA80;
extern s32 clank_section_camera_started_us;

extern s32 level_chunk_is_current_at(void *);
extern void func_003BD360(void *);
extern void clank_section_controller_init(); /* defined later in this file with an H_6F18 * parameter */
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_00399F90(void);
extern void moby_set_state(void *, s32, s32);
extern void clank_section_start(void *);
extern void clank_section_moby_place_thran(void *, void *, void *);
extern void moby_sounds_stop(void *, s32);
extern void help_show(s32, s32);
extern void *camera_volume_add_us(s32, s32);
extern void func_L16_00400938(s32, void *);
extern void camera_volume_remove(s32, void *);
extern s32 moby_is_triggered(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_end_current(s32, s32);
extern void hero_move_to(void *, s32, f32);
extern f32 func_003BEBF8(void *, f32, f32);
extern void progress_flag_set(s32);
extern void clank_section_finish(void *);

void clank_section_controller_update(u8 *o) {
    vu0_v4 sum;
    vu0_v4 rot;
    V_003C6708 *v;
    u8 *m;
    u8 *p;
    s16 *list;
    f32 count;
    s32 all;

    v = *(V_003C6708 **)(o + 0x68);
    if (!level_chunk_is_current_at(o + 0x10)) {
        return;
    }
    if ((u32)(game_mode_thran_us - 1) < 2 || game_mode_pending_thran_us == 1 || game_mode_pending_thran_us == 2) {
        if (D_L19_001E6470[0] == 1) {
            m = moby_array_base_thran_us + (v->f4C << 8);
            if (m) {
                func_003BD360(m);
            }
        }
        return;
    }
    switch (o[0x20]) {
    case 0:
        clank_section_controller_init(o);
        moby_set_state(o, 1, -1);
        break;
    case 1:
        if (func_0037E0F0(hero_position_us, v->f14, 0) || hero_position_us[0x2564] == 1) {
            thran_clank_section_entered_us[0] = 1;
            func_00399F90();
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if (hero_body_kind_us[0] != 1) {
            clank_section_start(o);
        }
        clank_section_moby_place_thran(moby_array_base_thran_us + (v->f04 << 8), cuboid_array_thran_us + (v->f0C << 7) + 0x30, cuboid_array_thran_us + (v->f0C << 7) + 0x70);
        moby_set_state(o, 3, -1);
        break;
    case 3:
        if (D_00142C54[0] & 0x800000) {
            if ((*(unsigned long *)((u8 *)&((ClankSectionMoby *)moby_array_base_thran_us)[v->f04] + 0x30) & ((unsigned long)0x8208 << 29)) == ((unsigned long)0x8200 << 23)
                && ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f98 == 0) {
                ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f34 &= 0xFFBE;
                ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f34 |= *(u16 *)(((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f24 + 0x44) & 0x1000;
                ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f98 = *(s32 *)(((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f24 + 0x10);
                ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f34 &= 0xFFFD;
            }
            m = moby_array_base_thran_us + (v->f4C << 8);
            if (m && m[0x20] != 0xFE && m[0x20] != 0xFD) {
                func_003BD360(m);
            }
        } else {
            if ((*(unsigned long *)((u8 *)&((ClankSectionMoby *)moby_array_base_thran_us)[v->f04] + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23)
                || ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f98 != 0) {
                ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f34 |= 0x41;
                ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f34 &= 0xEFFF;
                ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f98 = 0;
                moby_sounds_stop(&((ClankSectionMoby *)moby_array_base_thran_us)[v->f04], 1);
                ((ClankSectionMoby *)moby_array_base_thran_us)[v->f04].f34 |= 2;
            }
        }
        if (func_0037E0F0(hero_position_us, v->f38, 0)) {
            if (++v->f46 > 1200) {
                if (D_001A8000[0] >= 0) {
                    help_show(0xB85, 0x28);
                }
                v->f46 = 0;
            }
            if (v->marker == 0) {
                v->marker = camera_volume_add_us(0, 5);
            }
            if (v->marker != 0) {
                v->marker->z = clank_section_marker_z_us;
                v->marker->y = clank_section_marker_y_us;
                v->marker->x = clank_section_marker_x_us;
                func_L16_00400938(0, v->marker);
            }
        } else if (v->marker) {
            camera_volume_remove(0, v->marker);
            v->marker = 0;
        }
        if (func_0037E0F0(hero_position_us, v->f3C, 0)) {
            *(f32 *)(hero_position_us + 0x19DC) = D_L19_001DEA80;
        } else {
            *(f32 *)(hero_position_us + 0x19DC) = 0.0f;
        }
        *(s32 *)(((ClankSectionMoby *)moby_array_base_thran_us)[v->f28].f68 + 0xC) = moby_is_triggered(moby_array_base_thran_us + (v->f2C << 8));
        D_L19_001DF42C[0]++;
        if (v->f24 >= 0 && func_0037E0F0(hero_position_us, v->f24, 0)) {
            if (!clank_section_camera_started_us) {
                if (++v->f44 > 30) {
                    camera_scripted_set(0, camera_position_thran_us, camera_position_thran_us + 0x10, 0, 0, 0);
                    camera_scripted_set_position(0, cuboid_array_thran_us + (v->f34 << 7) + 0x30);
                    clank_section_camera_started_us = 1;
                    v->f24 = -1;
                }
            } else {
                v->f30 = -1;
                v->f24 = -1;
            }
        }
        if (clank_section_camera_started_us && v->f30 >= 0) {
            qzero(&sum);
            count = 0.0f;
            all = 1;
            list = moby_groups_thran_us[v->f30];
            while ((v->f30 & 0xFF) != 0xFF && v->f30 <= moby_group_total_thran_us && list
                   && (list[-1] >= 0 || list == moby_groups_thran_us[v->f30])) {
                u8 *e = moby_array_base_thran_us + ((*(u16 *)list & 0x7FFF) << 8);
                if (!e) {
                    break;
                }
                vec_add_ab(&sum, &sum, e + 0x10);
                count += 1.0f;
                list++;
                if (e[0x20] != 2) {
                    all = 0;
                }
            }
            func_003886E8(&sum, &sum, 1.0f / count);
            rot.x = 0.0f;
            rot.y = -func_00388A28(func_00388800(cuboid_array_thran_us + (v->f34 << 7) + 0x30, &sum),
                                   sum.z - ((ClankSectionCuboid *)cuboid_array_thran_us)[v->f34].x38);
            rot.z = func_00388A28(sum.x - ((ClankSectionCuboid *)cuboid_array_thran_us)[v->f34].x30, sum.y - ((ClankSectionCuboid *)cuboid_array_thran_us)[v->f34].x34);
            camera_scripted_set_angles(0, &rot);
            if (all) {
                u8 *hero = hero_us;
                *(f32 *)(hero + 0x98) = func_00388A28(sum.x - *(f32 *)(hero + 0x80), sum.y - *(f32 *)(hero + 0x84));
                camera_end_current(0, 2);
                v->f30 = -1;
            }
        }
        if (moby_is_triggered(moby_array_base_thran_us + (v->f20 << 8))) {
            moby_set_state(o, 4, -1);
        }
        if ((progress_flags_us[v->f10 + (level_current_us << 4)] & 0x80) && func_0037E0F0(hero_position_us, v->f18, 0)) {
            moby_set_state(o, 4, -1);
        }
        break;
    case 4:
        if (*(u16 *)(o + 0x96) == 60) {
            hero_move_to(cuboid_array_thran_us + (v->f48 << 7) + 0x30, 0, *(f32 *)(cuboid_array_thran_us + (v->f48 << 7) + 0x78));
        }
        if (*(u16 *)(o + 0x96) >= 121) {
            func_003BEBF8(&screen_fade_level_thran_us, 1.0f, 0.0200000014f);
        }
        if (*(u16 *)(o + 0x96) >= 181) {
            progress_flag_set(v->f10);
            thran_clank_section_completed_us[0] = 1;
            func_00399F90();
            clank_section_finish(o);
            moby_set_state(o, 1, -1);
        }
        break;
    }
    if (*(u16 *)(o + 0x96) < 0xFFFF) {
        ++*(u16 *)(o + 0x96);
    }
}
/* localdecomp:end func_L19_003C4758 */
