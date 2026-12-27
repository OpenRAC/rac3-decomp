#ifndef STRUCTS_MOBY_H
#define STRUCTS_MOBY_H

/*
 * A moby: one 0x100-byte record per live object in a global array; its class's per-level
 * update function gets it in $a0. Its class's data (pClass) starts with struct MobyClass; a
 * class's sound table (class +0x28) holds struct MobyClassSound entries. pClass is +0x24,
 * oClass +0xAA and the pvars pointer +0x68. A hit the moby takes is a struct MobyHit in the
 * level's 64-entry hit table, indexed by +0xA8.
 *
 * The meanings come from this repository's matched C and some from tests in the running PAL game,
 * where the note says "live".
 *
 * From open-rac-engine (GPL-3.0-or-later; THIRD_PARTY_NOTICES.md) at c9306a5:
 * docs/research/moby-format.md, effects.md, weapons.md, camera.md and
 * re/SCUS-97353/symbols.toml. Read in UYA NTSC-U's code and data, some of it checked in the
 * running game; R&C3 and UYA are one game, so the layouts hold for PAL, but level data sits at
 * other addresses in each release and level. A field named like a names.h macro ends in _.
 */

#include "common.h"
#include "structs/vector.h"
#include "vu0.h"

struct MobyClass;
struct MobyAnimLayer;

