#include "common.h"

typedef struct {
    u8 is_weapon;
    u8 p1[0x89];
    u16 max_ammo;
    u8 p8C[0x64];
} T_503930;

/* The pad (through D_001D52FC), as the hero's button checks read it. */
typedef struct {
    u8 pad0[0x1A0];
    u32 held;                      /* 0x1A0 */
    s32 pressed;                   /* 0x1A4 */
    u8 pad1A8[0x1B8 - 0x1A8];
    s32 released;                  /* 0x1B8 */
} Pad_5075D8;

/* localdecomp:start func_L01_005063E8 */
typedef struct { f32 start, end, reserved0, reserved1; } Range_005063E8;
__asm__(".extern D_L01_001DBD50, 4");
__asm__(".extern D_L01_001DBE00, 4");
__asm__(".extern D_L01_001DBE20, 4");
extern f32 D_L01_001DBD50;
extern Range_005063E8 D_L01_001DBE00[] __attribute__((section(".sdata")));
extern s32 D_L01_001DBE20[][2] __attribute__((section(".sdata")));
extern u8 D_001A4BE0[];
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);

typedef struct {
    u8 pad0[0x170];
    f32 own_speed;                      /* 0x170 */
    u8 pad174[0x1B4 - 0x174];
    f32 speed;                     /* 0x1B4 */
    u8 pad1B8[0x1C0 - 0x1B8];
    s32 count_1C0;                 /* 0x1C0 */
    u8 pad1C4[0x3EE - 0x1C4];
    u8 b3EE;                       /* 0x3EE */
    u8 pad3EF[0xC00 - 0x3EF];
    f32 anim_scale;                /* 0xC00 */
    u8 padC04[0x1434 - 0xC04];
    s16 strafing;                  /* 0x1434 */
    u8 strafe_back;                /* 0x1436 */
    u8 pad1437[0x16B0 - 0x1437];
    s32 camera_mode;               /* 0x16B0 */
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *moby;                      /* 0x25C0 */
    s32 state;                     /* 0x25C4 */
    s32 substate;                  /* 0x25C8 */
    u8 pad25CC[0x25E4 - 0x25CC];
    u8 body_kind;                       /* 0x25E4 */
} H_005063E8;

/* the moby class: its sequence table, each sequence's byte 0x10 its keyframe count */
typedef struct { u8 pad[0x48]; u8 *entry[1]; } Seqs_005063E8;

/* Sets the hero's walk animation and playback rate (+0xC00) from his speed. Body kinds 3
   (disguise) and 1 (Clank) only scale the rate; strafing backwards plays sequence 20; otherwise
   the substate picks set-off (sequence 3) or run (4), switching by the speed bands in
   D_L01_001DBE00. */
void func_L01_005063E8(void) {
    s32 old_substate;
    if (((H_005063E8 *)D_001A4BE0)->body_kind == 3) {
        ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->own_speed * D_L01_001DBD50;
        if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.7f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.7f;
        return;
    }
    if (((H_005063E8 *)D_001A4BE0)->body_kind == 1) {
        ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->own_speed * 75.0f;
        if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.5f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.5f;
        return;
    }
    if (((H_005063E8 *)D_001A4BE0)->strafing != 0 || (((H_005063E8 *)D_001A4BE0)->camera_mode == 1 && func_L01_004606E8(0x28, 2, 0, 0) != 0)) {
        if (((H_005063E8 *)D_001A4BE0)->strafe_back != 0) {
            if (((H_005063E8 *)D_001A4BE0)->moby[0x43] != 20)
                func_L01_0050FB40(20, 0, 9.0f);
            ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->speed * 5.0f / 6.0f * 25.0f;
            if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.7f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.7f;
            if (2.2f < ((H_005063E8 *)D_001A4BE0)->anim_scale) ((H_005063E8 *)D_001A4BE0)->anim_scale = 2.2f;
            return;
        }
    }
    if (((H_005063E8 *)D_001A4BE0)->moby[0x43] == 20) {
        func_L01_0050FB40(((H_005063E8 *)D_001A4BE0)->substate + 3, 0, 6.0f);
    } else if (((H_005063E8 *)D_001A4BE0)->count_1C0 > 3 && ((H_005063E8 *)D_001A4BE0)->b3EE == 0) {
        f32 speed = ((H_005063E8 *)D_001A4BE0)->speed;
        f32 band_start;
        s32 below_band;
        band_start = D_L01_001DBE00[((H_005063E8 *)D_001A4BE0)->substate].start * 0.020000001f;
        below_band = speed < band_start;
        if (below_band || D_L01_001DBE00[((H_005063E8 *)D_001A4BE0)->substate].end * 0.020000001f < speed) {
            old_substate = ((H_005063E8 *)D_001A4BE0)->substate;
            if (below_band) {
                if (speed < band_start) {
                    do {
                        --((H_005063E8 *)D_001A4BE0)->substate;
                    } while (speed < D_L01_001DBE00[((H_005063E8 *)D_001A4BE0)->substate].start * 0.020000001f);
                }
            } else {
                while (D_L01_001DBE00[((H_005063E8 *)D_001A4BE0)->substate].end * 0.020000001f < speed) ((H_005063E8 *)D_001A4BE0)->substate++;
            }
            if (((H_005063E8 *)D_001A4BE0)->substate < 0) ((H_005063E8 *)D_001A4BE0)->substate = 0;
            if (((H_005063E8 *)D_001A4BE0)->substate > 1) ((H_005063E8 *)D_001A4BE0)->substate = 1;
            if (old_substate != ((H_005063E8 *)D_001A4BE0)->substate) {
                u8 *moby = ((H_005063E8 *)D_001A4BE0)->moby;
                Seqs_005063E8 *moby_class = *(Seqs_005063E8 **)(moby + 0x24);
                s32 old_key_count = moby_class->entry[old_substate + 3][0x10];
                s32 new_key_count = moby_class->entry[((H_005063E8 *)D_001A4BE0)->substate + 3][0x10];
                /* carry the current keyframe over, scaled to the new sequence's length plus a
                   per-pair offset */
                s32 key_offset = D_L01_001DBE20[old_substate][((H_005063E8 *)D_001A4BE0)->substate];
                func_L01_0050FB40(((H_005063E8 *)D_001A4BE0)->substate + 3, (moby[0x41] * new_key_count / old_key_count + key_offset) % new_key_count, 7.0f);
            }
        }
    }
    switch (((H_005063E8 *)D_001A4BE0)->substate) {
    case 0:
        ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->speed * 130.83333f;
        if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.6f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.6f;
        if (4.0f < ((H_005063E8 *)D_001A4BE0)->anim_scale) ((H_005063E8 *)D_001A4BE0)->anim_scale = 4.0f;
        break;
    case 1:
        ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->speed * 10.833333f;
        if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.6f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.6f;
        if (2.2f < ((H_005063E8 *)D_001A4BE0)->anim_scale) ((H_005063E8 *)D_001A4BE0)->anim_scale = 2.2f;
        break;
    }
}
/* localdecomp:end func_L01_005063E8 */

