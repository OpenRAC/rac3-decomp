#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/challenge_hud_update.h"
#include "pvars/levels.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void challenge_hud_update(struct Moby *, struct Challenge2Vars *);
extern s32 challenge_tracked_moby_head;

/* localdecomp:start func_L01_003B4D80 */
extern s32 libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_text(s32, char *);
extern s32 challenge_has_extra_hud(void *a, struct Challenge2Vars *b);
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
extern u8 *moby_array;


__asm__(".extern D_L01_001E001C_003B4D80, 16");

/* Refreshes a timed round's HUD: writes the time left as minutes and seconds, rounding up, and
   on level 26 also the remaining count (total minus done) of the member that spawns class
   0x1D75. */
void challenge_hud_update(struct Moby *moby, struct Challenge2Vars *vars) {
    s32 time_limit;
    s32 frames_left;
    s32 minutes;
    s32 seconds;
    s32 remaining;
    struct Moby *node;
    struct ChallengeHudNodeVars *node_vars;
    s16 *member;

    time_limit = vars->time_limit;
    if (time_limit == 0) {
        return;
    }
    frames_left = time_limit * 50 - (frame_counter - ((ChallengeHudUpdateVars *)((struct Moby *)*(u8 **)&vars->unk_04[4])->pvar)->unk_60);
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
    if (challenge_tracked_moby_head != 0) {
        remaining = 0;
        for (node = (struct Moby *)challenge_tracked_moby_head; node != 0; node = node_vars->node) {
            node_vars = node->pvar;
            if (node_vars->unk_00 == 0x1D75) {
                remaining = node_vars->unk_C0 - node_vars->unk_C4;
                break;
            }
        }
        libc_sprintf(challenge_hud_count_text, challenge_hud_count_format, remaining);
        gui_element_set_text(0x140007, challenge_hud_count_text);
    } else {
        if (vars->moby_group_index != -1) {
            remaining = 0;
            for (member = moby_groups[vars->moby_group_index]; (vars->moby_group_index & 0xFF) != 0xFF && vars->moby_group_index <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[vars->moby_group_index]); member++) {
                node = (struct Moby *)(moby_array + ((*(u16 *)member & 0x7FFF) << 8));
                if (node == 0) break;
                node_vars = node->pvar;
                if (node_vars->unk_00 == 0x1D75) {
                    remaining = node_vars->unk_C0 - node_vars->unk_C4;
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
