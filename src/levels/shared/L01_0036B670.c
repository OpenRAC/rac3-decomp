#include "common.h"

typedef struct {
    u8 pad0[104];
    u8 *inner;
} Obj3899C0;
typedef struct {
    u8 b[8];
} Pair_371CB8;
typedef struct {
    u8 pad0[16];
    f32 pos[4];
    u8 pad32[4];
    s32 i36;
    s32 i40;
    u8 pad44[4];
    f32 f48;
} Obj_371CB8;
typedef struct {
    u8 pad_0[0x80];
    f32 x;                     /* 0x80: position */
    f32 y;                     /* 0x84 */
    u8 pad_88[0x1210 - 0x88];
    s32 fire_button;           /* 0x1210: the button the item fires on */
    u8 pad_1214[0x25C0 - 0x1214];
    u8 *camera;                /* 0x25C0 */
    s32 state;                 /* 0x25C4: the hero's state (0x1D aiming) */
    u8 pad_25C8[0x25ED - 0x25C8];
    u8 no_firing;              /* 0x25ED: guns refuse to fire while set */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 mode;                  /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aiming_fire_wait;      /* 0x28BC: 40 outside state 29 */
} Hero_3727B8;

/* localdecomp:start func_L01_0036B670 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036B670;
typedef struct {
    Vec_0036B670 vec;
    u8 *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} Packet_0036B670;
typedef struct {
    u8 pad0[0x20];
    u8 phase;
    u8 pad21[0x7C - 0x21];
    s16 bangles;
} Moby_0036B670;
typedef struct {
    f32 cooldown;
    s16 sound_delay;
    s16 fire_delay;
    s16 muzzle_frames;
    s16 beam_frames;
    f32 spin_angle;
    Vec_0036B670 muzzle_pos;
    f32 muzzle_fade_step;
    f32 beam_fade_step;
    f32 swirl_angle_a;
    f32 swirl_angle_b;
    Vec_0036B670 shot_dir;
    s32 flash_frames;
    f32 flash_fade_step;
    s32 strong_shake;
    s32 rumble_slot;
    s32 charge_frames;
    s32 charged;
    s32 charge_sound_slot;
    s32 recover_frames;
} Vars_0036B670;
typedef struct {
    u8 pad0[0xBD8];
    u8 *fBD8;
    u8 pad0BDC[0x1210 - 0xBDC];
    s32 fire_button;
    u8 pad1214[0x1220 - 0x1214];
    s32 f1220;
    u8 pad1224[0x1430 - 0x1224];
    u8 *f1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 f16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 f16D4;
    s32 f16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *camera;
    s32 state;
    u8 pad25C8[4];
    s32 f25CC;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 b25E9;
    u8 pad25EA[0x25ED - 0x25EA];
    u8 no_firing;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 h2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 f28BC;
} Hero_0036B670;
typedef struct { u8 pad0[0x1A0]; s32 w1A0; s32 w1A4; } Pad_0036B670;
typedef struct { u8 p0; u8 kind; u8 p2[0x22]; s32 i24; u8 p28[0x50 - 0x28]; f32 f50; u8 p54[0x6C - 0x54]; f32 f6C; u8 p70[0xF0 - 0x70]; } Row_0036B670;
typedef struct { u8 pad[0x1A0]; u8 *p1A0; } T_221098_0036B670;
typedef struct { u8 pad[0xD0]; u8 bD0; u8 padD1[0xDC - 0xD1]; u8 *wDC; u8 padE0[0x80 - 0x60]; } Slot_0036B670;
extern Hero_0036B670 D_001A4BE0_0036B670;
extern Pad_0036B670 *D_001D52FC_0036B670;
extern Row_0036B670 D_L01_002C5600_0036B670[];
extern u8 D_001425C0[];
extern u8 D_00142A60[];
extern s32 D_L01_001D6694_36B670;
__asm__(".extern D_L01_001D6694_36B670, 4");
extern s32 D_L01_001D6694_0036B670;
extern s32 D_001D545C;
extern s32 D_L01_001D7BE0;
__asm__(".extern D_L01_001D7BE0, 4");
extern u8 D_L01_001D66B0_0036B670[8];
extern T_221098_0036B670 D_L01_00221098_0036B670;
extern u8 D_001A30B0[];
extern u8 D_L01_002B38C0[];
extern u8 *D_L01_001EEA80[];
extern Vec_0036B670 D_L01_001E29E0_0036B670[];
typedef struct { u8 p0[0x20]; f32 f20; u8 p24[4]; s32 f28; s32 f2C; f32 f30; u8 p34[4]; s32 f38; } Shake_0036B670;
extern Shake_0036B670 D_L01_001E2A40_0036B670;
extern s32 D_L01_001E1D14;
__asm__(".extern D_L01_001E1D14, 4");
extern s32 D_L01_001E1D18_36B670;
__asm__(".extern D_L01_001E1D18_36B670, 4");
extern s32 D_L01_001E1D1C;
extern s32 D_L01_001E1D14_0036B670;
extern s32 D_L01_001E1D18_0036B670;
extern s32 D_L01_001DD810;
__asm__(".extern D_L01_001DD810, 4");
extern s32 D_L01_001DD814;
__asm__(".extern D_L01_001DD814, 4");
extern s32 D_L01_001DD818;
__asm__(".extern D_L01_001DD818, 4");
extern s32 D_L01_001DD81C;
__asm__(".extern D_L01_001DD81C, 4");
extern s32 D_L01_001DD820;
__asm__(".extern D_L01_001DD820, 4");
extern s32 D_L01_001DD844;
__asm__(".extern D_L01_001DD844, 4");
extern s32 D_L01_001DD84C;
__asm__(".extern D_L01_001DD84C, 4");
extern s32 D_L01_001DD850;
__asm__(".extern D_L01_001DD850, 4");
extern f32 D_L01_001DD858_36B670;
__asm__(".extern D_L01_001DD858_36B670, 4");
extern f32 D_L01_001DD85C_36B670;
__asm__(".extern D_L01_001DD85C_36B670, 4");
extern f32 D_L01_001DD860;
__asm__(".extern D_L01_001DD860, 4");
extern f32 D_L01_001DD864;
__asm__(".extern D_L01_001DD864, 4");
/* Update for the Shock Blaster. Handles charging (from the second level up), the fire conditions
   and timers, then the shot itself: damage to mobys touching balls along the barrel and 23 short
   hitscan rays. */
void func_L01_0036B670(Moby_0036B670 *moby) {
    extern s32 func_0038CB00(s16 *);
    extern s32 func_0038CAD0(s32 *);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_005003D0(s32, s32);
    extern void func_L01_0040E050(void *);
    extern s32 func_L01_004CB1F0(f32, f32);
    extern void func_L01_003F6F20(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 func_L01_005119E0(s32);
    extern void func_003C2F58(s32, s32, void *);
    extern s32 func_L01_004AA710(void *, s32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 func_L01_005118D0(s32, s32);
    extern void func_L01_004EA7D8(s32);
    extern s32 func_L01_003F2058(void *, s32);
    extern f32 func_00382538(void);
    extern void func_L01_003F2278(s32, s32);
    extern void func_L01_00404A10(void *, void *);
    extern void func_L01_0036D018(void *);
    extern void func_L01_0036DB20(s32);
    extern void func_L01_0036D8C8(u8 *);
    extern void func_L01_00457588(void *, void *, void *, f32);
    extern void func_L01_0036CB08();
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_003D4D00(void *, s32, void *, s32, f32);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_0034C9F0(void *, s32, void *);
    extern void func_0038CF68(void *dst, void *src, f32 s);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern void func_003A4F28(s32);
    extern u8 *func_L01_0036C828(u8 *, vu0_v4 *, vu0_v4 *, f32 *, f32);
    Packet_0036B670 damage_record;
    Vec_0036B670 V30, V40, muzzle_pos;
    u8 *hit_mobys[23];
    s32 saved_word_98[23];
    Vec_0036B670 ray_forward, ray_side, ray_dir, ray_end;
    Vars_0036B670 *vars = *(Vars_0036B670 **)((u8 *)moby + 0x68);
    s32 can_fire = 0, wants_fire = 0, hit_count = 0, touched_count = 0;
    u8 *hit_moby;
    f32 pitch_angle;

    if (moby->phase == 0) {
        moby->phase = 1;
        vars->muzzle_frames = 0;
        vars->beam_frames = 0;
        vars->rumble_slot = -1;
        vars->charge_sound_slot = -1;
        vars->charge_frames = 0;
        D_L01_001E1D1C = 0;
    }
    if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind >= 2)
        D_00142A60[0x27] |= 0x20;
    if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind >= 3)
        D_00142A60[0x27] |= 2;
    if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind >= 2)
        moby->bangles = 3;
    else if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind == 1)
        moby->bangles = 2;
    if (D_001A4BE0_0036B670.f1430)
        D_001A4BE0_0036B670.fBD8 = D_001A4BE0_0036B670.f1430;
    if (D_L01_001DD84C) {
        if (func_0038CB00(&vars->sound_delay)) {
            D_L01_001DD84C = 0;
            func_003A52A0(2, 0, moby);
        }
    }
    if (moby->phase == 6) {
        if (func_0038CAD0(&vars->recover_frames))
            moby->phase = 1;
    }
    if (D_001A4BE0_0036B670.state == 1)
        func_L01_005003D0(0x1D, 1);
    func_L01_0040E050(vars);
    if (D_001A4BE0_0036B670.state == 0x1D || D_001A4BE0_0036B670.f16B0) {
        s32 reticle_color = func_L01_004CB1F0(0.949999988079071f, 150.0f);
        func_L01_003F6F20(0, moby, reticle_color, 0, 0x5B, -1, 4, 1.0f, 1.5707963705062866f, 90.0f, 0.5f, 0.5f,
                          D_L01_001DD860, D_L01_001DD864);
    } else {
        D_001A4BE0_0036B670.f16D4 = 0;
        D_001A4BE0_0036B670.f16D8 = 0;
    }
    {
    s32 ball;
    can_fire = 1;
    if (D_001A4BE0_0036B670.state == 0x1D) {
        if (func_0038CAD0(&D_001A4BE0_0036B670.f28BC) == 0)
            can_fire = 0;
    } else
        D_001A4BE0_0036B670.f28BC = 0x21;
    if (D_001A4BE0_0036B670.state == 0x74 || D_L01_001D6694_36B670) {
        vars->charge_frames = 0;
        vars->charged = 0;
    }

    if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind != 0) {
        if ((D_001D52FC_0036B670->w1A0 & D_001A4BE0_0036B670.fire_button) && func_L01_005119E0(-1) && !D_001A4BE0_0036B670.no_firing
            && !D_L01_001D6694_0036B670 && D_001A4BE0_0036B670.state != 0x74) {
            if ((u32)vars->charge_frames < 0x14) {
                wants_fire = 1;
            } else {
                wants_fire = 0;
            }

            vars->charge_frames = vars->charge_frames + 1;
            func_003C2F58((s32)moby, 0, &vars->muzzle_pos);
            if (func_L01_004AA710(moby, vars->charge_sound_slot) == 0)
                vars->charge_sound_slot = func_003A52A0(4, 4, moby);
            if (vars->charge_frames >= 0x42) {
                vars->charged = 1;
                {
                    s32 i;
                for (i = 0; i < 2; i++) {
                    s32 life = (func_00382498(10, 20) * 5 + 2) / 6;
                    u8 *p = func_L01_004713C8(&vars->muzzle_pos, D_L01_001D66B0_0036B670, life, 0x965050, func_00382498(-1, -3), 0x40, 0, 0,
                                              42000.0f, 178500.0f, -0.0004000000189989805f);
                    if (p != 0)
                        p[2] = D_L01_00221098_0036B670.p1A0[func_00382498(0, 3)];
                }
                }
            } else {
                {
                    s32 j;
                for (j = 0; j < 2; j++) {
                    s32 life = (func_00382498(10, 20) * 5 + 2) / 6;
                    u32 color = ((vars->charge_frames + 0x20) << 16) | 0x8000 | (0xFF - vars->charge_frames / 2);
                    u8 *p = func_L01_004713C8(&vars->muzzle_pos, D_L01_001D66B0_0036B670, life, color, func_00382498(-1, -3), vars->charge_frames / 3, 0, 0,
                                              21000.0f, 115500.0f, -0.0004000000189989805f);
                    if (p != 0)
                        p[2] = D_L01_00221098_0036B670.p1A0[func_00382498(0, 3)];
                }
                }
            }
        } else {
            if ((D_001D52FC_0036B670->w1A4 & D_001A4BE0_0036B670.fire_button) && !func_L01_005119E0(-1))
                func_003A52A0(3, 0, moby);
            if (vars->charge_frames >= 0x42) wants_fire = 1; else wants_fire = 0;
            vars->charge_frames = 0;
            if (vars->charge_sound_slot != -1) {
                u8 *sound_slot = D_001A30B0 + vars->charge_sound_slot * 128;
                if (*(Moby_0036B670 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    func_003A4F28(vars->charge_sound_slot);
                }
            }
            vars->charge_sound_slot = -1;
        }
    } else {
        if ((D_001D52FC_0036B670->w1A0 & D_001A4BE0_0036B670.fire_button) || ((D_001D52FC_0036B670->w1A0 & 8) && D_001A4BE0_0036B670.state == 0x1D)) wants_fire = 1; else wants_fire = 0;
    }

    if (wants_fire && !D_001A4BE0_0036B670.no_firing && moby->phase == 1 && vars->cooldown == 0.0f && D_001A4BE0_0036B670.f1220 >= 0x13
        && can_fire && !D_L01_001D6694_36B670 && D_001A4BE0_0036B670.state != 0x74) {
        if (func_L01_005119E0(-1)) {
            if (*(u8 *)(D_001A4BE0_0036B670.camera + 0x43) == (D_L01_002C5600_0036B670 + D_001425C0[0x27])->i24
                || D_001A4BE0_0036B670.f25CC != 0 || D_001A4BE0_0036B670.h2874 != 0) {
                vars->fire_delay = (D_L01_001DD810 * 5 + 2) / 6;
                vars->muzzle_frames = (D_L01_001DD818 * 5 + 2) / 6;
                vars->beam_frames = (D_L01_001DD820 * 5 + 2) / 6;
                vars->strong_shake = 1;
            } else {
                vars->fire_delay = 2;
                vars->muzzle_frames = (D_L01_001DD814 * 5 + 2) / 6;
                vars->beam_frames = (D_L01_001DD81C * 5 + 2) / 6;
                vars->strong_shake = 0;
            }
            func_L01_005118D0(-1, 1);
            D_L01_001E1D14 = 1;
            func_L01_004EA7D8(-1);
            vars->rumble_slot = func_L01_003F2058(D_L01_002B38C0, 0);
            moby->phase = 2;
            vars->spin_angle = func_00382538();
            if (vars->charged) {
                D_L01_001E1D1C = 0x11;
                D_L01_001DD858_36B670 = 1.0f;
                D_L01_001DD85C_36B670 = 1.0f;
                D_L01_001E1D18_36B670 = (D_L01_001DD850 * 5 + 2) / 6;
            } else {
                D_L01_001E1D1C = 0;
                D_L01_001E1D18_0036B670 = 0;
            }
            vars->muzzle_fade_step = 1.0f / (f32)vars->muzzle_frames;
            vars->beam_fade_step = 1.0f / (f32)vars->beam_frames;
            vars->swirl_angle_a = func_00382538();
            vars->swirl_angle_b = func_00382538();
            vars->flash_frames = (D_L01_001DD844 * 5 + 2) / 6;
            vars->flash_fade_step = 1.0f / (f32)vars->flash_frames;
        } else {
            if ((D_001D52FC_0036B670->w1A4 & D_001A4BE0_0036B670.fire_button) || D_L01_001E1D14_0036B670 == 1) {
                func_003A52A0(3, 0, moby);
                D_L01_001E1D14_0036B670 = 0;
            }
        }
        if (!(((D_001D52FC_0036B670->w1A0 & D_001A4BE0_0036B670.fire_button)
               || ((D_001D52FC_0036B670->w1A0 & 8) && D_001A4BE0_0036B670.state == 0x1D))
              && func_L01_005119E0(-1) && D_001A4BE0_0036B670.b25E9)) {
            if (vars->rumble_slot >= 0) {
                func_L01_003F2278(vars->rumble_slot, 0);
                vars->rumble_slot = -1;
            }
        }
    }
    if (vars->fire_delay == 0) {
        func_0038CB00(&vars->beam_frames);
        func_0038CB00(&vars->muzzle_frames);
        func_0038CAD0(&vars->flash_frames);
        if (vars->muzzle_frames != 0 || vars->beam_frames != 0)
            func_L01_00404A10(func_L01_0036D018, moby);
    }
    if (func_0038CAD0(&D_L01_001E1D18_0036B670) == 0)
        func_L01_00404A10(func_L01_0036DB20, moby);
    if (func_0038CAD0(&D_L01_001E1D1C) == 0) {
        if (D_L01_001E1D1C >= 0xD) {
            D_L01_001DD858_36B670 = D_L01_001DD858_36B670 + 0.5f;
            D_L01_001DD85C_36B670 = D_L01_001DD85C_36B670 + 0.30000001192092896f;
        } else {
            D_L01_001DD858_36B670 = D_L01_001DD858_36B670 - 0.30000001192092896f;
            D_L01_001DD85C_36B670 = D_L01_001DD85C_36B670 - 0.20000000298023224f;
        }
        func_L01_00404A10(func_L01_0036D8C8, moby);
    }
    if (moby->phase == 2 || moby->phase == 3) {
    if (func_0038CB00(&vars->fire_delay) != 0) {
    if (D_001A4BE0_0036B670.fBD8) {
        func_L01_00457588(D_001A4BE0_0036B670.fBD8, &vars->muzzle_pos, (u8 *)&D_001A4BE0_0036B670 + 0x6F0, 1.0f);
        *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6C0) = *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6F0);
    }
    /* When the fire delay runs out, phase 2 shows the shot (effects, sound, shake); a frame
       later, in phase 3, its damage is applied and the recovery phase begins. */
    if (moby->phase == 2) {
        moby->phase = 3;
        func_003C2F58((s32)moby, 0, &vars->muzzle_pos);
        func_L01_0036CB08(moby, &vars->muzzle_pos);
        vars->shot_dir = *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6F0);
        func_L01_00404A10(func_L01_0036D018, moby);
        func_003A52A0(0, 0, moby);
        if (vars->strong_shake) {
            D_L01_001E2A40_0036B670.f2C = 0;
            D_L01_001E2A40_0036B670.f20 = 0.09f;
            D_L01_001E2A40_0036B670.f28 = 0x19;
            D_L01_001E2A40_0036B670.f38 = 0x19;
            D_L01_001E2A40_0036B670.f30 = 0.09f;
        } else {
            D_L01_001E2A40_0036B670.f2C = 0;
            D_L01_001E2A40_0036B670.f20 = 0.04f;
            D_L01_001E2A40_0036B670.f28 = 0x19;
            D_L01_001E2A40_0036B670.f38 = 0x19;
            D_L01_001E2A40_0036B670.f30 = 0.04f;
        }

    } else {
    moby->phase = 6;
    D_L01_001DD84C = 1;
    vars->sound_delay = 0x2A;
    vars->recover_frames = 0x11;
    damage_record.flags = 0x10000;
    damage_record.i20 = 1;
    damage_record.b18 = 3;
    damage_record.b19 = 2;
    damage_record.h1A = *(u16 *)((u8 *)moby + 0xAA);
    damage_record.f1C = (D_L01_002C5600_0036B670 + D_001425C0[0x27])->f6C;
    damage_record.owner = (u8 *)moby;
    if (vars->charged)
        damage_record.f1C = damage_record.f1C * 3.0f;
    {
    for (ball = 0; ball < 4 && (!((D_L01_001D7BE0 >= 0 && D_L01_001D7BE0 < 9) || D_001D545C == 8 || D_001D545C == 0x1C || D_001D545C == 0x16) || ball < 1); ball++) {
        s32 touched_index;
        func_0038CE20(&V30, (u8 *)moby + 0xD0, (f32)(ball + 1) * -1.350000023841858f);
        vec_add_ab(&V30, &V30, (Vec_0036B670 *)((u8 *)moby + 0x10));
        func_0038CE20(&V40, (u8 *)moby + 0xC0, (f32)(ball + 1) * -0.17499999701976776f);
        vec_add_ab(&V30, &V30, &V40);
        touched_count = func_003D4D00(&V30, 1, D_001A4BE0_0036B670.camera, 0, (f32)ball * 0.25f + 1.5f);
        for (touched_index = 0; touched_index < touched_count; touched_index++) {
            if (D_L01_001EEA80[touched_index] != D_001A4BE0_0036B670.camera) {
                func_0038CE20(&damage_record, (u8 *)moby + 0xD0, -1.75f);
                damage_record.vec.w = 5627.9248046875f;
                func_L01_00446978(D_L01_001EEA80[touched_index], &damage_record);
                if ((D_L01_002C5600_0036B670 + D_001425C0[0x27])->kind != 0)
                    func_L01_0034C9F0(D_L01_001EEA80[touched_index], 0x27, moby);
            }
        }
    }
    }
    func_003C2F58((s32)moby, 0, &muzzle_pos);
    if (D_001A4BE0_0036B670.h2874 == 1) {
        func_0038CE20(&V30, (u8 *)moby + 0xD0, -1.0f);
        func_0038CE20(&V40, (u8 *)moby + 0xC0, -1.0f);
    } else if (D_001A4BE0_0036B670.f16B0 == 1) {
        V30 = D_L01_001E29E0_0036B670[0];
        V40 = D_L01_001E29E0_0036B670[1];
    } else {
        V30 = *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6C0);
        V40 = *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6D0);

    }
    /* From here V30 is the shot's forward direction and V40 its side axis. */
    vars->shot_dir = V30;
    hit_count = 0;
    {
        s32 slot;
    for (slot = 0; slot < 23; slot++) {
        hit_mobys[slot] = 0;
        saved_word_98[slot] = 0;
    }
    }
    {
        s32 ray;
    for (ray = 0; ray < 20; ray++) {
        func_0038CF68(&ray_side, &V40, 1.0f);
        func_0038CF68(&ray_forward, &vars->shot_dir, 1.0f);
        pitch_angle = func_003824E0(0.0f, -17.0f) * 0.01745329238474369f;
        func_0038D890(&ray_dir, &ray_forward, &ray_side, pitch_angle);
        func_0038D890(&ray_dir, &ray_dir, &ray_forward, func_003824E0(-170.0f, 170.0f) * 0.01745329238474369f);
        func_0038CE20(&ray_dir, &ray_dir, 32.0f);
        vec_add_ab(&ray_end, &muzzle_pos, &ray_dir);
        hit_moby = func_L01_0036C828((u8 *)moby, (vu0_v4 *)&muzzle_pos, (vu0_v4 *)&ray_end, (f32 *)&damage_record, pitch_angle);
        if (hit_moby) {
            /* The word at +0x98 of each moby hit is zeroed until all rays are cast, probably so
               later rays pass through it. */
            saved_word_98[hit_count] = *(s32 *)(hit_moby + 0x98);
            hit_mobys[hit_count] = hit_moby;
            *(s32 *)(hit_moby + 0x98) = 0;
            hit_count++;
        }
    }
    }
    {
        s32 center_ray;
    for (center_ray = 0; center_ray < 3; center_ray++) {
        func_0038CF68(&ray_side, &V40, 1.0f);
        func_0038CF68(&ray_forward, &vars->shot_dir, 1.0f);
        func_0038D890(&ray_dir, &ray_forward, &ray_side, -0.2617993950843811f);
        func_0038D890(&ray_dir, &ray_dir, &ray_forward, (f32)center_ray * 0.3490658402442932f + -0.3490658402442932f);
        func_0038CE20(&ray_dir, &ray_dir, 32.0f);
        vec_add_ab(&ray_end, &muzzle_pos, &ray_dir);
        hit_moby = func_L01_0036C828((u8 *)moby, (vu0_v4 *)&muzzle_pos, (vu0_v4 *)&ray_end, (f32 *)&damage_record, -0.2617993950843811f);
        if (hit_moby) {
            saved_word_98[hit_count] = *(s32 *)(hit_moby + 0x98);
            hit_mobys[hit_count] = hit_moby;
            *(s32 *)(hit_moby + 0x98) = 0;
            hit_count++;
        }
    }
    }
    {
        s32 hit_index;
    for (hit_index = 0; hit_index < hit_count; hit_index++)
        *(s32 *)(hit_mobys[hit_index] + 0x98) = saved_word_98[hit_index];
    }
    {
        if ((D_L01_002C5600_0036B670 + D_001425C0[0x27])->kind == 0)
            vars->cooldown = 1.0f / (D_L01_002C5600_0036B670 + D_001425C0[0x27])->f50;
        else
            vars->cooldown = 0.0f;
    }

    vars->charged = 0;
    if (vars->charge_sound_slot != -1) {
        u8 *sound_slot = D_001A30B0 + vars->charge_sound_slot * 128;
        if (*(Moby_0036B670 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
            func_003A4F28(vars->charge_sound_slot);
        }
    }
    vars->charge_sound_slot = -1;
}
}
}
    }
}
/* localdecomp:end func_L01_0036B670 */

