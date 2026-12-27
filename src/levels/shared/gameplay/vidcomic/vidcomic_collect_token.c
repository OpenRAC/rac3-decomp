#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L30_00357DD8 */
typedef struct {
    u8 pad[0x60];
    s32 token_bits[1];
} VidcomicTokenSave;

extern VidcomicTokenSave player_bolts;
extern void vidcomic_help_show_once(void *, s32);

/* Collects a token moby: a class 0x1B30 bundle counts as ten tokens, any other as one. Shows the
   matching help message the first time, records the token as collected and triggers the moby. */
void vidcomic_collect_token(struct Moby *controller, struct Moby *token) {
    struct VidcomicCollectTokenRecord *vars = controller->pvar;
    struct Vidcomic3Vars *token_vars = token->pvar;

    if (controller != 0 && token != 0) {
        if (token->oclass == 0x1B30) {
            ((void (*)(s32, s32))vidcomic_help_show_once)(0xC6B, 0x55);
            vidcomic_collect_token_bundle(controller, token);
        } else {
            s32 token_id;
            s32 bit;

            ((void (*)(s32, s32))vidcomic_help_show_once)(0xC6A, 0x54);
            token_id = token_vars->token_id;
            bit = token_id % 32;
            if (((player_bolts.token_bits[token_id >> 5] >> bit) ^ 1) & 1) {
                vars->counter += 1;
                player_bolts.token_bits[token_id >> 5] |= 1 << bit;
            }
            moby_set_triggered(token, 1);
        }
    }
}
/* localdecomp:end func_L30_00357DD8 */

/* localdecomp:start func_L30_00357ED8 */
extern s32 vidcomic_token_bits[];
extern void moby_set_triggered(void *, s32);

/* Collects the ten tokens of a bundle: each one not yet recorded is added to the count and
   saved, then the bundle is triggered. */
void vidcomic_collect_token_bundle(struct Moby *controller, u8 *bundle) {
    s32 i;
    struct Moby *bundle_moby = bundle;
    struct VidcomicCollectTokenRecord *vars = controller->pvar;
    s32 *bundle_vars = bundle_moby->pvar;

    if (controller != 0 && bundle_moby != 0) {
        i = 0;
        do {
            s32 token_id = *bundle_vars + i;
            s32 bit = token_id % 32;
            s32 mask = 1 << bit;
            s32 *word = &vidcomic_token_bits[token_id >> 5];
            if (((*word >> bit) ^ 1) & 1) {
                vars->counter += 1;
                *word |= mask;
            }
            i++;
        } while (i < 10);
        moby_set_triggered(bundle_moby, 1);
    }
}
/* localdecomp:end func_L30_00357ED8 */

/* localdecomp:start func_L30_00357F90 */
extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L30_001DF71C, 16");
extern s32 moby_group_total;
extern s32 vidcomic_token_collected(u8 *, struct Moby *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 counter;
} VidcomicTokensInitVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 token_id;
} VidcomicTokenCollectedVarsView;


/*
 * Numbers the level's tokens at start-up from the controller's moby group, giving a bundle ten
 * ids, and counts and triggers those already collected. Leaves the total at pvars +0xE8 and the
 * collected count.
 */
