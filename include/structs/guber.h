#ifndef STRUCTS_GUBER_H
#define STRUCTS_GUBER_H

/*
 * Multiplayer network objects ("gubers") and the units built on them: the Siege Ranger (the
 * Galactic Ranger), Shock Droids, Ball Bots, the turrets. Multiplayer levels only (39 and 40-53
 * and the shared code of both): campaign and multiplayer are different programs, and nothing
 * here is assumed to hold in single player. In particular struct MpPlayer is the multiplayer
 * player, not struct Hero (structs/hero.h, the campaign's Ratchet).
 *
 * A guber is the network side of a moby: moby +0x90 points at it. Its UID is
 * creator << 28 | type << 24 | generation << 12 | index (guber_make_uid): type 0 a player, 2 a
 * unit (the 50-entry unit table, struct GuberUnit), 3 a vehicle, 7 a level moby's (turrets,
 * node columns; struct GuberMoby), others the pool's (struct Guber). Level-code names are in
 * config/names.tsv (guber_*, net_*, ranger_*, node_turret_*).
 *
 * From this project's own research on PAL multiplayer (Bakisi Isles, map 40), checked
 * against the matched C named in each note. Where the note says "live" the field was also read or
 * written in the running game. A field only the research notes name, not this repository's C, is
 * tagged [notes]. Level data sits at other addresses on each map and release; class ids and
 * offsets in a pVar do not. Gaps are pad_*; a field whose size is not known is a comment at its
 * offset.
 */

#include "common.h"
#include "structs/vector.h"

struct Guber;
struct Moby;

/* A guber's vtable. Only the slots read in this repository's C. */
struct GuberVtable {
    /* 0x000 */ u8 unk_00[0x8];
    /* 0x008 */ void (*init)(struct Guber *g); /* run by guber_alloc and guber_alloc_uid on a new entry */
    /* 0x00C */ void (*fn_C)(struct Guber *g); /* another per-entry hook (guber_alloc, guber_owned_add) */
    /* 0x010 */ void *(*get_moby)(struct Guber *g); /* the guber's moby (node_turret_event) */
    /* 0x014 */ u8 unk_14[0x8];
    /* 0x01C */ s32 (*same_team)(struct Guber *g, s32 team); /* 1 when the guber is of the team code (ranger_take_damage) */
    /* 0x020 */ u8 unk_20[0x14];
    /* 0x034 */ void (*set_state)(struct Guber *g, s32 state, s32 a, s32 b, s32 c); /* players: enter a hero state (hero_update_timers_mp) */
};

/* A guber of a pooled type (guber_alloc; entry size per type): the 0x18-byte header every
 * type shares. The unit table's entries (GuberUnit) and the type-7 ones (GuberMoby) go on from
 * it with their own fields. */
struct Guber {
    /* 0x000 */ u32 uid; /* guber_make_uid; -1 on a free owned entry */
    /* 0x004 */ s32 owner; /* the console that owns it (guber_alloc's third argument) */
    /* 0x008 */ s32 state; /* 1 in use, 2 freed (guber_free), 0 never used */
    /* 0x00C */ struct Guber *next; /* used / free list link */
    /* 0x010 */ struct Guber *prev; /* previous link */
    struct GuberVtable *vtable;   /* 0x14 */
};
/* size 0x18 */

/* A type-7 guber: a level moby's (guber_type7_create), made for turrets and node columns. */
struct GuberMoby {
    struct Guber head;            /* 0x00 */
    struct Moby *moby;            /* 0x18 */
    /* 0x01C */ u16 mode_flags; /* the moby's +0x34 when it was made */
    /* 0x01E */ u8 unk_1E[0x2];
    /* 0x020 */ void (*hook)(struct Moby *m); /* the class interface's +8; guber_type7_update calls it with the moby */
    /* 0x024 */ s32 timer; /* frame at which guber_type7_update calls class interface +0x14; -1 none */
    /* 0x028 */ u8 unk_28[0x4];
    /* 0x02C */ u8 elect; /* set = this guber takes part in the ownership election (the last argument of guber_type7_create) */
};

/* One entry of the unit table (moby_guber_attach; 50 entries, 0x44 bytes): Rangers, Shock
 * Droids, Ball Bots and their spawners. */
struct GuberUnit {
    u32 uid;                      /* 0x00 */
    /* 0x004 */ u8 unk_04[0x10];
    struct GuberVtable *vtable;   /* 0x14 */
    /* 0x018 */ u8 unk_18[0x4];
    struct Moby *moby;            /* 0x1C */
    /* 0x020 */ s32 time; /* frame it was attached */
    /* 0x024 */ u8 unk_24[0x4];
    /* 0x028 */ void *update; /* the class table row's update callback (net_class_register) */
    /* 0x02C */ void *think; /* the row's think callback */
    /* 0x030 */ u8 kind; /* the creator's kind byte (net_class_moby) */
    /* 0x031 */ u8 active; /* 1 while in use (moby_guber_release clears it) */
    /* 0x032 */ u8 unk_32[0x6];
    /* 0x038 */ s32 zero; /* set to 0 */
    /* 0x03C */ s32 sender; /* value2 given to moby_guber_attach (the create message's sender) */
    /* 0x040 */ s32 time2; /* the frame again */
};
/* size 0x44 */