/* localdecomp:start func_L01_0036C828 */
#include "vu0.h"
typedef struct { u8 pad[0x54]; s32 charged; } Vars_0036C828;
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 pos; } Hit_0036C828;
typedef struct { u8 p0; u8 effect; u8 p2[0x6A]; f32 damage; u8 p70[0x80]; } Weapon_0036C828;
extern Hit_0036C828 D_L01_001EAA00;
extern vu0_v4 D_L01_001EAA20;
extern u8 *D_001A71A0[];
extern u8 D_001425C0[];
extern Weapon_0036C828 D_L01_002C5600_0036C828[];
/* Casts one Shock Blaster ray from `from` to `to`, spawning its tracer, and damages the moby it
   hits, less with distance (tripled when charged). Returns the moby hit if its class type is 5
   (probably an enemy), otherwise 0. */
u8 *func_L01_0036C828(u8 *owner, vu0_v4 *from, vu0_v4 *to, f32 *damage_record, f32 angle_then_damage) {
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_003D3CB0(void *, void *, s32, u8 *, s32);
    extern void func_L01_00389B00(void *, void *, void *, s32, f32);
    extern void func_L01_0036AA60(void *, void *, void *, s32, f32);
    extern f32 func_0038CF00(void *, void *);
    extern void func_L01_00446978(u8 *, f32 *);
    extern void func_L01_0034C9F0(u8 *, s32, u8 *);
    Vars_0036C828 *vars;
    vu0_v4 delta;
    f32 hit_distance;
    u8 *hit_moby;
    u8 *result;
    vars = *(Vars_0036C828 **)(owner + 0x68);
    vec_sub_ab(damage_record, to, from);
    func_0038CF68(damage_record, damage_record, 1.5f);
    damage_record[3] = 5627.9248046875f;
    if (func_003D3CB0(from, to, 16, D_001A71A0[0], 0)) {
        vec_sub_ba(&delta, to, from);
        func_0038CF68(&delta, &delta, 1.0f);
        vec_sub_ba(&delta, &D_L01_001EAA20, from);
        if (vars->charged) func_L01_00389B00(from, &delta, &D_L01_001EAA20, 1, angle_then_damage);
        else func_L01_0036AA60(from, &delta, &D_L01_001EAA20, 1, angle_then_damage);
        /* The last argument starts as the ray's pitch, handed to the tracer, and is reused below
           for the weapon's damage. */
        if (D_L01_001EAA00.hit != 0) {
            angle_then_damage = ((Weapon_0036C828 *)(D_001425C0[0x27] * 0xF0 + (u8 *)D_L01_002C5600_0036C828))->damage;
            if (vars->charged) angle_then_damage *= 3.0f;
            hit_distance = func_0038CF00(&D_L01_001EAA00.pos, from);
            if (hit_distance < 10.0f) damage_record[7] = angle_then_damage;
            else if (hit_distance < 14.0f) damage_record[7] = angle_then_damage * 0.75f;
            else if (hit_distance < 20.0f) damage_record[7] = angle_then_damage * 0.5f;
            else damage_record[7] = angle_then_damage * 0.125f;
            func_L01_00446978(D_L01_001EAA00.hit, damage_record);
            if (D_L01_002C5600_0036C828[D_001425C0[0x27]].effect) func_L01_0034C9F0(D_L01_001EAA00.hit, 39, owner);
            hit_moby = D_L01_001EAA00.hit;
            if (hit_moby == 0) goto none;
            if (*(u8 **)(hit_moby + 0x24) == 0) goto none;
            result = hit_moby;
            if ((*(u8 **)(hit_moby + 0x24))[0x46] == 5) goto done;
            goto none;
        }
    } else {
        vec_sub_ab(&delta, to, from);
        if (vars->charged) func_L01_00389B00(from, &delta, to, 0, angle_then_damage);
        else func_L01_0036AA60(from, &delta, to, 0, angle_then_damage);
    }
none:
    result = 0;
done:
    return result;
}
/* localdecomp:end func_L01_0036C828 */

/* localdecomp:start func_L01_0036CB08 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0036CB08;

extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, s32, void *, f32, u32, s32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_L01_00448D88(u32, s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

typedef struct { u8 p0[0x110]; u8 velocity[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 aim_forward[0x10]; u8 aim_side[0x10]; } H_0036CB08;
extern H_0036CB08 D_001A4BE0_0036CB08;
/* Muzzle effects of one Shock Blaster shot: a fan of smoke puffs and embers around the aim
   direction, two fire puffs, all carried along by the hero's velocity where that applies. */
void func_L01_0036CB08(u8 *self, V4_0036CB08 *pos) {
    V4_0036CB08 spin_quat;
    V4_0036CB08 spray_dir;
    V4_0036CB08 tilted_aim = { 0.3f, -1.0f, 0.0f };
    V4_0036CB08 center;
    V4_0036CB08 velocity;
    V4_0036CB08 spawn_pos;
    V4_0036CB08 hero_drift;
    V4_0036CB08 offset;
    V4_0036CB08 puff_velocity;
    u8 *p;
    f32 angle;
    f32 ember_size;
    f32 puff_scale;
    s32 i;
    s32 j;
    s32 spin;
    u8 *smoke;
    u8 *smoke_data;

    tilted_aim.w = 1.0f;
    angle = 0.0f;
    center = *pos;
    func_0038D890(&tilted_aim, D_001A4BE0_0036CB08.aim_forward, D_001A4BE0_0036CB08.aim_side, 0.34906584f);
    spray_dir = tilted_aim;
    qzero(&hero_drift);
    if (D_001A4BE0_0036CB08.f360 != 0) {
        func_0038CE20(&hero_drift, D_001A4BE0_0036CB08.velocity, 1.7f);
    }
    func_0038CE20(&offset, D_001A4BE0_0036CB08.aim_forward, 0.4f);
    vec_add_ab(&center, &center, &offset);
    for (i = 0; i < 20; i++) {
        angle = func_0038DAB8(angle, func_003824E0(0.0f, 0.62831855f));
        func_0038CE20(&velocity, &spray_dir, func_003824E0(0.24000001f, 0.32000002f));
        vec_add_ab(&velocity, &velocity, &hero_drift);
        spawn_pos.x = center.x + func_L01_00443A18(0.0f, 0.3f);
        spawn_pos.y = center.y + func_L01_00443A18(0.0f, 0.3f);
        spawn_pos.z = center.z + func_L01_00443A18(0.0f, 0.3f);
        spin = func_L01_00443A18(1.0f, 2.0f);
        smoke = func_L01_004669B0(&spawn_pos, 0.0f, 1.0f, 1.01f, spin, D_001A4BE0_0036CB08.velocity,
                              func_003824E0(0.2f, 0.75f) * 210000.0f, 0x7FFFFFFF, 0);
        if (smoke != 0) {
            smoke[3] = 0x48;
            *(s16 *)(smoke + 0xA) = 50;
            smoke[9] = 0x44;
            smoke_data = smoke + 0x20;
            *(f32 *)(smoke_data + 0x1C) = 4.0f;
            *(s32 *)(smoke_data + 0x4) = 3;
            smoke_data[0xA] = 0x30;
            smoke_data[0xB] = smoke[0xA];
        }
        spawn_pos.x = center.x + func_L01_00443A18(0.0f, 0.6f);
        spawn_pos.y = center.y + func_L01_00443A18(0.0f, 0.6f);
        spawn_pos.z = center.z + func_L01_00443A18(0.0f, 0.6f);
        ember_size = func_003824E0(0.2f, 1.75f);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        func_L01_0046A610(&spawn_pos, &velocity, 5, 0x7F, 0x404040, spin, ember_size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(angle) > 1e-5f) {
            func_003C4840(&spin_quat, D_001A4BE0_0036CB08.aim_forward, angle);
            func_0038D850(&spray_dir, &tilted_aim, &spin_quat);
        }
    }
    {
        f32 speed = func_003824E0(8.0f, 12.0f) * 0.020000001f;
        func_0038CE20(&tilted_aim, D_001A4BE0_0036CB08.aim_forward, speed);
    }
    puff_scale = 0.5f;
    for (j = 0; j < 2; j++) {
        f32 pitch = func_003824E0(0.2617994f, 1.3962634f);
        f32 yaw = func_00382538();
        func_00382760(&puff_velocity, puff_scale * (func_003824E0(7.0f, 10.5f) * 0.020000001f), yaw, pitch);
        vec_add_ab(&puff_velocity, &puff_velocity, &tilted_aim);
        puff_velocity.z += 0.060000002f;
        {
            s32 start_color = func_L01_00448D88(0x4F007FFF, 0);
            s32 end_color = func_L01_00448D88(0x1F00007F, 0);
            func_L01_00465738(pos, &puff_velocity, start_color, end_color, func_00382498(50, 100), 1, -1, -1, 0, puff_scale * 40000.0f);
        }
    }
}
/* localdecomp:end func_L01_0036CB08 */

/* localdecomp:start func_L01_0036D018 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036D018;
typedef struct { Vec_0036D018 p[4]; s32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } Quad_0036D018;
typedef struct {
    u8 pad0[8];
    s16 count;
    s16 s0A;
    f32 angle0C;
    Vec_0036D018 pos10;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    Vec_0036D018 v30;
    s32 i40;
    f32 f44;
    u8 pad48[0x54 - 0x48];
    s32 i54;
} Vars_0036D018;
typedef struct { u8 pad[0x80]; f32 x; f32 y; } Hero_0036D018;
typedef struct { u8 pad[0x5C]; u8 *p5C; } T_221098_0036D018;
typedef struct { u8 pad_0[0x150]; s16 width; s16 height; } Screen_0036D018;
extern Hero_0036D018 D_001A4BE0_0036D018;
extern Screen_0036D018 D_001CFEC0_0036D018;
extern Vec_0036D018 D_L01_001E2A40;
extern f32 D_L01_001E2880[];
extern T_221098_0036D018 D_L01_00221098_0036D018;
extern f32 D_L01_001DD824;
__asm__(".extern D_L01_001DD824, 4");
extern f32 D_L01_001DD828;
__asm__(".extern D_L01_001DD828, 4");
extern f32 D_L01_001DD82C;
__asm__(".extern D_L01_001DD82C, 4");
extern f32 D_L01_001DD830;
__asm__(".extern D_L01_001DD830, 4");
extern f32 D_L01_001DD834;
__asm__(".extern D_L01_001DD834, 4");
extern f32 D_L01_001DD838;
__asm__(".extern D_L01_001DD838, 4");
extern f32 D_L01_001DD83C;
__asm__(".extern D_L01_001DD83C, 4");
extern f32 D_L01_001DD840;
__asm__(".extern D_L01_001DD840, 4");
extern f32 D_L01_001DD848;
__asm__(".extern D_L01_001DD848, 4");
/* Draw callback for a fired Shock Blaster shot: spokes and two squares at the muzzle, the fading
   swirl out along the shot, and for a time a glow over the view with a full-screen flash. A
   charged shot also throws sparks. */
