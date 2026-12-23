#include "common.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern f32 func_L39_005B4410(f32, f32);
extern s32 D_L39_0024112C;
typedef struct {
    u8 pad0[0xAA];
    s16 hAA;
    u8 padAC[0xBE - 0xAC];
    u8 bBE;
} O_00539268;
extern s32 func_L39_0061D7B0(void *);

/* localdecomp:start func_L39_00539398 */
#include "vu0.h"

struct Vars_00539398;

typedef struct Cls_00539398 {
    u8 pad0[0x10];
    s32 i10;
    u8 pad14[0x10];
    f32 f24;
} Cls_00539398;

typedef struct Moby_00539398 {
    u8 pad0[0x10];
    vu0_v4 pos;                         /* 0x10 */
    u8 state;                           /* 0x20 */
    u8 pad21[3];
    Cls_00539398 *cls;                  /* 0x24 */
    u8 pad28[4];
    f32 f2C;                            /* 0x2C */
    u8 b30;                             /* 0x30 */
    u8 pad31[3];
    u16 flags;                          /* 0x34 */
    u8 pad36[0x43 - 0x36];
    u8 b43;                             /* 0x43 */
    u8 pad44[0x68 - 0x44];
    struct Vars_00539398 *vars;         /* 0x68 */
    u8 pad6C[0x98 - 0x6C];
    s32 i98;                            /* 0x98 */
    s32 i9C;                            /* 0x9C */
    u8 padA0[8];
    u8 bA8;                             /* 0xA8 */
    u8 padA9;
    s16 type;                           /* 0xAA */
    u8 padAC[0xB8 - 0xAC];
    struct Moby_00539398 *parent;       /* 0xB8 */
    u8 bBC;                             /* 0xBC */
    u8 padBD[0xF0 - 0xBD];
    f32 rot[3];                         /* 0xF0 */
} Moby_00539398;

typedef struct Vars_00539398 {
    vu0_v4 vel;                         /* 0x00 */
    u8 pad10[0x10];
    vu0_v4 dir;                         /* 0x20 */
    u8 pad30[4];
    s16 arm_timer;                      /* 0x34 */
    s16 s36;                            /* 0x36 */
    u8 pad38[8];
    f32 homing_speed;                            /* 0x40 */
    u8 pad44[4];
    s32 t48;                            /* 0x48 */
    Moby_00539398 *stuck_to;            /* 0x4C */
    u8 in_water;                        /* 0x50 */
    u8 lobbed;                          /* 0x51 */
    s16 s52;                            /* 0x52 */
    Moby_00539398 *target;              /* 0x54 */
    s32 t58;                            /* 0x58 */
    s32 launch_tick;                    /* 0x5C */
    f32 f60;                            /* 0x60 */
    f32 f64;                            /* 0x64 */
    s32 sound_slot;                     /* 0x68 */
    f32 f6C;                            /* 0x6C */
    f32 f70;                            /* 0x70 */
    s32 i74;                            /* 0x74 */
    u8 pad78[4];
    u16 player_index;                   /* 0x7C */
    s16 shot_id;                        /* 0x7E */
} Vars_00539398;

typedef struct Player_00539398 {
    u8 pad0[0xE0];
    vu0_v4 vE0;                         /* 0xE0 */
    u8 padF0[0x450 - 0xF0];
    Moby_00539398 *m450;                /* 0x450 */
    u8 pad454[0x1310 - 0x454];
    s32 i1310;                          /* 0x1310 */
    u8 pad1314[0x1A08 - 0x1314];
    unsigned long l1A08;                          /* 0x1A08 */
    u8 pad1A10[4];
    u8 b1A14;                           /* 0x1A14 */
    u8 pad1A15[0x23A0 - 0x1A15];
    vu0_v4 v23A0;                       /* 0x23A0 */
    u8 pad23B0[0x2488 - 0x23B0];
    s16 s2488;                          /* 0x2488 */
    u8 pad248A[0x24C9 - 0x248A];
    u8 b24C9;                           /* 0x24C9 */
    u8 pad24CA[0x2524 - 0x24CA];
    Moby_00539398 *hero_moby;               /* 0x2524 */
    u8 pad2528[0x2544 - 0x2528];
    s32 i2544;                          /* 0x2544 */
    s32 team;                           /* 0x2548 */
} Player_00539398;

typedef struct Tgt_00539398 {
    u8 pad0[3];
    u8 b3;                              /* 0x03 */
    u8 pad4[0x2D8 - 4];
    struct Tgt_00539398 *p2D8;          /* 0x2D8 */
    u8 pad2DC[0x19E4 - 0x2DC];
    u8 b19E4;                           /* 0x19E4 */
    u8 pad19E5;
    u8 b19E6;                           /* 0x19E6 */
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 b1A06;                           /* 0x1A06 */
    u8 pad1A07[0x1A14 - 0x1A07];
    u8 b1A14;                           /* 0x1A14 */
} Tgt_00539398;

typedef struct Coll_00539398 {
    u8 pad0[0x18];
    Moby_00539398 *hit;                 /* 0x18 */
    s32 count;                          /* 0x1C */
    vu0_v4 pos;                         /* 0x20 */
    vu0_v4 v30;                         /* 0x30 */
    vu0_v4 normal;                      /* 0x40 */
} Coll_00539398;

typedef struct Ent_00539398 {
    u8 pad0[0x21];
    s8 b21;                             /* 0x21 */
    u8 pad22[0x30 - 0x22];
    f32 f30;                            /* 0x30 */
    u8 pad34[0x80 - 0x34];
} Ent_00539398;