struct Moby {
    /* 0x00 */ vu0_v4 bsphere;            /* bounding sphere; a free slot's w is not used */
    /* 0x10 */ vu0_v4 position;           /* world position; the root joint's world position */
    /* 0x20 */ u8 state;                  /* state (moby_set_state); from 0xFD on it is not there, 0xFF ends the array */
    /* 0x21 */ u8 group;                  /* its group in the level, 0xFF for none (live: 0xFF on most mobys of Veldin) */
    /* 0x22 */ u8 class_slot;             /* its class's place in the level's class table */
    /* 0x23 */ u8 opacity;                /* 0x80 from moby_init; rings fade it */
    /* 0x24 */ struct MobyClass *pclass;  /* class data, a struct MobyClass; func_L01_004ED188 reads its sequence count (+0x0C) */
    /* 0x28 */ struct Moby *next;         /* the next moby of the list that moby_update_all walks (moby_update_list_head) */
    /* 0x2C */ f32 scale;                 /* starts as the class's (class +0x24, moby_init) */
    /* 0x30 */ u8 update_dist;            /* farther from the camera than this and out of view it is not updated; 0xFF: always is */
    /* 0x31 */ u8 in_view;                /* not 0 when it is in view: much code makes effects only then */
    /* 0x32 */ s16 draw_dist;             /* draw distance: guiseSpawn (func_L01_004F5DC8) sets 64; live, a moby left at 0 isn't drawn */
    /* 0x34 */ u16 mode_flags;            /* 1 and 0x80: not drawn, 2: update not called, 4: bounds not updated, 0x10: has
                                             glow_color, 0x20: has a damage record, 0x40: not animated and no looped
                                             sound, 0x100: draw with matrix as it is, not from rotation, 0x400: has a
                                             shadow, 0x1000: in the list of mobys that weapons can aim at */
    /* 0x36 */ u16 occlusion;             /* drawn while this bit (low byte) of that byte (high byte) of the view's table is
                                             set (live: 0x7F80 on every moby of Veldin) */
    union {
        /* 0x38 */ long light;            /* the light on it, its tint included */
        struct {
            /* 0x38 */ u8 unk_38[4];
            /* 0x3C */ u8 colour[3];      /* tint r, g, b, 0x80 = 1 (moby_set_colour); from class +0x40 */
            /* 0x3F */ u8 unk_3F;
        };
    };
    /* 0x40 */ u8 prev_key;               /* previous keyframe's number (func_L01_004395E0, func_L01_004ED658) */
    /* 0x41 */ u8 cur_key;                /* current keyframe's number */
    /* 0x42 */ u8 prev_seq;               /* previous sequence, 0xFF none; blending while it differs from cur_seq */
    /* 0x43 */ u8 cur_seq;                /* current sequence (func_L01_004ED188 tests it before moby_anim_blend) */
    /* 0x44 */ f32 anim_time;             /* time between previous and current keyframe; hero_anim_set sets it to 0 */
    /* 0x48 */ f32 anim_speed;            /* advances speed x sequence rate a tick; 1 from moby_init */
    /* 0x4C */ f32 anim_step;             /* keyframe step, as hero +0xC04 for the hero; live, 0 holds the pose */
    /* 0x50 */ struct MobyAnimLayer *anim_layer; /* first of its extra animations (moby_anim_layer_new) */
    /* 0x54 */ void *first_joint_layer;   /* joint layers listed from here (joint_layer_drive) */
    /* 0x58 */ void *prev_keyframe;       /* pointing into the sequence's frames (moby_anim_keys) */
    /* 0x5C */ void *cur_keyframe;
    /* 0x60 */ u8 anim_flags;             /* 1: on a keyframe step, 2: on the frame the sequence wraps (func_L01_004ED188) */
    /* 0x61 */ u8 bounds_seq;             /* the sequence that bsphere_class is from; 0xFF makes moby_update_bounds take it again */
    /* 0x62 */ u8 lod_dist;               /* from this distance on the simple model is drawn; from the class */
    /* 0x63 */ u8 metal_dist;             /* its metal parts shine up to this distance, weaker over the last 16 units; 0: none */
    /* 0x64 */ void *update;              /* update function (the heli-pack moby's is heli_pack_update) */
    /* 0x68 */ void *pvar;                /* class variables (pvars); the first word points at the damage record when mode_flags has 0x20 */
    /* 0x6C */ u8 loop_sound;             /* looped sound entry of the class, from the sequence; 0xFF: none */
    /* 0x6D */ u8 sound_slot;             /* the slot that plays it (moby_update_sound); 0xFF: none */
    /* 0x6E */ u8 anim_trigger_count;     /* MobySequence.trigger_count of the sequence it is in */
    /* 0x6F */ u8 shadow_range;           /* its shadow is drawn up to this distance; 0: none */
    /* 0x70 */ f32 ground_offset;         /* the ground under it, from position along its own z axis (moby_ground_probe) */
    /* 0x74 */ f32 shadow_depth;          /* the shadow falls on what is this far above and below that ground; 0: no shadow */
    /* 0x78 */ s32 glow_color;            /* red in the lowest byte; tie_follow_moby gives it to the tie */
    /* 0x7C */ u16 bangles;               /* bit n shows part n of the model; gun updates set it by level */
    /* 0x7E */ u8 armor_tint;             /* armor_change tints the hero moby by the armor kept when it is 1-3 */
    /* 0x7F */ u8 unk_7F;
    /* 0x80 */ vu0_v4 bsphere_class;      /* bounding sphere in class units */
    /* 0x90 */ void *guber;            /* network record of this moby */
    /* 0x94 */ u8 prev_state;             /* previous state, kept by moby_set_state when it sets state */
    /* 0x95 */ u8 behavior;               /* set with the state by moby_set_state */
    /* 0x96 */ u16 state_time;            /* frames in this state (live: goes up by one a frame) */
    /* 0x98 */ s32 collision;             /* collision data; its +8 set means the object can take damage (0x4435E8) */
    /* 0x9C */ s32 ray_coll;               /* live: rays test its collision while this is >= 0; -1 leaves it out */
    /* 0xA0 */ u32 free_until;            /* of a deleted moby: moby_spawn leaves the slot free until this frame, two after the deletion */
    /* 0xA4 */ u8 grid_bounds[4];         /* first x and y, last x and y of the cells of the moby grid it is in; 16 units each */
    /* 0xA8 */ u8 hit;                    /* pending hit: its struct MobyHit's index in the hit table, 0xFF for none */
    /* 0xA9 */ u8 prev_seq2;
    /* 0xAA */ s16 oclass;                /* class id; func_L01_004566F8 compares it to 0x19C6 and 0x1967-0x1969 */
    /* 0xAC */ s32 pose_key;              /* low half: one more each time its bounds are updated; high half: its place in the moby array */
    /* 0xB0 */ u8 mission;                /* 0xFF: belongs to none; the area of a checkpoint moby (to 0x1A71D7) */
    /* 0xB1 */ u8 bolt_source;            /* with mission, picks a bank-reward trigger's progress bit (0x1BBC40) */
    /* 0xB2 */ u16 uid;                   /* its id in the level (record_find_by_id; live: differs on every moby) */
    /* 0xB4 */ s16 bolts;                 /* bolt crates: the bolts it holds (11, 44 or 61 on Veldin) */
    /* 0xB6 */ u16 xp;                 /* XP the hero gets for it */
    /* 0xB8 */ struct Moby *parent;       /* its owner: func_L23_00309798 and func_L16_003E8580 set it; live, the wrench's is Ratchet */
    /* 0xBC */ u8 class_byte;          /* its use depends on the class */
    /* 0xBD */ u8 shadow_dir;             /* the shadow's direction: a row of the level's light directions, or 0xFF to fall
                                             along its own z axis (live: 1 for the hero, 0 for others) */
    /* 0xBE */ u8 pending_flags;          /* flag_set_second_pending */
    /* 0xBF */ u8 shadow_hide;            /* bit n leaves shape n out of its shadow; for the first eight */
    /* 0xC0 */ vu0_v4 matrix[3];          /* rows x, y and z; a gun's barrel runs along -y */
    /* 0xF0 */ vu0_v4 rotation;           /* angles x, y, z; matrix is made from it unless mode_flags has 0x100 */
};
/* size 0x100 */