/* A row of the class table (net_class_register; 10 rows at D_L40_00340030). */
struct NetClassRow {
    /* 0x000 */ s32 class_id; /* 0 = free row */
    void *update;                 /* 0x04 */
    void *think;                  /* 0x08 */
    void *create;                 /* 0x0C */
};
/* size 0x10 */

/* A network message's header (net_msg_header); the class's own data follows it. */
struct NetMsgHeader {
    /* 0x000 */ s32 size; /* the whole message, written by the sender after its data */
    /* 0x004 */ s32 sender; /* the console's client index */
    /* 0x008 */ s32 type; /* 0 create, 1 update (a think's message), 2 destroy */
    u32 uid;                      /* 0x0C */
    /* 0x010 */ s32 time; /* the frame it is for (the sender's frame counter + a delay) */
    s32 class_id;                 /* 0x14 */
};
/* size 0x18 */

/* One entry of the target registry (target_registry_add; 40 entries, 0x0C bytes); the shared
 * AI target finder (target_find) scans it. */
struct TargetEntry {
    /* 0x000 */ u32 uid; /* 0 = free */
    /* 0x004 */ s32 team_code; /* 0 Blue, 1 Red, 6 node defenders (the notes' ids) */
    /* 0x008 */ struct GuberUnit *guber; /* the moby's object (guber_find of the UID) */
};
/* size 0xC */

/* The Siege Ranger legs' (class 0x109F) pVar, struct Moby +0x68; the torso (0x109E) has none of
 * its own. The pVar is 0x3E0 bytes; this struct stops at 0x360, the last field this repository's
 * C reads as a whole word (the fields past it are noted below). The first 0x30 bytes are a
 * pointer table that the create callback fills (ranger_net_create). */
struct RangerPvar {
    /* 0x000 */ void *target_vars; /* -> +0x30 */
    /* 0x004 */ u8 unk_04[0x8];
    /* 0x00C */ void *unk_0C; /* -> +0x220 */
    /* 0x010 */ void *unk_10; /* -> +0x160 */
    /* 0x014 */ u8 unk_14[0x8];
    /* 0x01C */ void *unk_1C; /* -> +0x70 */
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ f32 health; /* TargetVars health; set to the base HP (+0x3D0) on respawn; 20 when 0 in state-0 init */
    /* 0x034 */ s16 health_max; /* TargetVars, the same value as an integer */
    /* 0x036 */ s16 hit_cooldown; /* frames; 8 after a hit, 0x32 after one of class 0x108F (ranger_take_damage) */
    /* 0x038 */ u8 unk_38[0x6];
    /* 0x03E */ u8 target_state; /* TargetVars state; the create callback sets 1; the notes: 2 = dead [notes] */
    /* 0x03F */ u8 unk_3F[0x121];
    /* 0x160: hit and damage block: 0x167 colour flash set to 0xC8 on a hit (ranger_take_damage) */
    /* 0x160 */ u8 unk_160[0xC0];
    /* 0x220: target position [notes] */
    /* 0x220 */ u8 unk_220[0x20];
    /* 0x240 */ Vec4f home; /* home position, written by ranger_state0_init */
    /* 0x250 */ u8 unk_250[0x20];
    /* 0x270 */ struct Moby *torso; /* the torso moby (class 0x109E); 0 or state 0xFE/0xFD = spawn again */
    /* 0x274 */ u8 unk_274[0x1C];
    /* 0x290 */ s32 node; /* path point it is walking to; the create callback sets 0 */
    /* 0x294 */ u8 unk_294[0xC];
    /* 0x2A0 */ struct Moby *attacker; /* the shooter of the hit it took (cleared each ranger_take_damage) */
    /* 0x2A4 */ u8 unk_2A4[0x10];
    /* 0x2B4 */ s32 target_uid; /* written by ranger_net_think after target_find */
    /* 0x2B8 */ s32 team; /* -1 dormant twin, 0 Blue, 1 Red, 2 neutral; from the create message */
    /* 0x2BC */ u8 unk_2BC[0x4];
    /* 0x2C0 */ f32 aggro_range; /* target_find's range */
    /* 0x2C4 */ u8 unk_2C4[0x8];
    /* 0x2CC */ s32 dead_frames; /* frames spent at 0 health; past 200 the guber is destroyed */
    /* 0x2D0 */ u8 unk_2D0[0x20];
    /* 0x2F0 */ s32 team_code; /* 0 Blue, 1 Red, 6 for a team of 2 or more, -1 none; the registry's code */
    /* 0x2F4 */ u8 unk_2F4[0x54];
    /* 0x348 */ s32 boot; /* 0 new, 1 create message due, 2 running (ranger_legs_update) */
    /* 0x34C */ s32 respawn_frames; /* counts up in state 0x25 until the respawn */
    /* 0x350 */ Vec4f home_copy; /* position at the first frame (ranger_update_prelude) */
    /* 0x360: think state (ranger_net_think: 1 find a target, 2 keep it); the struct goes on to
     * 0x3E0 with +0x37C player_in_way, +0x3D0 base HP and +0x3D8 the respawn delay */
};

#endif /* STRUCTS_GUBER_H */