void vidcomic_tokens_init(struct Moby *controller) {
    struct VidcomicCollectTokenRecord *vars = controller->pvar;
    s16 *entry;

    vars->counter = 0;
    vars->counter2 = 0;
    entry = moby_groups[vars->moby_group_index];
    while ((vars->moby_group_index & 0xFF) != 0xFF && vars->moby_group_index <= moby_group_total && entry != 0 &&
           (entry[-1] >= 0 || entry == moby_groups[vars->moby_group_index])) {
        struct Moby *token = moby_array + (*entry & 0x7FFF) * 0x100;

        if (token == 0) {
            return;
        }
        if (token->oclass == 0x1B30) {
            *(s32 *)token->pvar = vars->counter2;
            vars->counter2 += 10;
            if (vidcomic_token_collected(controller, token)) {
                vars->counter += 10;
                moby_set_triggered(token, 1);
            }
        } else {
            ((VidcomicTokensInitVars *)token->pvar)->counter = vars->counter2;
            vars->counter2 += 1;
            if (vidcomic_token_collected(controller, token)) {
                vars->counter += 1;
                moby_set_triggered(token, 1);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L30_00357F90 */

/* localdecomp:start func_L30_003580F8 */
/* `player_bolts` is declared by the file (S_00357DD8: pad[0x60], s32 x60[]) */

/* Returns 1 if the token moby's saved bit is set, that is, it was already collected (for a
   bundle, its first token). Returns 0 for a null argument. */
s32 vidcomic_token_collected(u8 *controller, struct Moby *token) {
    s32 token_id;
    s32 word_index;
    s32 bit;

    if (controller == 0 || token == 0) {
        return 0;
    }
    if (token->oclass == 0x1B30) {
        token_id = *(s32 *)token->pvar;
        word_index = token_id >> 5;
        bit = token_id % 32;
    } else {
        token_id = ((VidcomicTokenCollectedVarsView *)token->pvar)->token_id;
        word_index = token_id >> 5;
        bit = token_id % 32;
    }
    return (player_bolts.token_bits[word_index] >> bit) & 1;
}
/* localdecomp:end func_L30_003580F8 */

LINKER_REMNANT("asm/levels", func_L30_00358170);

/* localdecomp:start func_L30_00358180 */
#include "vu0.h"

extern void vidcomic_iris_stop(struct Moby *);
extern void hero_change_state_vidcomic(s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Starts an iris transition lasting n frames: stores the given point (zero if null) at pvars
   +0xC0, ends any transition already running, puts the hero in state 0x74 and switches the
   controller to state 1. */
void vidcomic_iris_start(struct Moby *controller, u8 *point, s32 frames) {
    vu0_q zero;
    struct Vidcomic2Vars *vars;

    qzero(&zero);
    vars = controller->pvar;
    if (vars->iris_duration > 0) {
        vidcomic_iris_stop(controller);
    }
    *(vu0_q *)&vars->iris_point = point != 0 ? *(vu0_q *)point : zero;
    vars->iris_duration = vars->iris_frames_left = frames;
    hero_change_state_vidcomic(0x74, 1);
    moby_set_state(controller, 1, -1);
}
/* localdecomp:end func_L30_00358180 */

/* localdecomp:start func_L30_00358210 */
/* Ends the iris transition: clears its timers, puts the hero in state 0x9A and returns the
   controller to state 6. */
void vidcomic_iris_stop(struct Moby *controller) {
    struct Vidcomic2Vars *vars = controller->pvar;
    vars->iris_frames_left = 0;
    vars->iris_duration = 0;
    hero_change_state_vidcomic(154, 1);
    moby_set_state(controller, 6, -1);
}
/* localdecomp:end func_L30_00358210 */

/* localdecomp:start func_L30_00358258 */
extern s32 vidcomic_iris_ramp_frames;

/* Computes how far the iris is closed, from 0 to 1, at pvars +0xD0: it closes over the first
   `vidcomic_iris_ramp_frames` frames of the transition, stays closed, and opens over the last ones. */
void vidcomic_iris_amount(struct Moby *controller) {
    struct VidcomicIrisAmountRecord *vars = controller->pvar;
    s32 ramp_frames = vidcomic_iris_ramp_frames;
    s32 frames_left = vars->frames_left;
    f32 frames_left_f = frames_left;
    s32 duration = vars->duration;

    if (frames_left < ramp_frames) {
        vars->unk_D0 = frames_left_f / ramp_frames;
        return;
    }
    if (duration - ramp_frames < frames_left) {
        vars->unk_D0 = (f32)(frames_left - duration) / (f32)(-ramp_frames);
        return;
    }
    vars->unk_D0 = 1.0f;
}
/* localdecomp:end func_L30_00358258 */

/* localdecomp:start func_L30_003582E0 */

extern struct HelpSlots help_slots[];
extern s32 help_show(void *, s32);
extern void help_queue_add(void *, s32);

/* Shows a help message once: if help slot i has never been shown, asks for the text now, queues
   it if that fails, and marks the slot as shown. */
void vidcomic_help_show_once(void *text, s32 slot) {
    struct HelpSlots *help_slot = &help_slots[slot];

    if (help_slot->count == 0) {
        if (help_show(text, slot) == 0) {
            help_queue_add(text, slot);
        }
        if (help_slot->count == 0) {
            help_slot->count = 1;
        }
    }
}
/* localdecomp:end func_L30_003582E0 */

/* localdecomp:start func_L30_00358360 */
extern u16 vidcomic_level_time_saved[];

/* Returns the vid-comic level timer, in frames. */
u16 vidcomic_level_time(void) {
    return vidcomic_level_time_saved[0];
}
/* localdecomp:end func_L30_00358360 */

LINKER_REMNANT("asm/levels", func_L30_00358370);
