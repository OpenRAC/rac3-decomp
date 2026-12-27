#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/gameplay/challenge_start.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

/* declared by functions of L01_003B2688.c, which this file was cut from */
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B2AA0 */
typedef struct {
    u8 pad0[0x14];
    void (*unk_14)(s32);
    u8 pad18[4];
    s32 (*unk_1C)(void);
    u8 pad20[4];
    void (*unk_24)(s32, s32);
    void (*unk_28)(s32);
    void (*unk_2C)(void *, f32);
} ChallengeSceneInterface;
typedef struct {
    u8 pad0[0x10];
    s32 unk_10;
    u8 pad14[4];
    s32 moby_index;
    u8 pad1C[0x2C - 0x1C];
    f32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    u8 pad3C[4];
    s32 unk_40;
    u8 pad44[4];
    s32 track;
    u8 pad4C[4];
    u8 level;
    u8 pad51[0x5C - 0x51];
    s32 unk_5C;
    s32 unk_60;
} ChallengeStartVars;
extern struct Hero hero;
extern s32 frame_counter __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DFB40, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 progress_flags[];
__asm__(".extern D_001BBC40, 16");
extern u8 story_flags[];
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C_003B2AA0, 16");
extern void *class_vtable_get_kind0(s32, s32);
extern void request_level_change(s32, s32);
extern void hero_change_state(s32, s32);
extern void challenge_teleport_hero(u8 *);
extern s32 hero_move_to_status(void);
extern void hero_change_to_idle(s32);
extern void challenge_round_start(u8 *);
extern void music_request_track(s32, s32);

/* Starts the challenge from its terminal: records the start frame, then either requests a level
   change or runs the class 0x19E1 scene, moves the hero, and activates the first round. */
void challenge_start(struct Moby *moby, void *vars) {
    u8 *terminal = moby;
    ChallengeStartVars *terminal_vars = vars;
    ChallengeSceneInterface *iface = class_vtable_get_kind0(0x19E1, 0x6C);
    s32 not_yet_done;

    terminal_vars->unk_60 = frame_counter;
    if (terminal_vars->unk_5C != -1 && !(progress_flags[terminal_vars->unk_5C + level_current * 16] & 0x80)) {
        not_yet_done = 1;
    } else {
        not_yet_done = 0;
    }
    if (terminal_vars->unk_30 != 0) {
        if (terminal_vars->level != 0) {
            if (terminal_vars->level != 0xFF) {
                if (terminal_vars->unk_40 != 0) {
                    u32 t = (terminal_vars->unk_40 & 0x7FF) | ((terminal_vars->level & 0x1F) << 11);
                    story_flags[0x72] = t;
                    story_flags[0x71] = t >> 8;
                }
                request_level_change(terminal_vars->level, 1);
            } else {
                request_level_change(-1, 1);
            }
            return;
        }
        iface->unk_24(terminal_vars->unk_34, not_yet_done);
        moby_set_state((s32)terminal, 0xB, -1);
        if (terminal_vars->unk_10 == -1 || not_yet_done) {
            if (hero.state != 0xB0) {
                iface->unk_28(not_yet_done);
                if (not_yet_done || terminal_vars->unk_2C != 0.0f) {
                    iface->unk_2C(&hero, -100.0f);
                } else if (terminal_vars->unk_2C == 0.0f) {
                    hero_change_state(0, 1);
                }
            }
        }
    } else {
        if (iface->unk_1C()) {
            iface->unk_24(-2, not_yet_done);
            if (terminal_vars->unk_10 == -1 || not_yet_done) {
                if (hero.state != 0xB0) {
                    iface->unk_28(not_yet_done);
                    iface->unk_2C(0, -100.0f);
                }
            }
        }
        if (not_yet_done) {
            moby_set_state((s32)terminal, 5, -1);
        } else {
            moby_set_state((s32)terminal, 7, -1);
        }
    }
    if (terminal_vars->unk_10 != -1 && !not_yet_done) {
        iface->unk_14(terminal_vars->unk_38);
        challenge_teleport_hero(terminal);
        if (terminal_vars->unk_30 != 0) {
            if (iface->unk_1C()) {
                if (terminal_vars->unk_2C != 0.0f) {
                    iface->unk_2C(&hero, -100.0f);
                }
            }
        }
    } else {
        if (hero.state != 0xB0) {
            if (!hero_move_to_status()) {
                hero_change_to_idle(0);
            }
        }
    }
    if (terminal_vars->unk_30 == 0) {
        challenge_round_start(moby_array + (terminal_vars->moby_index << 8));
    }
    if (terminal_vars->track != -1) {
        music_request_track(terminal_vars->track, -1);
    }
}
/* localdecomp:end func_L01_003B2AA0 */
