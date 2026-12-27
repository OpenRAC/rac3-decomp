#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/levels.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern void challenge_hud_update_us(u8 *, struct Challenge2Vars *);
extern s32 D_L01_001DE674_003B3580;

/* localdecomp:start func_L01_003B3580 */
extern s32 libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_text(s32, char *);
extern s32 challenge_has_extra_hud(void *a, struct Challenge2Vars *b);
extern s32 D_L01_001DFBC0_003B3580;
__asm__(".extern D_L01_001DFBC0_003B3580, 16");
extern char D_L01_001DE760_003B3580[];
extern char D_L01_001DE768_003B3580[];
extern char D_L01_001DE778_003B3580[];
extern char challenge_hud_count_format_us[];
extern char challenge_hud_clock_text_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E21B0, 4");
extern char challenge_hud_count_text_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E21F0, 4");
extern s32 moby_group_total_us;
__asm__(".extern D_L01_001E00D8, 4");
extern s16 *moby_groups_us[];
extern u8 *D_L01_001E009C_003B3580;


__asm__(".extern D_L01_001E009C_003B3580, 16");

/* Refreshes a timed round's HUD: writes the time left as minutes and seconds, rounding up, and on
   level 26 also the remaining count (total minus done) of the member that spawns class 0x1D75. */
void challenge_hud_update_us(u8 *a0, struct Challenge2Vars *a1) {
    s32 t;
    s32 rem;
    s32 mins;
    s32 secs;
    s32 diff;
    struct Moby *n;
    struct ChallengeHudNodeVars *s;
    s16 *q;

    t = a1->time_limit;
    if (t == 0) {
        return;
    }
    rem = t * 60 - (D_L01_001DFBC0_003B3580 - ((ChallengeHudUpdateVars *)((struct Moby *)*(u8 **)&a1->unk_04[4])->pvar)->unk_60);
    if (rem < 0) {
        rem = 0;
    }
    secs = rem / 60 % 60;
    mins = rem / 3600;
    if (rem % 60 != 0) {
        secs++;
        if (secs >= 60) {
            mins++;
            secs = 0;
        }
    }
    libc_sprintf(challenge_hud_clock_text_us, D_L01_001DE768_003B3580, mins < 10 ? D_L01_001DE778_003B3580 : D_L01_001DE760_003B3580, mins,
                  secs < 10 ? D_L01_001DE778_003B3580 : D_L01_001DE760_003B3580, secs);
    gui_element_set_text(0x140004, challenge_hud_clock_text_us);
    if (challenge_has_extra_hud(a0, a1) == 0) {
        return;
    }
    if (D_L01_001DE674_003B3580 != 0) {
        diff = 0;
        for (n = (struct Moby *)D_L01_001DE674_003B3580; n != 0; n = s->node) {
            s = n->pvar;
            if (s->unk_00 == 0x1D75) {
                diff = s->unk_C0 - s->unk_C4;
                break;
            }
        }
        libc_sprintf(challenge_hud_count_text_us, challenge_hud_count_format_us, diff);
        gui_element_set_text(0x140007, challenge_hud_count_text_us);
    } else {
        if (a1->moby_group_index != -1) {
            diff = 0;
            for (q = moby_groups_us[a1->moby_group_index]; (a1->moby_group_index & 0xFF) != 0xFF && a1->moby_group_index <= moby_group_total_us && q != 0 && (q[-1] >= 0 || q == moby_groups_us[a1->moby_group_index]); q++) {
                n = (struct Moby *)(D_L01_001E009C_003B3580 + ((*(u16 *)q & 0x7FFF) << 8));
                if (n == 0) break;
                s = n->pvar;
                if (s->unk_00 == 0x1D75) {
                    diff = s->unk_C0 - s->unk_C4;
                    break;
                }
            }
            libc_sprintf(challenge_hud_count_text_us, challenge_hud_count_format_us, diff);
            gui_element_set_text(0x140007, challenge_hud_count_text_us);
        } else {
            gui_element_set_text(0x140007, D_L01_001DE778_003B3580);
        }
    }
}
/* localdecomp:end func_L01_003B3580 */
