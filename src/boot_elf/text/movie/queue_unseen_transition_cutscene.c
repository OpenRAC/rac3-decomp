#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/queue_unseen_transition_cutscene.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/sound.h"
#include "structs/system_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void queue_level_change_cutscene();
extern void transition_fixed_packets_append(void);
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern CutscenePlayback cutscene_playback;
extern s32 game_mode;
extern void fade_to_black(s32);
s32 play_movie_003BD338(s32);
extern u8 transition_loader_done;
extern s32 pending_cutscene_id;
extern u8 transition_alt_copy;
typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s16 unk_40;
} S_003B8700;

/* localdecomp:start func_003BE3C8 */
extern u32 popup_seen_bits[];
extern s32 transition_source_level();
extern s32 transition_destination_level();
/* Queues a cutscene (probably) for a level change if the change matches and its seen bit is
   still clear. A level of -1 matches any. Returns 1 when it was queued. */
s32 queue_unseen_transition_cutscene(s32 from_level, s32 to_level, u32 cutscene) {
    u32 word;
    if (from_level == -1 || transition_source_level() == from_level) {
        if (to_level == -1 || transition_destination_level() == to_level) {
            word = cutscene >> 2;
            if (!(popup_seen_bits[word] & (1 << (cutscene & 0x1F)))) {
                pending_cutscene_id = cutscene;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BE3C8 */

/*
 * From the NTSC decomp's func_003BE388. PAL fix: retail reads the flag byte with `lui $v0` + `lbu
 * $v0, %lo(D_001D558C)($v0)`, i.e. the destination register is reused. Under `@ps2as` that shape
 * is the assembler's expansion of a `$gp`-relative access to a *sized* global (see
 * ``save_screen_load_done_front_end`` / `D_001D5571_003B6AA8`), so the flag is read through a
 * sized scalar alias of the same address. As an unsized array gcc emits its own split form (`lui
 * $v0` + `lbu $v1, %lo($v0)`), which was the only difference. The alias needs `D_001D558C_003BE478
 * = 0x001D558C;` in config/boot_elf/symbol_addrs_resolved.txt when this goes into
 * src/boot_elf/text/3BE3C8.c (same shape as `D_001D5571_003B6AA8`). The file's own `extern u8
 * D_001D558C[];` stays for the other blocks of the file.
 */

/* localdecomp:start func_003BE478 */
extern s32 queue_unseen_transition_cutscene_003BE478(s32, s32, s32);
extern u8 D_001D558C_003BE478;
/* Queues the cutscene that belongs to the current level change, taking the first matching rule.
   Id 0 queues nothing to play, so those rules only stop the later ones. */
void queue_level_change_cutscene(void) {
    if (queue_unseen_transition_cutscene_003BE478(0x1C, 8, 0)) return;
    if (queue_unseen_transition_cutscene_003BE478(8, 8, 0)) return;
    if (queue_unseen_transition_cutscene_003BE478(8, 0x1B, 0)) return;
    if (queue_unseen_transition_cutscene_003BE478(8, 0x1C, 0)) return;
    if (queue_unseen_transition_cutscene_003BE478(-1, 8, 0x11)) return;
    if (D_001D558C_003BE478 != 0) queue_unseen_transition_cutscene_003BE478(8, -1, 0x12);
}
/* localdecomp:end func_003BE478 */

/* localdecomp:start func_003BE520 */
void play_cutscene(s32);
void play_movie(s32);
extern StreamState sound_stream_state[];

/* Runs the pending cutscene, if any (ids 17 and 18 are handled), then returns to game mode 6 and
   clears the request. */
void play_queued_cutscene(void) {
    if (pending_cutscene_id != 0) {
        sound_stream_state->suspended = 0;
        switch (pending_cutscene_id) {                       /* irregular */
        case 17:
            play_cutscene(0x11);
            break;
        case 18:
            play_movie(0x12);
            break;
        }
        sound_stream_state->suspended = 1;
        game_mode = 6;
        pending_cutscene_id = 0;
    }
}
/* localdecomp:end func_003BE520 */

/* localdecomp:start func_003BE5B0 */
/* Sets whether the transition screen's renderer also sends the fixed packets of `transition_fixed_packets_append`. */
void transition_fixed_packets_set_enabled(s32 enabled) {
    transition_alt_copy = enabled;
}
/* localdecomp:end func_003BE5B0 */

/* localdecomp:start func_003BE5B8 */
__asm__(".extern D_001D8D00, 4");
extern u32 *packet_write_ptr;
extern u8 gfx_display_copy_packet[];
extern u8 gfx_display_copy_trailer[];
extern s32 transition_copy_preamble;
/* Appends three DMA reference tags to the display list, each sending a prebuilt block straight
   to the GS path: 2 quadwords from `transition_copy_preamble`, 0x29 from `gfx_display_copy_packet` and 3 from `gfx_display_copy_trailer`. */
void transition_fixed_packets_append(void) {
    packet_write_ptr[0] = 0x30000002;
    packet_write_ptr[1] = (u32)&transition_copy_preamble;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000002;
    packet_write_ptr += 4;
    packet_write_ptr[0] = 0x30000029;
    packet_write_ptr[1] = (u32)gfx_display_copy_packet;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000029;
    packet_write_ptr += 4;
    packet_write_ptr[0] = 0x30000003;
    packet_write_ptr[1] = (u32)gfx_display_copy_trailer;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000003;
    packet_write_ptr += 4;
}
/* localdecomp:end func_003BE5B8 */

/* localdecomp:start func_003BE6B8 */
/* Returns the flag that is set once the background level load has completed. */
u8 level_load_is_done(void) {
    return transition_loader_done;
}
/* localdecomp:end func_003BE6B8 */

/* localdecomp:start func_003BE6C0 */
extern u32 moby_table_start;
extern u32 moby_dynamic_start;
/* Calls a function on every moby in the main moby array, then on every moby of the current
   scene. */
void scene_for_each_moby(void (*callback_fn)(u32)) {
    u32 moby;
    s32 i;
    for (moby = moby_table_start; moby != moby_dynamic_start; moby += 0x100) {
        callback_fn(moby);
    }
    for (i = 0; i < cutscene_playback.actor_count; i++) {
        if (cutscene_playback.actors[i] != 0) {
            ((void (*)(void *))callback_fn)(cutscene_playback.actors[i]);
        }
    }
}
/* localdecomp:end func_003BE6C0 */

/*
 * Retail accesses the global at 0x001DA2C0 with the assembler's macro form (`lui $at, %hi(...)` +
 * `sw ..., %lo(...)($at)`), which under @ps2as is what a *sized scalar* global gets. The file's
 * shared declaration is an unsized array, which gcc splits itself (`lui $v1` + `sw ...,
 * off($v1)`), so the store uses the second name of the same address (the one retail's own assembly
 * uses for boot_elf) declared here as a scalar.
 */

/* localdecomp:start func_003BE770 */
extern void screen_chunk_load(s32, s32);
extern s32 D_1DA2C0;
/* Init callback of a timed screen: resets the level state and starts a 250-frame timer. Returns
   1. */
s32 timed_screen_init(void) {
    screen_chunk_load(0, 0);
    fade_to_black(5);
    D_1DA2C0 = 250;
    return 1;
}
/* localdecomp:end func_003BE770 */


/* localdecomp:start func_003BE7A8 */
extern s16 D_0016C5A2[];
extern s32 timer_tick(s32 *);
void screen_fade_update(s16, s32, s32, s32);
extern u8 D_001DA2C0_003BE7A8;

/* Step callback of the timed screen: counts the timer down and fades in and out over 12 frames.
   Returns 1 when the timer has run out. */
s32 timed_screen_update(void) {
    s32 done;

    done = timer_tick(&D_001DA2C0_003BE7A8) != 0;
    screen_fade_update(D_0016C5A2[0], 0xFA, 0xC, 0xC);
    return done;
}
/* localdecomp:end func_003BE7A8 */

/* localdecomp:start func_003BE7F8 */
/* Does nothing. */
s32 func_003BE7F8(void) {
}
/* localdecomp:end func_003BE7F8 */
