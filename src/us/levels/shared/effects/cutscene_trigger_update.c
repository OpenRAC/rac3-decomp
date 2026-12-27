#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern u8 *moby_array_base_veldin_us;
extern u8 *level_cuboids_l01_us;
#include "vu0.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/effects_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00329D10 */
extern s32 level_current_us;
#include "vu0.h"


extern u8 item_owned_flags_us[8];
__asm__(".extern D_001D5530, 16");
extern u8 progress_flags_us[][16];
extern struct Pad *hero_pad_us;
extern s32 D_L01_001DFBC0_00329D10;
extern s32 level_occlusion_mode_us;
extern s32 D_L01_001E1900_00329D10;
extern s32 D_L01_001DFCA8;
extern f32 screen_fade_level_us;
extern s32 cutscene_playing_id_us[];
extern s32 game_mode_current_us;
extern s32 game_mode_requested_us;
extern s32 message_slots_us[];
extern u8 gravity_boots_owned_us[];
extern u8 D_0014275D[];
extern u8 D_0014275C[];
extern u8 item_owned_us[];
extern u8 item_owned_1e_us[];
extern u8 D_00142D62[];
extern u8 story_flags_us[];
extern u8 D_L01_001DFF02;
extern u32 popup_seen_bits_us[];
extern u8 popup_queue_us[];
extern s32 level_chunk_current_us[];
extern s16 **cutscene_level_scene_lists_us[];
extern struct Hero hero_us;
extern DebrisUpdateView D_0016C580;
extern u8 hero_position_us[];

extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern void moby_remove_us(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern void scene_start_fade_begin_us(void);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void hero_item_grant(s32);
extern void objectives_refresh_all_us(void);
extern void message_show_from_table_us(s32, s32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern void request_level_change_us(s32, s32);
extern void func_0039BEC0_00329D10(s32, s32, s32, s32, s32);
extern void autosave_request_us(s32, s32);
extern void level_chunk_load(s32, s32);
extern CutsceneTriggerClassCallbacks *class_vtable_get_kind0(s32, s32);
extern void item_give(s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void hero_move_to(void *, s32, f32);

/* Update of what is probably a cutscene trigger moby: waits until triggered and allowed, loads
   its scenes, starts them behind a screen fade and, once they end, gives its rewards (items,
   flags, triggered mobys, level change or hero move) and removes itself. */
void cutscene_trigger_update_us(struct Moby *o) {
    CutsceneTriggerVars *v;
    s32 i;
    s32 j;
    s32 id;
    s32 g;
    s32 ok;
    s32 f;
    s16 **tbl;
    s16 *p;
    u8 *hero;
    CutsceneTriggerWokenMoby *e;
    vu0_v4 vec;
    CutsceneTriggerClassCallbacks *vt;
    s32 c;
    u32 x;

    v = o->pvar;
    if (level_current_us == 0x11 && o->state == 0 && v->unk_10 != 0 && (progress_flags_us[level_current_us][o->mission] & 0x80)) {
        for (i = 0; i < 4; i++) {
            if (v->unk_20[i] >= 0) {
                moby_set_triggered(moby_array_base_veldin_us + (v->unk_20[i] << 8), 1);
            }
        }
        moby_remove_us(o);
        return;
    }
    if (D_L01_001DFBC0_00329D10 <= 0) {
        return;
    }
    switch (o->state) {
    case 0:
        if (v->unk_09 != -1 && item_owned_flags_us[v->unk_09] != 0) {
            moby_remove_us(o);
            return;
        }
        if (o->mission != 0xFF && (progress_flags_us[level_current_us][o->mission] & 0x80)) {
            moby_remove_us(o);
            return;
        }
        moby_set_state(o, 1, -1);
    case 1:
        if (v->ba == 0 && moby_is_triggered(o) == 0 && o->class_byte == 0) {
            return;
        }
        v->ba = 1;
        moby_set_state(o, 2, -1);
    case 2:
        if (v->unk_14 != 0) {
            if (gravity_boots_owned_us[0] == 0) {
                return;
            }
            if (D_0014275D[0] == 0) {
                return;
            }
            if (level_current_us == 0xD) {
                if ((hero_pad_us->pressed & 0x10) == 0) {
                    return;
                }
                if (message_slots_us[0] == 0xC) {
                    return;
                }
            }
        }
        if (level_current_us == 4 && game_mode_current_us == 6) {
            return;
        }
        if (v->ba == 0) {
            moby_set_state(o, 1, -1);
            return;
        }
        if (hero_us.state == 0x1C) {
            return;
        }
        if (hero_us.state == 0x31) {
            return;
        }
        if (hero_us.health <= 0) {
            return;
        }
        if (game_mode_current_us != 0) {
            return;
        }
        if (v->cuboid_index != -1 && point_in_cuboid_us(&hero_us.pos.x, v->cuboid_index, 0) == 0) {
            return;
        }
        ok = 1;
        D_L01_001E1900_00329D10 = level_occlusion_mode_us;
        id = -1;
        if (cutscene_level_scene_lists_us[level_current_us] != 0 && cutscene_level_scene_lists_us[level_current_us][v->unk_08] != 0) {
            for (j = 0; cutscene_level_scene_lists_us[level_current_us][v->unk_08][j] != -1; j++) {
                id = cutscene_level_scene_lists_us[level_current_us][v->unk_08][j];
                if (v->bd == 0 && (v->unk_34 == -1 || (progress_flags_us[level_current_us][v->unk_34] & 0x80)) &&
                    (popup_seen_bits_us[(u32)id >> 2] & (1 << (id & 0x1F)))) {
                    continue;
                }
                if (popup_queue_push_us(popup_queue_us, id) == 0 && j == 0) {
                    return;
                }
                ok = 0;
            }
        }
        if (ok != 0) {
            v->bf = 0;
            moby_set_state(o, 4, -1);
            return;
        }
        v->bf = 1;
        popup_queue_show_next_us(popup_queue_us);
        if (D_L01_001DFBC0_00329D10 < 5 || screen_fade_level_us >= 0.83f) {
            screen_fade_level_us = 1.5f;
            scene_start_fade_begin_us();
        }
        moby_set_state(o, 3, -1);
        break;
    case 3:
        if (level_current_us == 3 && v->unk_08 == 0) {
            level_occlusion_mode_us = 0;
        }
        if (level_current_us == 0xA && (u32)(cutscene_playing_id_us[0] - 5) < 2) {
            level_occlusion_mode_us = 0;
        }
        if (game_mode_current_us != 2) {
            if (D_L01_001DFBC0_00329D10 < 300 && screen_fade_level_us > 0.7f) {
                screen_fade_level_us = 1.5f;
            }
            if (v->unk_14 != 0 && level_current_us == 0xD && game_mode_requested_us != 6 && game_mode_current_us != 6) {
                vec.x = 260.53f;
                vec.y = 268.38f;
                vec.z = 100.0f;
                D_L01_001DFCA8 = 1;
                D_0016C580.unk_26 = 1;
                D_0016C580.unk_70 = *(vu0_q *)&vec;
            }
        }
        if (game_mode_in_cutscene() == 0) {
            if (v->cuboid_index2 != -1) {
                hero_teleport(level_cuboids_l01_us + (v->cuboid_index2 << 7) + 0x30, level_cuboids_l01_us + (v->cuboid_index2 << 7) + 0x70, 0, 1);
            }
            moby_set_state(o, 4, -1);
        }
        if (level_current_us != 0 || v->unk_09 == -1 || game_mode_in_cutscene() != 0) {
            goto chk;
        }
        f = 0;
        if (v->unk_09 != -1) {
            hero_item_grant(v->unk_09);
            objectives_refresh_all_us();
            if (v->unk_09 != 0x18) {
                message_show_from_table_us(v->unk_09, 0);
            }
            f = 1;
        }
        if (o->mission != 0xFF && (progress_flags_us[level_current_us][o->mission] & 0x80) == 0) {
            progress_flag_set(o->mission);
            f = 1;
        }
        if (v->cb != 0) {
            if (*(u32 *)&v->cc & 0xFFFF0000) {
                if (v->cuboid_index2 != -1) {
                    checkpoint_save(level_cuboids_l01_us + (v->cuboid_index2 << 7) + 0x30, level_cuboids_l01_us + (v->cuboid_index2 << 7) + 0x70);
                } else {
                    checkpoint_save((u8 *)&o->position, &o->rotation);
                }
            }
        }
        if (v->cc != -1) {
            if (v->unk_39 == 0) {
                request_level_change_us(v->cc, 1);
            } else {
                game_mode_current_us = 3;
                game_mode_requested_us = -2;
                func_0039BEC0_00329D10(6, 2, 1, v->cc, 0);
            }
        } else if (f != 0 || v->bf != 0) {
            autosave_request_us(0, -1);
        }
    chk:
        if (o->state != 4) {
            break;
        }
    case 4:
        level_occlusion_mode_us = D_L01_001E1900_00329D10;
        g = 0;
        if (v->unk_09 != -1) {
            hero_item_grant(v->unk_09);
            objectives_refresh_all_us();
            message_show_from_table_us(v->unk_09, 0);
            if (v->message_index != -1) {
                hero_item_grant(v->message_index);
                objectives_refresh_all_us();
                message_show_from_table_us(v->message_index, 1);
            }
            g = 1;
        }
        if (o->mission != 0xFF && (progress_flags_us[level_current_us][o->mission] & 0x80) == 0) {
            progress_flag_set(o->mission);
            g = 1;
        }
        if (v->unk_10 != 0) {
            if (level_current_us == 0x13) {
                story_flags_us[0x82] |= 1;
                objectives_refresh_all_us();
            } else if (level_current_us == 0x11) {
                if (item_owned_us[0x22] == 0) {
                    item_owned_us[0x22] = 1;
                    D_00142D62[0] = 1;
                    objectives_refresh_all_us();
                    message_slot_show(0, 0xF, 0x14EB, 0xB4, 0, 0, 0);
                }
            } else if (level_current_us == 7) {
                if (item_owned_1e_us[0] == 0) {
                    item_give(0x1E);
                    message_slot_show(0, 0xF, 0xAF0, 0xB4, 0, 0, 0);
                }
            } else {
                D_0014275C[0] = 1;
            }
            g = 1;
        }
        if (v->cb > 0 && (*(u32 *)&v->cc & 0xFFFF0000)) {
            if (v->cuboid_index2 != -1) {
                checkpoint_save(level_cuboids_l01_us + (v->cuboid_index2 << 7) + 0x30, level_cuboids_l01_us + (v->cuboid_index2 << 7) + 0x70);
            } else {
                checkpoint_save(hero_position_us, hero_position_us + 0x10);
            }
        }
        for (i = 0; i < 4; i++) {
            if (v->unk_20[i] >= 0) {
                moby_set_triggered(moby_array_base_veldin_us + (v->unk_20[i] << 8), 1);
            }
        }
        if (level_current_us == 0x16) {
            if (v->unk_20[0] >= 0) {
                vt = class_vtable_get_kind0(0x19E1, 0x6C);
                vt->unk_24(0, 0);
                vt->unk_44(1);
                progress_flags_us[0x16][2] = 0x80;
                D_L01_001DFF02 = 0x80;
                x = ((level_current_us & 0x1F) << 11) | 0x64;
                story_flags_us[0x72] = x;
                story_flags_us[0x71] = x >> 8;
            }
        }
        if (v->cc != -1) {
            if (level_current_us == 0xA && v->unk_08 == 0) {
                level_chunk_load(1, 0);
            } else if (v->cc == level_current_us) {
                if (level_chunk_current_us[3] > 0) {
                    level_chunk_load(1 - level_chunk_current_us[0], 0);
                } else {
                    goto lab_a40;
                }
            } else {
            lab_a40:
                if (v->unk_39 == 0) {
                    request_level_change_us(v->cc, 1);
                } else {
                    game_mode_current_us = 3;
                    game_mode_requested_us = -2;
                    func_0039BEC0_00329D10(6, 2, 1, v->cc, 0);
                }
            }
        } else if (g != 0 || v->bf != 0) {
            if (v->cb != v->cc) {
                autosave_request_us(0, -1);
            }
        }
        if (v->moby_index != -1) {
            e = (CutsceneTriggerWokenMoby *)(moby_array_base_veldin_us + (v->moby_index << 8));
            moby_set_triggered(e, 1);
            e->unk_34 &= ~2;
            e->unk_30 = 0xFF;
            e->unk_64((u8 *)e);
        }
        if (v->b3a != 0) {
            vec_scale_us(&vec, &hero_us, 3.0f);
            vec_add_ab(&vec, &vec, &hero_us.pos.x);
            vec.z += 0.5f;
            vec.z = raycast_down_height_us(&vec, 0, 0, 0.5f);
            if (fabs_asm(hero_us.pos.z - vec.z) > 0.3f) {
                return;
            }
            hero_move_to(&vec, 1, hero_us.rot.z);
        }
        if (v->b3b != 0 && o->prev_state == 3) {
            func_0039BEC0_00329D10(5, 1, 6, 0, 0);
        }
        moby_remove_us(o);
        break;
    }
}
/* localdecomp:end func_L01_00329D10 */