/* A hit on a moby: one of the 64 records in the level's hit table. damage_queue_add writes it, the
 * victim's Moby.hit names it, and the victim's own update reads it with a mask of flag bits. */
struct MobyHit {
    /* 0x00 */ vu0_v4 point;               /* where it hit */
    /* 0x10 */ vu0_v4 momentum;            /* the push */
    /* 0x20 */ struct Moby *attacker;     /* who made it; splash damage credits the shooter */
    /* 0x24 */ s32 flags;                 /* a weaker hit on a moby that has one only adds its flags */
    /* 0x28 */ u8 unk_28;                 /* set to 0 */
    /* 0x29 */ u8 unk_29[3];
    /* 0x2C */ f32 damage;                /* a hit that is at least as strong replaces it */
    /* 0x30 */ s32 pushed;                /* 1 when momentum is longer than 0.0001 */
    /* 0x34 */ f32 damage_start;          /* the damage as it was filed */
    /* 0x38 */ struct Moby *victim;       /* the record is that moby's only while this matches */
    /* 0x3C */ s32 unk_3C;                /* set to 0 */
};
/* size 0x40 */

/* A class's animation sequence: this header, then one keyframe pointer per keyframe. */
struct MobySequence {
    /* 0x00 */ Vec4f bsphere;             /* bounding sphere */
    /* 0x10 */ u8 frame_count;            /* number of keyframes */
    /* 0x11 */ s8 sound;                  /* looped sound entry of the class for this sequence; negative for none */
    /* 0x12 */ u8 trigger_count;          /* {sound entry, frame x 16} pairs after the frame table */
    /* 0x13 */ u8 format;                 /* 0xFF when its keyframes are not compressed */
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ f32 rate;                  /* the animation advances by moby speed x this each frame */
    /* 0x1C */ void *frames[1];           /* one per keyframe; the top 4 bits of a compressed one's address are 0xF */
};

/* One entry of a class's sound table. */
struct MobyClassSound {
    /* 0x00 */ f32 near;                  /* up to this distance it has near_volume */
    /* 0x04 */ f32 far;                   /* from this distance on it has far_volume */
    /* 0x08 */ s32 far_volume;            /* 0x400 is the largest */
    /* 0x0C */ s32 near_volume;
    /* 0x10 */ s32 pitch_bend_min;        /* the bend is a random value between the two; 127 is a semitone
                                             (live: every value on Veldin is a multiple) */
    /* 0x14 */ s32 pitch_bend_max;
    /* 0x18 */ u8 loops;                  /* a loop only starts when the call has flag 4 */
    /* 0x19 */ u8 flags;                  /* bit 0: the volume falls with the square of the distance left */
    /* 0x1A */ s16 number;                /* the sound's number in its bank */
    /* 0x1C */ s32 bank;                  /* 0 is the level's; gadget_install sets a gun's to 4 */
};
/* size 0x20 */

