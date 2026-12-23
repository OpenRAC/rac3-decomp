#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_announce_kill_streak.h"

typedef struct E_003354A0 {
    u8 pad0[0x9E];
    u8 challenge;
    u8 round;
    u8 pad1[4];
    s16 frames_left;
} E_003354A0;
typedef struct O_003354A0 {
    u8 pad0[0x68];
    E_003354A0 *f68;
} O_003354A0;

/* localdecomp:start func_L07_00334B68 */
s32 rand_int(s32, s32);
s32 sound_stream_queue_add(s32, s32, s32, s32);

/* Queues a random announcer line from 0x43 to 0x46, for a run of quick kills. */
void arena_announce_kill_streak(s32 controller) {
    sound_stream_queue_add(rand_int(0x43, 0x46) & 0xFF, controller, 0, 0x64);
}
/* localdecomp:end func_L07_00334B68 */

/* localdecomp:start func_L07_00334BA8 */
s32 rand_int(s32, s32);
s32 sound_stream_queue_add(s32, s32, s32, s32);

/* Queues a random announcer line from 0x47 to 0x49, for heavy recent damage. */
void arena_announce_heavy_damage(s32 controller) {
    sound_stream_queue_add(rand_int(0x47, 0x49) & 0xFF, controller, 0, 0x64);
}
/* localdecomp:end func_L07_00334BA8 */

/* localdecomp:start func_L07_00334BE8 */
s32 rand_int(s32, s32);
s32 sound_stream_queue_add(s32, s32, s32, s32);

/* Queues a random announcer line from 0x4A to 0x4E, for many kills or much damage since the last
   one. */
void arena_announce_big_total(s32 controller) {
    sound_stream_queue_add(rand_int(0x4A, 0x4E) & 0xFF, controller, 0, 0x64);
}
/* localdecomp:end func_L07_00334BE8 */

/* localdecomp:start func_L07_00334C28 */
typedef struct { u8 pad[0xE0]; u32 flags; } Data_00334C28;
typedef struct { s32 pad[2]; s32 count; } ArenaMaxHealthView;
typedef struct { u8 pad[0x2808]; u8 *target; u8 gap[0x44]; s32 count; } ArenaHeroHealthView;
extern ArenaMaxHealthView player_bolts[];
extern ArenaHeroHealthView hero[];
/* Announcer reaction when the hero loses health: below an eighth or a quarter of maximum it may
   say one of the low-health lines (each once), otherwise a line that depends on the class of the
   moby at hero+0x2808. */
void arena_announce_hero_hurt(s32 controller) {
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern s32 sound_stream_queue_add(s32, s32, s32, s32);
    Data_00334C28 *pvars = *(Data_00334C28 **)(controller + 0x68);
    s32 pick;
    if ((player_bolts[0].count >> 3) >= hero[0].count) {
        switch (pick = rand_below(3)) {
        case 0:
            if (!(pvars->flags & 0x40)) {
                sound_stream_queue_add(0x59, controller, 0, 100);
                pick = pvars->flags;
                pick |= 0x40;
                pvars->flags = pick;
                return;
            }
        case 1:
            if (!(pvars->flags & 0x80)) {
                sound_stream_queue_add(0x5A, controller, 0, 100);
                pick = pvars->flags;
                pick |= 0x80;
                pvars->flags = pick;
                return;
            }
        }
    }
    if ((player_bolts[0].count >> 2) >= hero[0].count) {
        switch (pick = rand_below(3)) {
        case 0:
            if (!(pvars->flags & 0x100)) {
                sound_stream_queue_add(0x57, controller, 0, 100);
                pick = pvars->flags;
                pick |= 0x100;
                pvars->flags = pick;
                return;
            }
        case 1:
            if (!(pvars->flags & 0x200)) {
                sound_stream_queue_add(0x58, controller, 0, 100);
                pick = pvars->flags;
                pick |= 0x200;
                pvars->flags = pick;
                return;
            }
        }
    }
    if (hero[0].target) {
        switch (*(s16 *)(hero[0].target + 0xAA)) {
        case 0x1A18:
            if (rand_below(5) == 0) {
                sound_stream_queue_add(0x5B, controller, 0, 100);
                return;
            }
        case 0x1769: case 0x195E: case 0x19BE: case 0x19D2:
        case 0x1D88: case 0x1D89: case 0x1D8B: case 0x1D8C:
            sound_stream_queue_add(rand_int(0x54, 0x56) & 0xFF, controller, 0, 100);
            return;
        }
    }
    sound_stream_queue_add(rand_int(0x52, 0x53) & 0xFF, controller, 0, 100);
}
/* localdecomp:end func_L07_00334C28 */