typedef struct Probe_00539398 {
    Moby_00539398 *owner;               /* 0x00 */
    s32 mask;                           /* 0x04 */
    u8 a;                               /* 0x08 */
    u8 b;                               /* 0x09 */
    u16 type;                           /* 0x0A */
    f32 f0C;                            /* 0x0C */
    s32 i10;                            /* 0x10 */
    s32 i14;                            /* 0x14 */
    s32 i18;                            /* 0x18 */
} Probe_00539398;

typedef struct Ev_00539398 {
    vu0_v4 pos;                         /* 0x00 */
    s32 a;                              /* 0x10 */
    u32 b;                              /* 0x14 */
    s32 c;                              /* 0x18 */
    u8 d;                               /* 0x1C */
} Ev_00539398;

typedef struct Out_00539398 {
    vu0_v4 v;                           /* 0x00 */
    u8 pad10[9];
    u8 b19;                             /* 0x19 */
    u8 pad1A[0x16];
} Out_00539398;

typedef struct Res_00539398 {
    u8 pad0[0x20];
    Moby_00539398 *m20;                 /* 0x20 */
} Res_00539398;

typedef union Buf_00539398 {
    u8 b[8];
    u32 w[2];
} Buf_00539398;

typedef struct Snd_00539398 {
    u8 pad0[4];
    s32 i4;                             /* 0x004 */
    u8 pad8[0x128 - 8];
    s32 i128;                           /* 0x128 */
    u8 pad12C[0x170 - 0x12C];
    s32 i170;                           /* 0x170 */
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;                            /* 0x7D4 */
} Snd_00539398;

extern Snd_00539398 D_001A5CD0;
extern u8 D_001FE020[];
extern u8 D_L39_004997E0[];
extern Ent_00539398 D_L39_0049C890[];
extern Coll_00539398 D_L39_0025F740;
extern Moby_00539398 *D_L39_00292C20[];
extern Moby_00539398 *D_L39_002637C0[];
typedef struct Hud_00539398 {
    u8 pad0[0x20];
    f32 f20;                            /* 0x20 */
    u8 pad24[4];
    s32 i28;                            /* 0x28 */
    s32 i2C;                            /* 0x2C */
    u8 pad30[0x460 - 0x30];
} Hud_00539398;

extern Hud_00539398 D_L39_0024DE80[];
extern s32 D_L39_002412DC;
__asm__(".extern D_L39_002412DC, 16");
extern s32 D_L39_002405AC;
__asm__(".extern D_L39_002405AC, 16");
extern s32 D_L39_0024CAF8;
__asm__(".extern D_L39_0024CAF8, 16");
extern s16 D_L39_00293F38[][64];
extern s32 D_L39_0024ADA8;
__asm__(".extern D_L39_0024ADA8, 4");
extern void *D_L39_0024CAF0;
__asm__(".extern D_L39_0024CAF0, 4");
extern s16 D_L39_0024ADA0;
__asm__(".extern D_L39_0024ADA0, 2");
extern s16 D_L39_0024ADA4;
__asm__(".extern D_L39_0024ADA4, 2");
extern u8 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");

