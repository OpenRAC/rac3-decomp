#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/challenge_hud_update.h"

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

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);
extern s32 challenge_round_enemy_total(u8 *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void challenge_hud_update(u8 *, u8 *);
extern s32 challenge_tracked_moby_head;

/* localdecomp:start func_L01_003B4D80 */
extern s32 libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_text(s32, char *);
extern s32 challenge_has_extra_hud(void *a, u8 *b);
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40_003B4D80, 16");
extern char challenge_hud_empty_text[];
extern char challenge_hud_clock_format[];
extern char challenge_hud_zero_text[];
extern char challenge_hud_count_format[];
extern char challenge_hud_clock_text[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E2130, 4");
extern char challenge_hud_count_text[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E2170, 4");
extern s32 moby_group_total;
__asm__(".extern D_L01_001E0058, 4");
extern s16 *moby_groups[];
extern u8 *moby_array_003B4D80;
__asm__(".extern D_L01_001E001C_003B4D80, 16");

/* Refreshes a timed round's HUD: writes the time left as minutes and seconds, rounding up, and
   on level 26 also the remaining count (total minus done) of the member that spawns class
   0x1D75. */
void challenge_hud_update(u8 *moby, u8 *vars) {
    s32 time_limit;
    s32 frames_left;
    s32 minutes;
    s32 seconds;
    s32 remaining;
    u8 *node;
    u8 *node_vars;
    s16 *member;

    time_limit = *(s32 *)(vars + 0x24);
    if (time_limit == 0) {
        return;
    }
    frames_left = time_limit * 50 - (frame_counter - *(s32 *)(*(u8 **)(*(u8 **)(vars + 8) + 0x68) + 0x60));
    if (frames_left < 0) {
        frames_left = 0;
    }
    seconds = frames_left / 50 % 60;
    minutes = frames_left / 3000;
    if (frames_left % 50 != 0) {
        seconds++;
        if (seconds >= 60) {
            minutes++;
            seconds = 0;
        }
    }
    libc_sprintf(challenge_hud_clock_text, challenge_hud_clock_format, minutes < 10 ? challenge_hud_zero_text : challenge_hud_empty_text, minutes,
                  seconds < 10 ? challenge_hud_zero_text : challenge_hud_empty_text, seconds);
    gui_element_set_text(0x140004, challenge_hud_clock_text);
    if (challenge_has_extra_hud(moby, vars) == 0) {
        return;
    }
    if ((u8 *)challenge_tracked_moby_head != 0) {
        remaining = 0;
        for (node = (u8 *)challenge_tracked_moby_head; node != 0; node = *(u8 **)(node_vars + 0x58)) {
            node_vars = *(u8 **)(node + 0x68);
            if (*(s32 *)node_vars == 0x1D75) {
                remaining = *(s32 *)(node_vars + 0xC0) - *(s32 *)(node_vars + 0xC4);
                break;
            }
        }
        libc_sprintf(challenge_hud_count_text, challenge_hud_count_format, remaining);
        gui_element_set_text(0x140007, challenge_hud_count_text);
    } else {
        if (*(s32 *)(vars + 0xC) != -1) {
            remaining = 0;
            for (member = moby_groups[*(s32 *)(vars + 0xC)]; (*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[*(s32 *)(vars + 0xC)]); member++) {
                node = moby_array_003B4D80 + ((*(u16 *)member & 0x7FFF) << 8);
                if (node == 0) break;
                node_vars = *(u8 **)(node + 0x68);
                if (*(s32 *)node_vars == 0x1D75) {
                    remaining = *(s32 *)(node_vars + 0xC0) - *(s32 *)(node_vars + 0xC4);
                    break;
                }
            }
            libc_sprintf(challenge_hud_count_text, challenge_hud_count_format, remaining);
            gui_element_set_text(0x140007, challenge_hud_count_text);
        } else {
            gui_element_set_text(0x140007, challenge_hud_zero_text);
        }
    }
}
/* localdecomp:end func_L01_003B4D80 */
