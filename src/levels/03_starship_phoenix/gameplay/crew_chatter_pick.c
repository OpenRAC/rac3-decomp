#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/crew_chatter_pick.h"

typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } SpeechStreamState;

/* declared by functions of L03_003AFC08.c, which this file was cut from */
extern int crew_present_mask_sda;

/* localdecomp:start func_L03_003B0810 */
typedef struct { char pad0[0x128]; int f128; int f12C; char pad130[0x190-0x130]; int f190[4]; int a1A0[1]; char p1A4[0x1E0-0x1A4]; int a1E0[1]; char p1E4[0x220-0x1E4]; int a220[1]; char p224[0x2A0-0x224]; int a2A0[1]; char p2A4[0x310-0x2A4]; int a310[1]; char p314[0x360-0x314]; int a360[1]; } CrewLineBankPvars;
typedef struct { char pad0[0x68]; CrewLineBankPvars *p; } CrewLinePickMoby;
extern s32 crew_present_mask_sda;
__asm__(".extern D_001DE858_sda, 4");
extern s32 crew_speaker_queue[1];
__asm__(".extern D_001DE830_sda, 4");
extern s32 crew_listener_queue[1];
__asm__(".extern D_001DE840_sda, 4");
extern u32 crew_last_main_speaker;
extern s32 crew_opening_line_ranges[][6];
extern s32 crew_followup_reply_masks[][6];
extern s32 crew_closing_line_masks[][5];
extern s32 crew_line_queues[][30];
extern s32 crew_answer_line_first[][2] __attribute__((section(".sdata")));
extern s32 crew_answer_line_last[][2] __attribute__((section(".sdata")));
extern s32 crew_main_followup_line_first[][2] __attribute__((section(".sdata")));
extern s32 crew_main_followup_line_last[][2] __attribute__((section(".sdata")));
extern s32 crew_main_closing_line_first[][2] __attribute__((section(".sdata")));
extern s32 crew_main_closing_line_last[][2] __attribute__((section(".sdata")));
extern s32 crew_followup_line_first[][2] __attribute__((section(".sdata")));
extern s32 crew_followup_line_last[][2] __attribute__((section(".sdata")));
extern s32 crew_closing_line_first[][2] __attribute__((section(".sdata")));
extern s32 crew_closing_line_last[][2] __attribute__((section(".sdata")));
extern f32 rand_range(f32, f32);
extern s32 pick_least_recent_in_set();
extern s32 pick_least_recent_in_range();

/* Chooses the next exchange: a speaker and a listener from the present characters, favoring
   those not used recently, and four unused lines for them. Stores the line ids at pvars+0x190
   and returns 1, or 0 if it found none. */
s32 crew_chatter_pick(CrewLinePickMoby *moby) {
    CrewLineBankPvars *pvars = moby->p;
    s32 main_count, i, n, speaker, listener, skip, t;
    s32 candidates[6];
    s32 picked[4];
    s32 replies[12];
    s32 reply_mask, lo, hi, A;
    s32 between_mains = 0;

    {
        s32 enabled = crew_present_mask_sda;
        s32 pair = enabled & 2;
        main_count = (enabled & 1) + (pair > 0);
    }
    if (main_count == 1 && rand_range(0.0f, 1.0f) < 0.3f || main_count == 2 && rand_range(0.0f, 1.0f) < 0.6f) {
        if (main_count == 2) {
            speaker = crew_last_main_speaker == 0;
        } else {
            speaker = 0 < (crew_present_mask_sda & 2);
        }
        crew_last_main_speaker = speaker;
        between_mains = 1;
    } else {
        n = 0;
        for (i = 0; i < 6; i++) {
            if ((crew_present_mask_sda >> i) & 1) {
                candidates[n++] = i;
            }
        }
        skip = rand_range(0.0f, 1.0f) < 0.35f;
        speaker = pick_least_recent_in_set(crew_speaker_queue, 4, candidates, n, skip);
        if (speaker == 4) {
            if (rand_range(0.0f, 1.0f) < 0.35f) {
                speaker = pick_least_recent_in_set(crew_speaker_queue, 4, candidates, n, 0);
            }
        }
    }
    pvars->f128 = speaker;
    n = 0;
    for (i = 0; i < 6; i++) {
        if (crew_opening_line_ranges[speaker][i] >= 0 && ((crew_present_mask_sda >> i) & 1)) {
            if (i >= 2 || rand_range(0.0f, 1.0f) < 0.7f) {
                candidates[n++] = i;
            }
        }
    }
    skip = rand_range(0.0f, 1.0f) < 0.6f;
    listener = pick_least_recent_in_set(crew_listener_queue, 6, candidates, n, skip);
    if (listener == -1) return 0;
    pvars->f12C = listener;
    if (between_mains) {
        picked[0] = pick_least_recent_in_range(crew_line_queues[speaker], 30, crew_opening_line_ranges[speaker][listener], crew_opening_line_ranges[speaker + 6][listener], 0);
    } else {
        picked[0] = crew_opening_line_ranges[speaker][listener];
    }
    if (picked[0] == -1) goto fail;
    lo = crew_answer_line_first[listener][0];
    hi = crew_answer_line_last[listener][0];
    t = 0;
    if (listener != 5 && rand_range(0.0f, 1.0f) < 0.25f) t = 1;
    picked[1] = pick_least_recent_in_range(crew_line_queues[listener], 30, lo, hi, t);
    if (picked[1] == -1) goto fail;
    if (between_mains) {
        A = crew_main_followup_line_first[speaker][0];
        hi = crew_main_followup_line_last[speaker][0];
    } else {
        A = crew_followup_line_first[speaker][0];
        hi = crew_followup_line_last[speaker][0];
    }
    picked[2] = pick_least_recent_in_range(crew_line_queues[speaker], 30, A, hi, 0);
    if (picked[2] == -1) goto fail;
    if (between_mains) {
        lo = crew_main_closing_line_first[listener][0];
        hi = crew_main_closing_line_last[listener][0];
        picked[3] = pick_least_recent_in_range(crew_line_queues[listener], 30, lo, hi, 0);
    } else {
        reply_mask = crew_followup_reply_masks[speaker][picked[2] - A];
        lo = crew_closing_line_first[listener][0];
        hi = crew_closing_line_last[listener][0];
        n = 0;
        for (i = 0; i <= hi - lo; i++) {
            if (crew_closing_line_masks[listener][i] & reply_mask) {
                replies[n++] = lo + i;
            }
        }
        picked[3] = pick_least_recent_in_set(crew_line_queues[listener], 30, replies, n, 0);
    }
    if (picked[3] == -1) {
    fail:
        return 0;
    }
    for (i = 0; i < 4; i++) {
        switch ((i & 1) ? pvars->f12C : pvars->f128) {
        case 0: pvars->f190[i] = pvars->a220[picked[i]]; break;
        case 1: pvars->f190[i] = pvars->a2A0[picked[i]]; break;
        case 2: pvars->f190[i] = pvars->a1A0[picked[i]]; break;
        case 3: pvars->f190[i] = pvars->a310[picked[i]]; break;
        case 4: pvars->f190[i] = pvars->a1E0[picked[i]]; break;
        case 5: pvars->f190[i] = pvars->a360[picked[i]]; break;
        }
    }
    return 1;
}
/* localdecomp:end func_L03_003B0810 */