void func_L01_0036D018(u8 *moby) {
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_003D93B0(void *, s32, s32, long);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_003D2DA0(void *, s32, s32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_L01_004713C8(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
    extern void func_003A9440(s32 code, long value);
    extern void func_0038AF30(s32, s32, s32, s32, s32);
    Quad_0036D018 quad;
    Vec_0036D018 muzzle_pos, up_dir, to_camera, VC0, VD0, VE0, VF0, V100, V110, half_height, half_width, quad_center, glow_offset;
    Vars_0036D018 *vars = *(Vars_0036D018 **)(moby + 0x68);
    f32 a, bearing, t, fade;
    s32 i, j, col, life;
    u8 *spark;

    muzzle_pos = vars->pos10;
    func_003C5180(&muzzle_pos, &up_dir, 1);
    vec_sub_ba(&to_camera, &D_L01_001E2A40, &muzzle_pos);
    func_0038CF68(&to_camera, &to_camera, 1.0f);
    if (vars->count) {
        a = (f32)vars->count * vars->f20;
        func_003D93B0(&quad, 0x1A, 1, 0x80);
        a = a * 255.0f;
        col = ((s32)a << 24) | 0x2040FF;
        quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
        quad.uv[0] = 0.5f; quad.uv[1] = 0.0f; quad.uv[2] = 0.5f; quad.uv[3] = 1.0f;
        quad.uv[4] = 1.0f; quad.uv[5] = 0.0f; quad.uv[6] = 1.0f; quad.uv[7] = 1.0f;
        func_0038CE20(&VC0, &up_dir, D_L01_001DD824);
        vec_add_ab(&VD0, &muzzle_pos, &VC0);
        func_003C4840(&VE0, &to_camera, vars->angle0C);
        func_0038D850(&VC0, &VC0, &VE0);
        for (i = 0; i < 8; i++) {
            func_0038CE90(&VF0, &to_camera, &VC0);
            func_0038CF68(&VF0, &VF0, D_L01_001DD828);
            t = D_L01_001DD82C / D_L01_001DD828;
            vec_add_ab(&quad.p[0], &muzzle_pos, &VF0);
            vec_sub_ab(&quad.p[1], &muzzle_pos, &VF0);
            func_0038CE20(&VF0, &VF0, t);
            vec_add_ab(&V100, &muzzle_pos, &VC0);
            vec_add_ab(&quad.p[2], &V100, &VF0);
            vec_sub_ab(&quad.p[3], &V100, &VF0);
            func_003D2DA0(&quad, 0, 0);
            if (i < 7) {
                func_003C4840(&VE0, &to_camera, 0.7853981852531433f);
                func_0038D850(&VC0, &VC0, &VE0);
            }
        }
        if (vars->i54) {
            for (j = 39; j >= 0; j--) {
                bearing = func_0038D160(D_001A4BE0_0036D018.x - D_L01_001E2880[0x50], D_001A4BE0_0036D018.y - D_L01_001E2880[0x51]);
                func_L01_00443A18(1.0f, 2.0f);
                VF0.x = *(f32 *)(moby + 0x10) + func_L01_00443A18(0.0f, 0.15000000596046448f);
                VF0.y = *(f32 *)(moby + 0x14) + func_L01_00443A18(0.0f, 0.15000000596046448f);
                VF0.z = *(f32 *)(moby + 0x18) - 0.30000001192092896f;
                bearing = func_0038DAB8(bearing, func_L01_00443A18(0.0f, -6.2831854820251465f));
                V100.x = func_0038D098(bearing) * 0.20000001788139343f;
                V100.y = func_0038D0B0(bearing) * 0.20000001788139343f;
                V100.z = 0.0f;
                life = (func_00382498(10, 30) * 5 + 2) / 6;
                spark = func_L01_004713C8(&VF0, &V100, life, 0x707070, func_00382498(-2, -4), 0x30, 0,
                                          63000.00390625f, 168000.0f, 0.0f, 0);
                if (spark)
                    spark[2] = *D_L01_00221098_0036D018.p5C;
            }
        }
    }
    fade = (f32)vars->s0A * vars->f24;
    vars->f28 = func_0038DAB8(vars->f28, D_L01_001DD838 * 0.01745329238474369f);
    vars->f2C = func_0038DAB8(vars->f2C, D_L01_001DD83C * 0.01745329238474369f);
    func_003D93B0(&quad, 0x3D, 1, 0x80);
    quad.uv[0] = 0.0f; quad.uv[1] = 0.0f; quad.uv[2] = 0.0f; quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f; quad.uv[5] = 0.0f; quad.uv[6] = 1.0f; quad.uv[7] = 1.0f;
    col = ((s32)(fade * 20.0f) << 24) | 0x8080FF;
    quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
    func_0038CE20(&VC0, &vars->v30, fade * -16.0f + 16.0f);
    vec_add_ba(&VD0, &muzzle_pos, &VC0);
    vec_sub_ab(&VE0, &D_L01_001E2A40, &VD0);
    func_0038CF68(&VE0, &VE0, 1.0f);
    func_003C4840(&VF0, &VE0, vars->f28);
    func_0038CE90(&V100, &VE0, &up_dir);
    func_0038CE90(&V110, &V100, &VE0);
    func_0038D850(&half_height, &V110, &VF0);
    t = D_L01_001DD834 + (D_L01_001DD830 - D_L01_001DD834) * fade;
    func_0038CF68(&half_height, &half_height, t);
    func_0038CE90(&half_width, &VE0, &half_height);
    func_0038CF68(&half_width, &half_width, t);
    vec_add_ba(&quad_center, &VD0, &half_height);
    vec_add_ab(&quad.p[0], &quad_center, &half_width);
    vec_sub_ab(&quad.p[1], &quad_center, &half_width);
    vec_sub_ab(&quad_center, &VD0, &half_height);
    vec_add_ba(&quad.p[2], &quad_center, &half_width);
    vec_sub_ab(&quad.p[3], &quad_center, &half_width);
    func_003D2DA0(&quad, 0, 0);
    func_003C4840(&VF0, &VE0, vars->f2C);
    func_0038D850(&half_height, &V110, &VF0);
    func_0038CE20(&half_height, &half_height, t);
    func_0038CE90(&half_width, &VE0, &half_height);
    func_0038CF68(&half_width, &half_width, t);
    vec_add_ba(&quad_center, &VD0, &half_height);
    vec_add_ab(&quad.p[0], &quad_center, &half_width);
    vec_sub_ab(&quad.p[1], &quad_center, &half_width);
    vec_sub_ab(&quad_center, &VD0, &half_height);
    vec_add_ba(&quad.p[2], &quad_center, &half_width);
    vec_sub_ab(&quad.p[3], &quad_center, &half_width);
    func_003D2DA0(&quad, 0, 0);
    if (vars->i40) {
        fade = (f32)vars->i40 * vars->f44;
        func_003D93B0(&quad, 0xB, 4, 0x80);
        col = ((s32)(fade * 255.0f) << 24) | 0x808080;
        quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
        func_0038CE20(&glow_offset, &to_camera, -0.10000000149011612f);
        vec_add_ba(&VD0, &D_L01_001E2A40, &glow_offset);
        func_0038CE90(&half_width, &to_camera, &up_dir);
        func_0038CF68(&half_width, &half_width, D_L01_001DD840);
        func_0038CE90(&half_height, &half_width, &to_camera);
        func_0038CF68(&half_height, &half_height, D_L01_001DD840);
        vec_add_ba(&quad_center, &VD0, &half_height);
        vec_add_ab(&quad.p[0], &quad_center, &half_width);
        vec_sub_ab(&quad.p[1], &quad_center, &half_width);
        vec_sub_ab(&quad_center, &VD0, &half_height);
        vec_add_ba(&quad.p[2], &quad_center, &half_width);
        vec_sub_ab(&quad.p[3], &quad_center, &half_width);
        func_003D2DA0(&quad, 0, 0);
        col = ((s32)(D_L01_001DD848 * fade) << 24) | 0x808080;
        quad.c[3] = col; quad.c[2] = col; quad.c[1] = col; quad.c[0] = col;
        func_003A9440(0x42, 0x48);
        func_0038AF30(0, D_001CFEC0_0036D018.height, 0, D_001CFEC0_0036D018.width, quad.c[0]);
    }
}
/* localdecomp:end func_L01_0036D018 */

/* localdecomp:start func_L01_0036D8C8 */
#include "vu0.h"
typedef int Q_0036D8C8 __attribute__((mode(TI)));
typedef union { Q_0036D8C8 q; f32 f[4]; } V_0036D8C8;
typedef struct {
    u8 pad[0x25C0];
    u8 *camera;
    u8 pad25C4[0x2874-0x25C4];
    s16 mode;
} Hero_0036D8C8;
extern Hero_0036D8C8 D_001A4BE0_0036D8C8;
extern f32 D_L01_001E1D20;
extern s32 D_L01_001E1D1C;
extern f32 D_L01_001DD85C;
__asm__(".extern D_L01_001DD85C, 4");
extern f32 D_L01_001DD858;
__asm__(".extern D_L01_001DD858, 4");
extern f32 D_L01_001DD854;
__asm__(".extern D_L01_001DD854, 4");
extern s32 D_L01_001DD868;
__asm__(".extern D_L01_001DD868, 4");
extern s32 D_L01_001DD86C;
__asm__(".extern D_L01_001DD86C, 4");
/* Draws the two rings of a charged Shock Blaster 5 units ahead of the gun, oriented along the
   aim, with a scrolling texture. */
void func_L01_0036D8C8(u8 *moby) {
    extern void func_003C2F58(s32,s32,void *);
    extern void func_0038CE20(void *,void *,f32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32,f32);
    extern void func_0038D328(void *,void *);
    extern void func_003D9740(void *,s32,u32,s32,s32,f32);
    V_0036D8C8 matrix[4];
    V_0036D8C8 ring_pos, aim_dir, angles, offset;
    func_003C2F58((s32)moby,0,&ring_pos);
    if(D_001A4BE0_0036D8C8.mode) func_0038CE20(&aim_dir,moby+0xD0,-1.0f);
    else aim_dir.q=*(Q_0036D8C8 *)(D_001A4BE0_0036D8C8.camera+0xC0);
    angles.f[0]=0.0f;
    angles.f[1]=-func_0038D160(func_0038CED8(&aim_dir),aim_dir.f[2]) + -1.5707964f;
    angles.f[2]=func_0038D160(aim_dir.f[0],aim_dir.f[1]);
    angles.f[3]=1.0f;
    func_0038D328(matrix,&angles);
    if(D_001A4BE0_0036D8C8.mode) func_0038CE20(&offset,moby+0xD0,-1.0f);
    else offset.q=*(Q_0036D8C8 *)(D_001A4BE0_0036D8C8.camera+0xC0);
    func_0038CE20(&offset,&offset,5.0f);
    vec_add_ab(&ring_pos, &ring_pos, &offset);
    *(Q_0036D8C8 *)&matrix[3]=*(Q_0036D8C8 *)&ring_pos;
    func_0038CE20(&matrix[0],&matrix[0],D_L01_001DD85C);
    func_0038CE20(&matrix[1],&matrix[1],D_L01_001DD858);
    func_0038CE20(&matrix[2],&matrix[2],D_L01_001DD854);
    D_L01_001E1D20 += 0.2f;
    if(D_L01_001E1D20 >= 7.0f) D_L01_001E1D20 -= 7.0f;
    func_003D9740(matrix,D_L01_001DD868,(D_L01_001E1D1C*5 <<24)|0x00FF8080,4,1,D_L01_001E1D20);
    func_0038CE20(&matrix[0],&matrix[0],D_L01_001DD85C*1.25f);
    func_0038CE20(&matrix[1],&matrix[1],D_L01_001DD858*1.25f);
    func_003D9740(matrix,D_L01_001DD86C,(D_L01_001E1D1C*3 <<24)|0x00FFC480,2,1,D_L01_001E1D20);
}
/* localdecomp:end func_L01_0036D8C8 */

/* localdecomp:start func_L01_0036DB20 */
extern s32 D_L01_001E1D18;
extern void func_003C2F58(s32, s32, void *);
extern void func_L01_0036DB78(void *, s32, s32, f32, f32, f32, f32);
/* Draw callback: warps the screen at the gun's first point, as strongly as the Shock Blaster's
   charge timer says. */
void func_L01_0036DB20(s32 moby) {
    u8 muzzle_pos[16];
    func_003C2F58(moby, 0, muzzle_pos);
    func_L01_0036DB78(muzzle_pos, 66, D_L01_001E1D18 * 5, 1.0f, 0.0f, 0.0f, 0.9f);
}
/* localdecomp:end func_L01_0036DB20 */

/* localdecomp:start func_L01_0036DB78 */
extern s32 D_L01_001DD870;
__asm__(".extern D_L01_001DD870, 4");
extern s32 D_L01_001DD878;
__asm__(".extern D_L01_001DD878, 4");
extern s32 D_L01_001DD87C;
__asm__(".extern D_L01_001DD87C, 4");
extern s32 D_L01_001DD880;
__asm__(".extern D_L01_001DD880, 4");
extern s32 D_L01_001DD884;
__asm__(".extern D_L01_001DD884, 4");
extern s32 D_L01_001DD888;
__asm__(".extern D_L01_001DD888, 4");
extern s32 D_L01_001DD88C;
__asm__(".extern D_L01_001DD88C, 4");
extern s32 D_L01_001DD890;
__asm__(".extern D_L01_001DD890, 4");
extern s32 D_L01_001DD894;
__asm__(".extern D_L01_001DD894, 4");
extern s32 D_L01_001DD898;
__asm__(".extern D_L01_001DD898, 4");
extern s32 D_L01_001DD89C;
__asm__(".extern D_L01_001DD89C, 4");
extern s32 D_L01_001DD8A0;
__asm__(".extern D_L01_001DD8A0, 4");
extern s32 D_L01_001DD8A4;
__asm__(".extern D_L01_001DD8A4, 4");
extern s32 D_L01_001DD8A8;
__asm__(".extern D_L01_001DD8A8, 4");
extern s32 D_L01_001DD8CC;
__asm__(".extern D_L01_001DD8CC, 4");
typedef struct {
    u8 pad_0[0x150];
    s16 width;                 /* 0x150: the frame's width */
    s16 height;                /* 0x152: the frame's height */
} Screen_36DB78;

extern s32 D_001D5520;
extern s32 D_001A1ED0[];
extern Screen_36DB78 D_001CFEC0;
extern void func_L01_004C5E28(void);
extern void func_003A9440(s32 code, long value);
extern void func_003D1030(void);
extern long func_00389598(s32 tex);
extern void func_0038B4D0(s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1, long colour, long tex);

/* screen_warp_draw: redraws the frame (texture -7) in four mirrored quarters through the warp's
   texture; the Nitro, Flux scope and RY3NO code have copies */
void func_L01_0036DB78(void *buf, s32 tex, s32 alpha, f32 unused_a, f32 unused_b, f32 unused_c, f32 unused_d)
{
    long colour;
    long frame_tex;
    s32 w;
    s32 h;

    func_L01_004C5E28();
    if (D_001D5520) {
        D_L01_001DD8CC = -1;
        D_L01_001DD8A4 = 0xEC;
        D_L01_001DD8A8 = 0xF0;
    }
    func_003A9440(0x4E, (D_001A1ED0[2] >> 13) | 0x1000000 | 0x100000000);
    func_003A9440(0x42, (long)D_L01_001DD87C | ((long)D_L01_001DD880 << 2) | ((long)D_L01_001DD884 << 4) | ((long)D_L01_001DD888 << 6) | 0x8000000000);
    func_003D1030();
    frame_tex = func_00389598(D_L01_001DD870);
    colour = (alpha << 24) | 0x7F7F7F;
    func_0038B4D0(0, 0, (s32)(D_001CFEC0.width * 0.5f), (s32)(D_001CFEC0.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    func_0038B4D0(D_001CFEC0.width, 0, -(s32)(D_001CFEC0.width * 0.5f), (s32)(D_001CFEC0.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    func_0038B4D0(0, D_001CFEC0.height, (s32)(D_001CFEC0.width * 0.5f), -(s32)(D_001CFEC0.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    func_0038B4D0(D_001CFEC0.width, D_001CFEC0.height, -(s32)(D_001CFEC0.width * 0.5f), -(s32)(D_001CFEC0.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    func_003A9440(0x42, (long)D_L01_001DD87C | ((long)D_L01_001DD880 << 2) | ((long)D_L01_001DD884 << 4) | ((long)D_L01_001DD888 << 6) | 0x8000000000);
    func_003A9440(0x42, (long)D_L01_001DD88C | ((long)D_L01_001DD890 << 2) | ((long)D_L01_001DD894 << 4) | ((long)D_L01_001DD898 << 6) | 0x8000000000);
    func_0038B4D0(0, 0, D_001CFEC0.width, D_001CFEC0.height, D_L01_001DD89C, D_L01_001DD8A0, D_L01_001DD8A4, D_L01_001DD8A8, D_L01_001DD878, func_00389598(D_L01_001DD8CC));
    func_003A9440(0x4E, 0x1000000 | (D_001A1ED0[2] >> 13));
}
/* localdecomp:end func_L01_0036DB78 */

/* localdecomp:start func_L01_0036DEB0 */
#include "vu0.h"
extern void func_L01_0040E020(void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382468_0036DEB0(s32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/* While the byte at +0xBC of the gun is non-zero, counts it down and puffs smoke at the muzzle:
   four small tinted puffs and three white ones of shrinking size. */
void func_L01_0036DEB0(u8 *moby) {
    vu0_v4 pos;
    vu0_v4 offset;
    vu0_v4 velocity;
    s32 i;
    s32 j;
    s32 spin;
    s32 life;
    f32 size;

    if (moby[0xBC] == 0) {
        return;
    }
    func_L01_0040E020(moby + 0xBC);
    func_0038CE20(&pos, moby + 0xD0, 0.1f);
    vec_add_ba(&pos, &pos, moby + 0x10);
    func_0038CE20(&offset, moby + 0xC0, 0.275f);
    vec_add_ab(&pos, &pos, &offset);
    func_0038CE20(&velocity, moby + 0xD0, 0.120000005f);
    for (i = 0; i < 4; i++) {
        u8 *smoke;
        spin = func_00382468_0036DEB0(0x10);
        if (func_00382468_0036DEB0(2) != 0) {
            spin = -spin;
        }
        smoke = func_L01_004669B0(&pos, 0.04f, 1.0f, 0.9f, spin, &velocity, 84000.0f, 0x7F204080, 0);
        if (smoke != 0) {
            u8 *smoke_data = smoke + 0x20;
            *(s16 *)(smoke + 0xA) = 7;
            smoke[9] = ((*(s16 *)(moby + 0x32) >> 5) << 4) + 4;
            *(s32 *)(smoke_data + 4) = 2;
            smoke_data[0xA] = 0x7F;
            smoke_data[0xB] = smoke[0xA];
        }
    }
    spin = 0x10;
    size = 15750.001f;
    life = 2;
    for (j = 0; j < 3; j++) {
        u8 *smoke;
        smoke = func_L01_004669B0(&pos, 0.02f, 1.0f, 1.0f, spin, &velocity, size, 0x7FFFFFFF, 0);
        if (smoke != 0) {
            u8 *smoke_data = smoke + 0x20;
            smoke[9] = ((*(s16 *)(moby + 0x32) >> 5) << 4) + 4;
            *(s16 *)(smoke + 0xA) = life;
            smoke[8] = func_00382468_0036DEB0(0xFF);
            *(s32 *)(smoke_data + 4) = 2;
            smoke_data[0xA] = 0x7F;
            smoke_data[0xB] = smoke[0xA];
        }
        spin = -spin;
        life <<= 1;
        size -= 3150.0f;
    }
}
/* localdecomp:end func_L01_0036DEB0 */

/* localdecomp:start func_L01_0036E120 */
#include "vu0.h"

extern f32 D_L01_001DD8D0;
__asm__(".extern D_L01_001DD8D0, 4");
extern f32 D_L01_001DD8D4;
__asm__(".extern D_L01_001DD8D4, 4");
extern s32 D_L01_001DD8D8;
__asm__(".extern D_L01_001DD8D8, 4");
extern s32 D_L01_001DD8DC;
__asm__(".extern D_L01_001DD8DC, 4");
extern s32 D_L01_001DD8E0;
__asm__(".extern D_L01_001DD8E0, 4");
extern f32 D_L01_001DD8E4;
__asm__(".extern D_L01_001DD8E4, 4");
extern f32 D_L01_001DD8E8;
__asm__(".extern D_L01_001DD8E8, 4");
extern f32 D_L01_001DD8EC;
__asm__(".extern D_L01_001DD8EC, 4");
extern f32 D_L01_001DD8F0;
__asm__(".extern D_L01_001DD8F0, 4");
extern f32 D_L01_001DD8F4;
__asm__(".extern D_L01_001DD8F4, 4");
extern f32 D_L01_001DD8F8;
__asm__(".extern D_L01_001DD8F8, 4");

extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_004660F8(void *, void *);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
typedef struct { u8 p0[0x110]; u8 velocity[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 aim_forward[0x10]; u8 aim_side[0x10]; } H_0036E120;
extern H_0036E120 D_001A4BE0_0036E120;
extern u8 *D_L01_00221098_0036E120[];
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* One-off effects of an Annihilator shot: starts the 5-frame muzzle smoke and throws 20 fire
   streaks and 20 embers in a fan around the aim direction. */
void func_L01_0036E120(u8 *moby) {
    vu0_v4 spin_quat;
    vu0_v4 spray_dir;
    vu0_v4 axis;
    vu0_v4 muzzle_pos;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    vu0_v4 hero_drift;
    u8 *streak;
    u8 *ember;
    s32 i;
    f32 angle;
    s32 life;
    s32 spin;
    f32 size_scale;
    vu0_v4 *streak_data;
    s32 color;

    *(vu0_q *)&axis = 0;
    axis.x = 0.3f;
    axis.y = -1.0f;
    axis.w = 1.0f;
    color = 0x307F7F7F;
    func_0038D000(&axis, &axis, moby + 0xC0);
    angle = 0.0f;
    vec_add_ab(&muzzle_pos, moby + 0x10, &axis);
    moby[0xBC] = 5;
    func_0038D890(&axis, D_001A4BE0_0036E120.aim_forward, D_001A4BE0_0036E120.aim_side, 0.34906584f);
    spray_dir = axis;
    for (i = 19; i >= 0; i--) {
        angle = func_0038DAB8(angle, func_003824E0(0.0f, 0.62831855f));
        func_0038CE20(&velocity, &spray_dir, func_003824E0(0.120000005f, 0.36f));
        streak = func_L01_004660F8(&muzzle_pos, &velocity);
        if (streak != 0) {
            streak_data = (vu0_v4 *)(streak + 0x30);
            func_0038CE20(&velocity, &spray_dir, 0.75f);
            vec_add_ab(streak + 0x10, &muzzle_pos, &velocity);
            *(vu0_v4 *)(streak + 0x20) = muzzle_pos;
            streak_data->w = 2.0f;
            *(f32 *)(streak + 0x1C) = 0.05f;
            *(f32 *)(streak + 0x2C) = 0.5f;
            *(s32 *)(streak + 0x4) = color;
            *(s32 *)(streak + 0xC) = color;
        }
        if (fabs_asm(angle) > 1e-5f) {
            func_003C4840(&spin_quat, D_001A4BE0_0036E120.aim_forward, angle);
            func_0038D850(&spray_dir, &axis, &spin_quat);
        }
    }
    func_0038D890(&axis, D_001A4BE0_0036E120.aim_forward, D_001A4BE0_0036E120.aim_side, D_L01_001DD8D0 * 0.017453292f);
    angle = 0.0f;
    spray_dir = axis;
    qzero(&hero_drift);
    if (D_001A4BE0_0036E120.f360 != 0) {
        func_0038CE20(&hero_drift, D_001A4BE0_0036E120.velocity, 1.7f);
    }
    for (i = 0; i < 20; i++) {
        angle = func_0038DAB8(angle, func_003824E0(0.0f, 0.62831855f));
        func_0038CE20(&velocity, &spray_dir, func_003824E0(D_L01_001DD8E8 * 0.020000001f, D_L01_001DD8EC * 0.020000001f));
        vec_add_ab(&velocity, &velocity, &hero_drift);
        life = (D_L01_001DD8E0 * 5 + 2) / 6;
        spin = func_L01_00443A18(1.0f, 2.0f);
        spawn_pos.x = muzzle_pos.x + func_L01_00443A18(0.0f, D_L01_001DD8D4);
        spawn_pos.y = muzzle_pos.y + func_L01_00443A18(0.0f, D_L01_001DD8D4);
        spawn_pos.z = muzzle_pos.z + func_L01_00443A18(0.0f, D_L01_001DD8D4);
        size_scale = func_003824E0(D_L01_001DD8F0, D_L01_001DD8F4);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        ember = func_L01_0046A610(&spawn_pos, &velocity, life, D_L01_001DD8D8, D_L01_001DD8DC, spin,
                          size_scale * 210000.0f, D_L01_001DD8F8, D_L01_001DD8E4, 0.0f, 0.0f);
        if (ember != 0) {
            ember[2] = D_L01_00221098_0036E120[0x5B][0];
        }
        if (fabs_asm(angle) > 1e-5f) {
            func_003C4840(&spin_quat, D_001A4BE0_0036E120.aim_forward, angle);
            func_0038D850(&spray_dir, &axis, &spin_quat);
        }
    }
}
/* localdecomp:end func_L01_0036E120 */

/* localdecomp:start func_L01_0036E578 */
#include "vu0.h"
typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                /* 0x80 */
    u8 pad_90[0x6F0 - 0x90];
    vu0_v4 aim;                /* 0x6F0 */
    u8 pad_700[0xBD8 - 0x700];
    u8 *last_lockon;           /* 0xBD8 */
    u8 pad_BDC[0x1210 - 0xBDC];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 i16B0;                 /* 0x16B0 */
    u8 pad_16B4[0x16D4 - 0x16B4];
    s32 i16D4;                 /* 0x16D4 */
    s32 i16D8;                 /* 0x16D8 */
    u8 pad_16DC[0x25C0 - 0x16DC];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aiming_fire_wait;      /* 0x28BC */
} Hero_0036E578;
typedef struct {
    f32 timer;                 /* 0x00 */
    u8 pad_4[0xC - 4];
    f32 spin;                  /* 0x0C */
    u8 *target;                /* 0x10 */
    s32 lose_wait;             /* 0x14 */
    f32 radius;                /* 0x18 */
    s16 light;                 /* 0x1C */
    s16 flash;                 /* 0x1E */
    u8 *last;                  /* 0x20 */
    s32 lock_wait;             /* 0x24 */
    s32 aiming;                /* 0x28 */
    s32 rumble;                /* 0x2C */
} Vars_0036E578;
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0x50 - 2]; f32 rate; u8 pad_54[0xF0 - 0x54]; } Row_0036E578;
typedef struct { f32 r, g, b, pad; vu0_v4 pos; } Light_0036E578;
extern Hero_0036E578 D_001A4BE0_0036E578;
extern u8 *D_001D52FC;
extern u8 D_00142A60[];
extern s32 D_L01_001D6694;
extern s32 D_L01_001E1D24;
extern u8 D_L01_002B3940[];
extern Row_0036E578 D_L01_002C5600_0036E578[];
extern u8 *D_L01_001EEA80[];
extern Light_0036E578 D_L01_001F1B40[];
extern vu0_v4 D_L01_001E29C0_0036E578;

/* Update for the Annihilator. Finds a target with the aim assist and locks on once it has stayed
   the same for a few frames, fires missiles at the weapon's rate, and runs the muzzle light and
   rumble. */
void func_L01_0036E578(u8 *self)
{
    extern s32 func_L01_0040E050(void *);
    extern void func_L01_005003D0(s32, s32);
    extern void func_L01_00444F38(u8 *, s32, s32, s32, s32);
    extern u32 func_L01_004CB1F0(f32, f32);
    extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern u8 *func_L01_00450BB0(void *, void *, f32, f32, f32, f32, f32, s32);
    extern u8 *func_00382348(void *);
    extern s32 func_0038CAD0(void *);
    extern f32 func_0038CF00(void *, void *);
    extern void func_L01_004CB128(void *, void *, s32);
    extern void func_003C3A10(void *, s32, s32, s32);
    extern s32 func_L01_005118D0(s32, s32);
    extern s32 func_003D4D00(void *, s32, void *, s32, f32);
    extern s32 func_003C4B50(void *);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_004EA7D8(s32);
    extern s32 func_L01_003F2058(void *, s32);
    extern s32 func_L01_005119E0(s32);
    extern void func_L01_003F2278(s32, s32);
    extern s32 func_L01_00424CB0(void *, f32, f32, f32, f32, f32);
    extern void func_0038CB00(void *);
    extern void func_L01_00424D88(s32);
    extern void func_L01_0036F120(u8 *);
    Vars_0036E578 *vars;
    u8 *target;
    u8 *info;
    u8 *locked;
    s32 i;
    s32 count;
    s32 can_fire;
    f32 distance_fraction;
    f32 cone;
    f32 cone2;
    f32 light_r;
    f32 light_g;
    f32 light_b;
    vu0_v4 aim_dir;
    vu0_v4 aim_from;
    vu0_v4 mark_pos;
    vu0_v4 pos;
    vu0_v4 offset;
    vu0_v4 hero_offset;

    vars = *(Vars_0036E578 **)(self + 0x68);
    if (self[0x20] == 0) {
        self[0x20] = 1;
        vars->light = -1;
        vars->lock_wait = 4;
        vars->rumble = -1;
        vars->flash = 0;
        vars->target = 0;
        vars->last = 0;
        vars->aiming = 0;
    }
    if ((D_L01_002C5600_0036E578 + D_001425C0[0x3F])->kind >= 2)
        D_00142A60[0x3F] |= 2;
    if ((D_L01_002C5600_0036E578 + D_001425C0[0x3F])->kind >= 3)
        D_00142A60[0x3F] |= 0x20;
    func_L01_0036DEB0(self);
    func_L01_0040E050(&vars->timer);
    if (D_001A4BE0_0036E578.state == 1)
        func_L01_005003D0(0x1D, 1);
    if (self[0x42] == self[0x43] && (self[0x60] & 2))
        func_L01_00444F38(self, 1, 0, 2, 0);
    if (D_001A4BE0_0036E578.lockon_target != 0)
        D_001A4BE0_0036E578.last_lockon = D_001A4BE0_0036E578.lockon_target;
    {
        u8 kind = (D_L01_002C5600_0036E578 + D_001425C0[0x3F])->kind;
        if (kind == 2)
            *(s16 *)(self + 0x7C) = 3;
        else if (kind == 1)
            *(s16 *)(self + 0x7C) = kind;
        else if (kind >= 3)
            *(s16 *)(self + 0x7C) = 7;
    }
    if ((D_001A4BE0_0036E578.state == 0x1D && (*(u16 *)(D_001A4BE0_0036E578.moby + 0x34) & 1)) ||
        D_001A4BE0_0036E578.i16B0 != 0) {
        if (vars->aiming == 0) {
            vars->target = 0;
            vars->lock_wait = 4;
        }
        vars->aiming = 1;
        func_L01_003F6F20(0, self, func_L01_004CB1F0(0.97f, 150.0f), 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f,
                          40.0f, 40.0f);
        cone = cone2 = 0.06981317f;
        if (D_001A4BE0_0036E578.h2874 != 0 && D_001A4BE0_0036E578.i16B0 != 2) {
            func_0038CE20(&aim_dir, self + 0xD0, -1.0f);
        } else {
            vu0_v4 *p = &D_001A4BE0_0036E578.aim;
            aim_dir = *p;
        }
        func_0038CE20(&aim_from, D_001A4BE0_0036E578.moby + 0xE0, 0.75f);
        vec_add_ab(&aim_from, &D_001A4BE0_0036E578.pos, &aim_from);
    } else {
        D_001A4BE0_0036E578.i16D4 = 0;
        D_001A4BE0_0036E578.i16D8 = 0;
        vars->aiming = 0;
        cone = 0.31415927f;
        cone2 = 0.29670596f;
        if (D_001A4BE0_0036E578.h2874 != 0 && D_001A4BE0_0036E578.i16B0 != 2) {
            func_0038CE20(&aim_dir, self + 0xD0, -1.0f);
        } else {
            vu0_v4 *p = &D_001A4BE0_0036E578.aim;
            aim_dir = *p;
        }
        func_0038CE20(&aim_from, D_001A4BE0_0036E578.moby + 0xE0, 0.75f);
        vec_add_ab(&aim_from, &D_001A4BE0_0036E578.pos, &aim_from);
    }
    target = func_L01_00450BB0(&aim_from, &aim_dir, cone, cone2, 30.0f, cone, cone, 1);
    if (vars->target != 0) {
        info = func_00382348(vars->target);
        locked = vars->target;
        if (locked == 0 || locked[0x20] == 0xFE || locked[0x20] == 0xFD || *(u8 **)(locked + 0x24) == 0 ||
            (*(u8 **)(locked + 0x24))[0x46] != 5 || (info != 0 && *(f32 *)info <= 0.0f) || locked[0x31] == 0 ||
            D_001A4BE0_0036E578.h2874 != 0) {
            vars->target = 0;
            vars->lock_wait = 4;
        } else if (target != vars->target) {
            if (func_0038CAD0(&vars->lose_wait) != 0) {
                vars->target = 0;
                vars->lock_wait = 4;
            }
        } else {
            vars->lose_wait = 4;
            if (D_001A4BE0_0036E578.i16B0 == 0) {
                distance_fraction = func_0038CF00(&D_L01_001E29C0_0036E578, target + 0x10) / 150.0f;
                func_L01_004CB128(&mark_pos, target, 0);
                vars->spin = func_0038DAB8(vars->spin, 0.034906585f);
                func_L01_003F6F20(0, self, 0xFF0FFF0F, &mark_pos, 0x26, -1, 4, fabs_asm(0.9f - distance_fraction * 0.65f), -vars->spin, 90.0f,
                                  0.5f, 0.5f, 40.0f, 40.0f);
            }
            D_001A4BE0_0036E578.last_lockon = target;
        }
    } else if (target == vars->last) {
        if (func_0038CAD0(&vars->lock_wait) != 0) {
            vars->target = target;
            vars->lose_wait = 4;
            {
                u8 *record = func_00382348(target);
                if (record == 0)
                    vars->radius = 0.1f;
                else
                    vars->radius = *(f32 *)(record + 0x10);
            }
        }
    } else {
        vars->lock_wait = 4;
    }
    vars->last = target;
    target = vars->target;
    can_fire = 1;
    if (D_001A4BE0_0036E578.state == 0x1D) {
        if (func_0038CAD0(&D_001A4BE0_0036E578.aiming_fire_wait) == 0)
            can_fire = 0;
    } else {
        D_001A4BE0_0036E578.aiming_fire_wait = 0x21;
    }
    if (D_L01_001D6694 != 2 && vars->timer == 0.0f && D_001A4BE0_0036E578.no_firing == 0 && self[0x42] < 2 &&
        D_001A4BE0_0036E578.i1220 >= 0x17 &&
        ((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0_0036E578.fire_button) ||
         ((*(s32 *)(D_001D52FC + 0x1A0) & 8) && D_001A4BE0_0036E578.state == 0x1D)) &&
        can_fire) {
        if (self[0x43] == 0)
            func_003C3A10(self, 1, 0, 3);
        if (func_L01_005118D0(-1, 1)) {
            D_L01_001E1D24 = 1;
            if (target == 0) {
                func_0038CE20(&pos, self + 0xD0, -1.0f);
                vec_add_ab(&pos, &pos, self + 0x10);
                func_0038CE20(&offset, self + 0xC0, 0.275f);
                vec_add_ab(&pos, &pos, &offset);
                count = func_003D4D00(&pos, 1, D_001A4BE0_0036E578.moby, 0, 1.0f);
                if (count != 0) {
                    for (i = 0; i < count; i++) {
                        u8 *nearby = D_L01_001EEA80[i];
                        u8 *nearby_damage = func_00382348(nearby);
                        u8 *t;
                        if (nearby[0x31] != 0 && *(s16 *)(nearby + 0x32) > 0 && nearby != 0 && nearby[0x20] != 0xFE &&
                            nearby[0x20] != 0xFD && *(s16 *)(nearby + 0xAA) != 0xC87 && *(s16 *)(nearby + 0xAA) != 0xECC &&
                            *(s16 *)(nearby + 0xAA) != 0x1D61 && *(s16 *)(nearby + 0xAA) != 0x1BAE && nearby_damage != 0 &&
                            (0.0f < *(f32 *)nearby_damage || func_003C4B50(nearby) != 0)) {
                            t = *(u8 **)(nearby + 0x24);
                            if (t == 0 || t[0x46] != 5) {
                                target = D_L01_001EAA00.hit;
                                vars->target = target;
                                break;
                            }
                        }
                    }
                }
            }
            vars->flash = 0xC;
            func_L01_0036E120(self);
            func_003A52A0(0, 0, self);
            func_L01_0036F120(self);
            func_L01_004EA7D8(-1);
            func_003C3A10(self, 2, 0, 0);
            if ((D_L01_002C5600_0036E578 + D_001425C0[0x3F])->kind >= 4)
                *(f32 *)(self + 0x48) = 2.0f;
            vars->rumble = func_L01_003F2058(D_L01_002B3940, 0);
            vars->timer = 1.0f / (D_L01_002C5600_0036E578 + D_001425C0[0x3F])->rate;
        } else if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0_0036E578.fire_button) || D_L01_001E1D24 == 1) {
            func_003A52A0(1, 0, self);
            D_L01_001E1D24 = 0;
        }
        if (!(((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0_0036E578.fire_button) ||
               ((*(s32 *)(D_001D52FC + 0x1A0) & 8) && D_001A4BE0_0036E578.state == 0x1D)) &&
              func_L01_005119E0(-1) && D_001A4BE0_0036E578.b25E9 != 0) &&
            vars->rumble >= 0) {
            func_L01_003F2278(vars->rumble, 0);
            vars->rumble = -1;
        }
    }
    if (self[0x42] != 2 && vars->flash > 0) {
        count = vars->flash;
        if (count > 10) {
            f32 t = (f32)(12 - count);
            light_r = t * 0.5f;
            light_b = t * 0.5f * 0.5f;
            light_g = t * 0.8f * 0.5f;
        } else {
            f32 t = (f32)count;
            light_r = t * 0.1f;
            light_g = t * 0.8f * 0.1f;
            light_b = t * 0.5f * 0.1f;
        }
        if (D_001A4BE0_0036E578.h2874 != 0) {
            func_0038CE20(&offset, self + 0xD0, -1.0f);
            func_003C2F58((s32)self, 0, &pos);
        } else {
            offset = D_001A4BE0_0036E578.aim;
            func_003C2F58((s32)self, 0, &pos);
        }
        vec_add_ab(&pos, &pos, &offset);
        func_0038CE20(&hero_offset, D_001A4BE0_0036E578.moby + 0xE0, 0.3f);
        vec_add_ab(&pos, &pos, &hero_offset);
        if (vars->light == -1) {
            vars->light = func_L01_00424CB0(&pos, 8.0f, 0.0f, light_r, light_g, light_b);
        } else {
            Light_0036E578 *light = &D_L01_001F1B40[vars->light];
            light->pos = pos;
            light->pos.w = 8.0f;
            light->r = light_r;
            light->g = light_g;
            light->b = light_b;
        }
        func_0038CB00(&vars->flash);
    } else if (vars->light != -1) {
        func_L01_00424D88(vars->light);
        vars->light = -1;
        vars->flash = 0;
    }
    if (self[0x43] == 2) {
        if (vars->light != -1)
            func_L01_00424D88(vars->light);
        vars->light = -1;
        vars->flash = 0;
    }
}
/* localdecomp:end func_L01_0036E578 */

LINKER_REMNANT("asm/levels", func_L01_0036F118);

/* localdecomp:start func_L01_0036F120 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_0036F120;
typedef struct {
    u8 pad0[0x10]; void *target; u8 pad14[0x30-0x14];
    Vec_0036F120 direction, endpoint;
} Vars_0036F120;
typedef struct {
    u8 pad0[0x1430]; s32 f1430; u8 pad1434[0x16B0-0x1434]; s32 f16B0;
    u8 pad16B4[0x16D4-0x16B4]; s32 f16D4,f16D8;
    u8 pad16DC[0x25C0-0x16DC]; u8 *f25C0; s32 f25C4;
    u8 pad25C8[0x2874-0x25C8]; s16 f2874;
} Hero_0036F120;
extern Hero_0036F120 D_001A4BE0_0036F120;
extern Vec_0036F120 D_L01_001E29E0;
/* Aims and spawns one Annihilator missile: towards the locked target, along the gun or the
   free-look aim, or else along the hero's facing. */
void func_L01_0036F120(u8 *moby) {
    extern void func_003C2F58(s32,s32,void *);
    extern void func_L01_004CB128(void *,void *,s32);
    extern void func_0038CF68(void *,void *,f32);
    extern u8 *func_L01_00397A28(void *,void *,void *,void *,void *);
    Vec_0036F120 muzzle_pos, target_pos;
    Vars_0036F120 *vars = *(Vars_0036F120 **)(moby+0x68);
    u8 *missile;
    func_003C2F58((s32)moby,0,&muzzle_pos);
    if(vars->target) {
        func_L01_004CB128(&target_pos,vars->target,0);
        vec_sub_ba(&vars->direction,&target_pos,&muzzle_pos);
        func_0038CF68(&vars->direction,&vars->direction,20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
    }
    if(D_001A4BE0_0036F120.f2874 && D_001A4BE0_0036F120.f25C4!=29 &&
       (!D_001A4BE0_0036F120.f16B0 || D_001A4BE0_0036F120.f1430)) {
        func_0038CF68(&vars->direction,moby+0xD0,-20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
        D_001A4BE0_0036F120.f16D4=0;
        D_001A4BE0_0036F120.f16D8=0;
    } else if(D_001A4BE0_0036F120.f25C4==29 ||
       (D_001A4BE0_0036F120.f16B0 && !D_001A4BE0_0036F120.f1430)) {
        func_0038CF68(&vars->direction,&D_L01_001E29E0,20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
    } else if(D_001A4BE0_0036F120.f25C4==29 ||
       (D_001A4BE0_0036F120.f16B0 && D_001A4BE0_0036F120.f1430)) {
        func_L01_004CB128(&target_pos,vars->target,0);
        vec_sub_ba(&vars->direction,&target_pos,&muzzle_pos);
        func_0038CF68(&vars->direction,&vars->direction,20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
    } else if(!vars->target) {
        func_0038CF68(&vars->direction,D_001A4BE0_0036F120.f25C0+0xC0,20.0f);
        vec_add_ab(&vars->endpoint,&vars->direction,&muzzle_pos);
    }
    missile=func_L01_00397A28(moby,&muzzle_pos,vars->target,&vars->direction,&vars->endpoint);
    if(missile) *(u8 **)(missile+0xB8)=moby;
}
/* localdecomp:end func_L01_0036F120 */

/* localdecomp:start func_L01_0036F330 */
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_0036F330;
typedef struct { s32 w[6]; } Skip_0036F330;
typedef struct {
    u8 pad_0[0x1D8];
    s32 i1D8;                  /* 0x1D8 */
    u8 pad_1DC[0x6F0 - 0x1DC];
    Vec_0036F330 aim;          /* 0x6F0 */
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x25C0 - 0x1434];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x28BC - 0x25EE];
    s32 aiming_fire_wait;      /* 0x28BC */
} Hero_0036F330;
typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          /* 0x10 */
    f32 cooldown;              /* 0x20 */
    s32 has_landing;           /* 0x24 */
    s32 w28;                   /* 0x28 */
    s32 rumble;                /* 0x2C */
} Vars_0036F330;
typedef struct {
    u8 pad_0[0x10];
    Vec_0036F330 pos;          /* 0x10 */
    u8 phase;                  /* 0x20 */
    u8 pad_21[0x42 - 0x21];
    u8 b42;                    /* 0x42 */
    u8 b43;                    /* 0x43 */
    u8 pad_44[0x60 - 0x44];
    u8 b60;                    /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    Vars_0036F330 *vars;       /* 0x68 */
    u8 pad_6C[0x7C - 0x6C];
    s16 h7C;                   /* 0x7C */
} Moby_0036F330;
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0x50 - 2]; f32 rate; u8 pad_54[0xF0 - 0x54]; } Row_0036F330;
extern Hero_0036F330 D_001A4BE0_0036F330;
extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern u8 D_001425C0[];
extern u8 D_00142A60[];
extern u8 D_L01_001DAFF0_0036F330;
extern s32 D_L01_001D673C_0036F330;
extern s32 D_L01_001E1D28;
extern f32 D_L01_001DD900;
__asm__(".extern D_L01_001DD900, 4");
extern f32 D_L01_001DD904;
__asm__(".extern D_L01_001DD904, 4");
extern f32 D_L01_001DD908;
__asm__(".extern D_L01_001DD908, 4");
extern f32 D_L01_001DD90C;
__asm__(".extern D_L01_001DD90C, 4");
extern Skip_0036F330 D_L01_001DD910;
extern Skip_0036F330 D_L01_001DD928;
extern u8 D_L01_002B39C0[];
extern Row_0036F330 D_L01_002C5600_0036F330[];

/* Update for the Nitro Launcher. Picks a target (lock-on or aim assist), works out the lob
   velocity and where it would land, and lobs a charge when fire is held and the cooldown is
   over. */
void func_L01_0036F330(Moby_0036F330 *moby)
{
    extern void func_003C2F58(s32, s32, void *);
    extern void func_L01_00444F38(u8 *, s32, s32, s32, s32);
    extern f32 *func_00382348(void *);
    extern f32 func_0038CF00(void *, void *);
    extern s32 func_0038CAD0(void *);
    extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
    extern void func_L01_0036FA50(void *, void *, void *, void *, f32, f32, f32, f32);
    extern s32 func_L01_004C7A18(f32, void *, void *, void *, void *, void *, s32, s32);
    extern void func_L01_004EAA80(void);
    extern s32 func_L01_005118D0(s32, s32);
    extern void func_L01_004EA7D8(s32);
    extern s32 func_L01_003F2058(void *, s32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00362610(void *, void *, void *, s32, s32);
    extern void func_003A52A0(s32, s32, void *);
    extern s32 func_L01_005119E0(s32);
    extern void func_L01_003F2278(s32, s32);
    extern void func_L01_0040E050(void *);
    extern void func_L01_00404A10(void *, void *);
    extern void func_L01_0036F9F8();
    Vars_0036F330 *vars = moby->vars;
    u8 *target;
    Vec_0036F330 muzzle_pos;
    union { Skip_0036F330 skip; Vec_0036F330 dir; } scratch;
    s32 aim_result;
    s32 wide_aim_result;
    s32 can_fire;
    u8 level;

    func_003C2F58((s32)moby, 0, &muzzle_pos);
    if (moby->b42 == moby->b43 && (moby->b60 & 2))
        func_L01_00444F38((u8 *)moby, 1, 0, 2, 0);
    target = 0;
    if ((D_L01_002C5600_0036F330 + D_001425C0[0x77])->kind >= 2)
        D_00142A60[0x77] |= 0x20;
    if (D_001A4BE0_0036F330.lockon_target != 0 && D_001A4BE0_0036F330.lockon_target[0x20] != 0xFE &&
        D_001A4BE0_0036F330.lockon_target[0x20] != 0xFD) {
        f32 *health = func_00382348(D_001A4BE0_0036F330.lockon_target);
        if (health != 0 && 0.0f < *health &&
            func_0038CF00(D_001A4BE0_0036F330.lockon_target + 0x10, &moby->pos) < D_L01_001DD900)
            target = D_001A4BE0_0036F330.lockon_target;
    }
    level = (D_L01_002C5600_0036F330 + D_001425C0[0x77])->kind;
    if (level == 2)
        moby->h7C = 3;
    else if (level == 1)
        moby->h7C = level;
    else if (level >= 3)
        moby->h7C = 7;
    can_fire = 1;
    if (D_001A4BE0_0036F330.state == 0x1D || D_001A4BE0_0036F330.state == 1) {
        if (func_0038CAD0(&D_001A4BE0_0036F330.aiming_fire_wait) == 0)
            can_fire = 0;
    } else {
        D_001A4BE0_0036F330.aiming_fire_wait = 0x21;
        if (target == 0) {
            scratch.skip = D_L01_001DD910;
            target = func_L01_004501E8(&muzzle_pos, &D_001A4BE0_0036F330.aim, 0.39269909262657166f, 1.5707963705062866f,
                                       11.100000381469727f, 0.0f, &aim_result, 0, 0, 0, 0.0f, 0, &scratch.skip, 1, -1, 0);
        }
    }
    if (D_L01_001DAFF0_0036F330 != 0 && D_001D545C == 5) {
        scratch.skip = D_L01_001DD928;
        target = func_L01_004501E8(&muzzle_pos, &D_001A4BE0_0036F330.aim, 0.8726646304130554f, 1.0471975803375244f,
                                   30.0f, 0.0f, &wide_aim_result, 0, 0, 0, 0.0f, 0, &scratch.skip, 1, -1, 0);
        D_L01_001DD900 = 30.0f;
        D_L01_001DD90C = 20.0f;
    } else if (D_L01_001D673C_0036F330 != 0) {
        D_L01_001DD900 = 6.0f;
        D_L01_001DD90C = 12.5f;
    } else {
        D_L01_001DD900 = 12.0f;
        D_L01_001DD90C = 12.5f;
    }
    func_L01_0036FA50(&scratch.dir, &muzzle_pos, target, 0, D_L01_001DD904, D_L01_001DD900,
                      D_L01_001DD90C * 0.020000001415610313f, D_L01_001DD908 * 0.0004000000189989805f);
    vars->has_landing = func_L01_004C7A18(0.0052000004798173904f, &muzzle_pos, &scratch.dir, vars, vars->landing, moby, 0, 0);
    switch (moby->phase) {
    case 0:
        moby->phase = 1;
        vars->rumble = -1;
        vars->cooldown = 0.0f;
        vars->w28 = 0;
    case 1:
        if (D_001A4BE0_0036F330.i1D8 >= 0x12)
            func_L01_004EAA80();
        if (can_fire && vars->cooldown == 0.0f && D_001A4BE0_0036F330.no_firing == 0 &&
            (*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0_0036F330.fire_button) &&
            D_001A4BE0_0036F330.i1220 >= 0x13) {
            if (func_L01_005118D0(-1, 1)) {
                D_L01_001E1D28 = 1;
                func_L01_004EA7D8(-1);
                vars->rumble = func_L01_003F2058(D_L01_002B39C0, 0);
                func_L01_00444F38((u8 *)moby, 2, 0, 2, 0);
                if (target != 0 && *(s16 *)(target + 0xAA) == 0x1A13 && D_L01_001DAFF0_0036F330 != 0) {
                    vec_sub_ab(&scratch.dir, target + 0x10, &muzzle_pos);
                    func_0038CF68(&scratch.dir, &scratch.dir, 0.7000000476837158f);
                    func_0038D890(&scratch.dir, &scratch.dir, D_001A4BE0_0036F330.moby + 0xD0, -0.15707963705062866f);
                }
                if (D_L01_001DAFF0_0036F330 == 0) {
                    if (func_0038CEA8(&scratch.dir) > 0.6000000238418579f)
                        func_0038CF68(&scratch.dir, &scratch.dir, 0.4400000274181366f);
                }
                func_L01_00362610(&muzzle_pos, &scratch.dir, moby, 0, 0);
                func_003A52A0(0, 0, moby);
                vars->cooldown = 1.0f / (D_L01_002C5600_0036F330 + D_001425C0[0x77])->rate;
            } else if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0_0036F330.fire_button) || D_L01_001E1D28 == 1) {
                func_003A52A0(1, 0, moby);
                D_L01_001E1D28 = 0;
            }
            if (!((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0_0036F330.fire_button) && func_L01_005119E0(-1) &&
                  D_001A4BE0_0036F330.b25E9 != 0) && vars->rumble >= 0) {
                func_L01_003F2278(vars->rumble, 0);
                vars->rumble = -1;
            }
        }
        break;
    }
    func_L01_0040E050(&vars->cooldown);
    func_L01_00404A10(func_L01_0036F9F8, moby);
}
/* localdecomp:end func_L01_0036F330 */

/* localdecomp:start func_L01_0036F9F8 */

extern s32 func_L01_005119E0(s32);
extern void func_L01_004C70A8(u8 *, u8 *, s32, s32, f32);

/* Draw callback: draws the Nitro Launcher's landing marker when a landing point was found and
   the launcher has ammo. */
void func_L01_0036F9F8(Obj3899C0 *moby) {
    u8 *vars = moby->inner;
    if (*(s32 *)(vars + 36) == 0) {
        return;
    }
    if (func_L01_005119E0(-1)) {
        func_L01_004C70A8(vars, vars + 16, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_0036F9F8 */

/* localdecomp:start func_L01_0036FA50 */
#include "vu0.h"
typedef int u128_4C4A18 __attribute__((mode(TI)));
typedef struct {
    u128_4C4A18 pos;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 *x1C;
} E_4C4A18;
typedef struct {
    u8 pad0[872];
    s16 x368;
    u8 pad36A[8790];
    u8 *x25C0;
} S_4C4A18;
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
typedef struct {
    u8 p0[0x10];
    Vec4_004C4AD8 x10;
} O_004C4AD8;
typedef struct {
    u8 p0[0xE0];
    Vec4_004C4AD8 xE0;
} P_004C4AD8;
typedef struct {
    Vec4_004C4AD8 x0;
    f32 x10;
    f32 x14;
    f32 x18;
    O_004C4AD8 *x1C;
} T_004C4AD8;
typedef struct { u8 pad[0x368]; s16 state; u8 gap[0x25C0-0x36A]; u8 *camera; s32 mode; u8 gap2[0x25ED-0x25C8]; u8 disabled; } Hero_004C7438;
extern S_4C4A18 D_001A4BE0_0036FA50;
extern s32 D_L01_001D6740;
extern s32 D_L01_001D673C;
extern u8 *D_001D52FC;
extern Vec4_004C4AD8 D_L01_001E29E0_0036FA50;
/* Computes a lob's launch velocity: a fixed horizontal `speed` towards the target moby (or,
   without one, the aimed point, clamped between the two distances) with the vertical part solved
   so gravity brings it down there. Writes it to the first argument. */
void func_L01_0036FA50(Vec4_004C4AD8 *out_velocity, Vec4_004C4AD8 *muzzle, u8 *target_moby, u8 *aim_moby,
                     f32 min_distance, f32 max_distance, f32 speed, f32 gravity) {
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003C5180(u128_4C4A18 *, E_4C4A18 *, s32);
    extern void func_L01_005003D0(s32, s32);
    extern s32 func_003A3BB8(s32, s32);
    extern void func_0038CF68(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 func_0038CE68(Vec4_004C4AD8 *, T_004C4AD8 *);
    extern void func_0038CE90(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    extern void func_0038D810(Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern void func_0038D5F0(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern f32 func_0038CEA8(Vec4_004C4AD8 *);
    extern f32 func_L01_004451A8(f32);
    extern void func_0038D000(void *, void *, void *);
    extern f32 *func_00382348(u8 *);
    Vec4_004C4AD8 horizontal, temp, up_dir, aim_point, to_aim, vertical_velocity;
    Vec4_004C4AD8 muzzle_height, target_height, gravity_drop, height_error;
    Vec4_004C4AD8 aim_matrix[4];
    Vec4_004C4AD8 quat, axis, unit, rotated[3], matrix[3], point;
    f32 distance, denominator, plane, angle, flight_frames, inv_flight_frames;
    f32 *data;
    if (aim_moby) {
        *(u128_4C4A18 *)&aim_matrix[0] = *(u128_4C4A18 *)(aim_moby+0x10);
        *(u128_4C4A18 *)&aim_matrix[1] = *(u128_4C4A18 *)(aim_moby+0xC0);
        *(u128_4C4A18 *)&aim_matrix[2] = *(u128_4C4A18 *)(aim_moby+0xD0);
        *(u128_4C4A18 *)&aim_matrix[3] = *(u128_4C4A18 *)(aim_moby+0xE0);
    } else {
        *(u128_4C4A18 *)&aim_matrix[0] = *(u128_4C4A18 *)(D_001A4BE0_0036FA50.x25C0+0x10);
        *(u128_4C4A18 *)&aim_matrix[1] = *(u128_4C4A18 *)((u8 *)&D_001A4BE0_0036FA50+0x6C0);
        *(u128_4C4A18 *)&aim_matrix[2] = *(u128_4C4A18 *)((u8 *)&D_001A4BE0_0036FA50+0x6D0);
        *(u128_4C4A18 *)&aim_matrix[3] = *(u128_4C4A18 *)((u8 *)&D_001A4BE0_0036FA50+0x6E0);
    }
    out_velocity->x=1; out_velocity->y=0; out_velocity->z=0; out_velocity->w=0;
    if (D_001A4BE0_0036FA50.x368 && !D_L01_001D6740)
        func_0038CE20(&up_dir,(Vec4_004C4AD8 *)(D_001A4BE0_0036FA50.x25C0+0xE0),-1.0f);
    else func_003C5180((u128_4C4A18 *)&aim_matrix[0],(E_4C4A18 *)&up_dir,0);
    distance=max_distance;
    if (!target_moby) {
        if (((Hero_004C7438 *)&D_001A4BE0_0036FA50)->mode==1) func_L01_005003D0(29,1);
        if ((*(s32 *)(D_001D52FC+0x1A0)&func_003A3BB8(4,0)) && !((Hero_004C7438 *)&D_001A4BE0_0036FA50)->disabled) {
            func_0038CF68(&unit,&D_L01_001E29E0_0036FA50,1.0f);
            angle=func_0038CE68(&unit,(T_004C4AD8 *)&up_dir);
            func_0038CE20(&temp,&up_dir,angle);
            vec_sub_ab(&horizontal, &unit, &temp);
            func_0038CF68(&horizontal,&horizontal,1.0f);
            func_0038CE90(&axis,&unit,(T_004C4AD8 *)&horizontal);
            angle=func_0038CE68(&unit,(T_004C4AD8 *)&horizontal)*0.5f;
            func_0038CE20(&quat,&axis,func_0038D0B0(angle));
            quat.w=func_0038D098(angle);
            func_0038D810(&quat,matrix);
            func_0038D5F0(rotated,matrix,&D_L01_001E29E0_0036FA50);
            plane=-func_0038CE68(&aim_matrix[0],(T_004C4AD8 *)&up_dir);
            func_0038CF68(&point,&D_L01_001E29E0_0036FA50,1.0f);
            denominator=func_0038CE68(&up_dir,(T_004C4AD8 *)&point);
            if (denominator>0.0f) {
                func_0038CE20(&point,&point,(func_0038CE68(&up_dir,(T_004C4AD8 *)((u8 *)&D_L01_001E29E0_0036FA50-0x20))+plane)/denominator);
                vec_sub_ba(&point, (u8 *)&D_L01_001E29E0_0036FA50 - 0x20, &point);
                vec_sub_ba(&point, &point, (u8 *)&D_L01_001E29E0_0036FA50 - 0x20);
                angle=func_0038CE68(&point,(T_004C4AD8 *)&up_dir);
                func_0038CE20(&temp,&up_dir,angle);
                vec_sub_ab(&horizontal, &point, &temp);
                distance=func_0038CEA8(&horizontal);
                if (max_distance<distance) distance=max_distance;
                else if (distance<min_distance) distance=min_distance;
            }
            distance=max_distance*func_L01_004451A8(distance/max_distance);
            func_0038D000(out_velocity,out_velocity,rotated);
        } else func_0038D000(out_velocity,out_velocity,&aim_matrix[1]);
        func_0038CF68(out_velocity,out_velocity,distance);
        vec_add_ba(&aim_point, out_velocity, &aim_matrix[0]);
    } else {
        *(u128_4C4A18 *)&aim_point=*(u128_4C4A18 *)(target_moby+0x10);
    }
    vec_sub_ab(&to_aim, &aim_point, muzzle);
    angle=func_0038CE68(&to_aim,(T_004C4AD8 *)&up_dir);
    func_0038CE20(&temp,&up_dir,angle);
    vec_sub_ba(&horizontal, &to_aim, &temp);
    func_0038CF68(out_velocity,&horizontal,speed);
    flight_frames=func_0038CEA8(&horizontal)/speed;
    inv_flight_frames=1.0f/flight_frames;
    angle=func_0038CE68(muzzle,(T_004C4AD8 *)&up_dir);
    func_0038CE20(&muzzle_height,&up_dir,angle);
    angle=func_0038CE68(&aim_point,(T_004C4AD8 *)&up_dir);
    func_0038CE20(&target_height,&up_dir,angle);
    func_0038CE20(&gravity_drop,&up_dir,gravity*(flight_frames*flight_frames)*0.5f);
    vec_sub_ba(&height_error, &muzzle_height, &target_height);
    vec_add_ba(&height_error, &height_error, &gravity_drop);
    func_0038CE20(&height_error,&height_error,-1.0f);
    func_0038CE20(&vertical_velocity,&height_error,inv_flight_frames);
    vec_add_ab(out_velocity, out_velocity, &vertical_velocity);
}
/* localdecomp:end func_L01_0036FA50 */

/* localdecomp:start func_L01_0036FF90 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036FF90;
typedef struct {
    u8 pad0[0x20];
    u8 phase;
    u8 pad21[0x42 - 0x21];
    u8 b42;
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 flags60;
    u8 pad61[0x68 - 0x61];
    void *vars;
    u8 pad6C[0x7C - 0x6C];
    s16 bangles;
} Moby_0036FF90;
typedef struct { s32 cooldown; f32 mark_angle; } Vars_0036FF90;
typedef struct {
    u8 pad0[0x1210];
    s32 fire_button;
    u8 pad1214[0x1220 - 0x1214];
    s32 f1220;
    u8 pad1224[0x15CC - 0x1224];
    u8 *f15CC;
    u8 pad15D0[0x15F0 - 0x15D0];
    f32 f15F0;
    u8 pad15F4[0x16B0 - 0x15F4];
    s32 f16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 f16D4;
    s32 f16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *camera;
    s32 state;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 no_firing;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 f2874;
} Hero_0036FF90;
typedef struct { u8 pad0[0x1A0]; s32 w1A0; s32 w1A4; } Pad_0036FF90;
typedef struct { u8 p0; u8 kind; u8 p2[0x6A]; f32 damage; u8 p70[0xF0 - 0x70]; } Row_0036FF90;
extern Hero_0036FF90 D_001A4BE0_0036FF90;
extern Pad_0036FF90 *D_001D52FC_0036FF90;
extern Row_0036FF90 D_L01_002C5600_0036FF90[];
extern u8 D_001425C0_0036FF90[];
extern u8 D_L01_001DAFF0_0036FF90;
extern s32 D_L01_001D6694_0036FF90;
extern Vec_0036FF90 D_L01_001DD940[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD940, 8");
extern Vec_0036FF90 D_L01_001DD950[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD950, 8");
extern Vec_0036FF90 D_L01_001DD960 __attribute__((section(".sdata")));
extern s32 D_L01_001DD970;
__asm__(".extern D_L01_001DD970, 4");
extern Vec_0036FF90 D_L01_001E29C0_0036FF90;
extern Vec_0036FF90 D_L01_001E2DC0;
/* Update for the Disc Blade Gun. Marks the aim-assist target and, when fire is held, launches a
   disc (from level 4, alternately from two barrel points). */
void func_L01_0036FF90(Moby_0036FF90 *moby) {
    extern s32 func_L01_005003D0(s32, s32);
    extern void func_0038D000(void *, void *, void *);
    extern s32 func_0038CAD0(s32 *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00444F38(void *, s32, s32, s32, s32);
    extern u8 *func_L01_00450BB0(void *, void *, f32, f32, f32, f32, f32, s32);
    extern s32 func_L01_004CB128(void *, void *, s32);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_003F6F20(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 func_L01_004CB1F0(f32, f32);
    extern s32 func_L01_005119E0(s32);
    extern void func_003C3A10(void *, s32, s32, s32);
    extern s32 func_L01_005118D0(s32, s32);
    extern void func_L01_004EA7D8(s32);
    extern f32 *func_00382348(void *);
    extern void func_0038D890(void *, void *, void *, f32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void *func_L01_003706F0(void *, void *, void *, s32, void *, s32, s32, f32);
    Vec_0036FF90 muzzle_pos, shot_dir, point;
    Vars_0036FF90 *vars = moby->vars;
    u8 *target;
    u8 *camera;
    s32 level, single_barrel, buttons;
    f32 range, distance_fraction, angle;
    f32 *record;
    u8 target_state;

    if (moby->phase == 0) {
        vars->cooldown = 0;
        moby->phase = 1;
    }
    if (D_001A4BE0_0036FF90.state == 1)
        func_L01_005003D0(0x1D, 1);
    level = (D_L01_002C5600_0036FF90 + D_001425C0_0036FF90[0x4F])->kind;
    if (level == 3)
        moby->bangles = 7;
    if (level == 2)
        moby->bangles = 3;
    else if (level == 1)
        moby->bangles = level;
    func_0038D000(&muzzle_pos, D_L01_001DD940, (u8 *)moby + 0xC0);
    vec_add_ab(&muzzle_pos, &muzzle_pos, (Vec_0036FF90 *)((u8 *)moby + 0x10));
    func_0038CAD0(&vars->cooldown);
    shot_dir = *(Vec_0036FF90 *)(D_001A4BE0_0036FF90.camera + 0xC0);
    func_0038CF68(&shot_dir, &shot_dir, 0.3499999940395355f);
    if (moby->b42 == moby->b43 && (moby->flags60 & 2))
        func_L01_00444F38(moby, 1, 0, 2, 0);
    range = 20.0f;
    if (level >= 3)
        range = 35.0f;
    if (D_L01_001DAFF0_0036FF90)
        target = func_L01_00450BB0(&muzzle_pos, &shot_dir, 0.3490658402442932f, 0.1745329201221466f, 50.0f, 0.7853981852531433f, 0.7853981852531433f, 0);
    else
        target = func_L01_00450BB0(&muzzle_pos, &shot_dir, 0.5323254466056824f, 0.5323254466056824f, range, 0.7853981852531433f, 0.7853981852531433f, 0);
    if (target) {
        func_L01_004CB128(&point, target, 0);
        if (D_001A4BE0_0036FF90.f16B0 == 0) {
            distance_fraction = func_0038CF00(&D_L01_001E29C0_0036FF90, &point) / 150.0f;
            angle = func_0038DAB8(vars->mark_angle, 0.03490658476948738f);
            distance_fraction = distance_fraction * 0.6499999761581421f;
            vars->mark_angle = angle;
            func_L01_003F6F20(0, moby, 0xFF0FFF0F, &point, 0x26, -1, 4,
                              fabs_asm(0.8999999761581421f - distance_fraction), -angle, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if (D_001A4BE0_0036FF90.state == 0x1D || D_001A4BE0_0036FF90.f16B0) {
        s32 reticle_color;
        target = 0;
        reticle_color = func_L01_004CB1F0(0.9800000190734863f, 150.0f);
        if (0.9800000190734863f < D_001A4BE0_0036FF90.f15F0)
            target = D_001A4BE0_0036FF90.f15CC;
        func_L01_003F6F20(0, moby, reticle_color, 0, 0x5A, -1, 4,
                          0.800000011920929f, 3.1415927410125732f, 90.0f, 0.5f, 0.5f, 80.0f, 40.0f);
    } else {
        D_001A4BE0_0036FF90.f16D4 = 0;
        D_001A4BE0_0036FF90.f16D8 = 0;
    }
    if (D_L01_001D6694_0036FF90)
        goto release;
    if (D_001A4BE0_0036FF90.no_firing)
        goto release;
    if (vars->cooldown != 0)
        goto release;
    if (moby->b42 >= 2)
        goto release;
    buttons = D_001D52FC_0036FF90->w1A0;
    if (!(buttons & D_001A4BE0_0036FF90.fire_button)) {
        if (!(buttons & 8))
            goto release;
        if (D_001A4BE0_0036FF90.state != 0x1D)
            goto release;
    }
    if (D_001A4BE0_0036FF90.f1220 < 0x13)
        goto release;
    if (!func_L01_005119E0(-1))
        goto release;
    if (moby->b43 == 0)
        func_003C3A10(moby, 1, 0, 3);
    func_003C3A10(moby, 2, 0, 0);
    func_L01_005118D0(-1, 1);
    func_L01_004EA7D8(-1);
        if (target) {
        record = func_00382348(target);
        if (((target_state = target[0x20]) != 0xFE && target_state != 0xFD) || (record && *record >= 0.0f) || target[0x31] != 0 || D_001A4BE0_0036FF90.f2874 == 0) {
            vec_sub_ab(&shot_dir, (Vec_0036FF90 *)(target + 0x10), &muzzle_pos);
        }
    }
    single_barrel = level < 4;
    if (!single_barrel) {
        if (D_001A4BE0_0036FF90.state == 0x1D || D_001A4BE0_0036FF90.f16B0)
            shot_dir = D_L01_001E2DC0;
        func_0038CF68(&shot_dir, &shot_dir, 0.699999988079071f);
    } else {
        if (D_001A4BE0_0036FF90.state != 0x1D && D_001A4BE0_0036FF90.f16B0 == 0) {
            if (target)
                func_0038D890(&shot_dir, &shot_dir, D_001A4BE0_0036FF90.camera + 0xD0, -1.0559241771697998f);
            else
                func_0038D890(&shot_dir, &shot_dir, D_001A4BE0_0036FF90.camera + 0xD0, -0.39269909262657166f);
        } else {
            shot_dir = D_L01_001E2DC0;
        }
        func_0038CF68(&shot_dir, &shot_dir, 0.3499999940395355f);
    }
    if (!single_barrel) {
        if (D_L01_001DD970) {
            func_0038D000(&point, D_L01_001DD950, (u8 *)moby + 0xC0);
            vec_add_ab(&point, &point, (Vec_0036FF90 *)((u8 *)moby + 0x10));
            func_003A52A0(1, 0, moby);
            func_L01_003706F0(moby, &point, &shot_dir, 0x10000, target, 0, 0, (D_L01_002C5600_0036FF90 + D_001425C0_0036FF90[0x4F])->damage);
            D_L01_001DD970 = 0;
        } else {
            func_0038D000(&point, &D_L01_001DD960, (u8 *)moby + 0xC0);
            vec_add_ab(&point, &point, (Vec_0036FF90 *)((u8 *)moby + 0x10));
            func_003A52A0(1, 0, moby);
            func_L01_003706F0(moby, &point, &shot_dir, 0x10000, target, 0, 0, (D_L01_002C5600_0036FF90 + D_001425C0_0036FF90[0x4F])->damage);
            D_L01_001DD970 = 1;
        }
    } else {
        func_003A52A0(1, 0, moby);
        func_L01_003706F0(moby, &muzzle_pos, &shot_dir, 0x10000, target, 0, 0, (D_L01_002C5600_0036FF90 + D_001425C0_0036FF90[0x4F])->damage);
    }
    vars->cooldown = 0x19;
    return;
release:
    if ((D_001D52FC_0036FF90->w1A4 & D_001A4BE0_0036FF90.fire_button) && !func_L01_005119E0(-1))
        func_003A52A0(2, 0, moby);
}
/* localdecomp:end func_L01_0036FF90 */

/* localdecomp:start func_L01_003706F0 */
typedef int Q_003706F0 __attribute__((mode(TI)));
typedef struct { u8 bytes[0xF0]; } WeaponRow_003706F0;
typedef struct { Q_003706F0 rows[3]; } Basis_003706F0;
extern u8 D_0014260F[];
extern WeaponRow_003706F0 D_L01_002C5600_003706F0[];
extern s32 D_L01_001DD9A0;
__asm__(".extern D_L01_001DD9A0, 4");
typedef struct { u8 pad0[0x368]; s16 h368; u8 pad36A[0x16B0-0x36A]; s32 i16B0; u8 pad16B4[0x25C0-0x16B4]; u8 *p25C0; s32 i25C4; } Hero_003706F0;
extern Hero_003706F0 D_001A4BE0_003706F0;
extern Basis_003706F0 D_L01_001E29E0_003706F0;
extern s32 D_L01_001D673C;
extern u8 D_001A4C60[];
/* Spawns a Disc Blade disc at `position` moving at `direction`, with its damage, target and
   level stored in its pvars. Returns the disc, or 0 if no moby slot was free. */
void *func_L01_003706F0(void *owner, Q_003706F0 *position, Q_003706F0 *direction, f32 damage, s32 damage_flags, s32 target, s16 split_count, s32 skip_moby) {
    extern void *func_003C24B0(s32, s32);
    extern f32 func_00382538(void);
    extern s32 func_00382468(s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038D890(void *, void *, void *, f32);
    extern void func_L01_004C7D98(void *, void *);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CEA8(void *);
    extern void func_L01_004CAC78(void *, void *, f32, f32, f32);
    extern s32 func_L01_004C85C8(void *, s32, f32, f32, f32);
    Q_003706F0 up_dir, up_part;
    u8 *disc = func_003C24B0(0x1867, 0x300);
    if (disc) {
        u8 *vars;
        Q_003706F0 *flat_velocity;
        disc[0x30] = *(u16 *)(disc + 0x32) = 0xFF;
        *(f32 *)(disc + 0x2C) = 0.019f;
        vars = *(u8 **)(disc + 0x68);
        { WeaponRow_003706F0 *row = &D_L01_002C5600_003706F0[D_0014260F[0]]; *(s32 *)(vars + 0x2D4) = row->bytes[1]; }
        disc[0x20] = 0;
        *(u16 *)(disc + 0x34) |= 0x100;
        *(Q_003706F0 *)(disc + 0x10) = *position;
        *(Q_003706F0 *)vars = *direction;
        *(s32 *)(vars + 0x17C) = damage_flags;
        *(void **)(vars + 0x174) = owner;
        *(f32 *)(vars + 0x180) = func_00382538();
        *(s16 *)(vars + 0x188) = func_00382468(2);
        *(f32 *)(vars + 0x178) = damage;
        *(s32 *)(vars + 0x184) = target;
        *(s32 *)(vars + 0x2DC) = skip_moby;
        *(s16 *)(vars + 0x18A) = split_count;
        *(s32 *)(vars + 0x2D0) = -1;
        *(f32 *)(vars + 0x2A0) = 0.5f;
        *(f32 *)(vars + 0x2B0) = -0.5f;
        *(s32 *)(vars + 0x170) = 0;
        *(s32 *)(vars + 0x2A4) = 0;
        *(s32 *)(vars + 0x2A8) = 0;
        *(f32 *)(vars + 0x2AC) = 1.0f;
        *(s32 *)(vars + 0x2B4) = 0;
        *(s32 *)(vars + 0x2B8) = 0;
        *(f32 *)(vars + 0x2BC) = 1.0f;
        *(s32 *)(vars + 0x2C4) = 0;
        if (*(s32 *)(vars + 0x2D4) >= 4) D_L01_001DD9A0++;
        if (D_001A4BE0_003706F0.i25C4 == 29 || D_001A4BE0_003706F0.i16B0) {
            *(Basis_003706F0 *)(disc + 0xC0) = D_L01_001E29E0_003706F0;
        } else {
            *(Q_003706F0 *)(disc + 0xC0) = *(Q_003706F0 *)vars;
            func_0038CF68(disc + 0xC0, disc + 0xC0, 1.0f);
            func_0038CE90(disc + 0xE0, D_001A4BE0_003706F0.p25C0 + 0xD0, disc + 0xC0);
            func_0038CE90(disc + 0xD0, disc + 0xC0, disc + 0xE0);
            func_0038D890(disc + 0xD0, disc + 0xD0, vars, 1.57079637f);
            func_0038D890(disc + 0xE0, disc + 0xE0, vars, 1.57079637f);
        }
        flat_velocity = (Q_003706F0 *)(vars + 0x10);
        *flat_velocity = *(Q_003706F0 *)vars;
        if (D_L01_001D673C || D_001A4BE0_003706F0.h368) {
            func_L01_004C7D98(D_001A4C60, &up_dir);
            { f32 scale = func_0038CE68(vars, &up_dir); func_0038CE20(&up_part, &up_dir, scale); }
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*flat_velocity) : "m"(*(Q_003706F0 *)vars), "m"(up_part) : "memory");
        } else {
            *(s32 *)(vars + 0x18) = 0;
            func_0038CF68(flat_velocity, flat_velocity, 1.0f);
        }
        if (D_001A4BE0_003706F0.i16B0) {
            func_L01_004CAC78(flat_velocity, position, func_0038CEA8(flat_velocity), 30.0f, 1.39626336f);
            func_L01_004CAC78(vars, position, func_0038CEA8(vars), 30.0f, 1.39626336f);
        }
        *(s32 *)(vars + 0x2D8) = func_L01_004C85C8(disc, 0, 1.0f, 1.0f, 1.0f);
    }
    return disc;
}
/* localdecomp:end func_L01_003706F0 */

/* localdecomp:start func_L01_00370A48 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    u8 x80[0x368 - 0x80];
    s16 h368;
    u8 pad36A[0x16B0 - 0x36A];
    s32 i16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *p25C0;
    s32 i25C4;
} Hero_00370A48;
typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} Row_00370A48;
typedef struct {
    vu0_v4 v;
    u8 pad10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x14];
} Probe_00370A48;
extern Hero_00370A48 D_001A4BE0_00370A48;
typedef int Q_00370A48 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x18];
    u8 *hit;
    s32 w1C;
    Q_00370A48 pos;
    u8 pad30[0x10];
    vu0_v4 normal;
} Hit_00370A48;
extern Hit_00370A48 D_L01_001EAA00_00370A48;
extern Row_00370A48 D_L01_002C5600_00370A48[];
__asm__(".extern D_L01_001DFB40, 4");
__asm__(".extern D_L01_001DD9A0, 4");
extern s32 D_L01_001DFB40;
extern s32 D_L01_001DFB40_00370A48;
extern u8 D_001A30B0[];
extern void func_0038D890(void *, void *, void *, f32);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *dst, void *src, f32 s);
extern f32 func_0038CEA8(void *);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *a, void *b);
extern void func_L01_004C7D98(void *a, void *b);
extern f32 func_0038CE68(void *a, void *b);
void func_L01_00371CA8(u8 *self, vu0_v4 *source);
void func_L01_00372430(u8 *p, vu0_v4 *from_ptr, vu0_v4 *to_ptr);

typedef struct {
    vu0_v4 velocity;
    vu0_v4 flat_velocity;
    u8 x20[0x170 - 0x20];
    s32 age;
    s32 owner;
    f32 damage;
    s32 damage_flags;
    u8 pad180[4];
    u8 *target;
    s16 spin_reversed;
    s16 split_count;
    u8 pad18C[0x2C0 - 0x18C];
    s32 trail_count;
    s32 trail_newest;
    f32 trail_share;
    u8 pad2CC[4];
    s32 sound_slot;
    s32 level;
    s32 curve_slot;
    u8 *skip_moby;
} Vars_00370A48;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    Vars_00370A48 *vars;
    u8 pad6C[0xAA - 0x6C];
    u16 hAA;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} Moby_00370A48;

/* Update for a flying Disc Blade disc: spins it, homes on its target, falls, reflects off walls,
   and hits or (at higher levels) passes through and splits. In its second state it bursts
   according to its level and removes itself. */
void func_L01_00370A48(Moby_00370A48 *disc) {
    extern void *func_L01_003706F0_00370A48(void *, void *, void *, s32, void *, s32, s32, f32);
    extern void func_0038D570(void *, void *);
    extern void func_003C48A8(void *, void *);
    extern void func_L01_0044E468(void *, s32);
    extern u8 *func_00382348(void *);
    extern s32 func_L01_004AA710(u8 *, s32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004CB128(void *, void *, s32);
    extern void func_L01_004C7D40(void *, void *, f32);
    extern f32 func_L01_0040E548(void *, void *);
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_L01_004C84D8(s32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern s32 func_003C4B50(void *);
    extern void func_L01_0040E790(void *, void *, void *);
    extern s32 func_003D4D00(void *, s32, f32, void *, void *);
    extern s32 func_L01_004C8258(s32, void *);
    extern void func_L01_004C81F0(s32, void *, s32);
    extern s32 func_00382468(s32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern s32 func_0038DC20(void *, f32);
    extern void func_L01_00404A10(void *, void *);
    extern void func_L01_00372240_00370A48(void);
    extern void func_L01_00372128_00370A48(void);
    extern void func_L01_0044E740(void *);
    extern void func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                  s32, s32, s32, s32, s32);
    extern void func_L01_004C8598(s32);
    extern void func_003A4F28(s32);
    extern void func_L01_004C8668(s32);
    extern void func_003C2880(u8 *);
    vu0_v4 old_pos;
    vu0_v4 spin_quat;
    struct {
        vu0_v4 b, c, d, e;
    } L;
    vu0_v4 point;
    vu0_v4 work_vec;
    Vars_00370A48 *vars = disc->vars;
    u8 *r;
    u8 *sound_slot;
    s32 n;
    s32 count;
    s32 i;
    s32 j;
    s32 split_odds;
    f32 spin_rate;
    f32 speed;
    f32 new_speed;
    f32 old_speed;
    f32 f;

    if (vars->target == vars->skip_moby) {
        vars->target = 0;
    }
    func_0038D890(&disc->vC0, &disc->vC0, &disc->vE0, 1.0471976f);
    func_0038D890(&disc->vD0, &disc->vD0, &disc->vE0, 1.0471976f);
    if (vars->level > 0) {
        if (disc->scale <= 0.035f) {
            disc->scale = disc->scale + 0.001f;
        }
    } else {
        if (disc->scale <= 0.0225f) {
            disc->scale = disc->scale + 0.001f;
        }
    }
    spin_rate = 2.0f;
    if (vars->spin_reversed != 0) {
        spin_rate = -2.0f;
    }
    func_003C4840(&spin_quat, &vars->flat_velocity, spin_rate * 0.017453292f);
    func_0038D850(&disc->vC0, &disc->vC0, &spin_quat);
    func_0038D850(&disc->vD0, &disc->vD0, &spin_quat);
    func_0038D850(&disc->vE0, &disc->vE0, &spin_quat);
    /* State 0 is flying, state 1 is the burst. */
    switch (disc->state) {
    case 0: {
        func_0038D570(&L.b, &disc->vC0);
        func_003C48A8(&L.b, &disc->vF0);
        func_L01_0044E468(vars->x20, 0);
        if (vars->target != 0) {
            u8 *info = func_00382348(vars->target);
            u8 *tgt = vars->target;
            if (tgt == 0 || tgt[0x20] == 0xFE || tgt[0x20] == 0xFD) {
                vars->target = 0;
            } else if (*(u8 **)(tgt + 0x24) == 0 || (*(u8 **)(tgt + 0x24))[0x46] != 5 ||
                (*(unsigned long *)(tgt + 0x30) & ((unsigned long)0x8010 << 29)) != ((unsigned long)0x8000 << 29)) {
                vars->target = 0;
            } else if (info == 0 || *(f32 *)info <= 0.0f) {
                vars->target = 0;
            }
        }
        if (func_L01_004AA710(disc, vars->sound_slot) == 0) {
            vars->sound_slot = func_003A52A0(0, 4, disc);
        }
        old_pos = disc->pos;
        func_L01_004C8688(vars->curve_slot, vars, 0);
        vec_add_ab(&disc->pos, vars, &disc->pos);
        if (func_L01_004CB2D8() != 0) {
            func_L01_004CAB30(&disc->pos, &disc->pos);
        }
        if (vars->target != 0) {
            func_L01_004CB128(&point, vars->target, 0);
            vec_sub_ab(&work_vec, &point, &disc->pos);
            func_0038CF68(&work_vec, &work_vec, 0.1f);
            vec_add_ab(vars, &work_vec, vars);
            func_0038CF68(vars, vars, 0.35f);
        }
        if (vars->target == 0 && vars->level < 4 && D_001A4BE0_00370A48.i25C4 != 0x1D &&
            D_001A4BE0_00370A48.i16B0 == 0 && vars->age < 0x20) {
            func_L01_004C7D40(&disc->pos, vars, 0.0064000003f);
        }
        if (disc->pos.x < 2.0f || 1021.0f < disc->pos.x || disc->pos.y < 2.0f ||
            1021.0f < disc->pos.y || disc->pos.z < 2.0f || 1021.0f < disc->pos.z ||
            6561.0f < func_L01_0040E548(D_001A4C60, &disc->pos)) {
            func_L01_004450F0(disc, 1, -1);
        }
        if (vars->split_count >= 4 && vars->level < 5) {
            if ((D_L01_001DFB40 & 0xF) != (((s32)disc >> 8) & 0xF)) {
                goto count;
            }
        } else {
            if (D_L01_001DD9A0 < 15) {
                goto count;
            }
            if ((D_L01_001DFB40_00370A48 & 0xF) != (((s32)disc >> 8) & 0xF)) {
                goto count;
            }
        }
        if (2500.0f < func_L01_0040E548(D_001A4C60, &disc->pos)) {
            func_L01_004450F0(disc, 1, -1);
        }
    count:
        vars->age = vars->age + 1;
        func_L01_004C84D8(vars->owner);
        if (func_003D3CB0(&old_pos, &disc->pos, 0, vars->skip_moby, 0) != 0) {
            point = *(vu0_v4 *)&D_L01_001EAA00_00370A48.pos;
            if (vars->level < 2 && D_L01_001EAA00_00370A48.hit != 0 && D_L01_001EAA00_00370A48.hit != ((u8 *)vars->owner) &&
                D_L01_001EAA00_00370A48.hit != D_001A4BE0_00370A48.p25C0 &&
                ((D_L01_001EAA00_00370A48.hit != 0 && *(u8 **)(D_L01_001EAA00_00370A48.hit + 0x24) != 0 && (*(u8 **)(D_L01_001EAA00_00370A48.hit + 0x24))[0x46] == 5) ||
                 func_003C4B50(D_L01_001EAA00_00370A48.hit) != 0)) {
                disc->pos = *(vu0_v4 *)&D_L01_001EAA00_00370A48.pos;
                disc->state = 1;
            } else {
                if (vars->level == 0) {
                    func_003A52A0(1, 0, disc);
                    func_L01_0040E790(vars, vars, &D_L01_001EAA00_00370A48.normal);
                } else if (vars->level == 1) {
                    func_003A52A0(1, 0, disc);
                    func_L01_0040E790(vars, vars, &D_L01_001EAA00_00370A48.normal);
                    speed = func_0038CEA8(vars);
                    n = func_003D4D00(&disc->pos, 1, 10.0f, D_001A4BE0_00370A48.p25C0, 0);
                    for (i = 0; i < n; i++) {
                        u8 *t = D_L01_001EEA80[i];
                        u8 *r = func_00382348(t);
                        if (t != D_001A4BE0_00370A48.p25C0 && t != 0 && t[0x20] != 0xFE && t[0x20] != 0xFD &&
                            *(u8 **)(t + 0x24) != 0 && (*(u8 **)(t + 0x24))[0x46] == 5 &&
                            (*(u16 *)(t + 0x34) & 0x1000) && r != 0 && 0.0f < *(f32 *)r &&
                            !(*(u16 *)(t + 0x34) & 2)) {
                            vu0_v4 d110;
                            func_L01_004CB128(&work_vec, t, 0);
                            vec_sub_ab(&d110, &work_vec, &disc->pos);
                            func_0038CF68(vars, &d110, speed);
                            break;
                        }
                    }
                } else if (vars->level >= 2) {
                    Hit_00370A48 *h = &D_L01_001EAA00_00370A48;
                    if (h->hit == 0 || *(u8 **)(h->hit + 0x24) == 0 || (*(u8 **)(h->hit + 0x24))[0x46] != 5) {
                        func_003A52A0(1, 0, disc);
                        func_L01_0040E790(vars, vars, &h->normal);
                    } else {
                        r = func_00382348(h->hit);
                        if (r != 0) {
                            if (r[9] == 0) {
                                func_003A52A0(3, 0, disc);
                            } else if (r[9] == 1) {
                                func_003A52A0(2, 0, disc);
                            }
                        } else {
                            func_003A52A0(1, 0, disc);
                        }
                    }
                    vars->skip_moby = D_L01_001EAA00_00370A48.hit;
                    if (vars->level >= 4 && D_L01_001DD9A0 < 15) {
                        work_vec = vars->velocity;
                        new_speed = func_0038CEA8(vars);
                        work_vec.x = work_vec.x + func_003824E0(0.1f, 0.2f);
                        work_vec.y = work_vec.y + func_003824E0(0.1f, 0.2f);
                        work_vec.z = work_vec.z + func_003824E0(0.1f, 0.2f);
                        func_0038CF68(&work_vec, &work_vec, new_speed);
                        vars->split_count = vars->split_count + 1;
                        split_odds = 1 << ((vars->split_count - 1) >> 1);
                        if (func_00382468(split_odds) == 0) {
                            func_L01_003706F0_00370A48((void *)vars->owner, &disc->pos, &work_vec, 0x10000, 0, vars->split_count,
                                              (s32)D_L01_001EAA00_00370A48.hit, (D_L01_002C5600_00370A48 + D_0014260F[0])->damage);
                        }
                        if (func_00382468(split_odds) != 0) {
                            func_L01_004450F0(disc, 1, -1);
                        }
                    }
                    old_speed = func_0038CEA8(vars);
                    count = func_003D4D00(&disc->pos, 1, 10.0f, D_001A4BE0_00370A48.p25C0, 0);
                    for (j = 0; j < count; j++) {
                        u8 *t = D_L01_001EEA80[j];
                        u8 *r = func_00382348(t);
                        if (t != D_001A4BE0_00370A48.p25C0 && t != 0 && t[0x20] != 0xFE && t[0x20] != 0xFD &&
                            *(u8 **)(t + 0x24) != 0 && (*(u8 **)(t + 0x24))[0x46] == 5 &&
                            (*(u16 *)(t + 0x34) & 0x1000) &&
                            func_L01_004C8258(vars->owner, t) != 0 && r != 0 && 0.0f < *(f32 *)r &&
                            !(*(u16 *)(t + 0x34) & 2)) {
                            vu0_v4 d110;
                            func_L01_004C81F0(vars->owner, t, 500);
                            func_L01_004CB128(&work_vec, t, 0);
                            vec_sub_ab(&d110, &work_vec, &disc->pos);
                            func_0038CF68(vars, &d110, old_speed);
                            vars->target = 0;
                            break;
                        }
                    }
                }
                work_vec = *(vu0_v4 *)&D_L01_001EAA00_00370A48.pos;
                func_L01_00371CA8(disc, &work_vec);
                disc->vC0 = vars->velocity;
                func_0038CF68(&disc->vC0, &disc->vC0, 1.0f);
                func_0038CE90(&disc->vE0, D_001A4BE0_00370A48.p25C0 + 0xD0, &disc->vC0);
                func_0038CE90(&disc->vD0, &disc->vC0, &disc->vE0);
                *(Q_00370A48 *)&vars->flat_velocity = *(Q_00370A48 *)&vars->velocity;
                if (D_L01_001D673C != 0 || D_001A4BE0_00370A48.h368 != 0) {
                    vu0_v4 d110;
                    vu0_v4 d120;
                    func_L01_004C7D98(D_001A4BE0_00370A48.x80, &d110);
                    f = func_0038CE68(vars, &d110);
                    func_0038CE20(&d120, &d110, f);
                    vec_sub_ab(&vars->flat_velocity, vars, &d120);
                } else {
                    vars->flat_velocity.z = 0.0f;
                    func_0038CF68(&vars->flat_velocity, &vars->flat_velocity, 1.0f);
                }
            }
            if (vars->level >= 2) {
                {
                Probe_00370A48 probe;
                work_vec = vars->velocity;
                func_0038CE20(&work_vec, &work_vec, 3.0f);
                work_vec.w = 5627.9248f;
                func_L01_00446760(&probe, disc, vars->damage_flags, vars->damage, &work_vec);
                probe.b18 = 0;
                probe.b19 = 1;
                probe.h1A = disc->hAA;
                func_003D4D00(&disc->pos, 0, 1.0f, disc, &probe);
                }
            } else {
                Probe_00370A48 probe;
                work_vec = vars->velocity;
                func_0038CE20(&work_vec, &work_vec, 3.0f);
                work_vec.w = 5627.9248f;
                func_L01_00446760(&probe, disc, vars->damage_flags, vars->damage, &work_vec);
                probe.b18 = 0;
                probe.b19 = 1;
                probe.h1A = disc->hAA;
                if (func_003D3CB0(&old_pos, &disc->pos, 2, vars->skip_moby, 0) != 0) {
                    func_L01_0040E790(vars, vars, &D_L01_001EAA00_00370A48.normal);
                } else if (func_003D4D00(&disc->pos, 0, 1.0f, disc, &probe) != 0) {
                    disc->state = 1;
                }
            }
        }
        if (vars->level >= 3) {
            if (vars->age >= 334) {
                disc->state = 1;
            }
        } else {
            if (vars->age >= 168) {
                disc->state = 1;
            }
        }
        break;
    }
    case 1: {
        func_L01_0044E740(vars->x20);
        if (vars->level >= 4) {
            D_L01_001DD9A0 = D_L01_001DD9A0 - 1;
            func_L01_003303B8(&disc->pos, 0, 1, 1, 1, 10, 0, 0, 0.5f, 0.0f,
                              (D_L01_002C5600_00370A48 + D_0014260F[0])->damage * 0.5f, 4.0f, 0, 0, 0, 0, 0, 0,
                              0x10000, 0, 0x384EFF, 0x33FF, 0x404FFF, 0x20FF, 0x8FFF, 0x30FF, 0x7F60A0FF,
                              0x280000FF, 0x30FF, 0);
        } else if (vars->level == 3) {
            func_L01_003303B8(&disc->pos, 1, 25, 20, 20, 20, 45, 0, 0.5f, 0.0f,
                              (D_L01_002C5600_00370A48 + D_0014260F[0])->damage * 0.5f, 4.0f, 1, 1, 0, 0, 1, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else if (vars->level == 2) {
            func_L01_003303B8(&disc->pos, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else {
            func_L01_003303B8(&disc->pos, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 1.0f, 0.75f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
        }
        func_003A52A0(4, 0, disc);
        func_L01_004C8598(vars->owner);
        if (vars->sound_slot != -1) {
            sound_slot = D_001A30B0 + vars->sound_slot * 0x80;
            if (*(u8 **)(sound_slot + 0xDC) == disc && sound_slot[0xD0] != 0) {
                func_003A4F28(vars->sound_slot);
            }
        }
        vars->sound_slot = -1;
        func_L01_004C8668(vars->curve_slot);
        func_003C2880(disc);
        return;
    }
    }
    L.b = disc->pos;
    L.b.w = 0.5f;
    if (func_0038DC20(&L.b, 96.0f) > 0) {
        func_L01_00404A10(func_L01_00372240_00370A48, disc);
        L.c = disc->pos;
        func_L01_00372430((u8 *)disc, &L.c, &old_pos);
    }
    if (vars->level > 0 && disc != 0 && disc->state != 0xFE && disc->state != 0xFD && !(disc->h34 & 2)) {
        if (vars->level < 4) {
            f = (f32)(D_L01_001DFB40 % 6) * 0.16666667f;
            vars->trail_share = f;
            if (f == 0.0f) {
                vars->trail_newest = (vars->trail_newest + 1) % 6;
                if (vars->trail_count < 6) {
                    vars->trail_count = vars->trail_count + 1;
                }
            }
        } else {
            f = (f32)(D_L01_001DFB40_00370A48 % 4) * 0.25f;
            vars->trail_share = f;
            if (f == 0.0f) {
                vars->trail_newest = (vars->trail_newest + 1) % 4;
                if (vars->trail_count < 4) {
                    vars->trail_count = vars->trail_count + 1;
                }
            }
        }
        func_L01_00404A10(func_L01_00372128_00370A48, disc);
    }
    disc->vC0.w = 0;
    disc->vD0.w = 0;
    disc->vE0.w = 0;
    disc->vF0.w = 0;
}
/* localdecomp:end func_L01_00370A48 */

/* localdecomp:start func_L01_00371C98 */
/* Puts a Disc Blade disc into state 1, so that its next update bursts and removes it. */
void func_L01_00371C98(u8 *disc) {
    disc[0x20] = 1;
}
/* localdecomp:end func_L01_00371C98 */

/* localdecomp:start func_L01_00371CA8 */
#include "vu0.h"
extern vu0_v4 D_L01_001E29C0;
extern u8 D_L01_001D66B0[8];
/* Effects where a Disc Blade disc glances off something: glares below level 2, and from level 2
   (the stored level value) streaks, sparkles and bursts, recolored from level 4. */
void func_L01_00371CA8(u8 *disc, vu0_v4 *hit_pos)
{
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_00470668(void *, void *, s32, f32);
    extern void func_00382580(void *, f32, f32);
    extern void func_L01_00474078(void *, void *, s32, u32, u32, s32, s32, f32, f32, f32, f32);
    extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
    extern void func_L01_00470C78(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
    vu0_v4 velocity, to_camera;
    s32 i, j;

    if (*(s32 *)(*(u8 **)(disc + 0x68) + 0x2D4) < 2) {
        vec_sub_ba(&velocity, &D_L01_001E29C0, hit_pos);
        func_0038CF68(&velocity, &velocity, func_003824E0(0.1f, 0.2f));
        for (i = 0; i < 15; i++) {
            velocity.x += func_003824E0(-0.05f, 0.05f);
            velocity.y += func_003824E0(-0.05f, 0.05f);
            velocity.z += func_003824E0(-0.05f, 0.05f);
            func_L01_00470668(disc + 0x10, &velocity, (func_00382498(25, 40) * 5 + 2) / 6, 0.00584f);
        }
    } else {
        u32 streak_color, sparkle_color_a, sparkle_color_b, streak_end_color;
        f32 f, zero, g;
        streak_color = 0x80804020;
        streak_end_color = 0xFF0000;
        sparkle_color_a = 0xBF804020;
        sparkle_color_b = 0xBF604020;
        if (*(s32 *)(*(u8 **)(disc + 0x68) + 0x2D4) >= 4) {
            streak_color = 0x80204080;
            streak_end_color = 0xFF;
            sparkle_color_a = 0xBF2040FF;
            sparkle_color_b = 0xBF2040FF;
        }
        for (j = 0; j < 10; j++) {
            func_00382580(&velocity, 0.10000001f, 0.20000002f);
            func_L01_00474078(disc + 0x10, &velocity, (func_00382498(15, 25) * 5 + 2) / 6, streak_color, streak_end_color, 0, 0, 0.1f, 0.25f, 0.9f, 0.5f);
        }
        vec_sub_ba(&to_camera, &D_L01_001E29C0, disc + 0x10);
        func_0038CF68(&to_camera, &to_camera, 0.4f);
        f = 0.1f;
        zero = 0.0f;
        vec_add_ba(&velocity, disc + 0x10, &to_camera);
        g = 0.7f;
        func_L01_0046B458(&velocity, 14, 3.5f, f, sparkle_color_a, 2, 1, D_L01_001D66B0, zero, 1);
        func_L01_0046B458(&velocity, 14, 2.5f, f, sparkle_color_b, 2, -1, D_L01_001D66B0, zero, 1);
        func_L01_0046B458(&velocity, 14, 1.75f, f, 0xC0FFFFFF, 2, 1, D_L01_001D66B0, zero, 1);
        func_L01_0046B458(&velocity, 14, 1.25f, f, 0xB0FFFFFF, 2, -1, D_L01_001D66B0, zero, 1);
        func_L01_00470C78(&velocity, 17, 0.9f, g, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
        func_L01_00470C78(&velocity, 17, 1.7f, g, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
        func_L01_00470C78(&velocity, 17, 2.0f, 1.5f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
    }
}
/* localdecomp:end func_L01_00371CA8 */

LINKER_REMNANT("asm/levels", func_L01_00372120);

/* localdecomp:start func_L01_00372128 */
typedef int u128_372128 __attribute__((mode(TI)));
typedef struct {
    u8 pad_0[0x18C];
    s32 first_drawn;           /* 0x18C: set once rotation is kept */
    u128_372128 places[8];     /* 0x190: the ring of kept places */
    u128_372128 turns[8];      /* 0x210: each place's turn */
    u128_372128 rotation;      /* 0x290: the disc's rotation at its first draw */
    u8 trail[0x2C0 - 0x2A0];   /* 0x2A0: the trail's own state */
    s32 count;                 /* 0x2C0: places kept */
    s32 newest;                /* 0x2C4: the newest place's slot */
    f32 share;                 /* 0x2C8: share of the frames to the next kept place */
    u8 pad_2CC[0x2D4 - 0x2CC];
    s32 level;                 /* 0x2D4: the gun's level, 1 = V2 */
} DiscVars_372128;
typedef struct {
    u8 pad_0[0x10];
    u128_372128 position;
    u8 pad_20[0x68 - 0x20];
    DiscVars_372128 *vars;
    u8 pad_6C[0xF0 - 0x6C];
    u128_372128 rotation;
} Moby_372128;

extern void func_003C3FC0(u128_372128 *out, u128_372128 *angles);
extern void func_L01_00408C98(void *trail, s32 kind, u128_372128 *places, u128_372128 *turns,
                              s32 newest, s32 count, u32 head_colour, u32 tail_colour, f32 share,
                              s32 texture);

/* disc_blade_ribbon_draw: the Disc Blade's ribbon trail from V2: keeps the disc's place and turn
   in the ring and draws it with fx_trail, its colours by level */
void func_L01_00372128(Moby_372128 *disc) {
    DiscVars_372128 *vars = disc->vars;
    u32 head_colour;
    u32 tail_colour;
    s32 texture;

    if (vars->first_drawn != 0) {
        func_003C3FC0(&vars->turns[vars->newest], &vars->rotation);
    } else {
        func_003C3FC0(&vars->turns[vars->newest], &disc->rotation);
        vars->rotation = disc->rotation;
        vars->first_drawn = 1;
    }
    (&vars->places[0])[vars->newest] = disc->position;
    /* V2: (0xFF, 0x80, 0x40) at 0x6F to (0xFF, 0x20, 0) */
    head_colour = 0x6F4080FF;
    tail_colour = 0x20FF;
    texture = 8;
    if (vars->level == 2) {
        /* V3: (0x40, 0x80, 0xFF) at 0x6F to (0, 0x20, 0xFF), texture 29 */
        head_colour = 0x6FFF8040;
        tail_colour = 0xFF2000;
        texture = 0x1D;
    }
    if (vars->level == 3) {
        /* V4: (0x20, 0x10, 0xFF) at 0x4F to (0, 0, 0xFF), texture 60 */
        head_colour = 0x4FFF1020;
        tail_colour = 0xFF0000;
        texture = 0x3C;
    }
    if (vars->level >= 4) {
        /* V5: (0xFF, 0x10, 0x20) at 0x4F to (0xFF, 0, 0) */
        head_colour = 0x4F2010FF;
        tail_colour = 0xFF;
        texture = 0x3C;
    }
    func_L01_00408C98(vars->trail, 2, vars->places, vars->turns, vars->newest, vars->count,
                      head_colour, tail_colour, vars->share, texture);
}
/* localdecomp:end func_L01_00372128 */

/* localdecomp:start func_L01_00372240 */
typedef struct {
    u8 pad_0[0x180];
    f32 phase;                 /* 0x180: the turning phase of the sprites' rolls */
    u8 pad_184[0x2D4 - 0x184];
    s32 level;                 /* 0x2D4: the gun's level, 1 = V2 */
} DiscVars_372240;
typedef struct {
    u8 pad_0[0x10];
    u8 position[0x10];
    u8 pad_20[0x68 - 0x20];
    DiscVars_372240 *vars;
} Moby_372240;

extern s32 D_L01_001DD9A8;
__asm__(".extern D_L01_001DD9A8, 4");
extern f32 D_L01_001DD9BC;
__asm__(".extern D_L01_001DD9BC, 4");
extern f32 D_L01_001DD9C0;
__asm__(".extern D_L01_001DD9C0, 4");
extern f32 D_L01_001DD9C4;
__asm__(".extern D_L01_001DD9C4, 4");

extern f32 func_0038DAB8(f32 a, f32 b);
extern f32 func_00382538(void);
extern void func_003D9508(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);

/* disc_blade_sprites_draw: the Disc Blade's disc draws, to V4, added billboards of textures 57, 49
   and 47 on it, rolled by a turning phase */
void func_L01_00372240(Moby_372240 *disc) {
    DiscVars_372240 *vars = disc->vars;
    u32 colour_a = 0x207F7F7F;  /* grey 0x7F at 0x20 */
    u32 colour_b = 0x10007FFF;  /* (0xFF, 0x7F, 0) at 0x10 */
    f32 phase;

    phase = func_0038DAB8(vars->phase, D_L01_001DD9BC * 0.01745329238474369f);
    vars->phase = phase;
    if ((u32)(vars->level - 2) < 2) {
        colour_a = 0x20FF2020;  /* V3-V4 (0x20, 0x20, 0xFF) */
        colour_b = 0x10FF7F00;  /* V3-V4 (0, 0x7F, 0xFF) */
    }
    if (vars->level < 4) {
        func_003D9508(disc->position, D_L01_001DD9A8, colour_a, 1, D_L01_001DD9C4, 0.0799999982118f,
                      func_0038DAB8(-vars->phase * 1.5f, 0.0f));
        func_003D9508(disc->position, D_L01_001DD9A8, colour_a, 1, D_L01_001DD9C4, 0.0799999982118f,
                      vars->phase * 0.5f);
        func_003D9508(disc->position, D_L01_001DD9A8, colour_a, 1, D_L01_001DD9C4, 0.0799999982118f,
                      func_0038DAB8(vars->phase * 2.5f, 0.0f));
        func_003D9508(disc->position, 0x31, colour_b, 1, 0.36000001430511475f, 0.0799999982118f,
                      vars->phase * 0.5f);
        func_003D9508(disc->position, 0x31, colour_b, 1, 0.36000001430511475f, 0.0799999982118f,
                      vars->phase * -0.5f);
        func_003D9508(disc->position, 0x2F, 0x507F7F7F, 1, D_L01_001DD9C0, 0.0799999982118f,
                      func_00382538());
    }
}
/* localdecomp:end func_L01_00372240 */

/* localdecomp:start func_L01_00372430 */
#include "vu0.h"
typedef struct { u8 pad0[0x2D4]; s32 level; } Vars_00372240;
extern u8 *D_L01_00221098_00372430[];
extern u8 *D_L01_0022116C[];
extern f32 D_001A4EC0[];
/* Disc Blade smoke trail below level 4: dark smoke spaced every 0.1 units along the disc's path
   this frame, and about every other frame a fire puff thrown back from it. */
void func_L01_00372430(u8 *disc, vu0_v4 *new_pos, vu0_v4 *old_pos) {
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern u8 func_0013D3E0(void);
    extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 func_00382468(s32);
    extern void func_003C4C18(void *, f32);
    extern u8 *func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
    s32 roll;
    s32 color_a=0x407FFF, color_b=0x4040FF;
    vu0_v4 end=*new_pos;
    vu0_v4 start=*old_pos;
    vu0_v4 velocity, position, step, puff_velocity;
    Vars_00372240 *vars=*(Vars_00372240 **)(disc+0x68);
    f32 length=func_0038CEA8(vars);
    s32 count=length/0.1f;
    s32 i;
    position=start;
    vec_sub_ab(&step,&end,&start);
    func_0038CF68(&step,&step,length/count);
    if ((u32)(vars->level-2)<2) {color_a=0xFF7F40;color_b=0xFF4040;}
    if (vars->level<4) {
        for(i=0;i<count;++i) {
            s32 life, alpha, colour;
            u8 *particle;
            roll=func_L01_00443A18(1.0f,3.0f);
            {f32 sp_=func_003824E0(0.1f,0.2f); func_0038CE20(&velocity,D_001A4EC0,-(sp_*0.020000001415610313f));}
            life=func_00382498(3,6);
            if (func_0013D3E0()&2) {alpha=64;colour=color_a;}
            else {alpha=96;colour=color_b;}
            particle=func_L01_0046A610(&position,&velocity,(life*5+2)/6,alpha,colour,roll,63000.00390625f,10000.0f,1.0f,0.0f,0.0f);
            vec_add_ab(&position,&position,&step);
            if (particle) {
                particle[2]=*D_L01_00221098_00372430[23];
                particle[3]=alpha==64?0x48:0x44;
            }
        }
    }
    {
        s32 color_a=0x7F407FFF,color_b=0x7F80DFFF,alpha=255;
        if ((u32)(vars->level-2)<2) {color_a=0x7FFF7F40;color_b=0x7FFFDF80;alpha=0xFF0000;}
        if (vars->level<4 && func_00382468(2)) {
            s32 colour;
            u8 *particle;
            func_0038CE20(&puff_velocity,vars,-0.04000000283122063f);
            func_003C4C18(&puff_velocity,0.12000000476837158f);
            puff_velocity.z+=0.06000000238418579f;
            colour=func_00382468(2)?color_a:color_b;
            particle=func_L01_00465738(disc+0x10,&puff_velocity,colour,alpha,func_00382498(8,17),0,-1,-1,0,94500.0f);
            if (particle) {
                *(f32 *)(particle+0x2C)=0.002400000113993883f;
                particle[2]=*D_L01_0022116C[0];
            }
        }
    }
}
/* localdecomp:end func_L01_00372430 */

/* localdecomp:start func_L01_003727B8 */
typedef struct {
    u8 pad_0[0x20];
    s32 timer;                 /* 0x20: frames to the next phase */
    s32 has_landing;           /* 0x24 */
    s32 w28;                   /* 0x28: 1 once the glove is ready */
} GloveVars_3727B8;
typedef struct {
    u8 pad_0[0x20];
    u8 phase;                  /* 0x20: 0 start, 1 ready, 2 throwing, 3 wait */
    u8 pad_21[0x31 - 0x21];
    u8 level_flag;             /* 0x31 */
    u8 pad_32[0x68 - 0x32];
    GloveVars_3727B8 *vars;    /* 0x68 */
    u8 pad_6C[0x7C - 0x6C];
    s16 bangles;               /* 0x7C: the glove's bangles by level */
} Glove_3727B8;
typedef struct { u8 pad[0x5C]; u8 *p5C; } T_221098;

extern Hero_3727B8 D_001A4BE0;
extern u8 *D_001D52FC;
extern u8 D_00142627[];
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0xEE]; } Row_3727B8;
extern Row_3727B8 D_L01_002C5600[];
extern f32 D_L01_001E2880[];
extern T_221098 D_L01_00221098;
extern f32 D_L01_002F4D7C[];

extern void func_L01_004C7438(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 func_0038CAD0(s32 *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *dst, void *src, f32 s);
extern s32 func_L01_0037C720_003727B8(void);
extern s32 func_L01_005118D0(s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_004EA7D8(s32);
extern void func_L01_00377A10(f32, void *, void *, void *);
extern void func_L01_004EAA80(void);
extern s32 func_L01_004C7A18(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32 a, f32 b);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
extern void func_L01_00372CE8(u8 *moby);
extern void func_L01_00404A10_003727B8(void *, u8 *);

/* Update for the Holo Shield Glove: previews where the shield would land, throws it when fire is
   pressed (sound 2), or plays sound 1 without ammo and sound 3 when four shields are already out
   or the landing spot is too steep. Puffs sparks at the hand. */
void func_L01_003727B8(Glove_3727B8 *glove)
{
    GloveVars_3727B8 *vars = glove->vars;
    f32 points[20];
    f32 *throw_velocity;
    s32 can_throw;
    u8 kind;
    Row_3727B8 *row;
    s32 i;
    s32 life;
    f32 bearing;
    f32 ground_speed;

    func_003C2F58((s32)glove, 0, &points[0]);
    throw_velocity = &points[4];
    ground_speed = 5.0f;
    if (D_001A4BE0.state == 0x1D)
        ground_speed = 8.0f;
    func_L01_004C7438(throw_velocity, &points[0], 0, 0, 1.5f, ground_speed, 0.30000001192092896f, 0.004399999976158142f);
    if (glove->level_flag)
        D_L01_002F4D7C[0] = 0.10000000149011612f;
    can_throw = 1;
    if (D_001A4BE0.state == 0x1D) {
        if (func_0038CAD0(&D_001A4BE0.aiming_fire_wait) == 0)
            can_throw = 0;
    } else {
        D_001A4BE0.aiming_fire_wait = 0x21;
    }
    row = D_L01_002C5600 + D_00142627[0];
    kind = row->kind;
    if (kind == 3)
        glove->bangles = 7;
    if (kind == 2)
        glove->bangles = 3;
    else if (kind == 1)
        glove->bangles = kind;
    switch (glove->phase) {
    case 0:
        glove->phase = 1;
        vars->w28 = 1;
        vars->has_landing = 0;
    case 1:
        if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0.fire_button) ||
            ((*(s32 *)(D_001D52FC + 0x1A4) & 8) && D_001A4BE0.state == 0x1D)) {
            if (D_001A4BE0.no_firing == 0 && can_throw) {
                if (func_L01_0037C720_003727B8() || vars->w28 == 0) {
                    func_003A52A0(3, 0, glove);
                } else if (func_L01_005118D0(-1, 1)) {
                    func_003A52A0(2, 0, glove);
                    func_L01_004EA7D8(-1);
                    glove->phase = 2;
                    vars->timer = 0x11;
                } else {
                    func_003A52A0(1, 0, glove);
                }
            }
        }
        break;
    case 2:
        if (func_0038CAD0(&vars->timer)) {
            if (func_0038CEA8(throw_velocity) > 0.40000003576278687f)
                func_0038CF68(throw_velocity, throw_velocity, 0.40000003576278687f);
            func_L01_00377A10(1.0f, glove, &points[0], throw_velocity);
            func_L01_004EAA80();
            glove->phase = 3;
            vars->timer = 0x32;
        }
        break;
    case 3:
        if (func_0038CAD0(&vars->timer))
            glove->phase = 1;
        break;
    }
    if (glove->phase == 3)
        return;
    if (func_L01_0037C720_003727B8())
        return;
    vars->has_landing = func_L01_004C7A18(0.004399999976158142f, &points[0], throw_velocity, vars, (u8 *)vars + 0x10, 0, 0, 0);
    func_003C2F58((s32)glove, 1, &points[8]);
    for (i = 3; i >= 0; i--) {
        bearing = func_0038D160(D_001A4BE0.x - D_L01_001E2880[0x50], D_001A4BE0.y - D_L01_001E2880[0x51]);
        func_L01_00443A18(1.0f, 2.0f);
        points[12] = points[8] + func_003824E0(-0.15f, 0.15f);
        points[13] = points[9] + func_003824E0(-0.15f, 0.15f);
        points[14] = points[10] + func_003824E0(-0.15f, 0.15f);
        bearing = func_0038DAB8(bearing, func_L01_00443A18(0.0f, -6.2831854820251465f));
        points[16] = func_0038D098(bearing) * 0.015000000596046448f;
        points[17] = func_0038D0B0(bearing) * 0.015000000596046448f;
        points[18] = 0.0f;
        life = (func_00382498(10, 30) * 5 + 2) / 6;
        {
            u8 *spark = func_L01_004713C8(&points[12], &points[16], life, 0x804020, func_00382498(-2, -4), 0x7F, 0,
                                         46200.0f, 16800.0f, 0.000800000037997961f, 0);
            if (spark)
                spark[2] = D_L01_00221098.p5C[0];
        }
    }
    func_L01_00404A10_003727B8(func_L01_00372CE8, (u8 *)glove);
}
/* localdecomp:end func_L01_003727B8 */

/* localdecomp:start func_L01_00372CE8 */
extern void func_003C2F58(s32, s32, void *);
extern void func_L01_004C70A8(u8 *, u8 *, s32, s32, f32);


extern Pair_371CB8 D_L01_001DD9D0[];
extern void func_L01_004C7D98(void *a, void *b);
extern f32 func_0038CE68(void *a, void *b);
extern f32 func_0038DAB8(f32 a, f32 b);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *a, void *b);
extern void func_003D9508(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern f32 func_00382538(void);

/* Draw callback for the Holo Shield Glove: records whether the landing spot is level enough,
   draws the landing marker (in other colors when it is not), and layers spinning glow sprites on
   the glove. */
void func_L01_00372CE8(u8 *moby) {
    u8 up_dir[16];
    Pair_371CB8 steep_colors;
    f32 glove_pos[4];
    Obj_371CB8 *vars = *(Obj_371CB8 **)(moby + 104);

    func_L01_004C7D98(vars, up_dir);
    if (func_0038CE68(vars->pos, up_dir) <= 0.9f) {
        vars->i40 = 0;
    } else {
        vars->i40 = 1;
    }
    steep_colors = D_L01_001DD9D0[0];
    if (vars->i36) {
        if (vars->i40) {
            ((void (*)(f32 s, void *a, void *b, void *c, s32 d))func_L01_004C70A8)(1.0f, vars, vars->pos, 0, 1);
        } else {
            ((void (*)(f32 s, void *a, void *b, void *c, s32 d))func_L01_004C70A8)(1.0f, vars, vars->pos, &steep_colors, 1);
        }
    }
    ((void (*)(void *a, s32 b, void *c))func_003C2F58)(moby, 1, glove_pos);
    vars->f48 = func_0038DAB8(vars->f48, 0.017453292f);
    if (func_L01_004CB2D8()) {
        func_L01_004CAB30(glove_pos, glove_pos);
    }
    func_003D9508(glove_pos, 57, 0x50505050, 1, 0.25f, 0.0f, func_0038DAB8(vars->f48 * 2.5f, 0.0f));
    func_003D9508(glove_pos, 42, 0x307F2040, 1, 0.25f, 0.0f, func_0038DAB8(-vars->f48 * 1.5f, 0.0f));
    func_003D9508(glove_pos, 44, 0x307F2040, 1, 0.25f, 0.0f, func_0038DAB8(vars->f48, 0.0f));
    func_003D9508(glove_pos, 49, 0x30FF7F00, 1, 0.18f, 0.0f, vars->f48 * 0.5f);
    func_003D9508(glove_pos, 49, 0x0030FF7F, 1, 0.18f, 0.0f, vars->f48 * -0.5f);
    func_003D9508(glove_pos, 47, 0x607F7F7F, 1, 0.06f, 0.0f, func_00382538());
}
/* localdecomp:end func_L01_00372CE8 */

/* localdecomp:start func_L01_00372F78 */
#include "vu0.h"
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
struct Moby_373368;
void func_L01_00373410(struct Moby_373368 *);
/* Update for the Ultrashield's pulse. Its head speeds up every frame and stops at the first
   thing it meets; from frame 15 the tail catches up, the damage fades from frame 32, and at
   frame 38 it is removed. */
void func_L01_00372F78(u8 *pulse) {
    extern f32 func_00382538(void);
    extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038CF38(void *, void *);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern void func_L01_00404A10_00372F78(void (*)(struct Moby_373368 *), u8 *);
    extern s32 func_L01_00456250(void *);
    extern void func_L01_003738E0(void *, s32);
    extern void func_L01_00456230(void *, s32);
    extern void func_003C2880(u8 *);
    extern void func_L01_003739B8(void *);
    vu0_v4 previous_pos, velocity;
    u8 damage_record[0x30];
    vu0_v4 behind_head, tail_step;
    u8 *vars = *(u8 **)(pulse + 0x68);
    f32 damage = *(f32 *)(vars + 0x3C);
    vu0_v4 *hit_point;
    s32 hit;
    s32 roll;
    *(f32 *)(vars + 0x38) += 1.0f;
    if (*(f32 *)(vars + 0x38) > 32.0f) damage *= 1.0f - (*(f32 *)(vars + 0x38) - 32.0f) / 6.0f;
    if (*(f32 *)(vars + 0x38) > 2.0f) previous_pos = *(vu0_v4 *)(vars + 0x10);
    else previous_pos = *(vu0_v4 *)vars;
    roll = (s32)func_00382538();
    func_L01_0046A610(vars + 0x10, D_L01_001D66B0, 3, 96, 0xFF1010, roll, 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (*(f32 *)(vars + 0x38) < 15.0f) {
        *(f32 *)(vars + 0x34) += 0.50000006f;
        func_0038CF68((f32 *)(vars + 0x10), (f32 *)(vars + 0x20), *(f32 *)(vars + 0x34));
        func_0038CF68((f32 *)&velocity, (f32 *)(vars + 0x20), 0.08000000566244125f);
        func_L01_00446760(damage_record, pulse, 0x10000, damage, &velocity);
        *(u8 **)(damage_record + 0x10) = pulse;
        *(u16 *)(damage_record + 0x1A) = *(u16 *)(pulse + 0xAA);
        vec_add_ba(vars + 0x10, vars, vars + 0x10);
        func_0038CF68((f32 *)&behind_head, (f32 *)(vars + 0x20), -0.50000006f);
        vec_add_ab(&behind_head, &behind_head, vars + 0x10);
        hit = func_003D3CB0(vars + 0x10, &previous_pos, 16, *(void **)(pulse + 0xB8), damage_record);
        if (hit) {
            Hit_0036C828 *collision = &D_L01_001EAA00;
            if (collision->hit == *(void **)(pulse + 0xB8)) goto first_continue;
            {
                hit_point = &collision->pos;
                *(vu0_q *)(vars + 0x10) = *(vu0_q *)hit_point;
                if (!func_L01_00456250(pulse)) {
                    func_L01_003738E0(hit_point, 20);
                    func_L01_00456230(pulse, 1);
                }
                func_003C2880(pulse);
                return;
            }
        }
    first_continue:
        func_L01_00404A10_00372F78(func_L01_00373410, pulse);
    } else if (*(f32 *)(vars + 0x38) < 38.0f) {
        if (0.50000006f < func_0038CF38(vars, vars + 0x10)) {
            *(f32 *)(vars + 0x34) += 0.50000006f;
            func_0038CF68((f32 *)(vars + 0x10), (f32 *)(vars + 0x20), *(f32 *)(vars + 0x34));
            func_0038CF68((f32 *)&velocity, (f32 *)(vars + 0x20), 0.08000000566244125f);
            func_L01_00446760(damage_record, pulse, 0x10000, damage, &velocity);
            *(u16 *)(damage_record + 0x1A) = *(u16 *)(pulse + 0xAA);
            vec_add_ba(vars + 0x10, vars, vars + 0x10);
            func_0038CF68((f32 *)&behind_head, (f32 *)(vars + 0x20), -0.50000006f);
            vec_add_ab(&behind_head, &behind_head, vars + 0x10);
            hit = func_003D3CB0(vars + 0x10, &previous_pos, 16, pulse, damage_record);
            {
                u8 *hit_moby;
                if (hit) {
                    Hit_0036C828 *collision = &D_L01_001EAA00;
                    hit_moby = collision->hit;
                    if (hit_moby != *(u8 **)(pulse + 0xB8) && (hit_moby == 0 || *(s16 *)(hit_moby + 0xAA) != 0x1625)) {
                        hit_point = &collision->pos;
                        *(vu0_q *)(vars + 0x10) = *(vu0_q *)hit_point;
                        if (!func_L01_00456250(pulse)) {
                            func_L01_003738E0(hit_point, 20);
                            func_L01_00456230(pulse, 1);
                        }
                        func_003C2880(pulse);
                        return;
                    }
                }
            }
            func_0038CF68((f32 *)&tail_step, (f32 *)(vars + 0x20), 1.0000001f);
            vec_add_ab(vars, vars, &tail_step);
            func_L01_00404A10_00372F78(func_L01_00373410, pulse);
        }
    } else {
        func_L01_003739B8(vars + 0x10);
        func_003C2880(pulse);
    }
}
/* localdecomp:end func_L01_00372F78 */

/* localdecomp:start func_L01_00373368 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_373368;
typedef struct {
    Vec_373368 start;
    Vec_373368 pos_10;
    Vec_373368 target;
    u8 pad_30[0x34 - 0x30];
    f32 speed;
    f32 age;
    f32 damage;
} PulseVars_373368;
typedef struct Moby_373368 {
    u8 pad_0[0x10];
    Vec_373368 position;
    s8 state;
    u8 pad_21[0x30 - 0x21];
    u8 unk_30;
    u8 unk_31;
    u16 unk_32;
    u8 pad_34[0x38 - 0x34];
    long unk_38;
    u8 pad_40[0x68 - 0x40];
    PulseVars_373368 *vars;
    u8 pad_6C[0xB8 - 0x6C];
    struct Moby_373368 *owner;
} Moby_373368;

extern void *func_003C24B0(s32 class_id, s32 flags);

/* holo_pulse_spawn: spawns the Ultrashield's pulse (class 0x1869) from shield, for damage,
   leaving from start toward target */
Moby_373368 *func_L01_00373368(Moby_373368 *shield, Vec_373368 *from, Vec_373368 *to, f32 damage) {
    Vec_373368 start = *from;
    Vec_373368 target = *to;
    Moby_373368 *pulse = func_003C24B0(0x1869, 0x80);

    if (pulse != 0) {
        PulseVars_373368 *vars;

        pulse->unk_30 = 0xFF;
        pulse->unk_32 = 0xFF;
        pulse->unk_31 = 1;
        pulse->state = 0;
        pulse->owner = shield;
        vars = pulse->vars;
        pulse->unk_38 = shield->unk_38;
        pulse->position = vars->start;
        vars->start = start;
        vars->target = target;
        vars->damage = damage;
        vars->age = 0.0f;
        vars->speed = 0.0f;
    }
    return pulse;
}
/* localdecomp:end func_L01_00373368 */

/* localdecomp:start func_L01_00373410 */
/* Draw callback for the Ultrashield's pulse: draws its beam from a copy of the tail position. */
void func_L01_00373410(Moby_373368 *pulse) {
    extern void func_L01_00373438_00373410(Moby_373368 *, Vec_373368 *);
    Vec_373368 tail=pulse->vars->start;
    func_L01_00373438_00373410(pulse,&tail);
}
/* localdecomp:end func_L01_00373410 */
