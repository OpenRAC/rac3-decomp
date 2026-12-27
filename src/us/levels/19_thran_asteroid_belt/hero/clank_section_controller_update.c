#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/veldin_records.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"
#include "structs/globals_gameplay.h"
/* localdecomp:start func_L19_003C4758 */


extern s32 game_mode_thran_us;
extern s32 game_mode_pending_thran_us;
extern s32 D_L19_001E6470[];
extern u8 *moby_array_base_thran_us;
extern u8 *cuboid_array_thran_us;
extern u8 hero_position_us[];
extern struct Hero hero_us;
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
extern void moby_remove_us(void *);
extern void clank_section_controller_init(); /* defined later in this file with an H_6F18 * parameter */
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void objectives_refresh_all_us(void);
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
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_end_current(s32, s32);
extern void hero_move_to(void *, s32, f32);
extern f32 approach_float_us(void *, f32, f32);
extern void progress_flag_set(s32);
extern void clank_section_finish(void *);


/* Update of the controller of what is probably a Clank section. It waits for the hero to enter a
   cuboid, switches him to Clank, then drives a barrier moby, a camera volume, a scripted camera
   over a moby group and a progress flag, and finally switches back. */
void clank_section_controller_update_us(struct Moby *o) {
    vu0_v4 sum;
    vu0_v4 rot;
    ClankSectionControllerUpdateView *v;
    struct Moby *m;
    u8 *p;
    s16 *list;
    f32 count;
    s32 all;

    v = o->pvar;
    if (!level_chunk_is_current_at(&o->position)) {
        return;
    }
    if ((u32)(game_mode_thran_us - 1) < 2 || game_mode_pending_thran_us == 1 || game_mode_pending_thran_us == 2) {
        if (D_L19_001E6470[0] == 1) {
            m = moby_array_base_thran_us + (v->moby_index4 << 8);
            if (m) {
                moby_remove_us(m);
            }
        }
        return;
    }
    switch (o->state) {
    case 0:
        clank_section_controller_init(o);
        moby_set_state(o, 1, -1);
        break;
    case 1:
        if (point_in_cuboid_us(hero_position_us, v->cuboid_index2, 0) || hero_position_us[0x2564] == 1) {
            thran_clank_section_entered_us[0] = 1;
            objectives_refresh_all_us();
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if (hero_body_kind_us[0] != 1) {
            clank_section_start(o);
        }
        clank_section_moby_place_thran(moby_array_base_thran_us + (v->moby_index << 8), cuboid_array_thran_us + (v->cuboid_index << 7) + 0x30, cuboid_array_thran_us + (v->cuboid_index << 7) + 0x70);
        moby_set_state(o, 3, -1);
        break;
    case 3:
        if (D_00142C54[0] & 0x800000) {
            if ((((ClankSectionControllerUpdateMobyArray *)(&((struct Moby *)moby_array_base_thran_us)[v->moby_index]))->unk_30 & ((unsigned long)0x8208 << 29)) == ((unsigned long)0x8200 << 23)
                && ((struct Moby *)moby_array_base_thran_us)[v->moby_index].collision == 0) {
                ((struct Moby *)moby_array_base_thran_us)[v->moby_index].mode_flags &= 0xFFBE;
                ((struct Moby *)moby_array_base_thran_us)[v->moby_index].mode_flags |= ((struct ClankSectionControllerRecord *)*(u8 **)&((struct Moby *)moby_array_base_thran_us)[v->moby_index].pclass)->unk_44 & 0x1000;
                ((struct Moby *)moby_array_base_thran_us)[v->moby_index].collision = ((struct ClankSectionControllerRecord *)*(u8 **)&((struct Moby *)moby_array_base_thran_us)[v->moby_index].pclass)->collision;
                ((struct Moby *)moby_array_base_thran_us)[v->moby_index].mode_flags &= 0xFFFD;
            }
            m = moby_array_base_thran_us + (v->moby_index4 << 8);
            if (m && m->state != 0xFE && m->state != 0xFD) {
                moby_remove_us(m);
            }
        } else {
            if ((((ClankSectionControllerUpdateMobyArray *)(&((struct Moby *)moby_array_base_thran_us)[v->moby_index]))->unk_30 & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23)
                || ((struct Moby *)moby_array_base_thran_us)[v->moby_index].collision != 0) {
                ((struct Moby *)moby_array_base_thran_us)[v->moby_index].mode_flags |= 0x41;
                ((struct Moby *)moby_array_base_thran_us)[v->moby_index].mode_flags &= 0xEFFF;
                ((struct Moby *)moby_array_base_thran_us)[v->moby_index].collision = 0;
                moby_sounds_stop(&((struct Moby *)moby_array_base_thran_us)[v->moby_index], 1);
                ((struct Moby *)moby_array_base_thran_us)[v->moby_index].mode_flags |= 2;
            }
        }
        if (point_in_cuboid_us(hero_position_us, v->cuboid_index5, 0)) {
            if (++v->counter2 > 1200) {
                if (D_001A8000[0] >= 0) {
                    help_show(0xB85, 0x28);
                }
                v->counter2 = 0;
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
        if (point_in_cuboid_us(hero_position_us, v->unk_3C, 0)) {
            ((struct HeroPosition *)hero_position_us)->unk_19DC = D_L19_001DEA80;
        } else {
            ((struct HeroPosition *)hero_position_us)->unk_19DC = 0.0f;
        }
        ((ClankSectionMobyUnk68 *)*(u8 **)&((struct Moby *)moby_array_base_thran_us)[v->unk_28].pvar)->unk_0C = moby_is_triggered(moby_array_base_thran_us + (v->moby_index3 << 8));
        D_L19_001DF42C[0]++;
        if (v->cuboid_index4 >= 0 && point_in_cuboid_us(hero_position_us, v->cuboid_index4, 0)) {
            if (!clank_section_camera_started_us) {
                if (++v->counter > 30) {
                    camera_scripted_set(0, camera_position_thran_us, camera_position_thran_us + 0x10, 0, 0, 0);
                    camera_scripted_set_position(0, cuboid_array_thran_us + (v->cuboid_array_thran_index << 7) + 0x30);
                    clank_section_camera_started_us = 1;
                    v->cuboid_index4 = -1;
                }
            } else {
                v->moby_group = -1;
                v->cuboid_index4 = -1;
            }
        }
        if (clank_section_camera_started_us && v->moby_group >= 0) {
            qzero(&sum);
            count = 0.0f;
            all = 1;
            list = moby_groups_thran_us[v->moby_group];
            while ((v->moby_group & 0xFF) != 0xFF && v->moby_group <= moby_group_total_thran_us && list
                   && (list[-1] >= 0 || list == moby_groups_thran_us[v->moby_group])) {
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
            vec_scale_us(&sum, &sum, 1.0f / count);
            rot.x = 0.0f;
            rot.y = -fast_atan2_us(vec_distance_xy_us(cuboid_array_thran_us + (v->cuboid_array_thran_index << 7) + 0x30, &sum),
                                   sum.z - ((Cuboid *)cuboid_array_thran_us)[v->cuboid_array_thran_index].position.z);
            rot.z = fast_atan2_us(sum.x - ((Cuboid *)cuboid_array_thran_us)[v->cuboid_array_thran_index].position.x, sum.y - ((Cuboid *)cuboid_array_thran_us)[v->cuboid_array_thran_index].position.y);
            camera_scripted_set_angles(0, &rot);
            if (all) {
                struct Hero *hero = &hero_us;
                hero->rot.z = fast_atan2_us(sum.x - hero->pos.x, sum.y - hero->pos.y);
                camera_end_current(0, 2);
                v->moby_group = -1;
            }
        }
        if (moby_is_triggered(moby_array_base_thran_us + (v->moby_index2 << 8))) {
            moby_set_state(o, 4, -1);
        }
        if ((progress_flags_us[v->flag + (level_current_us << 4)] & 0x80) && point_in_cuboid_us(hero_position_us, v->cuboid_index3, 0)) {
            moby_set_state(o, 4, -1);
        }
        break;
    case 4:
        if (o->state_time == 60) {
            hero_move_to(cuboid_array_thran_us + (v->cuboid_array_thran_index2 << 7) + 0x30, 0, ((Cuboid *)cuboid_array_thran_us)[v->cuboid_array_thran_index2].angles.z);
        }
        if (o->state_time >= 121) {
            approach_float_us(&screen_fade_level_thran_us, 1.0f, 0.0200000014f);
        }
        if (o->state_time >= 181) {
            progress_flag_set(v->flag);
            thran_clank_section_completed_us[0] = 1;
            objectives_refresh_all_us();
            clank_section_finish(o);
            moby_set_state(o, 1, -1);
        }
        break;
    }
    if (o->state_time < 0xFFFF) {
        ++o->state_time;
    }
}
/* localdecomp:end func_L19_003C4758 */
