#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/gameplay/challenge_start.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} MissionResultMoby;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} EnemySpawnerCounts;
typedef struct {
    u8 pad0[0x68];
    EnemySpawnerCounts *p68;
} EnemySpawnerMoby;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } PoolMobyClass;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } PoolMobySourceVars;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; PoolMobyClass *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; PoolMobySourceVars *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} PoolMoby;
typedef struct { f32 f0; s16 h4; } PoolMobyHealth;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } PoolMobyTint;
typedef struct { u8 p0[8]; void *w8; } PoolMobyOwnerLink;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

/* declared by functions of L01_003B2688.c, which this file was cut from */
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B2AA0 */
typedef struct {
    u8 pad0[0x14];
    void (*f14)(s32);
    u8 pad18[4];
    s32 (*f1C)(void);
    u8 pad20[4];
    void (*f24)(s32, s32);
    void (*f28)(s32);
    void (*f2C)(void *, f32);
} ChallengeSceneInterface;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[4];
    s32 w18;
    u8 pad1C[0x2C - 0x1C];
    f32 f2C;
    s32 w30;
    s32 w34;
    s32 w38;
    u8 pad3C[4];
    s32 w40;
    u8 pad44[4];
    s32 w48;
    u8 pad4C[4];
    u8 b50;
    u8 pad51[0x5C - 0x51];
    s32 w5C;
    s32 w60;
} ChallengeStartVars;
typedef struct {
    u8 pad0[0x25C4];
    s32 state;
} ChallengeStartHeroView;
extern ChallengeStartHeroView hero;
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
extern void moby_set_state(s32, s32, s32);
extern void hero_change_state(s32, s32);
extern void challenge_teleport_hero(u8 *);
extern s32 hero_move_to_status(void);
extern void hero_change_to_idle(s32);
extern void challenge_round_start(u8 *);
extern void music_request_track(s32, s32);

/* Starts the challenge from its terminal: records the start frame, then either requests a level
   change or runs the class 0x19E1 scene, moves the hero, and activates the first round. */
void challenge_start(void *moby, void *vars) {
    u8 *terminal = moby;
    ChallengeStartVars *terminal_vars = vars;
    ChallengeSceneInterface *iface = class_vtable_get_kind0(0x19E1, 0x6C);
    s32 not_yet_done;

    terminal_vars->w60 = frame_counter;
    if (terminal_vars->w5C != -1 && !(progress_flags[terminal_vars->w5C + level_current * 16] & 0x80)) {
        not_yet_done = 1;
    } else {
        not_yet_done = 0;
    }
    if (terminal_vars->w30 != 0) {
        if (terminal_vars->b50 != 0) {
            if (terminal_vars->b50 != 0xFF) {
                if (terminal_vars->w40 != 0) {
                    u32 t = (terminal_vars->w40 & 0x7FF) | ((terminal_vars->b50 & 0x1F) << 11);
                    story_flags[0x72] = t;
                    story_flags[0x71] = t >> 8;
                }
                request_level_change(terminal_vars->b50, 1);
            } else {
                request_level_change(-1, 1);
            }
            return;
        }
        iface->f24(terminal_vars->w34, not_yet_done);
        moby_set_state((s32)terminal, 0xB, -1);
        if (terminal_vars->w10 == -1 || not_yet_done) {
            if (hero.state != 0xB0) {
                iface->f28(not_yet_done);
                if (not_yet_done || terminal_vars->f2C != 0.0f) {
                    iface->f2C(&hero, -100.0f);
                } else if (terminal_vars->f2C == 0.0f) {
                    hero_change_state(0, 1);
                }
            }
        }
    } else {
        if (iface->f1C()) {
            iface->f24(-2, not_yet_done);
            if (terminal_vars->w10 == -1 || not_yet_done) {
                if (hero.state != 0xB0) {
                    iface->f28(not_yet_done);
                    iface->f2C(0, -100.0f);
                }
            }
        }
        if (not_yet_done) {
            moby_set_state((s32)terminal, 5, -1);
        } else {
            moby_set_state((s32)terminal, 7, -1);
        }
    }
    if (terminal_vars->w10 != -1 && !not_yet_done) {
        iface->f14(terminal_vars->w38);
        challenge_teleport_hero(terminal);
        if (terminal_vars->w30 != 0) {
            if (iface->f1C()) {
                if (terminal_vars->f2C != 0.0f) {
                    iface->f2C(&hero, -100.0f);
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
    if (terminal_vars->w30 == 0) {
        challenge_round_start(moby_array + (terminal_vars->w18 << 8));
    }
    if (terminal_vars->w48 != -1) {
        music_request_track(terminal_vars->w48, -1);
    }
}
/* localdecomp:end func_L01_003B2AA0 */
