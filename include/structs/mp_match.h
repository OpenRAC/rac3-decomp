#ifndef STRUCTS_MP_MATCH_H
#define STRUCTS_MP_MATCH_H

#include "common.h"

/* What the host picked on the rules screens. 0 is off, any other value is on, unless a comment says more. */
struct MpMatchOptions {
    /* 0x00 */ s8 vehicles[4];       /* one for each kind; the menu sets all four together */
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 droids;
    /* 0x06 */ s8 unk_06;
    /* 0x07 */ s8 nodes;             /* the nodes can be captured */
    /* 0x08 */ s8 base_structures;   /* the menu clears it for the maps of the original cities */
    /* 0x09 */ s8 unk_09[2];
    /* 0x0B */ s8 node_turrets;
    /* 0x0C */ s8 base_defenses;
    /* 0x0D */ s8 vehicle_pads;
    /* 0x0E */ s8 variant;           /* 1: attrition in siege, chaos in capture the flag */
    /* 0x0F */ s8 frag_limit;        /* 0: no limit */
    /* 0x10 */ s8 capture_limit;     /* 0: no limit */
    /* 0x11 */ s8 weapon_mask;       /* one bit for each weapon that is allowed */
    /* 0x12 */ s8 charge_boots;      /* everyone starts with them */
    /* 0x13 */ s8 unlimited_ammo;
    /* 0x14 */ s8 spawn_with_weapons;
    /* 0x15 */ s8 team_play;
};

/* The match that the players joined: who is in it and its rules. */
struct MpMatchSettings {
    /* 0x000 */ u8 names[8][16];
    /* 0x080 */ char clan_tags[8][8];
    /* 0x0C0 */ s16 skins[8];
    /* 0x0D0 */ s16 teams[8];
    /* 0x0E0 */ s16 clients[8];      /* -1: the slot is empty */
    /* 0x0F0 */ s16 slot_states[8];  /* 5: ready, 7 and up: the match starts */
    /* 0x100 */ s16 reservations[8];
    /* 0x110 */ f32 ratings[8];
    /* 0x130 */ f32 deviations[8];
    /* 0x150 */ s32 account_ids[8];
    /* 0x170 */ s32 time;
    /* 0x174 */ s32 start_time;
    /* 0x178 */ s32 player_count;
    /* 0x17C */ s16 level;
    /* 0x17E */ s16 map_option;
    /* 0x180 */ s32 mode;            /* 0: siege, 1: capture the flag, 2: deathmatch */
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ struct MpMatchOptions options;
    /* 0x19E */ u8 talking;          /* one bit for each client whose voice is heard */
    /* 0x19F */ u8 player_names;     /* names are shown above the players */
    /* 0x1A0 */ s32 object_id;
};

/* The create screen sets the options for the next match through the pointer in front of them. */
struct MpMatchSettingsPtr {
    /* 0x00 */ struct MpMatchSettings *settings;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ struct MpMatchOptions options;
};

#endif