extern void func_003C2880(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern s32 func_003D3CB0(f32 *, u8 *, s32, u8 *, s32);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);
extern s32 func_003D5630(void);
extern u8 *func_00382348(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_003C3EC8(void *, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern u8 *func_003C4D58(u8 *);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern s32 func_L39_0053B6B0(u8 *, u8 *, u8 *);
extern s32 func_L39_0053C110(void *, void *, void *);
extern void func_L39_0053C1E8(void *, void *, f32);
extern f32 func_L39_0053C248(void *, void *);
extern void func_L39_0053C2A0(void *);
extern void func_L39_0053C300(void *);
extern f32 func_L39_00537908(f32, f32, f32);
extern s32 func_L39_005FF0B8(void *, void *, void *, s32, f32);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005B43C8(s32, s32);
extern f32 func_L39_005B44C8(void);
extern void *func_L39_005CA8B0(void *, void *, u32, f32, f32);
extern s32 func_L39_00648AE0(u8 *, s32);
extern u8 *func_L39_0061BF38(s32);
extern s32 func_L39_005F2FA0(void *, s32);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern void func_L39_005F3088(s32);
extern void func_L39_005B8978(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern u8 *func_L01_003016B0(void *, s32, f32, f32);
extern void func_L01_004C67A0(void *, s32, u32, f32, f32, f32, f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_L01_004463D0(void *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
extern void func_L01_004471A8(void *, f32);
extern void *func_L01_00447490(void *, s32, s32);
extern void func_L01_0044BB30(void *, void *, s32, f32, f32);
extern void func_L01_0044BEC8(void *, void *);
extern s32 func_L01_0044C638(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern void func_L01_0044EBA0(void *, void *, void *, f32, f32, f32);
extern void *func_L01_00468A68(void *, void *, s32, s32);
extern void func_L01_00511158(void *, void *, void *, f32);
extern void func_L01_0040E790(void *, void *, void *);
extern void func_L32_003B8498(void *, f32, f32, f32, s32, u8, f32, s32, s32, s32, s32);

/* the weapon table row of id, or its upgraded row */
static __inline__ Ent_00539398 *ent_00539398(u8 *p, s32 id) {
    if (func_L39_00648AE0(p, id)) {
        return &D_L39_0049C890[D_L39_0049C890[id].b21];
    }
    return &D_L39_0049C890[id];
}


/* Returns the network unit of moby if it is a player (unit type 0), else 0. */
static __inline__ Tgt_00539398 *live_00539398(void *moby) {
    Tgt_00539398 *guber = (Tgt_00539398 *)func_L39_0061D7B0(moby);
    Tgt_00539398 *player = 0;

    if (guber != 0) {
        player = (guber->b3 & 0xF) ? 0 : guber;
    }
    return player;
}

/* Returns the network unit of moby if it is a player (unit type 0), else 0. */
static __inline__ Tgt_00539398 *tgt_00539398(void *moby) {
    Tgt_00539398 *guber = (Tgt_00539398 *)func_L39_0061D7B0(moby);
    Tgt_00539398 *player = 0;

    if (guber != 0 && !(guber->b3 & 0xF)) {
        player = guber;
    }
    return player;
}

/* Reads a scrambled value of the player: returns 0 when the byte at p is 0, otherwise the word
   rebuilt from the table D_L39_004997E0. */
static __inline__ u32 decode_00539398(u8 *p) {
    Buf_00539398 buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Puts a stuck shot back into flight: stops its sound and removes the velocity along its up
   direction. */
static __inline__ void release_00539398(Moby_00539398 *moby, Vars_00539398 *pvars) {
    s32 slot;

    moby->state = 1;
    slot = pvars->sound_slot;
    if (slot != -1) {
        u8 *e = D_001FE020 + slot * 128;
        if (*(Moby_00539398 **)(e + 0xDC) == moby && e[0xD0] != 0) {
            func_L39_005F3088(slot);
        }
    }
    pvars->sound_slot = -1;
    func_L39_0053C2A0(moby);
}


/* Sets d to the world up vector (0, 0, 1, 0). */
static __inline__ void up_00539398(vu0_v4 *d) {
    vu0_q q;
    __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
    __asm__("sqc2 %1, %0" : "=m"(*d) : "j"(q));
}


/* Per-tick update of a hand-thrown shot (class 0x1099, probably a mine), from the hand through
   flight, sinking in water or sticking to a surface (state bit 4), arming when its timer ends
   (bit 2) and homing on a nearby enemy (bit 0x10) to detonation. Sends network events when it
   lands, picks a target or is destroyed. */
void func_L39_00539398(Moby_00539398 *moby) {
    vu0_v4 grav = { 0.0f, 0.0f, 0.040000003f, 0.0f };
    vu0_v4 prev_pos;
    vu0_v4 dir;
    vu0_v4 up;
    vu0_v4 fwd;
    Probe_00539398 damage;
    vu0_v4 side;
    vu0_v4 hover_offset;
    Vars_00539398 *pvars;
    Player_00539398 *player;
    u8 *moving_surface;
    s32 line_hit;
    f32 f;
    f32 k;

    moving_surface = 0;
    pvars = moby->vars;
    if (pvars->player_index >= 8) {
        func_003C2880(moby);
        return;
    }
    player = (Player_00539398 *)D_L39_0024CE20[(s16)pvars->player_index];
    func_0038CF68(&dir, &pvars->dir, 1.0f);
    if (player != 0 && ((player->l1A08 & 0xFFFF0000) != 0 || player->i1310 == 2 || player->s2488 != 0) && moby->state == 0) {
        moby->flags |= 0x41;
    } else {
        moby->flags &= ~0x41;
    }
    if (player == 0 || !((player->m450 != 0 && player->m450->type == 0x1098) || moby->state != 0)) {
        func_003C2880(moby);
        return;
    }
    if (moby->parent != 0 && moby->parent->state != 0xFE && moby->parent->state != 0xFD &&
        moby->parent->type == 0x1098 && pvars->s36 == 0 && 0.0f < func_0038CEA8(pvars)) {
        func_L39_0053B6B0((u8 *)pvars, (u8 *)moby, (u8 *)moby->parent->vars);
    }
    if (moby->state == 0) {
        Moby_00539398 *p;

        if (player->m450 == 0 || player->m450->type != 0x1098) {
            func_003C2880(moby);
        return;
        }
        p = moby->parent;
        if (p == 0 || p->state == 0xFE || p->state == 0xFD) {
            return;
        }
        if (p->type == 0x1098) {
            moby->i98 = 0;
        }
        return;
    }

    moby->flags &= ~0x100;
    prev_pos = moby->pos;
    if (!(moby->state & 4)) {
        if (pvars->in_water == 0) {
            if (func_L39_005FF0B8(&pvars->dir, &moby->pos, pvars, pvars->s36 == -1, 0.00472f)) {
                pvars->s36 = -1;
            } else {
                pvars->s36 = 1;
            }
            vec_add_ab(&moby->pos, &pvars->vel, &moby->pos);
        } else {
            pvars->vel.z -= 0.00039200002f;
            if (func_L39_005B4398(4) == 0) {
                f = func_003C3EC8(&moby->pos, &up);
                func_0038CE20((f32 *)&up, pvars, 0.25f);
                func_L39_005CA8B0(&moby->pos, &up, 0x88A0A0A0, func_L39_005B4410(0.05f, 0.1f) * 210000.0f, f);
            }
        }
    }
    damage.owner = moby;
    damage.mask = 0x01030001;
    damage.f0C = ent_00539398((u8 *)player, 6)->f30;
    damage.i10 = 1;
    fwd = pvars->vel;
    if (pvars->s36 == -1) {
        up = pvars->dir;
        func_0038CF68(&up, &up, 1.0f);
    } else {
        up_00539398(&up);
    }
    func_0038CF68(&fwd, &fwd, 1.0f);
    func_0038CE90(&side, &fwd, &up);
    func_0038CE90(&fwd, &side, &up);
    func_0038CF68(&fwd, &fwd, 1.0f);
    vec_add_ab(&fwd, &fwd, &up);
    fwd.w = 5627.925f;
    damage.a = 2;
    damage.b = 3;
    damage.type = moby->type;
    if ((moby->state & 4) || pvars->arm_timer < 0x5C) {
        if (pvars->s36 == -1) {
            hover_offset = pvars->dir;
        } else {
            up_00539398(&hover_offset);
        }
        func_0038CF68(&hover_offset, &hover_offset, 0.4f);
        f = (f32)(D_L39_0024112C - pvars->i74) / 5.3333335f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        {
            vu0_v4 t;

            {
                func_0038CF68(&t, &hover_offset, pvars->f6C * func_0038D0B0(pvars->f70) * f);
                vec_add_ba(&hover_offset, &hover_offset, &t);
            }
        }
        vec_sub_ab(&moby->pos, &moby->pos, &hover_offset);
    } else {
        qzero(&hover_offset);
    }

    if (!(moby->state & 4)) {
        line_hit = func_003D3CB0((f32 *)&prev_pos, (u8 *)&moby->pos, D_L39_0024ADA8 | 0x10, (u8 *)moby, 0);
        vec_add_ab(&moby->pos, &moby->pos, &hover_offset);
    }
    if (!(moby->state & 4)) {
        if (line_hit != 0) {
            vu0_v4 vel;
            s32 near;
            f32 vz;
            Moby_00539398 *h;

            near = func_L39_00539268(player->team, (O_00539268 *)D_L39_0025F740.hit, 0) != 0;
            if (near) {
                func_L01_00446978(D_L39_0025F740.hit, &fwd);
            }
            vel = pvars->vel;
            if (func_003D5630() == 2) {
                vu0_v4 n;
{

                func_0038CF68(&n, &D_L39_0025F740.normal, 1.0f);
                vz = func_0038CE68(pvars, &n);
            }
} else {
                vz = vel.z;
            }
            if (pvars->in_water == 0 && (func_003D5630() == 0 || func_003D5630() == 0xD || func_003D5630() == 0xB) && vz < 0.0f) {
                vu0_v4 sp;
                vu0_v4 off;
                u8 *fx;
                s32 i;
                f32 ang;
                f32 r;
                s32 n;
{

                func_L01_004C67A0(D_L39_0024CAF0, D_L39_0024CAF8, 1, moby->pos.x, moby->pos.y, 0.5f, -0.35f);
                qzero(&pvars->vel);
                pvars->in_water = 1;
                pvars->vel.z = -0.030000001f;
                sp.x = moby->pos.x;
                sp.y = moby->pos.y;
                sp.z = D_L39_0025F740.pos.z;
                fx = func_L01_003016B0(&sp, 3, 2.0f, 1.025f);
                if (fx != 0) {
                    fx[0x23] = 0x70;
                }
                for (i = 0; i < 16; i++) {
                    ang = func_L39_005B44C8();
                    r = func_L39_005B4410(0.0f, 0.060000002f);
                    off.x = func_0038D098(ang) * r;
                    off.y = func_0038D0B0(ang) * r;
                    off.z = func_L39_005B4410(0.060000002f, 0.13000001f);
                    n = func_L39_005B43C8(0x5A, 0x78);
                    func_L01_00468A68(&sp, &off, func_L39_005B4398(2), n);
                }
            }
} else if (pvars->in_water != 0 || func_003D5630() != 0) {
                if (D_L39_0025F740.hit != 0 && near && D_L39_0025F740.hit->type != moby->type && player != 0 && D_L39_0025F740.hit != player->hero_moby && D_L39_0025F740.hit != moby->parent) {
                    Tgt_00539398 *t;

                    moby->bBC = 1;
                    if (moby->state != 1) {
                        moby->pos = D_L39_0025F740.pos;
                        t = live_00539398(moby);
                        if (t == 0 || t->b1A06 == 0) {
                            moby->pos.z = func_003C3D30(&moby->pos, 0, 0, 0.5f);
                        }
                        vec_add_ab(&moby->pos, &moby->pos, &hover_offset);
                    }
                } else if (D_L39_0025F740.hit != 0 && D_L39_0025F740.hit->type == moby->type) {
                    vu0_v4 c;
                    vu0_v4 d;
                    vu0_v4 o;
                    vu0_v4 w;
{

                    vec_sub_ba(&D_L39_0025F740.normal, &moby->pos, &D_L39_0025F740.hit->pos);
                    if (vz < -0.19600002f) {
                        moby->bBC = 1;
                        moby->pos = D_L39_0025F740.pos;
                        vec_add_ba(&moby->pos, &moby->pos, &hover_offset);
                        func_L01_0040E790(&grav, pvars, &D_L39_0025F740.normal);
                        func_0038CF68(&grav, &grav, 0.040000003f);
                        func_0038CF68(&dir, &D_L39_0025F740.normal, 1.0f);
                    } else {
                        moby->pos = D_L39_0025F740.pos;
                        vec_add_ba(&moby->pos, &moby->pos, &hover_offset);
                        func_0038CF68(&w, &D_L39_0025F740.normal, 0.0038800002f);
                        vec_add_ab(&moby->pos, &moby->pos, &w);
                        func_0038CF68(&w, &D_L39_0025F740.normal, 0.01f);
                        vec_add_ab(&c, &w, &D_L39_0025F740.pos);
                        if (func_003D3CB0((f32 *)&c, (u8 *)&moby->pos, D_L39_0024ADA8 | 2, 0, 0)) {
                            moby->pos = D_L39_0025F740.pos;
                        }
                        func_L01_0040E790(pvars, pvars, &w);
                        func_0038CE20((f32 *)pvars, pvars, 0.4f);
                        func_0038CF68(&c, &w, 1.0f);
                        func_0038CE68(&c, &dir);
                        d = D_L39_0025F740.normal;
                        k = 0.05235988f;
                        {
                            f32 cs;
                            f32 sn;

                            cs = func_0038D098(moby->rot[2]);
                            sn = func_0038D0B0(moby->rot[2]);
                            o.x = d.x * cs + d.y * sn;
                            cs = func_0038D098(moby->rot[2]);
                            sn = func_0038D0B0(moby->rot[2]);
                            o.y = d.y * cs - d.x * sn;
                            o.z = d.z;
                            moby->rot[0] = func_L39_00537908(moby->rot[0], -func_0038D160(sqrt_asm(o.x * o.x + o.z * o.z), o.y), k);
                            moby->rot[1] = func_L39_00537908(moby->rot[1], func_0038D160(o.z, o.x), k);
                        }
                    }
                }
} else if ((D_L39_0025F740.hit != 0 && player != 0 && D_L39_0025F740.hit != player->hero_moby && D_L39_0025F740.hit != moby->parent) || D_L39_0025F740.count > 0) {
                    if (pvars->in_water != 0 || func_003D5630() == 0 || func_003D5630() == 0xD || func_003D5630() == 0xB || vz < -0.19600002f) {
                        moby->bBC = 1;
                        *(vu0_q *)&moby->pos = *(vu0_q *)&D_L39_0025F740.pos;
                        vec_add_ba(&moby->pos, &moby->pos, &hover_offset);
                        func_L01_0040E790(&grav, pvars, &D_L39_0025F740.normal);
                        func_0038CF68(&grav, &grav, 0.040000003f);
                        func_0038CF68(&dir, &D_L39_0025F740.normal, 1.0f);
                    } else {
                        vu0_v4 c;
                        vu0_v4 d;
                        vu0_v4 o;
                        vu0_v4 w;
                        vu0_v4 land;
                        f32 dot;
                        s32 flip;
{

                        *(vu0_q *)&land = *(vu0_q *)&D_L39_0025F740.pos;
                        if (D_L39_0025F740.hit != 0) {
                            moving_surface = func_003C4D58((u8 *)D_L39_0025F740.hit);
                        }
                        *(vu0_q *)&moby->pos = *(vu0_q *)&D_L39_0025F740.pos;
                        func_0038CF68(&w, &D_L39_0025F740.normal, 0.0038800002f);
                        vec_add_ba(&moby->pos, &moby->pos, &w);
                        func_L01_0040E790(pvars, pvars, &D_L39_0025F740.normal);
                        func_0038CE20((f32 *)pvars, pvars, 0.6f);
                        func_0038CF68(&c, &D_L39_0025F740.normal, 1.0f);
                        dot = func_0038CE68(&c, &dir);
                        if (func_003D5630() == 2) {
                            vu0_v4 b;
{

                            func_0038CF68(&pvars->dir, &D_L39_0025F740.normal, 0.00472f);
                            f = func_0038CE68(pvars, &c) * 0.5f;
                            func_0038CF68(&b, &D_L39_0025F740.normal, -f);
                            vec_add_ab(&pvars->vel, &pvars->vel, &b);
                            if (pvars->f6C == 0.0f) {
                                pvars->f6C = f * 4.0f;
                                pvars->f70 = 0.0f < vz ? 0.7853982f : -2.3561945f;
                                pvars->i74 = D_L39_0024112C;
                            }
                        }
} else {
                            pvars->vel.z *= 0.5f;
                            if (pvars->f6C == 0.0f) {
                                f32 a;

                                pvars->f6C = fabs_asm(vel.z) + fabs_asm(vel.z);
                                a = -2.3561945f;
                                if (0.0f < vel.z) {
                                    a = 0.7853982f;
                                }
                                pvars->f70 = a;
                                pvars->i74 = D_L39_0024112C;
                            }
                        }
                        flip = 0;
                        if (dot > 0.707f && vz < 0.0f) {
                            if (func_003D5630() == 2) {
                                vu0_v4 g;
                                vu0_v4 r;
                                vu0_v4 b;
{

                                func_L39_0053C110(moby, &g, &moby->pos);
                                vec_sub_ab(&r, &g, &moby->pos);
                                if (func_0038CE68(&r, &c) > 0.0f) {
                                    moby->pos = g;
                                }
                                flip = 1;
                                f = func_0038CE68(pvars, &c) * -2.0f;
                                func_0038CF68(&b, &D_L39_0025F740.normal, f);
                                vec_add_ab(&pvars->vel, &pvars->vel, &b);
                            }
} else {
                                f32 z = func_003C3D30(&moby->pos, 0, 0, 0.5f);
                                if (D_L39_002412DC == 0x30) {
                                    z = func_L01_004463D0(&moby->pos);
                                }
                                if (moby->pos.z < z) {
                                    moby->pos.z = z;
                                }
                                pvars->vel.z = -pvars->vel.z;
                            }
                            if (func_0038CEA8(pvars) < 0.010000001f || moving_surface != 0) {
                                qzero(&pvars->vel);
                                moby->state |= 4;
                                if (player->b1A14 != 0) {
                                    {
                                        Ev_00539398 ev;

                                        {
                                            ev.d = 0xD;
                                            ev.c = (player->i2544 << 16) | pvars->shot_id;
                                            ev.a = 0x40;
                                            ev.b = -1;
                                            ((s32 *)&ev.pos)[3] = D_001A5CD0.i128;
                                            ev.pos = moby->pos;
                                            if (D_001A5CD0.i170 == 0) {
                                                func_0014AD08(D_001A5CD0.b7D4 | 0x40, D_001A5CD0.i4, -1, D_L39_002405AC, 0x20, &ev);
                                            }
                                        }
                                    }
                                }
                                moby->b30 = 0x40;
                                if (moby->b43 != 2) {
                                    func_003C3A10(moby, 2, 0, 10);
                                }
                                moby->i98 = moby->cls->i10;
                                moby->i9C = 0;
                                if (D_L39_0025F740.hit != 0 && moving_surface != 0) {
                                    pvars->stuck_to = D_L39_0025F740.hit;
                                }
                                if (flip) {
                                    pvars->s36 = -1;
                                }
                            } else {
                                vec_add_ab(&moby->pos, &moby->pos, &hover_offset);
                            }
                        } else {
                            vec_add_ab(&moby->pos, &moby->pos, &hover_offset);
                        }
                        func_0038CF68(&w, &w, 0.01f);
                        vec_add_ab(&c, &w, &land);
                        if (func_003D3CB0((f32 *)&c, (u8 *)&moby->pos, D_L39_0024ADA8 | 2, 0, 0)) {
                            *(vu0_q *)&moby->pos = *(vu0_q *)&D_L39_0025F740.pos;
                        }
                        *(vu0_q *)&d = *(vu0_q *)&D_L39_0025F740.normal;
                        k = 0.05235988f;
                        {
                            f32 cs;
                            f32 sn;

                            cs = func_0038D098(moby->rot[2]);
                            sn = func_0038D0B0(moby->rot[2]);
                            o.x = d.x * cs + d.y * sn;
                            cs = func_0038D098(moby->rot[2]);
                            sn = func_0038D0B0(moby->rot[2]);
                            o.y = d.y * cs - d.x * sn;
                            o.z = d.z;
                            moby->rot[0] = func_L39_00537908(moby->rot[0], -func_0038D160(sqrt_asm(o.x * o.x + o.z * o.z), o.y), k);
                            moby->rot[1] = func_L39_00537908(moby->rot[1], func_0038D160(o.z, o.x), k);
                        }
                    }
}
                }
            }
        }
    } else {
        vu0_v4 tgt;
{

        func_003C4138(&moby->f2C, moby->cls->f24 * 1.25f, moby->cls->f24 * 0.05f);
        func_L39_0053C110(moby, &tgt, &moby->pos);
        if (pvars->stuck_to != 0) {
            if (pvars->stuck_to->state == 0xFE) {
                moby->bBC = 1;
                pvars->stuck_to = 0;
            } else if (pvars->stuck_to->state == 0xFD) {
                moby->bBC = 1;
                pvars->stuck_to = 0;
            } else if (D_L39_0025F740.hit != 0) {
                moving_surface = func_003C4D58((u8 *)D_L39_0025F740.hit);
                if (moving_surface != 0) {
                    func_L01_0044C638((u8 *)moby, (u8 *)pvars->stuck_to, (u8 *)&moby->pos, (u8 *)moby->rot, (u8 *)&moby->pos, (u8 *)moby->rot);
                }
            }
            if (moving_surface == 0) {
                release_00539398(moby, pvars);
                pvars->stuck_to = 0;
                pvars->arm_timer = 100;
            }
        } else if (!(moby->state & 0x10)) {
            vu0_v4 d;
{

            vec_sub_ba(&d, &moby->pos, &tgt);
            if (func_0038CEA8(&d) < 0.016f) {
                moby->pos = tgt;
                pvars->arm_timer = 0;
                if (D_L39_0025F740.hit != 0 && func_003C4D58((u8 *)D_L39_0025F740.hit) != 0) {
                    pvars->stuck_to = D_L39_0025F740.hit;
                }
            } else {
                release_00539398(moby, pvars);
                pvars->arm_timer = 100;
            }
        }
}
        {
            s32 flag = 0;
            Tgt_00539398 *t;

            if (pvars->target != 0) {
                t = tgt_00539398(pvars->target);
                if (t != 0) {
                    if ((decode_00539398(&t->b19E6) ^ 0x14) == 0 || (decode_00539398(&t->b19E4) ^ 0x7A) == 0) {
                        flag = 1;
                    }
                }
            }
            if (!(pvars->target != 0 && pvars->target->state != 0xFE && pvars->target->state != 0xFD && flag == 0 && (pvars->target->flags & 0x1000))) {
                if (moby->state & 0x10) {
                    release_00539398(moby, pvars);
                    pvars->target = 0;
                    pvars->arm_timer = 100;
                }
            }
        }
        if (pvars->target != 0 && (moby->state & 0x10)) {
            vu0_v4 d;
            vu0_v4 saved;
            Out_00539398 out;
            vu0_v4 p;
            vu0_v4 q;
{

            saved = moby->pos;
            if (func_L39_005F2FA0(moby, pvars->sound_slot) == 0) {
                pvars->sound_slot = func_L39_005F33E0(1, 4, moby);
            }
            pvars->homing_speed += 0.0032000002f;
            if (pvars->homing_speed > 0.16000001f) {
                pvars->homing_speed = 0.16000001f;
            }
            if (pvars->s52 == 1) {
                func_L39_0053C1E8(moby, &moby->pos, 0.060000002f);
                if (func_0038CAD0(&pvars->t48)) {
                    pvars->t48 = 6;
                    pvars->s52 = 2;
                }
            } else if (pvars->s52 == 2) {
                func_L39_0053C1E8(moby, &moby->pos, -0.060000002f);
                if (func_0038CAD0(&pvars->t48)) {
                    pvars->s52 = 0;
                }
            }
            vec_sub_ba(&d, &pvars->target->pos, &moby->pos);
            func_0038CF68(&d, &d, pvars->homing_speed);
            vec_add_ab(&moby->pos, &moby->pos, &d);
            out.b19 = 3;
            {
                f32 w = player != 0 ? ent_00539398((u8 *)player, 6)->f30 : ent_00539398(func_L39_0061BF38(0), 6)->f30;

                func_L01_00446760(&out, moby, 0x10001, w, &d);
            }
            p = moby->pos;
            func_L39_0053C1E8(moby, &p, 0.35f);
            if (func_003D4D00(&p, 0x10, 0.35f, moby, &out)) {
                Moby_00539398 *h = D_L39_0025F740.hit;
                if (h != 0 && (h->flags & 0x1000) && h->type != 0x363 && h->type != 0x1099 &&
                    h->type != 0x458 && h->type != 0x365 && h->type != 0x367) {
                    moby->bBC = 1;
                }
            }
            p = moby->pos;
            func_L39_0053C1E8(moby, &p, 0.25f);
            if (func_L01_003FB640(&p, D_L39_0024ADA8, (u8 *)moby, 0.25f)) {
                vec_sub_ba(&q, &D_L39_0025F740.v30, &p);
                vec_add_ab(&moby->pos, &moby->pos, &q);
            }
            if (func_0038CAD0(&pvars->t58)) {
                moby->bBC = 1;
            }
        }
}
        func_L01_0044EBA0(moby, &pvars->f60, &pvars->f64, 0.5235988f, 0.010471976f, 0.0059341197f);
        if (moby->state & 4) {
            vu0_v4 c;
            vu0_v4 dd;
{

            vec_sub_ba(&dd, &moby->pos, &prev_pos);
            c = dd;
            pvars->vel = c;
        }
}
    }
}

    if (!(moby->state & 2) && func_0038CB00(&pvars->arm_timer)) {
        moby->state |= 2;
        pvars->target = 0;
    }
    {
        Res_00539398 *r = (Res_00539398 *)func_L01_00447490(moby, 0x01030000, 0);
        if (r != 0 && r->m20 != 0 && r->m20->type != moby->type) {
            moby->bBC = 1;
        }
    }
    moby->bA8 = 0xFF;
    if (moby->state & 4) {
        if (pvars->f6C > 0.05f) {
            pvars->f6C *= 0.9856f;
            if (pvars->f6C < 0.05f) {
                pvars->f6C = 0.05f;
            }
        }
        f = (f32)(D_L39_0024112C - pvars->i74) / 5.3333335f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        pvars->f70 = func_0038DAB8(pvars->f70, 0.12566371f);
        if (pvars->s36 == -1) {
            vu0_v4 b;
{

            b = pvars->dir;
            func_0038CF68(&b, &b, 0.4f);
            vec_add_ba(&moby->pos, &moby->pos, &b);
            func_0038CF68(&b, &b, pvars->f6C * func_0038D0B0(pvars->f70) * f);
            vec_add_ab(&moby->pos, &moby->pos, &b);
        }
} else {
            moby->pos.z = moby->pos.z + pvars->f6C * func_0038D0B0(pvars->f70) * f + 0.4f;
        }
    }
    if (moby->state & 2) {
        if (!(moby->state & 4)) {
            moby->bBC = 1;
            goto skip;
        }
        if (player != 0 && func_0038CF38(&player->vE0, &moby->pos) < 1.4f &&
            fabs_asm(func_L39_0053C248(moby, &player->vE0)) < 0.9f && (moby->state & 0x10)) {
            moby->bBC = 1;
            goto skip;
        }
        if ((D_L39_0024112C & 3) == (((s32)moby >> 8) & 3)) {
            vu0_v4 b;
            s32 j;
            Moby_00539398 *m;
            Moby_00539398 *best = 0;
            f32 bestd = 0.0f;
            f32 range = 10.0f;
{

            for (j = 0; (m = D_L39_00292C20[j]) != 0; j++) {
                {
                    if (m->i98 != 0) {
                        u8 *r = func_00382348(m);
                        f32 d;

                        if (r != 0) {
                            Tgt_00539398 *t2;
                            vu0_v4 *mp = &m->pos;

                            b = *mp;
                            t2 = tgt_00539398(m);
                            if (t2 != 0) {
                                func_L01_00511158(t2, &b, mp, *(f32 *)(r + 0x10));
                            } else {
                                b.z += *(f32 *)(r + 0x10);
                            }
                        } else {
                            b = m->pos;
                        }
                        if (!(func_0038CF00(&moby->pos, &b) > range + 4.0f) &&
                            func_L39_00539268(player->team, (O_00539268 *)m, 0) != 0) {
                            if (func_0038CF00(&moby->pos, &b) < 2.0f) {
                                moby->bBC = 1;
                                break;
                            }
                            d = func_0038CF38(&moby->pos, &b);
                            if (d < range && fabs_asm(func_L39_0053C248(moby, &b)) < 2.65f &&
                                (pvars->target == 0 || pvars->target->state == 0xFE || pvars->target->state == 0xFD) &&
                                (best == 0 || d < bestd)) {
                                best = m;
                                bestd = d;
                            }
                        }
                    }
                }
            }
            if (best != 0) {
                vu0_v4 c;
{

                b = moby->pos;
                func_L39_0053C1E8(moby, &b, 1.0f);
                c = best->pos;
                func_L39_0053C1E8(moby, &c, 2.0f);
                if (func_003D3CB0((f32 *)&b, (u8 *)&c, D_L39_0024ADA8, (u8 *)moby, 0) == 0 || D_L39_0025F740.hit == best) {
                    Tgt_00539398 *t2;

                    moby->state |= 0x10;
                    func_L39_005F33E0(0, 0, moby);
                    pvars->target = best;
                    pvars->homing_speed = 0.0f;
                    pvars->t58 = 500;
                    pvars->s52 = 1;
                    pvars->t48 = 6;
                    t2 = (Tgt_00539398 *)func_L39_0061D7B0(best);
                    if (t2 != 0 && ((t2->b3 & 0xF) == 0 || (t2->b3 & 0xF) == 3)) {
                        s32 ok = 0;

                        if ((t2->b3 & 0xF) == 0) {
                            ok = t2->b1A14 != 0;
                        } else if ((t2->b3 & 0xF) == 3 && t2->p2D8 != 0) {
                            ok = t2->p2D8->b1A14 != 0;
                        }
                        if (ok) {
                            Ev_00539398 ev;
{

                            ev.d = 0xD;
                            ev.c = (player->i2544 << 16) | pvars->shot_id;
                            ev.a = 0x20;
                            ev.b = *(s32 *)t2;
                            ((s32 *)&ev.pos)[3] = D_001A5CD0.i128;
                            ev.pos = best->pos;
                            if (D_001A5CD0.i170 == 0) {
                                func_0014AD08(D_001A5CD0.b7D4 | 0x40, D_001A5CD0.i4, -1, D_L39_002405AC, 0x20, &ev);
                            }
                        }
}
                    }
                }
            }
}
        }
}
    }
skip:
    /* A negative launch tick marks a shot to be destroyed: -1 quietly, -2 also tells the other
       machines. */
    if (pvars->launch_tick < 0) {
        func_L01_0044BB30(moby, &moby->pos, -1, 0.33f, 0.0f);
        if (pvars->launch_tick == -2) {
            {
                Ev_00539398 ev;

                {
                    ev.d = 0xD;
                    ev.c = (player->i2544 << 16) | pvars->shot_id;
                    ev.a = 0x10;
                    ev.b = 1;
                    ((s32 *)&ev.pos)[3] = D_001A5CD0.i128;
                    ev.pos = moby->pos;
                    if (D_001A5CD0.i170 == 0) {
                        func_0014AD08(D_001A5CD0.b7D4 | 0x40, D_001A5CD0.i4, -1, D_L39_002405AC, 0x20, &ev);
                    }
                }
            }
        }
        func_L01_0044BEC8(moby, D_L39_00293F38[player->i2544]);
        func_003C2880(moby);
        return;
    }
    if (func_003D3CB0((f32 *)&prev_pos, (u8 *)&moby->pos, D_L39_0024ADA8 | 2, 0, 0)) {
        moby->bBC = 1;
        moby->pos = prev_pos;
    }
    if (moby->bBC != 0 && player != 0) {
        vu0_v4 b;
        f32 dist = func_0038CF38(&moby->pos, &player->v23A0);
{

        if (pvars->in_water == 0) {
            Probe_00539398 pr;
            vu0_v4 u;
            vu0_v4 s;
            vu0_v4 x;
            s32 n;
            s32 i;
{

            n = func_003D4D00(&moby->pos, 0x10, 2.0f, moby, 0);
            pr.f0C = ent_00539398((u8 *)player, 6)->f30;
            pr.owner = moby;
            pr.mask = 0x01010001;
            pr.i10 = 0x01010001;
            pr.a = 4;
            pr.b = 3;
            pr.type = moby->type;
            pr.i18 = -1;
            if (pvars->s36 == -1) {
                u = pvars->dir;
                func_0038CF68(&u, &u, 1.0f);
            } else {
                up_00539398(&u);
            }
            for (i = 0; i < n; i++) {
                vec_sub_ba(&s, &D_L39_002637C0[i]->pos, &moby->pos);
                func_0038CF68(&s, &s, 1.0f);
                func_0038CE90(&x, &s, &u);
                func_0038CE90(&s, &x, &u);
                func_0038CF68(&b, &s, 0.25f);
                func_0038CF68(&u, &u, 1.5f);
                vec_add_ab(&b, &b, &u);
                b.w = 5627.925f;
                func_L01_00446978(D_L39_002637C0[i], &b);
            }
        }
}
        func_L39_0053C110(moby, &b, &moby->pos);
        if (pvars->in_water != 0) {
            func_L39_0053C300(moby);
        } else if (pvars->lobbed == 0 && func_0038CF00(&moby->pos, &b) > 2.0f) {
            vu0_v4 z;
{

            qzero(&z);
            func_L39_005B8978(moby, &z, 0, 0.0f, 0.0f, 3, 3, 5, 2.0f, 1.0f, 4.0f, 1.0f, 2, 7.0f, 0, 1, -1, 0, 0x01010001);
        }
} else {
            vu0_v4 dd;
            vu0_v4 *dp = 0;
{

            if (pvars->s36 == -1) {
                dd = pvars->dir;
                func_0038CF68(&dd, &dd, 1.0f);
                dp = &dd;
            }
            func_L32_003B8498(&moby->pos, 1.0f, 2.0f, 1.0f, 0, 0x7F, 1.4f, 0x30, D_L39_0024ADA0, D_L39_0024ADA4, (s32)dp);
        }
}
        moby->bBC = 0;
        func_L39_005F33E0(2, 0, moby);
        if (player != 0 && player->b1A14 != 0) {
            {
                Hud_00539398 *h = D_L39_0024DE80 + player->b24C9;

                h->f20 = dist < 8.0f ? 0.55f - dist * 0.0225f : 0.100000024f;
            }
            (D_L39_0024DE80 + player->b24C9)->i28 = 0x36;
            (D_L39_0024DE80 + player->b24C9)->i2C = 0;
        }
        {
            Ev_00539398 ev;

            {
                ev.d = 0xD;
                ev.c = (player->i2544 << 16) | pvars->shot_id;
                ev.a = 0x10;
                ev.b = 0;
                ((s32 *)&ev.pos)[3] = D_001A5CD0.i128;
                ev.pos = moby->pos;
                if (D_001A5CD0.i170 == 0) {
                    func_0014AD08(D_001A5CD0.b7D4 | 0x40, D_001A5CD0.i4, -1, D_L39_002405AC, 0x20, &ev);
                }
            }
        }
        func_L01_0044BEC8(moby, D_L39_00293F38[player->i2544]);
        func_003C2880(moby);
        return;
    }
}
    func_L01_004471A8(moby, 0.25f);
}
/* localdecomp:end func_L39_00539398 */