/* localdecomp:start func_L01_00506820 */
extern u8 D_001A4BE0[];
extern void func_003C2880(s32);
/* Removes the moby held at hero +0x1A04, if any, and clears bits 0x41 of the mode flags
   (probably the hidden bits) on the back pack and on Clank on his back. */
void func_L01_00506820(void) {
    u8 *hero = D_001A4BE0;
    u8 *back_moby;
    if (*(s32 *)(hero + 6660) != 0) {
        func_003C2880(*(s32 *)(hero + 6660));
        *(s32 *)(hero + 6660) = 0;
    }
    back_moby = *(u8 **)(hero + 4848);
    if (back_moby != 0) {
        *(u16 *)(back_moby + 52) &= 0xffbe;
    }
    back_moby = *(u8 **)(hero + 4852);
    if (back_moby != 0) {
        *(u16 *)(back_moby + 52) &= 0xffbe;
    }
}
/* localdecomp:end func_L01_00506820 */

/* localdecomp:start func_L01_00506888 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_506888;

typedef struct {
    u8 pad0[0x48];
    s32 sequence;       /* 0x48 */
    u8 pad4C[0x50 - 0x4C];
    s32 hand_item;      /* 0x50: the item the hand needs, -1 for any */
    u8 pad54[0x58 - 0x54];
    f32 mean;           /* 0x58: seconds between plays */
    f32 cooldown;       /* 0x5C: seconds of cooldown */
    s32 cooldown_frames; /* 0x60 */
    u8 pad64[0x70 - 0x64];
} F_506888;

typedef struct {
    u8 pad0[0xE0];
    V_506888 pickup_point; /* 0xE0 */
    u8 pad_F0[0x1B8 - 0xF0];
    s32 state_timer;       /* 0x1B8 */
    u8 pad_1BC[0x208 - 0x1BC];
    s16 fidget_gap;        /* 0x208 */
    u8 pad20A[0xC08 - 0x20A];
    u32 anim_flags;        /* 0xC08: & 2 */
    u8 pad_C0C[0x25C0 - 0xC0C];
    void *hero_moby;       /* 0x25C0 */
    s32 state;             /* 0x25C4 */
    u8 pad_25C8[0x25D4 - 0x25C8];
    s32 prev_state;        /* 0x25D4 */
    u8 pad_25D8[0x25EC - 0x25D8];
    u8 hold_type;          /* 0x25EC: 0 none, 1 one hand, 2 both */
    u8 pad_25ED[0x2850 - 0x25ED];
    s32 health;            /* 0x2850 */
} H_506888;

extern u8 D_001A4BE0[];
extern s32 D_L01_002F44E0[];
extern F_506888 D_L01_002F4330[];
extern s32 D_001D545C;        /* the level number; no size hint: Ps2EeAs reads it with `lui` */
extern s32 func_L01_004DFD60(void);
extern s32 func_L01_004E9238(s32 slot);
extern f32 func_003824E0(f32 lo, f32 hi);
extern s32 func_003D3CB0(void *from, void *to, s32 mask, void *skip, s32 unk);

