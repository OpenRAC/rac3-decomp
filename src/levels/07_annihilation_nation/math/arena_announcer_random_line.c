#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct { f32 f0; s16 h4; } EnemyDamageRecord;

typedef struct ArenaAnnouncerVars {
    u8 pad[0xA4];
    u16 flags;
} ArenaAnnouncerVars;

/* localdecomp:start func_L07_003BB768 */
s32 rand_int(s32, s32);
void sound_stream_queue_add(s32, s32, s32, s32);

/* Queues one of announcer lines 0x62 to 0x69 at random. */
void arena_announcer_random_line(s32 moby) {
    sound_stream_queue_add(rand_int(0x62, 0x69) & 0xFF, moby, 0, 0x64);
}
/* localdecomp:end func_L07_003BB768 */

/* localdecomp:start func_L07_003BB7A8 */
s32 rand_below(s32);
void sound_stream_queue_add(s32, s32, s32, s32);

/* Queues announcer line 0x41 or 0x42 at random, each only once. */
void arena_announcer_one_off_line(void *moby) {
    ArenaAnnouncerVars *vars = *(ArenaAnnouncerVars **)((u8 *)moby + 0x68);

    if (rand_below(2) != 0) {
        if (vars->flags & 0x10) {
            return;
        }
        ((long (*)(s32, s32, s32, s32))sound_stream_queue_add)(0x41, (s32)moby, 0, 0x64);
        vars->flags |= 0x10;
    } else {
        if (vars->flags & 0x20) {
            return;
        }
        ((long (*)(s32, s32, s32, s32))sound_stream_queue_add)(0x42, (s32)moby, 0, 0x64);
        vars->flags |= 0x20;
    }
}
/* localdecomp:end func_L07_003BB7A8 */

/* localdecomp:start func_L07_003BB840 */
/* Adapted from the repository's NTSC-U counterpart func_L07_003B9F50. */
typedef struct ArenaAnnouncerHurtView {
    u8 pad0[0x2808];
    u8 *target;
    u8 pad280C[0x2850 - 0x280C];
    s32 health;
} ArenaAnnouncerHurtView;
extern ArenaAnnouncerHurtView hero;
extern s32 player_bolts[];
__asm__(".extern D_00142660, 16");
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
/* Preserve the queue function's real return type without changing earlier callers. */
extern s32 sound_stream_queue_add_003BB840(s32, s32, s32, s32) __asm__("func_L07_003A2380");

/* Comments on the hero being hurt: a low-health line at one eighth or one quarter of maximum
   (each once), else a line that depends on the class of the moby at hero +0x2808, probably the
   attacker. */
void arena_announcer_damage_line(void *moby_arg) {
    u8 *moby = (u8 *)moby_arg;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *attacker;

    if ((player_bolts[2] >> 3) >= hero.health) {
        switch (rand_below(3)) {
        case 0:
            if (!(*(u16 *)(vars + 0xA4) & 0x40)) {
                sound_stream_queue_add_003BB840(0x59, (s32)moby, 0, 0x64);
                *(u16 *)(vars + 0xA4) |= 0x40;
                return;
            }
        case 1:
            if (!(*(u16 *)(vars + 0xA4) & 0x80)) {
                sound_stream_queue_add_003BB840(0x5A, (s32)moby, 0, 0x64);
                *(u16 *)(vars + 0xA4) |= 0x80;
                return;
            }
            break;
        }
    }
    if ((player_bolts[2] >> 2) >= hero.health) {
        switch (rand_below(3)) {
        case 0:
            if (!(*(u16 *)(vars + 0xA4) & 0x100)) {
                sound_stream_queue_add_003BB840(0x57, (s32)moby, 0, 0x64);
                *(u16 *)(vars + 0xA4) |= 0x100;
                return;
            }
        case 1:
            if (!(*(u16 *)(vars + 0xA4) & 0x200)) {
                sound_stream_queue_add_003BB840(0x58, (s32)moby, 0, 0x64);
                *(u16 *)(vars + 0xA4) |= 0x200;
                return;
            }
            break;
        }
    }
    attacker = hero.target;
    if (attacker != 0) {
        switch (*(s16 *)(attacker + 0xAA)) {
        case 0x197E:
            if (rand_below(5) == 0) {
                sound_stream_queue_add_003BB840(0x5B, (s32)moby, 0, 0x64);
                return;
            }
        case 0x1A85:
        case 0x1ADB:
        case 0x1B36:
        case 0x1D88:
        case 0x1D89:
        case 0x1D8B:
            sound_stream_queue_add_003BB840((u8)rand_int(0x54, 0x56), (s32)moby, 0, 0x64);
            return;
        }
    }
    sound_stream_queue_add_003BB840((u8)rand_int(0x52, 0x53), (s32)moby, 0, 0x64);
}
/* localdecomp:end func_L07_003BB840 */

/* localdecomp:start func_L07_003BBAC8 */
extern u8 arena_announcer_area_reaction_table;
__asm__(".extern D_L07_001DE4F8, 4");
/* Returns the announcer reaction for the lowest area bit set in mask, choosing at random between
   two for some areas, or 255 for none. */
s32 arena_announcer_area_reaction(s16 areas) {
    s32 rand_below(s32);
    s32 i;
    for (i = 0; i < 16; i++) {
        if ((areas >> i) & 1) {
            switch ((&arena_announcer_area_reaction_table)[i]) {
            case 5: return rand_below(2) ? 1 : 4;
            case 6: return rand_below(2) ? 3 : 4;
            case 8: return rand_below(2) ? 1 : 10;
            case 9: return rand_below(2) ? 3 : 10;
            case 11: break;
            default: return (&arena_announcer_area_reaction_table)[i];
            }
        }
    }
    return 255;
}
/* localdecomp:end func_L07_003BBAC8 */
