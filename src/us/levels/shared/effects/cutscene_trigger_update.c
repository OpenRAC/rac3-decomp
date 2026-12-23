#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0032A168 (src/levels/shared/L01_00329AD0.c). */
#include "common.h"
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern u8 *moby_array_base_veldin_us;
extern u8 *level_cuboids_l01_us;
#include "vu0.h"
extern u8 *moby_array_base_veldin_us;
#include "vu0.h"
extern u8 *moby_array_base_veldin_us;

/* localdecomp:start func_L01_00329D10 */
extern s32 level_current_us;
#include "vu0.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 b8;
    s8 c9;
    u8 ba;
    s8 cb;
    s8 cc;
    u8 bd;
    u8 pe;
    u8 bf;
    s32 w10;
    s32 w14;
    u8 p18[8];
    s32 w20[4];
    s32 w30;
    s32 w34;
    s8 c38;
    u8 b39;
    u8 b3a;
    u8 b3b;
} CutsceneTriggerVars;

typedef struct {
    u8 p0[0x20];
    u8 b20;
    u8 p21[0x47];
    CutsceneTriggerVars *vars;
    u8 p6c[0x28];
    u8 b94;
    u8 p95[0x1B];
    u8 bb0;
    u8 pb1[0xB];
    u8 bbc;
} CutsceneTriggerMoby;

typedef struct {
    u8 p0[0x80];
    f32 x80;
    f32 y84;
    f32 z88;
    u8 p8c[0xC];
    f32 f98;
    u8 p9c[0x25C4 - 0x9C];
    s32 w25C4;
    u8 p25C8[0x2850 - 0x25C8];
    s32 w2850;
} CutsceneTriggerHeroView;

typedef struct {
    u8 p0[0x26];
    s16 h26;
    u8 p28[0x48];
    vu0_q q70;
} G_32A168;

typedef struct {
    u8 p0[0x24];
    void (*f24)(s32, s32);
    u8 p28[0x1C];
    void (*f44)(s32);
} CutsceneTriggerClassCallbacks;

typedef struct {
    u8 p0[0x30];
    u8 b30;
    u8 p31[3];
    u16 h34;
    u8 p36[0x2E];
    void (*f64)(u8 *);
} CutsceneTriggerWokenMoby;

extern u8 item_owned_flags_us[8];
__asm__(".extern D_001D5530, 16");
extern u8 progress_flags_us[][16];
extern u8 *hero_pad_us;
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
extern u8 D_001BBDA2;
extern u8 D_L01_001DFF02;
extern u32 popup_seen_bits_us[];
extern u8 popup_queue_us[];
extern s32 level_chunk_current_us[];
extern s16 **cutscene_level_scene_lists_us[];
extern CutsceneTriggerHeroView hero_us;
extern G_32A168 D_0016C580;
extern u8 hero_position_us[];

extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern void func_003BD360(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0038E2E8(void *, s32);
extern s32 func_0038E440(void *);
extern void scene_start_fade_begin_us(void);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void hero_item_grant(s32);
extern void func_00399F90(void);
extern void message_show_from_table_us(s32, s32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern void func_0038E5B8(s32, s32);
extern void func_0039BEC0_00329D10(s32, s32, s32, s32, s32);
extern void func_00399C90(s32, s32);
extern void level_chunk_load(s32, s32);
extern CutsceneTriggerClassCallbacks *class_vtable_get_kind0(s32, s32);
extern void item_give(s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void hero_move_to(void *, s32, f32);

void cutscene_trigger_update(CutsceneTriggerMoby *o) {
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

    v = o->vars;
    if (level_current_us == 0x11 && o->b20 == 0 && v->w10 != 0 && (progress_flags_us[level_current_us][o->bb0] & 0x80)) {
        for (i = 0; i < 4; i++) {
            if (v->w20[i] >= 0) {
                moby_set_triggered(moby_array_base_veldin_us + (v->w20[i] << 8), 1);
            }
        }
        func_003BD360(o);
        return;
    }
    if (D_L01_001DFBC0_00329D10 <= 0) {
        return;
    }
    switch (o->b20) {
    case 0:
        if (v->c9 != -1 && item_owned_flags_us[v->c9] != 0) {
            func_003BD360(o);
            return;
        }
        if (o->bb0 != 0xFF && (progress_flags_us[level_current_us][o->bb0] & 0x80)) {
            func_003BD360(o);
            return;
        }
        moby_set_state(o, 1, -1);
    case 1:
        if (v->ba == 0 && moby_is_triggered(o) == 0 && o->bbc == 0) {
            return;
        }
        v->ba = 1;
        moby_set_state(o, 2, -1);
    case 2:
        if (v->w14 != 0) {
            if (gravity_boots_owned_us[0] == 0) {
                return;
            }
            if (D_0014275D[0] == 0) {
                return;
            }
            if (level_current_us == 0xD) {
                if ((*(s32 *)(hero_pad_us + 0x1A4) & 0x10) == 0) {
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
        if (hero_us.w25C4 == 0x1C) {
            return;
        }
        if (hero_us.w25C4 == 0x31) {
            return;
        }
        if (hero_us.w2850 <= 0) {
            return;
        }
        if (game_mode_current_us != 0) {
            return;
        }
        if (v->w0 != -1 && func_0037E0F0(&hero_us.x80, v->w0, 0) == 0) {
            return;
        }
        ok = 1;
        D_L01_001E1900_00329D10 = level_occlusion_mode_us;
        id = -1;
        if (cutscene_level_scene_lists_us[level_current_us] != 0 && cutscene_level_scene_lists_us[level_current_us][v->b8] != 0) {
            for (j = 0; cutscene_level_scene_lists_us[level_current_us][v->b8][j] != -1; j++) {
                id = cutscene_level_scene_lists_us[level_current_us][v->b8][j];
                if (v->bd == 0 && (v->w34 == -1 || (progress_flags_us[level_current_us][v->w34] & 0x80)) &&
                    (popup_seen_bits_us[(u32)id >> 2] & (1 << (id & 0x1F)))) {
                    continue;
                }
                if (func_0038E2E8(popup_queue_us, id) == 0 && j == 0) {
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
        func_0038E440(popup_queue_us);
        if (D_L01_001DFBC0_00329D10 < 5 || screen_fade_level_us >= 0.83f) {
            screen_fade_level_us = 1.5f;
            scene_start_fade_begin_us();
        }
        moby_set_state(o, 3, -1);
        break;
    case 3:
        if (level_current_us == 3 && v->b8 == 0) {
            level_occlusion_mode_us = 0;
        }
        if (level_current_us == 0xA && (u32)(cutscene_playing_id_us[0] - 5) < 2) {
            level_occlusion_mode_us = 0;
        }
        if (game_mode_current_us != 2) {
            if (D_L01_001DFBC0_00329D10 < 300 && screen_fade_level_us > 0.7f) {
                screen_fade_level_us = 1.5f;
            }
            if (v->w14 != 0 && level_current_us == 0xD && game_mode_requested_us != 6 && game_mode_current_us != 6) {
                vec.x = 260.53f;
                vec.y = 268.38f;
                vec.z = 100.0f;
                D_L01_001DFCA8 = 1;
                D_0016C580.h26 = 1;
                D_0016C580.q70 = *(vu0_q *)&vec;
            }
        }
        if (game_mode_in_cutscene() == 0) {
            if (v->w4 != -1) {
                hero_teleport(level_cuboids_l01_us + (v->w4 << 7) + 0x30, level_cuboids_l01_us + (v->w4 << 7) + 0x70, 0, 1);
            }
            moby_set_state(o, 4, -1);
        }
        if (level_current_us != 0 || v->c9 == -1 || game_mode_in_cutscene() != 0) {
            goto chk;
        }
        f = 0;
        if (v->c9 != -1) {
            hero_item_grant(v->c9);
            func_00399F90();
            if (v->c9 != 0x18) {
                message_show_from_table_us(v->c9, 0);
            }
            f = 1;
        }
        if (o->bb0 != 0xFF && (progress_flags_us[level_current_us][o->bb0] & 0x80) == 0) {
            progress_flag_set(o->bb0);
            f = 1;
        }
        if (v->cb != 0) {
            if (*(u32 *)((u8 *)v + 0xC) & 0xFFFF0000) {
                if (v->w4 != -1) {
                    checkpoint_save(level_cuboids_l01_us + (v->w4 << 7) + 0x30, level_cuboids_l01_us + (v->w4 << 7) + 0x70);
                } else {
                    checkpoint_save((u8 *)o + 0x10, (u8 *)o + 0xF0);
                }
            }
        }
        if (v->cc != -1) {
            if (v->b39 == 0) {
                func_0038E5B8(v->cc, 1);
            } else {
                game_mode_current_us = 3;
                game_mode_requested_us = -2;
                func_0039BEC0_00329D10(6, 2, 1, v->cc, 0);
            }
        } else if (f != 0 || v->bf != 0) {
            func_00399C90(0, -1);
        }
    chk:
        if (o->b20 != 4) {
            break;
        }
    case 4:
        level_occlusion_mode_us = D_L01_001E1900_00329D10;
        g = 0;
        if (v->c9 != -1) {
            hero_item_grant(v->c9);
            func_00399F90();
            message_show_from_table_us(v->c9, 0);
            if (v->c38 != -1) {
                hero_item_grant(v->c38);
                func_00399F90();
                message_show_from_table_us(v->c38, 1);
            }
            g = 1;
        }
        if (o->bb0 != 0xFF && (progress_flags_us[level_current_us][o->bb0] & 0x80) == 0) {
            progress_flag_set(o->bb0);
            g = 1;
        }
        if (v->w10 != 0) {
            if (level_current_us == 0x13) {
                story_flags_us[0x82] |= 1;
                func_00399F90();
            } else if (level_current_us == 0x11) {
                if (item_owned_us[0x22] == 0) {
                    item_owned_us[0x22] = 1;
                    D_00142D62[0] = 1;
                    func_00399F90();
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
        if (v->cb > 0 && (*(u32 *)((u8 *)v + 0xC) & 0xFFFF0000)) {
            if (v->w4 != -1) {
                checkpoint_save(level_cuboids_l01_us + (v->w4 << 7) + 0x30, level_cuboids_l01_us + (v->w4 << 7) + 0x70);
            } else {
                checkpoint_save(hero_position_us, hero_position_us + 0x10);
            }
        }
        for (i = 0; i < 4; i++) {
            if (v->w20[i] >= 0) {
                moby_set_triggered(moby_array_base_veldin_us + (v->w20[i] << 8), 1);
            }
        }
        if (level_current_us == 0x16) {
            if (v->w20[0] >= 0) {
                vt = class_vtable_get_kind0(0x19E1, 0x6C);
                vt->f24(0, 0);
                vt->f44(1);
                progress_flags_us[0x16][2] = 0x80;
                D_L01_001DFF02 = 0x80;
                x = ((level_current_us & 0x1F) << 11) | 0x64;
                story_flags_us[0x72] = x;
                story_flags_us[0x71] = x >> 8;
            }
        }
        if (v->cc != -1) {
            if (level_current_us == 0xA && v->b8 == 0) {
                level_chunk_load(1, 0);
            } else if (v->cc == level_current_us) {
                if (level_chunk_current_us[3] > 0) {
                    level_chunk_load(1 - level_chunk_current_us[0], 0);
                } else {
                    goto lab_a40;
                }
            } else {
            lab_a40:
                if (v->b39 == 0) {
                    func_0038E5B8(v->cc, 1);
                } else {
                    game_mode_current_us = 3;
                    game_mode_requested_us = -2;
                    func_0039BEC0_00329D10(6, 2, 1, v->cc, 0);
                }
            }
        } else if (g != 0 || v->bf != 0) {
            if (v->cb != v->cc) {
                func_00399C90(0, -1);
            }
        }
        if (v->w30 != -1) {
            e = (CutsceneTriggerWokenMoby *)(moby_array_base_veldin_us + (v->w30 << 8));
            moby_set_triggered(e, 1);
            e->h34 &= ~2;
            e->b30 = 0xFF;
            e->f64((u8 *)e);
        }
        if (v->b3a != 0) {
            func_003886E8(&vec, &hero_us, 3.0f);
            vec_add_ab(&vec, &vec, &hero_us.x80);
            vec.z += 0.5f;
            vec.z = func_003BE7F0(&vec, 0, 0, 0.5f);
            if (fabs_asm(hero_us.z88 - vec.z) > 0.3f) {
                return;
            }
            hero_move_to(&vec, 1, hero_us.f98);
        }
        if (v->b3b != 0 && o->b94 == 3) {
            func_0039BEC0_00329D10(5, 1, 6, 0, 0);
        }
        func_003BD360(o);
        break;
    }
}
/* localdecomp:end func_L01_00329D10 */