/* hero_fidget_pick: each idle frame picks a fidget (into *out) to play, or none. */
s32 func_L01_00506888(s32 *out) {
    H_506888 *hero = (H_506888 *)D_001A4BE0;
    s32 ready[20];
    s32 count = 0;
    s32 i;
    f32 total;
    f32 roll;

    if (hero->fidget_gap != 0) {
        return 0;
    }
    if (func_L01_004DFD60()) {
        *out = 3;
        if (D_L01_002F44E0[0] != 0) {
            return 0;
        }
        if ((hero->anim_flags & 2) == 0) {
            return 0;
        }
        if (func_003824E0(0.0f, 1.0f) < 0.33f) {
            return 1;
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        F_506888 *f = &D_L01_002F4330[i];
        s32 item;
        if (f->cooldown_frames != 0) {
            continue;
        }
        {
            /* a mean of 0 turns the fidget off (the 0 is a local so that the loop pass hoists it
               on its first run, ahead of the probe's 8.0, as retail has them) */
            f32 off = 0.0f;
            if (f->mean == off) {
                continue;
            }
        }
        item = func_L01_004E9238(0);
        if (f->hand_item != -1 && f->hand_item != item) {
            continue;
        }
        if (i == 2) {
            V_506888 top;
            V_506888 origin;
            if (D_001D545C != -1) {
                continue;
            }
            if (((H_506888 *)D_001A4BE0)->hold_type == 2) {
                continue;
            }
            origin = ((H_506888 *)D_001A4BE0)->pickup_point;
            top = ((H_506888 *)D_001A4BE0)->pickup_point;
            top.z = top.z + 8.0f;
            if (func_003D3CB0(&origin, &top, 2, ((H_506888 *)D_001A4BE0)->hero_moby, 0)) {
                continue;
            }
        }
        if (i == 3) {
            if (((H_506888 *)D_001A4BE0)->prev_state != 1) {
                continue;
            }
            if (!(((H_506888 *)D_001A4BE0)->state_timer < 0x2B)) {
                continue;
            }
            if (!(((H_506888 *)D_001A4BE0)->health < 2)) {
                continue;
            }
        }
        ready[count] = i;
        count++;
    }
    if (count == 0) {
        return 0;
    }
    total = 0.0f;
    for (i = 0; i < count; i++) {
        total = total + 1.0f / (f32)(s32)(((F_506888 *)D_L01_002F4330)[ready[i]].mean * 50.0f);
    }
    roll = func_003824E0(0.0f, 1.0f);
    if (roll < total) {
        for (i = 0; i < count; i++) {
            *out = ready[i];
            total = total - 1.0f / (f32)(s32)(((F_506888 *)D_L01_002F4330)[ready[i]].mean * 50.0f);
            if (total < roll) {
                break;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00506888 */

/* localdecomp:start func_L01_00506BB0 */
typedef struct {
    u8 pad0[0x160];
    f32 f160;                      /* 0x160 */
    u8 pad164[0x174 - 0x164];
    f32 f174;                      /* 0x174 */
    f32 f178;                      /* 0x178 */
    u8 pad17C[0x1E0 - 0x17C];
    s16 land_lockout;                      /* 0x1E0 */
    u8 pad1E2[0x3EE - 0x1E2];
    u8 b3EE;                       /* 0x3EE */
    u8 pad3EF[0x46C - 0x3EF];
    u8 jump_landed;                       /* 0x46C */
    u8 pad46D[0xC08 - 0x46D];
    u32 anim_flags;                /* 0xC08 */
    u8 padC0C[0x1474 - 0xC0C];
    u8 strafe_flag_wade;                      /* 0x1474 */
    u8 pad1475[0x25C4 - 0x1475];
    s32 state;                     /* 0x25C4 */
    s32 substate;                  /* 0x25C8 */
    u8 pad25CC[0x25EA - 0x25CC];
    u8 wading;                      /* 0x25EA */
    u8 pad25EB[0x280C - 0x25EB];
    s32 camera_request;                     /* 0x280C */
    u8 pad2810[0x2838 - 0x2810];
    f32 stick_mag;                 /* 0x2838 */
} H_00506BB0;
extern void func_L01_004EE850(s32, f32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_L01_0050FE88(s32, s32);
extern void func_003C4BB0(void *, f32);
extern s32 func_L01_004DFDB0(s32);
extern s32 D_L01_001DBE34;
extern Pad_5075D8 *D_001D52FC;
extern s32 func_003A3BB8(s32, s32);
extern void func_L01_005003D0(s32, s32);

/* Chooses what follows a landed jump from the buttons, the stick, his ground speed and how long
   ago he landed: state 0x2E, crouch, walk, skid or idle. May leave him in the current state. */
void func_L01_00506BB0(void) {
    ((H_00506BB0 *)D_001A4BE0)->camera_request = 0;
    if (((H_00506BB0 *)D_001A4BE0)->strafe_flag_wade != 0 && 0.010000001f < ((H_00506BB0 *)D_001A4BE0)->f174) {
        func_L01_005003D0(0x2E, 1);
        return;
    }
    func_L01_004EE850(0, 1.0f);
    if (D_001D52FC->held & func_003A3BB8(8, 0)) {
        func_L01_005003D0(4, 0);
        func_L01_0050FB40(13, 2, -2.0f);
        func_L01_0050FE88(3, 18);
        return;
    }
    if (0.3f < ((H_00506BB0 *)D_001A4BE0)->stick_mag && ((H_00506BB0 *)D_001A4BE0)->land_lockout == 0) {
        if (((H_00506BB0 *)D_001A4BE0)->strafe_flag_wade != 0 || ((H_00506BB0 *)D_001A4BE0)->wading != 0) {
            func_L01_005003D0(2, 1);
            return;
        }
        if (((s32 (*)(s32, s32))func_L01_005003D0)(2, 0)) {
            s32 frames = ((H_00506BB0 *)D_001A4BE0)->jump_landed >= 5 ? 12 : 7;
            ((H_00506BB0 *)D_001A4BE0)->substate = 1;
            func_L01_0050FB40(4, D_L01_001DBE34, frames);
            ((H_00506BB0 *)D_001A4BE0)->b3EE = 1;
        }
        return;
    }
    if ((0.060000002f < ((H_00506BB0 *)D_001A4BE0)->f178 && ((H_00506BB0 *)D_001A4BE0)->jump_landed >= 3)
        || ((H_00506BB0 *)D_001A4BE0)->state == 16) {
        if (((s32 (*)(s32, s32))func_L01_005003D0)(3, 0)) {
            func_L01_0050FB40(5, 0, -1.0f);
            func_003C4BB0(&((H_00506BB0 *)D_001A4BE0)->f160, 0.10000001f);
        }
        return;
    }
    if (((H_00506BB0 *)D_001A4BE0)->jump_landed < 11 && !(((H_00506BB0 *)D_001A4BE0)->anim_flags & 2)) {
        return;
    }
    if (!((s32 (*)(s32, s32))func_L01_005003D0)(0, 0)) {
        return;
    }
    if (func_L01_004DFDB0(0) == 0x4A) {
        func_L01_0050FB40(func_L01_004DFDB0(0), 0, 12.0f);
        return;
    }
    if (((H_00506BB0 *)D_001A4BE0)->anim_flags & 2) {
        func_L01_0050FB40(func_L01_004DFDB0(0), 0, -2.0f);
    }
}
/* localdecomp:end func_L01_00506BB0 */

/* localdecomp:start func_L01_00506E30 */
typedef struct {
    u8 pad0[0x178];
    f32 ground_speed;              /* 0x178: the speed the crouch jumps test (not named in hero.h) */
    u8 pad17C[0x1B8 - 0x17C];
    s32 state_timer;               /* 0x1B8: frames since the state began */
    u8 pad1BC[0x1E4 - 0x1BC];
    s16 thruster_wait;             /* 0x1E4: non-zero keeps the thruster dash from starting */
    u8 pad1E6[0x298 - 0x1E6];
    f32 f298;                      /* 0x298 */
    u8 pad29C[0x2A0 - 0x29C];
    f32 f2A0;                      /* 0x2A0 */
    u8 f2A4;                       /* 0x2A4: flag for the thruster dash */
    u8 pad2A5[0x25C4 - 0x2A5];
    s32 state;                     /* 0x25C4 */
    u8 pad25C8[0x2838 - 0x25C8];
    f32 stick_mag;                 /* 0x2838 */
    u8 pad283C[0x2884 - 0x283C];
    s16 unk_2884;                  /* 0x2884: must be 0 for the back-item jumps */
} H_506E30;
extern u8 D_001A4BE0[];
extern Pad_5075D8 *D_001D52FC;      /* a sized extern with no hint: Ps2EeAs reads it with `lui` */
extern u8 D_00142CA2[];
extern s32 func_L01_004FF5D8(void);
extern s32 func_003A3BB8(s32, s32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L01_00460778(s32, s32, s32, s32, s32);
extern s32 func_L01_004E9238(s32);
extern void func_L01_005003D0(s32, s32);

/* hero_crouch_jump: X from a crouch (or a jump's first frames) starts a jump; the back item
   says which. The flip and the back-item jumps share one state change (`change`); the standing
   jump (state 7) has its own, called as the value-returning function it is. With both calls of
   one type the compiler merges the two tails into one, which retail does not have. */
s32 func_L01_00506E30(void) {
    s32 state;
    s32 window;
    u32 crouch_button;
    s32 item;

    if (((H_506E30 *)D_001A4BE0)->state == 14) {
        return 0;
    }
    window = func_L01_004FF5D8();
    crouch_button = func_003A3BB8(8, 0);
    if (!((D_001D52FC->held & crouch_button) != 0 && window > 0
          && func_L01_00460778(func_003A3BB8(64, 0), 0x1F000, window + 4, window, 0) != 0)) {
        goto rest;
    }
    state = 11;
change:
    func_L01_005003D0(state, 1);
    return 1;
rest:
    if (((H_506E30 *)D_001A4BE0)->state_timer < 6) {
        return 0;
    }
    if (func_L01_004606E8(func_003A3BB8(64, 0), 7, 0, 0) == 0) {
        return 0;
    }
    item = func_L01_004E9238(3);
    if (item == 2 && D_00142CA2[0] != 0 && ((H_506E30 *)D_001A4BE0)->unk_2884 == 0) {
        if ((2.5f < ((H_506E30 *)D_001A4BE0)->f298 || ((H_506E30 *)D_001A4BE0)->f2A0 < 0.78539819f)
            && 0.7f < ((H_506E30 *)D_001A4BE0)->stick_mag
            && 0.018000001f < ((H_506E30 *)D_001A4BE0)->ground_speed) {
            state = 10;
            goto change;
        }
    }
    item = func_L01_004E9238(3);
    if (item == 3 && ((H_506E30 *)D_001A4BE0)->unk_2884 == 0) {
        if (0.7f < ((H_506E30 *)D_001A4BE0)->stick_mag
            && (2.5f < ((H_506E30 *)D_001A4BE0)->f298 || ((H_506E30 *)D_001A4BE0)->f2A4 != 0)
            && 0.018000001f < ((H_506E30 *)D_001A4BE0)->ground_speed) {
            if (((H_506E30 *)D_001A4BE0)->thruster_wait != 0) {
                return 1;
            }
            state = 16;
            goto change;
        }
    }
    item = func_L01_004E9238(3);
    if (item == 3 && ((H_506E30 *)D_001A4BE0)->unk_2884 == 0) {
        state = 13;
        goto change;
    }
    item = func_L01_004E9238(3);
    if (item == 2 && ((H_506E30 *)D_001A4BE0)->unk_2884 == 0 && D_00142CA2[0] != 0) {
        state = 15;
        goto change;
    }
    ((s32 (*)(s32, s32))func_L01_005003D0)(7, 1);
    return 1;
}
/* localdecomp:end func_L01_00506E30 */

/* localdecomp:start func_L01_005070E0 */
typedef int Q_005070E0 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_005070E0;
typedef struct {
    u8 pad0[0x80]; V_005070E0 pos; u8 pad90[8]; f32 yaw;
    u8 pad9C[0x74]; f32 vx,vy; u8 pad118[0x5C]; f32 own_speed_b;
    u8 pad178[0x10C]; f32 radius; u8 pad288[0x2338]; void *moby;
    u8 pad25C4[0x30]; u8 up_mode;
} H_005070E0;
extern u8 D_001A4BE0[];
extern V_005070E0 D_L01_001EAA20;
/* Returns 1 when there is ground close ahead: with him moving roughly the way he faces and fast
   enough, a collision line 0.75 of his radius ahead hits less than 0.395 above his height and
   less than 1 below it. The walk uses this to avoid starting a fall. Returns 0 in up mode 2. */
s32 func_L01_005070E0(void)
{
    extern f32 func_0038D160(f32,f32);
    extern f32 func_0038DBA0(f32,f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    H_005070E0 *hero = (H_005070E0 *)D_001A4BE0;
    V_005070E0 probe_top, probe_bottom;
    f32 height_difference;
    if (hero->up_mode == 2) return 0;
    if (hero->own_speed_b < hero->radius / 17.0f) return 0;
    if (func_0038DBA0(func_0038D160(hero->vx,hero->vy),hero->yaw) > 0.5235987901687622f) return 0;
    *(Q_005070E0 *)&probe_top = *(Q_005070E0 *)&hero->pos;
    probe_top.x += func_0038D098(hero->yaw) * (hero->radius * 0.75f);
    probe_top.y += func_0038D0B0(hero->yaw) * (hero->radius * 0.75f);
    *(Q_005070E0 *)&probe_bottom = *(Q_005070E0 *)&probe_top;
    probe_top.z += 0.4950000047683716f;
    probe_bottom.z -= 1.0f;
    if (func_003D3CB0(&probe_top,&probe_bottom,2,hero->moby,0)) {
        height_difference = D_L01_001EAA20.z - hero->pos.z;
        if (height_difference < 0.39500001072883606f && height_difference > -1.0f) return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_005070E0 */

/* localdecomp:start func_L01_00507268 */
typedef struct {
    u8 p0[0x160]; f32 f160; u8 p164[0x1B4-0x164]; f32 speed;
    u8 p1B8[0xE78-0x1B8]; s32 fire_layers; u8 pE7C[8]; s32 fire_layers_fade;
    u8 pE88[0x25E9-0xE88]; u8 firing; u8 p25EA; u8 firing_held;
    u8 p25EC[0x2830-0x25EC]; s32 fire_sequence, fire_item; u8 p2838[0x2874-0x2838]; s16 gun_arm_raised;
} Hero_00507268;
/* 0xF0 bytes per row; the handle is the row's one field this function reads. */
typedef struct {u8 pad[0x24]; s32 fire_anim; u8 tail[0xF0-0x28];} Row_00507268;
extern Row_00507268 D_L01_002C5600_00507268[];
extern u8 D_001425C0[];
extern u8 D_001A4BE0[];
/* The skid's exit while firing a hold-to-fire gun with the arm not raised: enters idle, caps his
   speed at 0.03 and plays the gun's whole-body firing animation. Returns 1 if it did. If the
   hand item is no longer the one firing, it stops firing and returns 0. */
s32 func_L01_00507268(void) {
    extern s32 func_L01_004E9238(s32);
    extern void func_L01_004EAA80(s32);
    extern void func_L01_005003D0(s32,s32);
    extern void func_003C4BB0(void *,f32);
    extern void func_L01_0050FB40(s32,s32,f32);
    Hero_00507268 *hero=(Hero_00507268 *)D_001A4BE0;
    s32 item, fire_anim;
    if(!hero->firing) return 0;
    if(!hero->firing_held) return 0;
    if(hero->gun_arm_raised) return 0;
    item=func_L01_004E9238(0);
    if(item!=hero->fire_item) {func_L01_004EAA80(item);return 0;}
    fire_anim=((Row_00507268 *)D_L01_002C5600_00507268)[D_001425C0[item]].fire_anim;
    /* The file declares this void; retail tests its result, so call it through a
       returning pointer the way func_L01_00506E30 does. */
    if(((s32 (*)(s32,s32))func_L01_005003D0)(0,0)) {
        func_003C4BB0(&hero->f160,0.030000001f);
        if(0.030000001f<hero->speed) hero->speed=0.030000001f;
        func_L01_0050FB40(fire_anim,0,9.0f);
        if(hero->fire_layers) hero->fire_layers_fade=1;
        hero->fire_sequence=fire_anim;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00507268 */

/* localdecomp:start func_L01_00507380 */
/* hero_lock_on (open-rac-engine lock_on.rs): picks the lock-on target through target_search
   (func_L01_004E9980). Its float arguments come before the ints in the prototype: same
   registers either way, but that order gives retail's argument setup. */
extern u8 D_001A4BE0[];
extern u8 D_00142A60[];
extern u8 D_L01_001E2A40[];
extern s32 D_001D4C38;
extern s32 D_001D545C;
extern f32 func_0038CF00(void *, void *);
extern void *func_L01_004E9980(void *from, f32 range, f32 yaw, f32 cone, f32 rise, s32 cls, s32 flag);

typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad90[0x98 - 0x90];
    f32 yaw;
    u8 pad9C[0x1228 - 0x9C];
    s32 held_item;
    u8 pad122C[0x1430 - 0x122C];
    void *lock_target;
    u8 pad1434[0x16B0 - 0x1434];
    s32 camera_mode;
    u8 pad16B4[0x25C4 - 0x16B4];
    s32 state;
} H_507380;
typedef struct {
    u8 pad0[0x1A0];
    u32 held;
    u32 pressed;
} P_507380;
typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x30 - 0x21];
    unsigned long flags;
} T_507380;
typedef struct {
    u8 pad0[0x1B0];
    u16 count;
    u8 pad1B2[0x1B4 - 0x1B2];
    u32 time;
    u32 levels;
} K_507380;
extern K_507380 D_001A7C10_507380;
extern P_507380 *D_001D52FC_507380;

/* hero_lock_on: holding L2 and R2, a new press picks a target near the middle of the view (else
   near his facing); the target is dropped beyond 30 u, when a button is let go, or when it dies,
   and a death is counted */
void func_L01_00507380(void) {
    u32 time;
    u8 *cam;
    unsigned long flag_bits;

    if (((H_507380 *)D_001A4BE0)->held_item < 0 || !(((flag_bits = D_00142A60[((H_507380 *)D_001A4BE0)->held_item]) >> 5) & 1)
        || ((H_507380 *)D_001A4BE0)->camera_mode == 1) {
        ((H_507380 *)D_001A4BE0)->lock_target = 0;
        return;
    }
    if (((H_507380 *)D_001A4BE0)->state == 0x31) {
        ((H_507380 *)D_001A4BE0)->lock_target = 0;
        return;
    }
    if (((H_507380 *)D_001A4BE0)->lock_target != 0) {
        if (func_0038CF00(((H_507380 *)D_001A4BE0)->pos,
                          ((T_507380 *)((H_507380 *)D_001A4BE0)->lock_target)->pos) > 30.0f) {
            ((H_507380 *)D_001A4BE0)->lock_target = 0;
        }
        if ((D_001D52FC_507380->held & 3) != 3) {
            ((H_507380 *)D_001A4BE0)->lock_target = 0;
        }
        if (((H_507380 *)D_001A4BE0)->lock_target == 0) {
            return;
        }
        if ((((T_507380 *)((H_507380 *)D_001A4BE0)->lock_target)->flags & 0x100200000000UL) == 0x100000000000UL) {
            {
                u8 st = ((T_507380 *)((H_507380 *)D_001A4BE0)->lock_target)->state;
                if (st == 0xFE) goto drop;
                if (st == 0xFD) goto drop;
                if (((u8 *)((H_507380 *)D_001A4BE0)->lock_target)[0x31] != 0) {
                    return;
                }
            }
drop:
        }
        ((H_507380 *)D_001A4BE0)->lock_target = 0;
        if (D_001A7C10_507380.count < 0xFFFF) {
            D_001A7C10_507380.count++;
        }
        time = (D_001D4C38 * 5 + 2) / 6;
        if (D_001A7C10_507380.time < time) {
            D_001A7C10_507380.time = time;
        }
        D_001A7C10_507380.levels |= 1 << D_001D545C;
        D_001A7C10_507380.levels |= 0x80000000;
        return;
    }
    if ((D_001D52FC_507380->held & 3) != 3) {
        return;
    }
    if ((D_001D52FC_507380->pressed & 3) == 0) {
        return;
    }
    cam = D_L01_001E2A40;
    {
        u8 *aim = cam + 0x380;
        f32 yaw = *(f32 *)(cam + 0x18);
        ((H_507380 *)D_001A4BE0)->lock_target = func_L01_004E9980(aim, 25.0f, yaw, 0.61086524f, 1.2217305f, 5, 1);
    }
    if (((H_507380 *)D_001A4BE0)->lock_target == 0) {
        ((H_507380 *)D_001A4BE0)->lock_target = func_L01_004E9980(D_001A4BE0, 25.0f, ((H_507380 *)D_001A4BE0)->yaw, 0.61086524f, 1.2217305f, 5, 1);
    }
}
/* localdecomp:end func_L01_00507380 */

LINKER_REMNANT("asm/levels", func_L01_005075D0);

/* localdecomp:start func_L01_005075D8 */
typedef struct {
    u8 pad0[0x25C4];
    s32 state;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 no_firing;
    u8 pad25EE[0x2880 - 0x25EE];
    s16 quick_switch_tap[2];
    u8 pad2884[0x28C0 - 0x2884];
    u8 quick_switch_request; /* taken by hero_quick_switch */
} Hero_5075D8;
extern u8 D_001A4BE0[];
extern Pad_5075D8 *D_001D52FC;
extern s32 D_L01_002D15F0[];
extern s32 D_L01_002E5F30[];
extern void func_0038CB00(void *a0);
extern void func_L01_00422430(void);

/* hero_quick_switch_button: Triangle pressed opens a 17-frame window; released inside it, asks for a quick switch */
void func_L01_005075D8(void) {
    s16 *tap = ((Hero_5075D8 *)D_001A4BE0)->quick_switch_tap;
    Hero_5075D8 *hero = (Hero_5075D8 *)D_001A4BE0;
    s32 state;

    func_0038CB00(&tap[0]);
    func_0038CB00(&tap[1]);
    state = hero->state;
    if (state == 0x37 || state == 0x13 || state == 0x15 || state == 0x88 || state == 0x14) {
        return;
    }
    if (hero->no_firing != 0) {
        return;
    }
    if (D_L01_002D15F0[0] != 0) {
        return;
    }
    if (D_L01_002E5F30[0] != 0 || D_L01_002E5F30[9] != -1) {
        return;
    }
    if (D_001D52FC->pressed & 0x10) {
        hero->quick_switch_tap[0] = 17; /* frames */
    }
    if (hero->quick_switch_tap[0] != 0 && (D_001D52FC->released & 0x10)) {
        hero->quick_switch_request = 1;
        func_L01_00422430();
        if (hero->quick_switch_tap[1] == 0) {
            hero->quick_switch_tap[1] = 17;
        }
    }
}
/* localdecomp:end func_L01_005075D8 */

/* localdecomp:start func_L01_005076D8 */
typedef struct {
    u8 pad0[0x10];
    s32 recent_guns[1];
} S_503760;

extern S_503760 D_00142660;

/* Moves the first entry of the recent guns list behind the other non-empty ones among its first
   count places. */
void func_L01_005076D8(s32 count) {
    s32 front = D_00142660.recent_guns[0];
    s32 last_filled = 0;
    s32 i;
    for (i = 1; i < count; i++) {
        if (D_00142660.recent_guns[i] != 0) {
            D_00142660.recent_guns[i - 1] = D_00142660.recent_guns[i];
            last_filled = i;
        }
    }
    D_00142660.recent_guns[last_filled] = front;
}
/* localdecomp:end func_L01_005076D8 */

/* localdecomp:start func_L01_00507738 */
typedef struct {
    u8 pad0[0x1228];
    s32 held_item; /* 9 the wrench */
    u8 pad122C[0x25F8 - 0x122C];
    s32 hand_item_request;
    u8 pad25FC[0x2880 - 0x25FC];
    s16 quick_switch_tap[2];
    u8 pad2884[0x28C0 - 0x2884];
    u8 quick_switch_request;
} Hero_507738;
typedef struct {
    u8 pad0[0x174];
    u16 quick_switches;
    u8 pad176[2];
    u32 quick_switch_time;
    u32 quick_switch_levels; /* a bit per level, and bit 31 */
} Stats_507738;
extern u8 D_001A4BE0[];
extern S_503760 D_00142660;
extern s32 D_001427F0[];
extern u8 D_001425C0[];
extern T_503930 D_L01_002C5600[];
extern Stats_507738 D_001A7C10;
extern s32 D_001D4C38;
extern s32 D_001D4C40;
extern s32 D_001D545C;
extern s32 func_L01_00511950(s32 arg0);
extern void func_L01_005076D8(s32 n);

/* hero_quick_switch: from the wrench to the equipped gun; otherwise turns the recent guns round
   among the first three until a gun with ammo leads, and asks to switch to it */
void func_L01_00507738(void) {
    s32 gun;
    s32 first;
    u32 time;

    if (((Hero_507738 *)D_001A4BE0)->quick_switch_request == 0) {
        return;
    }
    ((Hero_507738 *)D_001A4BE0)->quick_switch_request = 0;
    if (((Hero_507738 *)D_001A4BE0)->held_item != 9) {
        first = D_00142660.recent_guns[0];
        do {
            func_L01_005076D8(3);
            gun = D_00142660.recent_guns[0];
            /* rounds left, or a gun that uses none */
            if (D_001427F0[gun] != 0) {
                break;
            }
            if ((D_L01_002C5600 + D_001425C0[gun])->max_ammo == 0) {
                break;
            }
        } while (gun != first);
    } else {
        gun = func_L01_00511950(D_001D4C40);
    }
    if (((Hero_507738 *)D_001A4BE0)->held_item == gun) {
        return;
    }
    if (D_001A7C10.quick_switches < 0xFFFF) {
        D_001A7C10.quick_switches++;
    }
    /* the frame counter times 5/6, rounded */
    time = (D_001D4C38 * 5 + 2) / 6;
    if (D_001A7C10.quick_switch_time < time) {
        D_001A7C10.quick_switch_time = time;
    }
    D_001A7C10.quick_switch_levels |= 1 << D_001D545C;
    D_001A7C10.quick_switch_levels |= 0x80000000;
    ((Hero_507738 *)D_001A4BE0)->hand_item_request = gun;
    ((Hero_507738 *)D_001A4BE0)->quick_switch_tap[0] = 0;
    ((Hero_507738 *)D_001A4BE0)->quick_switch_tap[1] = 0;
}
/* localdecomp:end func_L01_00507738 */

/* localdecomp:start func_L01_005078C0 */
extern S_503760 D_00142660;
typedef struct {
    u8 p0[0x10];
    s32 recent_guns[8];
} L_503930;
extern s32 func_L01_00418F70(s32);
extern u8 D_001425C0[];
extern T_503930 D_L01_002C5600[];
extern s32 D_001427F0[];

/* Moves an item to the front of the recent guns list, ignoring the wrench (9), items 22, 30 and
   35, and items that are neither weapons nor found by func_L01_00418F70. If it comes from past
   the third place, the last empty gun among the first three is dropped first. */
void func_L01_005078C0(s32 item) {
    s32 place;
    s32 i;
    if (item == 9 || item == 30 || item == 22 || item == 35) return;
    if (D_L01_002C5600[D_001425C0[item]].is_weapon == 0 && !func_L01_00418F70(item)) return;
    place = -1;
    for (i = 0; i < 8; i++) {
        if ((*(L_503930 *)&D_00142660).recent_guns[i] == item) {
            place = i;
            break;
        }
    }
    if (place == 0) return;
    if (place >= 3 || place == -1) {
        s32 empty_place = -1;
        s32 j;
        for (j = 2; j >= 0; j--) {
            s32 gun = (*(L_503930 *)&D_00142660).recent_guns[j];
            if (gun != 0 && D_001427F0[gun] == 0 && (D_L01_002C5600 + D_001425C0[gun])->max_ammo != 0) {
                empty_place = j;
                break;
            }
        }
        if (empty_place != -1) {
            for (j = empty_place; j < 7; j++) {
                (*(L_503930 *)&D_00142660).recent_guns[j] = (*(L_503930 *)&D_00142660).recent_guns[j + 1];
                if (place == j + 1) place--;
            }
            (*(L_503930 *)&D_00142660).recent_guns[7] = 0;
        }
    }
    if (place != -1) {
        for (i = place; i < 7; i++) {
            (*(L_503930 *)&D_00142660).recent_guns[i] = (*(L_503930 *)&D_00142660).recent_guns[i + 1];
        }
        (*(L_503930 *)&D_00142660).recent_guns[7] = 0;
    }
    {
        s32 k;
        for (k = 7; k > 0; k--) {
            (*(L_503930 *)&D_00142660).recent_guns[k] = (*(L_503930 *)&D_00142660).recent_guns[k - 1];
        }
    }
    (*(L_503930 *)&D_00142660).recent_guns[0] = item;
}
/* localdecomp:end func_L01_005078C0 */
