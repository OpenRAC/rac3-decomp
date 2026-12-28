#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"

void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L03_003A0B78 */
/* localdecomp:start func_L03_003A0B78 */
extern struct Hero D_001A4BE0_003A0B78;
extern s32 hero_volume_table_us[];
extern s32 message_slot0_owner_us[];
extern s32 hero_moby[];
extern s32 D_001DFA1C_sda;
extern s32 D_001DE430_sda; __asm__(".extern D_001DE430_sda, 4");
extern char *hero_pad_us;
extern u8 D_00142765[];
extern u32 D_00142C1C[];

extern s32 timer_tick_short_us(void *);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void moby_volume_table_build(void *, void *);
extern s32 game_mode_in_cutscene(void);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void objectives_refresh_all_us(void);
extern void moby_set_triggered(void *, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern f32 rand_angle_us(void);
extern void hero_move_to(void *, s32, f32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void teleport_ring_effect_us(void *);
extern void hero_alpha_step(s32);
extern void teleport_hero_sparks(void *, void *);
extern s32 hero_move_to_status(void);
extern void hero_change_state_us(s32, s32);
extern void teleport_hero_to(void *, int);
extern s32 class_sound_play(s32, s32, s32, s32);

/* Update for a teleporter pad, its color pulsing. The hero stands on it and confirms the prompt;
   spark rings and a fade dissolve him, then he is moved to the linked exit moby. A missing
   progress flag instead has the pad activate another moby. */
void teleporter_pad_update_us(struct Moby *moby) {
    struct TeleporterPadL03Vars *p = moby->pvar;
    f32 f;
    if (timer_tick_short_us(&p->timer) != 0) {
        p->timer = 60;
    }
    f = fast_sin_us((f32)p->timer * 6.2831855f / 60.0f);
    moby->glow_color = colour_lerp_us(0x80B0B0B0, 0x80505050, f * 0.5f + 0.5f);
    switch (moby->state) {
    case 0:
        moby_volume_table_build((void *)hero_moby[0], hero_volume_table_us);
        moby_set_state((s32)moby, 2, -1);
        break;
    case 1:
        break;
    case 2:
        if (D_001A4BE0_003A0B78.ground_frames != 0 && D_001A4BE0_003A0B78.ground_moby == moby) {
            if (game_mode_in_cutscene() == 0) {
                moby_set_state((s32)moby, 3, -1);
            }
        }
        break;
    case 3:
        message_slot_show(0, 12, 0xA27, 1, 0, 0, 0);
        if (D_001A4BE0_003A0B78.ground_frames == 0 || D_001A4BE0_003A0B78.ground_moby != moby) {
            moby_set_state((s32)moby, 2, -1);
        }
        if (message_slot0_owner_us[0] == 12) {
            struct Pad *s = hero_pad_us;
            if (s->pressed & 0x10) {
                D_00142765[0] = 1;
                objectives_refresh_all_us();
                if ((D_00142C1C[0] & 0x40000000) == 0) {
                    struct Moby *r = (char *)D_001DFA1C_sda + (p->moby_index2 << 8);
                    moby_set_triggered(r, 1);
                    r->update_dist = 0xFF;
                    (*(void (**)(char *))(&r->update))(r);
                    moby_set_state((s32)moby, 2, -1);
                } else {
                    f32 g;
                    f32 one = 1.0f;
                    moby_play_sound_us(0, 0, moby);
                    D_001A4BE0_003A0B78.body_moby->mode_flags |= 0x2000;
                    g = rand_angle_us();
                    p->angle = g;
                    p->unk_14 = DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME;
                    p->unk_1C = 0.8f;
                    p->unk_20 = 0.8f;
                    p->full = one;
                    p->unk_10 = 0.3f;
                    hero_move_to(&moby->position, 0, moby->rotation.z);
                    ball_damage_pushed((u8 *)moby, &moby->position, 0x10000, 0, 1, 0, 1.5f, 20.0f, one);
                    moby_set_state((s32)moby, 4, -1);
                }
            }
        }
        break;
    case 4:
        teleport_ring_effect_us(moby);
        hero_alpha_step(-1);
        teleport_hero_sparks(moby, &D_001DE430_sda);
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
        if (hero_move_to_status() == 2) {
            hero_change_state_us(0x74, 1);
            moby_set_state((s32)moby, 5, -1);
        }
        break;
    case 5: {
        char *q;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
        q = (s8 *)D_001A4BE0_003A0B78.body_moby;
        if ((u8)q[0x23] >= 0xD) {
            hero_alpha_step(-1);
            teleport_hero_sparks(moby, &D_001DE430_sda);
            teleport_ring_effect_us(moby);
        } else {
            char *w;
            *(&D_001A4BE0_003A0B78.look_cam_ready) = 1;
            w = (char *)D_001DFA1C_sda + (p->moby_index << 8);
            teleport_hero_to(w, 1);
            class_sound_play(1, 0, (s32)w, 0x19CD);
            moby_set_state((s32)moby, 2, -1);
        }
        break;
    }
    }
}
/* localdecomp:end func_L03_003A0B78 */