/* localdecomp:start func_L07_00334EC0 */
typedef union ArenaSaidLines {
    u32 w;
    u8 b;
} ArenaSaidLines;
typedef struct S_00334EC0 {
    u8 pad0[0xE0];
    ArenaSaidLines said_lines;
} S_00334EC0;
typedef struct O_00334EC0 {
    u8 pad0[0x68];
    S_00334EC0 *f68;
} O_00334EC0;

s32 rand_below(s32);
s32 rand_int(s32, s32);
s32 sound_stream_queue_add(s32, s32, s32, s32);

/* Fills a silence: the first time one opening line, the next time two more, then half the time a
   random line from 0x62 to 0x69. Returns 1 if it said something. */
s32 arena_announce_idle(s32 controller) {
    S_00334EC0 *pvars = ((O_00334EC0 *)controller)->f68;

    if (pvars->said_lines.w & 1) {
        if (!(pvars->said_lines.w & 2)) {
            sound_stream_queue_add(0x3D, controller, 0, 0x64);
            sound_stream_queue_add(0x3E, controller, 0, 0x258);
            pvars->said_lines.w |= 2;
            return 1;
        }
    }
    if ((pvars->said_lines.b ^ 1) & 1) {
        sound_stream_queue_add(0x3C, controller, 0, 0x64);
        pvars->said_lines.w |= 1;
        return 1;
    }
    if (rand_below(2)) {
        sound_stream_queue_add(rand_int(0x62, 0x69) & 0xFF, controller, 0, 0x64);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_00334EC0 */

/* localdecomp:start func_L07_00334FB0 */
typedef struct ArenaChallengeEntry {
    u8 pad0[4];
    u8 *f4;
    u8 *f8;
    u8 fC;
} ArenaChallengeEntry;
typedef struct ArenaObjective {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    s32 f4;
    s32 f8;
} ArenaObjective;
typedef struct Ent_00334FB0 {
    u8 pad0[0x9E];
    u8 f9E;
    u8 f9F;
} Ent_00334FB0;
typedef struct Obj_00334FB0 {
    u8 pad0[0x68];
    Ent_00334FB0 *f68;
} Obj_00334FB0;

extern ArenaChallengeEntry arena_challenge_table_00334FB0[];
extern s32 arena_objective_get(s32, s32);
extern s32 sound_stream_queue_add(s32, s32, s32, s32);
extern s32 rand_int(s32, s32);

/* Announces the upcoming round's main rule (time limit, health drain, forced weapon or roulette,
   or per-round rules), else a general line. Used for boss challenges and ones already seen. */
void arena_announce_rules_repeat(s32 controller) {
    Ent_00334FB0 *pvars = ((Obj_00334FB0 *)controller)->f68;
    ArenaObjective *objective;
    s32 challenge;
    s32 said;

    challenge = pvars->f9E;
    said = 0;
    if (arena_challenge_table_00334FB0[challenge].fC == 0) {
        objective = (ArenaObjective *)arena_objective_get(challenge, pvars->f9F);
        if (objective->f4 != -1) {
            sound_stream_queue_add(0x2B, controller, 0, 0x64);
            said = 1;
        }
        if (!said) {
            if (objective->f2 != 0) {
                sound_stream_queue_add(0x37, controller, 0, 0x64);
                said = 1;
            }
            if (!said) {
                if (objective->f8 != -1) {
                    sound_stream_queue_add(0x2E, controller, 0, 0x64);
                    said = 1;
                }
                if (!said) {
                    if (objective->f3 != 0) {
                        sound_stream_queue_add(0x30, controller, 0, 0x64);
                        said = 1;
                    }
                }
            }
        }
    } else {
        sound_stream_queue_add(0x3A, controller, 0, 0x64);
        said = 1;
    }
    if (!said) {
        sound_stream_queue_add(rand_int(0x27, 0x29) & 0xFF, controller, 0, 0x64);
    }
}
/* localdecomp:end func_L07_00334FB0 */

/* localdecomp:start func_L07_003350F0 */
typedef struct {
    u8 pad[0xC];
    u8 f0C;
    u8 pad2[3];
} Ent_003350F0;

typedef struct {
    u8 pad0[0x9E];
    u8 f9E;
    u8 f9F;
} E_003350F0;

typedef struct {
    u8 pad0[0x68];
    E_003350F0 *f68;
} O_003350F0;

extern Ent_003350F0 arena_challenge_table_003350F0[];
extern s32 arena_objective_get(s32, s32);
extern s32 sound_stream_queue_add(s32, s32, s32, s32);
extern s32 rand_int(s32, s32);

/* Announces the upcoming round's main rule the first time a challenge is played, with the longer
   set of lines. */
void arena_announce_rules_first_time(O_003350F0 *controller) {
    E_003350F0 *pvars = controller->f68;
    u8 challenge = pvars->f9E;
    s32 *objective;
    s32 said = 0;

    if (((Ent_003350F0 *)((u8 *)arena_challenge_table_003350F0 + (challenge << 4)))->f0C == 0) {
        objective = (s32 *)arena_objective_get(challenge, pvars->f9F);
        if (objective[1] != -1) {
            sound_stream_queue_add(0x2B, (s32)controller, 0, 0x64);
            said = 1;
        }
        if (said == 0) {
            if (((u8 *)objective)[2] != 0) {
                sound_stream_queue_add(0x36, (s32)controller, 0, 0x64);
                said = 1;
            }
        }
        if (said == 0) {
            if (objective[2] != -1) {
                sound_stream_queue_add(0x2D, (s32)controller, 0, 0x64);
                said = 1;
            }
        }
        if (said == 0) {
            if (((u8 *)objective)[3] != 0) {
                sound_stream_queue_add(0x2F, (s32)controller, 0, 0x64);
                said = 1;
            }
        }
    } else {
        sound_stream_queue_add(0x3A, (s32)controller, 0, 0x64);
        said = 1;
    }
    if (said == 0) {
        sound_stream_queue_add(rand_int(0x27, 0x29) & 0xFF, (s32)controller, 0, 0x64);
    }
}
/* localdecomp:end func_L07_003350F0 */

/* localdecomp:start func_L07_00335230 */
s32 rand_below(s32);
s32 rand_int(s32, s32);
s32 sound_stream_queue_add(s32, s32, s32, s32);

/* Queues the announcer's closing line on a win: one of two particular lines a quarter of the
   time each, else a random one from 0x67 to 0x69. */
void arena_announce_win(s32 controller) {
    s32 pick = rand_below(4);

    switch (pick) {
    case 0:
        sound_stream_queue_add(0x4F, controller, 0, 0x64);
        break;
    case 1:
        sound_stream_queue_add(0x50, controller, 0, 0x64);
        break;
    default:
        sound_stream_queue_add(rand_int(0x67, 0x69) & 0xFF, controller, 0, 0x64);
        break;
    }
}
/* localdecomp:end func_L07_00335230 */

/* localdecomp:start func_L07_003352B8 */
typedef struct S_003352B8 {
    u8 pad0[0xB1];
    u8 roulette_next;
    u8 pad1[0xE0 - 0xB2];
    u32 said_lines;
} S_003352B8;
typedef struct O_003352B8 {
    u8 pad0[0x68];
    S_003352B8 *f68;
} O_003352B8;

s32 rand_below(s32);
s32 sound_stream_queue_add(s32, s32, s32, s32);

/* Announcer remark after roulette changes weapon: the line owed for running low, or else
   sometimes a one-time line about the change, certain weapons or the third weapon onwards. */
void arena_announce_weapon_change(O_003352B8 *controller, s32 item) {
    S_003352B8 *pvars = controller->f68;
    s32 pick;

    pvars->said_lines &= ~0x8000;
    if (pvars->said_lines & 0x10000) {
        sound_stream_queue_add(0x32, (s32)controller, 0, 0x64);
        pvars->said_lines &= ~0x10000;
        return;
    }
    pick = rand_below(6);
    switch (pick) {
    case 0:
        if (!(pvars->said_lines & 0x1000)) {
            sound_stream_queue_add(0x33, (s32)controller, 0, 0x64);
            pvars->said_lines |= 0x1000;
        }
        break;
    case 1:
        switch (item) {
        case 0x13:
        case 0x27:
        case 0x3F:
        case 0x97:
            if (!(pvars->said_lines & 0x2000)) {
                sound_stream_queue_add(0x34, (s32)controller, 0, 0x64);
                pvars->said_lines |= 0x2000;
            }
            break;
        }
        break;
    case 2:
        if (pvars->roulette_next >= 3 && !(pvars->said_lines & 0x4000)) {
            sound_stream_queue_add(0x35, (s32)controller, 0, 0x64);
            pvars->said_lines |= 0x4000;
        }
        break;
    }
}
/* localdecomp:end func_L07_003352B8 */

/* localdecomp:start func_L07_00335448 */
extern void segment_gauge_create(void *);
extern void gui_element_set_text(s32, void *);
extern u8 arena_round_text_00335448 __asm__("D_L07_001E0D10");
__asm__(".extern D_L07_001E0D10, 16");
extern u8 arena_time_text_00335448 __asm__("D_L07_001E0D20");
__asm__(".extern D_L07_001E0D20, 16");
extern void arena_hud_text_update(O_003354A0 *);

/* Creates the challenge HUD: the segment gauge, its two text elements and their strings. */
void arena_hud_create(O_003354A0 *controller) {
    segment_gauge_create(controller);
    gui_element_set_text(0x150006, &arena_round_text_00335448);
    gui_element_set_text(0x150007, &arena_time_text_00335448);
    arena_hud_text_update(controller);
}
/* localdecomp:end func_L07_00335448 */

/* localdecomp:start func_L07_003354A0 */
extern u8 arena_challenge_table[];
extern u8 arena_round_format[];
extern u8 arena_round_text[];
extern u8 arena_time_format[];
extern u8 arena_time_text[];
extern void libc_sprintf(long, ...);
extern s32 text_get(s32);
extern void frames_to_minutes_seconds(s32, s32 *, s32 *);
s32 arena_objective_get(s32, s32);

/* Rewrites the HUD's two strings: the round out of the total, and the time left as minutes and
   seconds (or text 0x1921 without a time limit). */
void arena_hud_text_update(O_003354A0 *controller) {
    E_003354A0 *pvars;
    s32 time[2];
    s32 *objective;
    s32 text, minutes, seconds;

    pvars = controller->f68;
    libc_sprintf((long)arena_round_text, arena_round_format, pvars->round + 1, *(s16 *)(arena_challenge_table + pvars->challenge * 16));
    objective = (s32 *)arena_objective_get(pvars->challenge, pvars->round);
    if (objective[1] != -1) {
        frames_to_minutes_seconds(pvars->frames_left, &time[0], &time[1]);
        seconds = time[1];
        minutes = time[0];
        libc_sprintf((long)arena_time_text, arena_time_format, minutes, seconds);
    } else {
        text = text_get(0x1921);
        libc_sprintf((long)arena_time_text, text);
    }
}
/* localdecomp:end func_L07_003354A0 */

/* localdecomp:start func_L07_00335558 */
typedef struct ArenaChallengeVars {
    u8 pad0[0x80];
    u8 order[0x30];
    u8 current;
    u8 next;
    u8 padB2[2];
    s16 shots_left;
} ArenaChallengeVars;
typedef struct ArenaChallengeMoby {
    u8 pad0[0x68];
    ArenaChallengeVars *f68;
} ArenaChallengeMoby;
typedef struct ArenaRouletteWeapon {
    s32 w0;
    s32 w4;
} ArenaRouletteWeapon;
typedef struct ArenaItemIconRow {
    u8 pad0[0x38];
    u16 icon;
    u8 pad1[0xF0 - 0x3A];
} ArenaItemIconRow;

extern ArenaRouletteWeapon arena_roulette_weapons[];
extern ArenaItemIconRow annihilation_item_table[];
extern u8 item_weapon_rows[];
extern void pause_menu_save_prompt_start(void);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text(s32, s32);
extern void hud_weapon_xp_update(s32);
extern void hud_weapon_show(s32);

/* Shows the weapon HUD for roulette: the current weapon's icon, shots left and XP, and the next
   weapon's icon. */
void arena_roulette_hud_update(ArenaChallengeMoby *controller) {
    ArenaChallengeVars *pvars = controller->f68;
    ArenaRouletteWeapon *row;
    ArenaItemIconRow *weapon_row;

    pause_menu_save_prompt_start();
    row = &arena_roulette_weapons[pvars->current];
    weapon_row = &annihilation_item_table[item_weapon_rows[row->w0]];
    hud_weapon_icon_set(weapon_row->icon, 0);
    hud_weapon_ammo_text(pvars->shots_left, 0);
    hud_weapon_xp_update(row->w0);
    hud_weapon_show(8);
    /* Offsets the base so that f80[0] reads the order entry of the next weapon. */
    pvars = (ArenaChallengeVars *)((u8 *)pvars + pvars->next);
    row = &arena_roulette_weapons[pvars->order[0]];
    weapon_row = &annihilation_item_table[item_weapon_rows[row->w0]];
    hud_weapon_icon_set(weapon_row->icon, 1);
}
/* localdecomp:end func_L07_00335558 */