/* A moby class: its models, joints, sounds and animations. moby_init reads most of it. */
struct MobyClass {
    /* 0x00 */ void *packets;             /* model packets: the near ones, the far ones, then the metal ones */
    /* 0x04 */ u8 near_count;             /* packets of the near model (hero: 60) */
    /* 0x05 */ u8 far_count;              /* packets of the simple model (hero: 22) */
    /* 0x06 */ u8 metal_count;            /* packets that shine like metal; not 0: Moby.metal_dist starts at 24 */
    /* 0x07 */ u8 metal_start;            /* the first metal packet's place in the table */
    /* 0x08 */ u8 joint_count;
    /* 0x09 */ u8 far_joint_count;        /* of the simple model */
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ u8 seq_count;              /* number of entries in sequences */
    /* 0x0D */ u8 sound_count;            /* number of entries in sounds */
    /* 0x0E */ u8 lod_dist;               /* goes to Moby.lod_dist */
    /* 0x0F */ u8 shadow_qw;              /* quadwords of its shadow shapes, which end where the skeleton starts; not 0:
                                             the moby gets mode flag 0x400 and a shadow range of 24 */
    /* 0x10 */ s32 collision;             /* collision data; goes to Moby.collision */
    /* 0x14 */ void *skeleton;            /* one 0x40-byte inverse bind matrix per joint */
    /* 0x18 */ void *joint_offsets;       /* 0x10 bytes per joint: x, y, z from its parent, then the parent */
    /* 0x1C */ void *points;              /* joint lists: a count, then a pointer per list */
    /* 0x20 */ void *gifs;                /* its texture packets: twelve texture numbers (0xFF ends them), then a pointer;
                                             the last one's pointer has the top bit set */
    /* 0x24 */ f32 scale;                 /* goes to Moby.scale; one class unit is scale / 1024 world units */
    /* 0x28 */ struct MobyClassSound *sounds;
    /* 0x2C */ u8 bangle_qw;              /* where the bangle table is, in quadwords from the class start; 0 for none */
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ s16 table_offset;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ s32 glow_color;            /* not 0: goes to Moby.glow_color and sets mode flag 0x10 */
    /* 0x44 */ u16 mode_flags;            /* goes into Moby.mode_flags; 0x1000: weapons can aim at it */
    /* 0x46 */ u8 kind;                   /* what it is; the weapons aim at kind 5, the creatures */
    /* 0x47 */ u8 armor_tint;             /* goes into Moby.armor_tint */
    /* 0x48 */ struct MobySequence *sequences[1]; /* seq_count of them, by Moby.cur_seq; 0 when the class has not got it */
};

/* An extra animation that plays on some joints of a moby, over its own. There are 16 of them in
 * moby_anim_layers; a moby's are a list from Moby.anim_layer. */
struct MobyAnimLayer {
    /* 0x00 */ s16 point;                 /* which joints: a list of the class's points */
    /* 0x02 */ s16 joint_count;           /* rows of pose */
    /* 0x04 */ u8 used;                   /* 0 when the slot is free */
    /* 0x05 */ u8 flags;                  /* events of this frame, as Moby.anim_flags */
    /* 0x06 */ u8 has_pose[2];            /* 1 when that keyframe is unpacked in pose_buffers */
    /* 0x08 */ f32 weight;                /* 0 does not show, 1 hides the moby's own animation */
    /* 0x0C */ void *joints;              /* the joints of the list */
    /* 0x10 */ void *pose;                /* where the blended pose goes */
    /* 0x14 */ struct MobyClass *pclass;
    /* 0x18 */ struct MobyClass *anim_class; /* the class whose sequences it plays */
    /* 0x1C */ struct MobyAnimLayer *next;
    /* 0x20 */ u8 prev_key;               /* it blends from this keyframe of prev_seq */
    /* 0x21 */ u8 cur_key;                /* to this one of cur_seq */
    /* 0x22 */ u8 prev_seq;
    /* 0x23 */ u8 cur_seq;
    /* 0x24 */ f32 anim_time;             /* 0 to 1 between the two */
    /* 0x28 */ f32 anim_speed;
    /* 0x2C */ f32 blend_rate;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 leaving;               /* 1 fades it out; hero_item_switch sets it when the hold type changes */
    /* 0x38 */ void *pose_buffers[2];     /* the two unpacked keyframes */
};
/* size 0x40 */

/* A keyframe that is not compressed, or one that was unpacked. The rotations follow it: one
 * quaternion of four s16 per joint (0x8000 is 1.0, stored inverted), then the scale entries and
 * the translation entries. */
struct MobyKeyframe {
    /* 0x00 */ f32 inv_ticks;             /* 1 / the frames that the keyframe lasts */
    /* 0x04 */ u16 time_stamp;            /* in sixteenths of an animation frame */
    /* 0x06 */ u16 size_qw;               /* quadwords after this header */
    /* 0x08 */ u16 joints_x8;             /* joint count x 8: where the scale entries start */
    /* 0x0A */ u16 scale_count;           /* entries of 8 bytes: x, y, z, the joint */
    /* 0x0C */ u16 trans_offset;          /* where the translation entries start */
    /* 0x0E */ u16 trans_count;           /* entries of 8 bytes: x, y, z, the joint */
};
/* size 0x10 */

/* A compressed keyframe, as the class holds it. Its bit stream follows. */
struct MobyKeyframePacked {
    /* 0x00 */ u16 ticks;                 /* frames that the keyframe lasts */
    /* 0x02 */ u16 time_stamp;            /* in sixteenths of an animation frame */
};
/* size 0x4 */

#endif /* STRUCTS_MOBY_H */
