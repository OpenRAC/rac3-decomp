#include "common.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x228]; f32 blade_length; u8 pad22C[0x244 - 0x22C]; s32 blades_out;
    u8 pad248[0x2BC - 0x248]; s32 trail_head;
    V4 first_base[8]; V4 first_tip[8]; V4 second_base[8]; V4 second_tip[8];
} P_3AFAF0;
typedef struct { u8 pad0[0x68]; P_3AFAF0 *p; } S_3AFAF0;
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 x20;
    u8 pad21[0xB];
    f32 scale;
    u8 x30;
    u8 pad31;
    s16 x32;
    u16 x34;
    u8 pad36[0x32];
    u8 *vars;
} Moby_3B12C8;
typedef struct {
    u8 pad0[0x220]; s32 w220; u8 pad224[0x22C - 0x224]; void *p22C;
    u8 pad230[0x2BC - 0x230]; s32 i2BC;
    V4 a2C0[8]; V4 a340[8];
} P_3AFC40;
typedef struct { u8 pad0[0x20]; u8 b20; u8 pad21[0x68 - 0x21]; P_3AFC40 *p; u8 pad6C[0xAA - 0x6C]; u16 hAA; } S_3AFC40;
typedef struct { u8 pad0[0x18]; u8 b18; u8 b19; u16 h1A; u8 pad1C[0x14]; } B_3AFC40;
typedef struct { u8 pad0[0x18]; void *p18; u8 pad1C[4]; u8 a20[1]; } H_3AFC40;
typedef struct {
    u8 pad0[0x10];
    V4 pos;
    u8 x20;
    u8 pad21[0x95 - 0x21];
    u8 x95;
    u8 pad96[0xA8 - 0x96];
    u8 xA8;
} Moby_3AF6E8;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B0200;
typedef struct { u8 pad0[0x12]; s16 count; u8 pad14[0xC]; s32 *ids; u8 pad24[0xC]; } Path_3B0200;
typedef struct { s32 count; u8 pad4[0x1C]; Path_3B0200 paths[1]; } Paths_3B0200;
typedef struct { u8 pad0[0x30]; V4_3B0200 pos; u8 pad40[0x40]; } Node_3B0200;
typedef struct { u8 pad0[0x180]; struct Moby *target; } Vars_3B34F8;
typedef struct { s32 x0; void *x4; s32 x8; s32 xC; V4 pos; } Vars_3B0A20;
typedef struct { u8 pad0[0x18]; u8 b18; u8 b19; s16 h1A; u8 pad1C[4]; s32 x20; u8 pad24[0xC]; } Hit_3B0A20;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 pad20[0x48]; Vars_3B0A20 *vars; u8 pad6C[0x2A]; u16 x96; u8 pad98[0x12]; s16 xAA;
} M_3B0A20;
typedef struct {
    u8 pad0[0x220]; s32 w220; u8 pad224[0x238 - 0x224]; f32 texture_scroll;
    u8 pad23C[0x2BC - 0x23C]; s32 trail_head;
    V4 first_base[8]; V4 first_tip[8]; V4 second_base[8]; V4 second_tip[8];
} P_3B0480;
typedef struct { u8 pad0[0x68]; P_3B0480 *p; } S_3B0480;
typedef struct {
    u8 pad0[0x30];
    f32 x30;
    s16 x34;
    u8 pad36[0x39 - 0x36];
    u8 x39;
    u8 pad3A[0x40 - 0x3A];
    f32 x40;
    u8 pad44[0x58 - 0x44];
    u8 x58;
    u8 pad59;
    u8 x5A;
    u8 pad5B[0x70 - 0x5B];
    f32 x70;
    f32 x74;
    f32 x78;
    f32 x7C;
    f32 x80;
    u8 pad84[0xA8 - 0x84];
    s32 xA8;
    u8 padAC[0x2A4 - 0xAC];
    f32 x2A4;
    u8 pad2A8[0x2B8 - 0x2A8];
    f32 x2B8;
    u8 pad2BC[0x2DC - 0x2BC];
    s32 x2DC;
    s32 x2E0;
    s32 x2E4;
    u8 pad2E8[0x300 - 0x2E8];
    s32 x300;
    s32 x304;
    f32 x308;
    s32 x30C;
    u8 pad310[4];
    s32 x314;
    s32 x318;
    s32 x31C;
    u8 pad320[4];
    s32 x324;
    s32 x328;
    s32 x32C;
    s32 x330;
    s32 x334;
    f32 x338;
    s32 x33C;
    s32 x340;
    s32 x344;
    s32 x348;
    s32 x34C;
    V4 x350;
    V4 x360;
    V4 x370;
    s32 x380;
    s32 x384;
    s32 x388;
    s32 x38C;
    s32 x390;
    u8 pad394[4];
    s32 x398;
} Vars_3B3998;

/* localdecomp:start func_L23_003AD800 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct { u8 pad0[0x10]; u8 b10; } Sub_AD;
typedef struct {
    u8 pad0[0x10]; s32 i10; u8 pad14[0x30]; u16 h44; u8 pad46[2];
    Sub_AD *p48; Sub_AD *p4C; u8 pad50[0x10]; Sub_AD *p60; Sub_AD *p64;
} Cls_AD;
typedef struct {
    u8 pad0[0x30]; f32 f30; s16 h34; u8 pad36[0xA4 - 0x36]; f32 fA4;
    u8 padA8[0xF4 - 0xA8]; s32 iF4;
    u8 padF8[0x170 - 0xF8]; f32 f170; f32 f174; u8 pad178[0x184 - 0x178]; s16 h184;
    u8 pad186[0x210 - 0x186]; s32 i210; s32 i214; s32 i218; s32 i21C; s32 i220; f32 f224;
    s32 i228; s32 i22C; f32 f230; f32 f234; u8 pad238[4]; s32 i23C; s32 i240; s32 i244;
    u8 pad248[4]; f32 f24C; V4 v250; V4 v260; V4 v270; u8 pad280[0x10]; V4 v290;
    u8 pad2A0[0x10]; s32 i2B0; f32 f2B4; f32 f2B8; s32 i2BC;
} Vars_AD;
typedef struct {
    u8 pad0[0x10]; V4 pos;
    u8 b20; u8 b21; u8 pad22[2]; Cls_AD *cls; u8 pad28[8];
    union { unsigned long q; u8 b[8]; u16 h[4]; } f30;
    u8 pad38[8];
    u8 b40[2]; u8 b42; u8 b43; u8 pad44[4]; f32 f48; u8 pad4C[0x60 - 0x4C];
    u8 b60; u8 pad61[7]; Vars_AD *vars; u8 pad6C[0x94 - 0x6C];
    u8 b94; u8 b95; s16 h96; s32 i98; u8 pad9C[0xF0 - 0x9C]; V4 vF0;
} Moby_AD;

extern f32 D_L23_001DE1F0[6] __attribute__((section(".sdata"))); __asm__(".extern D_L23_001DE1F0, 4");
extern f32 D_L23_001DE208[6] __attribute__((section(".sdata"))); __asm__(".extern D_L23_001DE208, 4");
extern f32 D_L23_001DE220; __asm__(".extern D_L23_001DE220, 4");
extern f32 D_L23_001DE224; __asm__(".extern D_L23_001DE224, 4");
extern f32 D_L23_001DE228; __asm__(".extern D_L23_001DE228, 4");
extern f32 D_L23_001DE22C; __asm__(".extern D_L23_001DE22C, 4");
extern f32 D_L23_001DE234; __asm__(".extern D_L23_001DE234, 4");
extern f32 D_L23_001DE238; __asm__(".extern D_L23_001DE238, 4");
extern f32 D_L23_001DE23C; __asm__(".extern D_L23_001DE23C, 4");
extern f32 D_L23_001DE240; __asm__(".extern D_L23_001DE240, 4");
extern f32 D_L23_001DE248; __asm__(".extern D_L23_001DE248, 4");
extern f32 D_L23_001DE254; __asm__(".extern D_L23_001DE254, 4");
extern f32 D_L23_001DE258; __asm__(".extern D_L23_001DE258, 4");
extern f32 D_L23_001DE25C; __asm__(".extern D_L23_001DE25C, 4");
extern f32 D_L23_001DE264; __asm__(".extern D_L23_001DE264, 4");
extern f32 D_L23_001DE268; __asm__(".extern D_L23_001DE268, 4");
extern f32 D_L23_001DE26C; __asm__(".extern D_L23_001DE26C, 4");
extern f32 D_L23_001DE270; __asm__(".extern D_L23_001DE270, 4");
extern s32 D_L23_001DE278; __asm__(".extern D_L23_001DE278, 4");
extern Moby_AD *D_L23_001DE2D0;
extern s32 D_001A7430[];
extern s32 D_001A71A0[];

extern struct Hero D_001A4BE0;
extern Paths_3B0200 *D_L23_001DED4C; __asm__(".extern D_L23_001DED4C, 16");
extern Node_3B0200 *D_L23_001DF240; __asm__(".extern D_L23_001DF240, 16");
extern u16 *D_L23_0021C0E0[];
extern u8 *D_L23_001DF15C;
extern s32 D_L23_001DF198;
extern u8 D_L23_001E1A40[];
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_0044C108(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_004468C8(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void func_L01_00446780(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_L01_004395E0(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2880(void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_0045AA30(void *, void *);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_00463378(void *, void *, void *, u32, u32, s32, s32, s32, s32);
extern int func_00382380(void *, int, int);
extern void func_L23_0034DF80(f32, void *, void *, void *, void *, s32, s32);
extern void func_L23_003AF6E8();
extern void func_L23_003AFE10(u8 *);
extern void func_L23_003AFC40();
extern void func_L23_003AFAF0();
extern void func_L23_003B08E0(void *);
extern s32 func_L23_003B0110(u8 *, V4 *, f32, s32);


/* Update of an armed enemy that approaches the hero, draws and sheathes its blades and picks
   among melee, leaping, throwing and dodging attacks. A hit knocks it back; after dying it
   respawns at a node of its area away from the hero while it has respawns left. */
void func_L23_003AD800(Moby_AD *moby)
{
    Vars_AD *pvars;
    Cls_AD *cls;
    V4 t;
    V4 u;
    f32 charge_frame;
    f32 leap_frame;
    f32 leap_fraction;
    f32 r;
    f32 node_distance_sq;
    f32 goal_distance_sq;
    f32 camera_angle;
    f32 remaining_sq;
    f32 attack_distance_sq;
    f32 hero_angle;
    f32 spark_direction;
    f32 spark_speed;
    f32 knock_step;
    s32 i;
    s32 j;
    s32 node_free;
    s32 node;
    u16 *member;
    u8 *other;
    Path_3B0200 *area;
    Node_3B0200 *cuboid;

    if (func_L01_0044C108(&moby->pos) == 0) {
        return;
    }
    pvars = moby->vars;
    if (moby->b20 == 1) {
        return;
    }
    func_L23_003AF6E8(moby);
    /* The sub-state +0x95 says which state to return to after an animation. */
    switch (moby->b95) {
    case 2:
        if (func_L01_004561E0(moby) != 0) {
            if (pvars->i244 != 0) {
                func_L01_004450F0(moby, 10, -1);
            }
        }
        if (pvars->h184 == 1) {
            func_L01_004450F0(moby, 5, 3);
        }
        break;
    case 3:
        if (func_L01_004561E0(moby) != 0) {
            if (pvars->i244 != 0) {
                func_L01_004450F0(moby, 10, -1);
            }
        }
        if (pvars->h184 == 1) {
            func_L01_004450F0(moby, 11, 4);
        }
        break;
    case 4:
        if (func_L01_004561E0(moby) != 0) {
            pvars->i240 = 0;
            pvars->i21C = 0;
        }
        if (pvars->h184 == 1) {
            t.x = func_0038D098(func_0038D160(moby->pos.x - pvars->f170, moby->pos.y - pvars->f174)) * D_L23_001DE228;
            t.y = func_0038D0B0(func_0038D160(moby->pos.x - pvars->f170, moby->pos.y - pvars->f174)) * D_L23_001DE228;
            t.z = 0.0f;
            vec_add_ab(&pvars->v250, &pvars->f170, &t);
            pvars->f24C = func_0038D160(pvars->f170 - moby->pos.x, pvars->f174 - moby->pos.y);
        } else if (pvars->h184 == 0) {
            if (func_L01_004561E0(moby) == 0) {
                if (D_001A7430[0] <= 0) {
                    func_L01_004450F0(moby, 0x13, 2);
                } else {
                    func_L01_004450F0(moby, 5, 3);
                }
            }
        }
        if (D_L23_001DE2D0 != 0) {
            if (D_L23_001DE2D0->vars->f30 <= 0.0f) {
                func_L23_003AFE10((u8 *)moby);
                func_003C2880(moby);
                return;
            }
        }
        break;
    case 0:
        moby->i98 = 0;
        moby->f30.h[2] = (moby->f30.h[2] | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        break;
    }
    switch (moby->b20) {
    case 1:
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 0) {
                func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
            }
            pvars->i214 = func_00382498(0xFA, 0x1F4);
        }
        if (pvars->i214 > 0) {
        } else if (moby->b43 != 1) {
            func_003C3A10(moby, 1, 0, 8);
        }
        if (moby->b42 == moby->b43 && moby->b42 == 1 && (moby->b60 & 2) != 0) {
            func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
            pvars->i214 = func_00382498(0xFA, 0x1F4);
        }
        break;
    case 2:
        if ((moby->f30.q & 0x104100000000UL) == 0x4100000000UL && moby->i98 == 0 &&
            func_L01_0040E570(&moby->pos, &D_001A4BE0.pos) < 100.0f) {
            break;
        }
        if (func_L01_004561B8(moby) != 0) {
            moby->h96 = 0;
            moby->f30.h[2] &= 0xFFBE;
            cls = moby->cls;
            moby->f30.h[2] |= cls->h44 & 0x1000;
            moby->i98 = cls->i10;
            if (moby->b43 != 0x20) {
                func_003C3A10(moby, 0x20, 0, 0);
            }
        }
        if ((moby->b60 & 2) != 0 && moby->b42 == moby->b43) {
            func_L01_004450F0(moby, 4, 2);
        }
        if (moby->f30.b[1] != 0) {
            for (i = 0; i < 5; i++) {
                spark_direction = func_00382538();
                spark_speed = func_003824E0(0.0f, 0.120000005f);
                t.x = spark_speed * func_0038D098(spark_direction);
                t.y = spark_speed * func_0038D0B0(spark_direction);
                t.z = func_003824E0(0.120000005f, 0.32000002f) - spark_speed;
                t.w = 1.5f;
                func_0038CE20(&u, &t, 0.3f);
                u.w = 2.0f;
                func_L01_00463378(&moby->pos, &t, &u, 0x80808080, 0x60808080, 12, 25, 12, -1);
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->i2B0 == 0) {
                func_003C2880(moby);
                return;
            }
            pvars->i2B0 = pvars->i2B0 - 1;
        }
        /* Dead: wait for the respawn timer, then reappear at a free node away from the hero. */
        func_0038CAD0(&pvars->i210);
        if (pvars->i210 != 0) {
            break;
        }
        t = pvars->v290;
        area = &D_L23_001DED4C->paths[pvars->i23C];
        for (j = 0; j < area->count; j++) {
            node = area->ids[j];
            cuboid = &D_L23_001DF240[node];
            if (j == D_L23_001DE278) {
                continue;
            }
            node_distance_sq = func_L01_0040E570(&cuboid->pos, &D_001A4BE0.pos);
            if (node_distance_sq < D_L23_001DE26C * D_L23_001DE26C) {
                continue;
            }
            if (D_L23_001DE270 * D_L23_001DE270 < node_distance_sq) {
                continue;
            }
            if (fabs_asm(func_0038DB00(D_001A4BE0.rot.z, func_0038D160(cuboid->pos.x - D_001A4BE0.pos.x, cuboid->pos.y - D_001A4BE0.pos.y))) > 1.5707964f) {
                continue;
            }
            node_free = 1;
            member = D_L23_0021C0E0[moby->b21];
            while (moby->b21 != 0xFF && moby->b21 <= D_L23_001DF198 && member != 0 &&
                   ((s16)member[-1] >= 0 || member == D_L23_0021C0E0[moby->b21])) {
                other = D_L23_001DF15C + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if ((Moby_AD *)other != moby) {
                    if (func_00382380(other + 0x10, node, 0) != 0) {
                        node_free = 0;
                        break;
                    }
                }
                member++;
            }
            if (node_free != 0) {
                t = *(V4 *)&cuboid->pos;
                t.z = func_003C3D30(&t, 0, 0, 0.5f);
                break;
            }
        }
        qzero(&moby->vF0);
        moby->pos = t;
        pvars->v250 = t;
        pvars->f30 = (f32)pvars->h34;
        pvars->f24C = func_0038D160(D_001A4BE0.pos.x - moby->pos.x, D_001A4BE0.pos.y - moby->pos.y);
        pvars->i218 = 0;
        pvars->i244 = 0;
        pvars->i21C = 0;
        pvars->i240 = 0;
        pvars->i228 = 0;
        pvars->i2BC = 0;
        func_L01_004450F0(moby, 2, 1);
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 1) {
                func_003C3A10(moby, 1, func_00382468(moby->cls->p4C->b10), 8);
            }
        }
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->i218 == 0) {
                goal_distance_sq = func_L01_0040E570(&moby->pos, &pvars->v250);
                camera_angle = func_0038D160(moby->pos.x - *(f32 *)&D_L23_001E1A40[0], moby->pos.y - *(f32 *)&D_L23_001E1A40[4]);
                camera_angle = fabs_asm(func_0038DBA0(*(f32 *)&D_L23_001E1A40[0x18], camera_angle));
                if (pvars->i220 != 0) {
                    if (goal_distance_sq > 200.0f) {
                        pvars->i218 = func_00382468(2) ? 5 : 4;
                    } else if (camera_angle > 0.5235988f) {
                        pvars->i218 = 1;
                    } else {
                        pvars->i218 = func_00382468(2) ? (pvars->i244 ? 5 : 2) : 4;
                    }
                } else if (goal_distance_sq > 100.0f) {
                    pvars->i218 = 4;
                } else {
                    pvars->i218 = 3;
                }
                pvars->f224 = goal_distance_sq;
            }
            func_L01_0045BD78(moby, D_L23_001DE208[pvars->i218], D_L23_001DE1F0[pvars->i218], 0.0050265486f, 0.12566371f);
            switch (pvars->i218) {
            case 1:
                if (moby->b43 != 8) {
                    func_003C3A10(moby, 8, 0, 5);
                }
                break;
            case 2:
                if (moby->b43 != 0x1D) {
                    func_003C3A10(moby, 0x1D, 0, 5);
                }
                break;
            case 3:
            case 4:
                func_L01_004450F0(moby, 7, -1);
                break;
            case 5:
                if (moby->b43 != 0xB) {
                    func_003C3A10(moby, 0xB, 0, 5);
                }
                break;
            }
        } else if (moby->b42 == moby->b43 && (moby->b60 & 2) != 0) {
            func_L01_004450F0(moby, 7, -1);
        }
        func_L23_003B0110((u8 *)moby, &pvars->v250, pvars->f24C, pvars->i218);
        break;
    case 7:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b94 != 6) {
                func_L01_004450F0(moby, 6, -1);
                break;
            }
            switch (pvars->i218) {
            case 1:
                if (moby->b43 != 9) {
                    func_003C3A10(moby, 9, 0, 0);
                }
                break;
            case 2:
                if (moby->b43 != 0x1E) {
                    func_003C3A10(moby, 0x1E, 0, 0);
                }
                break;
            case 3:
                if (moby->b43 != 6) {
                    func_003C3A10(moby, 6, func_00382468(moby->cls->p60->b10), 5);
                }
                break;
            case 4:
                if (moby->b43 != 7) {
                    func_003C3A10(moby, 7, func_00382468(moby->cls->p64->b10), 5);
                }
                break;
            case 5:
                if (moby->b43 != 0xC) {
                    func_003C3A10(moby, 0xC, 0, 0);
                }
                break;
            }
        }
        if (func_L23_003B0110((u8 *)moby, &pvars->v250, pvars->f24C, pvars->i218) == 0) {
            func_L01_004450F0(moby, 0xF, 4);
        }
        remaining_sq = func_L01_0040E570(&moby->pos, &pvars->v250);
        if (pvars->iF4 == D_001A71A0[0] || remaining_sq < pvars->fA4 * pvars->fA4) {
            func_L01_004450F0(moby, 8, -1);
        } else if (remaining_sq - pvars->f224 > 16.0f) {
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 8:
        if ((pvars->i218 == 2 || pvars->i218 == 5) && (moby->b60 & 2) == 0) {
            break;
        }
        if (func_L01_004561B8(moby) != 0) {
            switch (pvars->i218) {
            case 1:
                if (moby->b43 != 0xA) {
                    func_003C3A10(moby, 0xA, 0, 5);
                }
                break;
            case 2:
                if (moby->b43 != 0x1F) {
                    func_003C3A10(moby, 0x1F, 0, 0);
                }
                break;
            case 5:
                if (moby->b43 != 0xD) {
                    func_003C3A10(moby, 0xD, 0, 0);
                }
                break;
            case 3:
            case 4:
                break;
            }
            pvars->i218 = 0;
        } else if (moby->b42 == moby->b43) {
            if ((moby->b60 & 2) != 0) {
                switch (moby->b95) {
                case 2:
                    func_L01_004450F0(moby, 4, -1);
                    break;
                case 3:
                    func_L01_004450F0(moby, 5, -1);
                    break;
                case 4:
                    func_L01_004450F0(moby, 0xB, -1);
                    break;
                default:
                    func_L01_004450F0(moby, 4, 2);
                    break;
                }
            }
        }
        func_L23_003B0110((u8 *)moby, &moby->pos, pvars->f24C, pvars->i218);
        break;
    case 9:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 0xE) {
                func_003C3A10(moby, 0xE, 0, 8);
            }
            pvars->i240 = 0;
        }
        func_L23_003B0110((u8 *)moby, &moby->pos, pvars->f24C, pvars->i218);
        if (moby->b42 != moby->b43) {
            break;
        }
        if (func_L01_0044E1B8(moby, 12.0f) != 0) {
            pvars->i244 = 1;
        }
        if (moby->b42 == moby->b43 && (moby->b60 & 2) != 0) {
            switch (moby->b95) {
            case 2:
                func_L01_004450F0(moby, 4, -1);
                break;
            case 3:
                func_L01_004450F0(moby, 5, -1);
                break;
            case 4:
                func_L01_004450F0(moby, 0xB, -1);
                break;
            default:
                func_L01_004450F0(moby, 4, 2);
                break;
            }
        }
        break;
    case 10:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 0x12) {
                func_003C3A10(moby, 0x12, 0, 8);
            }
            pvars->i240 = 0;
        }
        if (moby->b42 != moby->b43) {
            break;
        }
        if (func_L01_0044E1B8(moby, 27.0f) != 0) {
            pvars->i244 = 0;
        }
        if (moby->b42 == moby->b43 && (moby->b60 & 2) != 0) {
            switch (moby->b95) {
            case 2:
                func_L01_004450F0(moby, 4, -1);
                break;
            case 3:
                func_L01_004450F0(moby, 5, -1);
                break;
            case 4:
                func_L01_004450F0(moby, 0xB, -1);
                break;
            default:
                func_L01_004450F0(moby, 4, 2);
                break;
            }
        }
        break;
    case 11:
        if (func_L01_004561B8(moby) != 0) {
            pvars->i240 = pvars->i21C;
            pvars->i22C = 0;
            attack_distance_sq = func_L01_0040E570(&moby->pos, &pvars->v250);
            hero_angle = func_0038DBA0(D_001A4BE0.rot.z, func_0038D160(moby->pos.x - D_001A4BE0.pos.x, moby->pos.y - D_001A4BE0.pos.y));
            if (attack_distance_sq > 40.0f && pvars->i244 == 0 && func_00382468(3) != 0) {
                func_L01_004450F0(moby, 0x10, -1);
            } else if (D_L23_001DE22C * D_L23_001DE22C < attack_distance_sq) {
                if (pvars->i244 != 0 || func_00382468(2) != 0) {
                    func_L01_004450F0(moby, 6, -1);
                } else {
                    func_L01_004450F0(moby, 9, -1);
                }
            } else if (pvars->i244 != 0) {
                if (pvars->i220 != 0 && hero_angle < 0.5235988f && func_00382468(2) != 0 && pvars->i240 != 2) {
                    func_L01_004450F0(moby, 0x11, -1);
                } else if (pvars->i240 == 0 && func_00382468(2) != 0) {
                    func_L01_004450F0(moby, 0x12, -1);
                } else if (func_00382468(3) != 0) {
                    func_L01_004450F0(moby, 0xE, -1);
                } else if (pvars->i240 != 6) {
                    func_L01_004450F0(moby, 0xF, -1);
                } else {
                    func_L01_004450F0(moby, 0xA, -1);
                }
            } else {
                if (pvars->i220 != 0 && hero_angle < 0.5235988f && func_00382468(2) != 0 && pvars->i240 != 2) {
                    func_L01_004450F0(moby, 0x11, -1);
                } else if (pvars->i240 == 0 && func_00382468(2) != 0) {
                    func_L01_004450F0(moby, 0x12, -1);
                } else if (func_00382468(3) != 0) {
                    func_L01_004450F0(moby, 0xC, -1);
                } else if (pvars->i240 != 4) {
                    func_L01_004450F0(moby, 0xD, -1);
                } else {
                    func_L01_004450F0(moby, 9, -1);
                }
            }
        }
        func_L23_003B0110((u8 *)moby, &pvars->v250, pvars->f24C, pvars->i218);
        break;
    case 12:
        if (func_L01_004561B8(moby) != 0) {
            pvars->i21C = 3;
            if (moby->b43 != 0x13) {
                func_003C3A10(moby, 0x13, 0, 5);
            }
        }
        func_L23_003B0110((u8 *)moby, &pvars->v250, pvars->f24C, pvars->i218);
        if (func_L01_004395E0(moby) < 20.0f && moby->b42 == moby->b43) {
            func_L01_004468C8(moby, 4, D_L23_001DE234, 3, D_L23_001DE238 + (pvars->i220 != 0 ? D_L23_001DE240 : 0.0f), 1.0f, 0, 1, 0);
        }
        if (func_L01_0044E1B8(moby, 21.0f) != 0 && moby->b42 == moby->b43) {
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    case 13:
        if (func_L01_004561B8(moby) != 0) {
            pvars->i21C = 4;
            if (moby->b43 != 0x1C) {
                func_003C3A10(moby, 0x1C, 0, 5);
            }
        }
        func_L23_003B0110((u8 *)moby, &pvars->v250, pvars->f24C, pvars->i218);
        if (func_L01_004395E0(moby) > 12.0f && moby->b42 == moby->b43) {
            func_L01_004468C8(moby, 9, D_L23_001DE234, 7, D_L23_001DE238 + (pvars->i220 != 0 ? D_L23_001DE240 : 0.0f), 1.0f, 0, 1, 0);
            func_L01_004468C8(moby, 10, D_L23_001DE234, 7, D_L23_001DE238 + (pvars->i220 != 0 ? D_L23_001DE240 : 0.0f), 1.0f, 0, 1, 0);
            func_L01_004468C8(moby, 8, D_L23_001DE234, 7, D_L23_001DE238 + (pvars->i220 != 0 ? D_L23_001DE240 : 0.0f), 1.0f, 0, 1, 0);
        }
        if (func_L01_0044E1B8(moby, 30.0f) != 0 && moby->b42 == moby->b43) {
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    case 14:
        if (func_L01_004561B8(moby) != 0) {
            pvars->i21C = 5;
            if (moby->b43 != 0xF) {
                func_003C3A10(moby, 0xF, 0, 5);
            }
        }
        func_L23_003B0110((u8 *)moby, &pvars->v250, pvars->f24C, pvars->i218);
        if (moby->b42 == moby->b43) {
            func_L23_003AFC40(moby);
        }
        if (func_L01_0044E1B8(moby, 20.0f) != 0 && moby->b42 == moby->b43) {
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    case 15:
        if (func_L01_004561B8(moby) != 0) {
            pvars->f230 = 0.0f;
            pvars->i21C = 5;
            pvars->f234 = 0.0f;
            if (moby->b43 != 0x1B) {
                func_003C3A10(moby, 0x1B, 0, 5);
            }
        }
        func_L23_003B0110((u8 *)moby, &pvars->v250, pvars->f24C, pvars->i218);
        if (moby->b42 != moby->b43) {
            break;
        }
        charge_frame = func_L01_004395E0(moby);
        if (charge_frame > 16.0f) {
            func_L23_003AFC40(moby);
        }
        if (func_L01_0044E1B8(moby, 16.0f) != 0) {
            pvars->f230 = 0.0f;
        }
        if (func_L01_0044E1B8(moby, 33.0f) != 0) {
            func_L01_004450F0(moby, 0xB, -1);
        }
        if (charge_frame > 8.0f && charge_frame < 16.0f) {
            func_003C41A0(&pvars->f234, &pvars->f230, 5.0f, 1.5625f, 0.25f, 1.0625f);
        }
        if (charge_frame > 16.0f && charge_frame < 24.0f) {
            func_003C41A0(&pvars->f234, &pvars->f230, 0.0f, 0.052083332f, 0.3125f, 0.9375f);
        }
        if (charge_frame > 8.0f && charge_frame < 24.0f) {
            t = moby->pos;
            t.z = func_003C3D30(&t, 0, 0, 0.5f) + pvars->f234;
            vec_sub_ab(&u, &t, &moby->pos);
            func_L01_0045AA30(moby, &u);
        }
        break;
    case 16:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 0x14) {
                func_003C3A10(moby, 0x14, 0, 5);
            }
        }
        func_L23_003B0110((u8 *)moby, &moby->pos, func_0038D160(D_001A4BE0.pos.x - moby->pos.x, D_001A4BE0.pos.y - moby->pos.y), 0);
        if (func_L01_0044E1B8(moby, 15.5f) != 0 && moby->b42 == moby->b43) {
            func_003C2F58(moby, 4, &u);
            vec_sub_ab(&t, &pvars->v250, &u);
            func_0038CF68(&t, &t, 0.50000006f);
            func_L23_0034DF80(D_L23_001DE23C, moby, &t, &u, &moby->vF0, 1, 0);
        }
        if (func_L01_0044E1B8(moby, 21.0f) != 0 && moby->b42 == moby->b43) {
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    case 18:
        if (func_L01_004561B8(moby) != 0) {
            pvars->i21C = 1;
            if (pvars->i244 != 0) {
                if (moby->b43 != 0x10) {
                    func_003C3A10(moby, 0x10, 0, 5);
                }
            } else if (moby->b43 != 0x15) {
                func_003C3A10(moby, 0x15, 0, 5);
            }
        }
        func_L23_003B0110((u8 *)moby, &moby->pos, moby->vF0.z, 0);
        if ((moby->b60 & 2) != 0 && moby->b42 == moby->b43) {
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    case 19:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 2) {
                func_003C3A10(moby, 2, 0, 8);
            }
        }
        if ((moby->b60 & 2) != 0 && moby->b42 == moby->b43) {
            func_L01_004450F0(moby, 4, 2);
        }
        func_L23_003B0110((u8 *)moby, &moby->pos, func_0038D160(D_001A4BE0.pos.x - moby->pos.x, D_001A4BE0.pos.y - moby->pos.y), 0);
        break;
    case 17:
        if (func_L01_004561B8(moby) != 0) {
            switch (func_00382468(4)) {
            case 0:
            case 1:
                if (moby->b43 != 4) {
                    func_003C3A10(moby, 4, 0, 5);
                }
                pvars->v260.x = func_0038D098(func_0038DAB8(1.5707964f, moby->vF0.z)) * D_L23_001DE264;
                pvars->v260.y = func_0038D0B0(func_0038DAB8(1.5707964f, moby->vF0.z)) * D_L23_001DE264;
                pvars->v260.z = 0.0f;
                vec_add_ab(&pvars->v260, &pvars->v260, &moby->pos);
                pvars->v260.z = func_003C3D30(&pvars->v260, 0, 0, 0.5f);
                break;
            case 2:
            case 3:
                if (moby->b43 != 3) {
                    func_003C3A10(moby, 3, 0, 5);
                }
                pvars->v260.x = func_0038D098(func_0038DB00(1.5707964f, moby->vF0.z)) * D_L23_001DE264;
                pvars->v260.y = func_0038D0B0(func_0038DB00(1.5707964f, moby->vF0.z)) * D_L23_001DE264;
                pvars->v260.z = 0.0f;
                vec_add_ab(&pvars->v260, &pvars->v260, &moby->pos);
                pvars->v260.z = func_003C3D30(&pvars->v260, 0, 0, 0.5f);
                break;
            case 4:
                if (moby->b43 != 5) {
                    func_003C3A10(moby, 5, 0, 5);
                }
                pvars->v260.x = func_0038D098(func_0038DAB8(3.1415927f, moby->vF0.z)) * D_L23_001DE264;
                pvars->v260.y = func_0038D0B0(func_0038DAB8(3.1415927f, moby->vF0.z)) * D_L23_001DE264;
                pvars->v260.z = 0.0f;
                vec_add_ab(&pvars->v260, &pvars->v260, &moby->pos);
                pvars->v260.z = func_003C3D30(&pvars->v260, 0, 0, 0.5f);
                break;
            }
            if (__builtin_fabsf(pvars->v260.z - moby->pos.z) > 2.0f) {
                func_L01_004450F0(moby, 0xB, -1);
                break;
            }
            pvars->f230 = 0.0f;
            pvars->i21C = 2;
            pvars->f234 = 0.0f;
            pvars->v270 = moby->pos;
        }
        if (moby->b42 != moby->b43) {
            break;
        }
        leap_frame = func_L01_004395E0(moby);
        leap_fraction = (leap_frame - D_L23_001DE254) / (D_L23_001DE25C - D_L23_001DE254);
        if (leap_fraction > 1.0f) {
            leap_fraction = 1.0f;
        } else if (leap_fraction < 0.0f) {
            leap_fraction = 0.0f;
        }
        if (D_L23_001DE254 < leap_frame && leap_frame <= D_L23_001DE258) {
            pvars->f234 = D_L23_001DE268 * sqrt_asm((leap_frame - D_L23_001DE254) / (D_L23_001DE258 - D_L23_001DE254));
        } else if (D_L23_001DE258 < leap_frame && leap_frame <= D_L23_001DE25C) {
            r = (leap_frame - D_L23_001DE258) / (D_L23_001DE25C - D_L23_001DE258);
            pvars->f234 = D_L23_001DE268 * (1.0f - r * r);
        }
        if (pvars->f234 > 0.0f) {
            vec_sub_ab(&t, &pvars->v260, &pvars->v270);
            func_0038CE20(&t, &t, leap_fraction);
            vec_add_ba(&t, &t, &pvars->v270);
            t.z = pvars->v260.z + pvars->f234;
            vec_sub_ab(&u, &t, &moby->pos);
            func_L01_0045AA30(moby, &u);
        } else {
            func_L23_003B0110((u8 *)moby, &pvars->v250, pvars->f24C, 0);
        }
        if (func_L01_0044E1B8(moby, 34.0f) != 0) {
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    case 20:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->f30 <= 0.0f) {
                func_L23_003AFE10((u8 *)moby);
                func_L01_004450F0(moby, 3, 0);
                return;
            }
            if (pvars->f2B8 >= D_L23_001DE220) {
                if (moby->b43 != 0x18) {
                    func_003C3A10(moby, 0x18, 0, 3);
                }
            } else if (moby->b43 != 0x18) {
                func_003C3A10(moby, 0x18, 0, 3);
            }
            if (pvars->i220 != 0) {
                moby->f48 = 1.5f;
            }
        }
        if (pvars->f2B8 < D_L23_001DE224) {
            knock_step = pvars->f2B8;
        } else {
            knock_step = D_L23_001DE224;
        }
        pvars->f2B8 = pvars->f2B8 - knock_step;
        t.x = func_0038D098(pvars->f2B4) * knock_step;
        t.y = func_0038D0B0(pvars->f2B4) * knock_step;
        t.z = 0.0f;
        func_L01_0045AA30(moby, &t);
        u.x = func_0038D098(pvars->f2B4) * D_L23_001DE248;
        u.y = func_0038D0B0(pvars->f2B4) * D_L23_001DE248;
        u.z = 0.0f;
        vec_add_ba(&u, &u, &moby->pos);
        u.z += D_L23_001DE248;
        func_L01_00446780((u8 *)moby, (u8 *)&u, 3, 0, 1, 0, D_L23_001DE248, 20.0f, 1.0f);
        if (moby->b42 == moby->b43) {
            if ((moby->b60 & 2) != 0) {
                func_L01_004450F0(moby, 5, 3);
            }
        }
        func_L23_003B0110((u8 *)moby, &moby->pos, func_0038DB48(pvars->f2B4 + 3.1415927f), 0);
        break;
    }
    func_L23_003AFAF0(moby);
    func_L23_003B08E0(moby);
}
/* localdecomp:end func_L23_003AD800 */

/* localdecomp:start func_L23_003AF6E8 */
#include "vu0.h"
extern f32 D_L23_001DE248;
__asm__(".extern D_L23_001DE248, 4");
extern f32 D_L23_001DE220;
__asm__(".extern D_L23_001DE220, 4");
extern V4 D_L23_001E87A0;
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern void func_L23_003AF9B8(u8 *self);
extern void func_L01_00451DF8(u8 *, void *, s32, s32, f32);
extern void *func_L01_00447490(void *, s32, s32);
extern void func_003C4A40(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0044ABD0(void *, void *);
extern void func_L01_00456BD0(void *, s32);


/* Per-frame sensing of the blade enemy: initializes it in state 0, takes hits (flash, health,
   knockback velocity and the hit state), treats a fall of more than 10 below its home as death,
   and records the hero as its target. */
void func_L23_003AF6E8(Moby_3AF6E8 *moby)
{
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    u8 *hit;
    V4 knockback;
    V4 from;
    V4 to;
    f32 length;

    if (moby->x20 == 0) {
        func_L23_003AF9B8((u8 *)moby);
    }
    func_L01_00451DF8((u8 *)moby, pvars + 0x190, 11, 1, 2.5f);
    hit = func_L01_00447490(moby, 0x1170000, 0);
    if (hit != 0) {
        if (moby->x20 != 20) {
            *(f32 *)(pvars + 0x30) -= *(f32 *)(hit + 0x2C);
            pvars[0x167] = 0xFF;
            func_003C4A40(moby, pvars + 0x160);
            if ((*(f32 *)(pvars + 0x30) <= 0.0f || 10.0f <= *(f32 *)(hit + 0x2C)) && moby->x95 != 1 && moby->x95 != 0) {
                if (40.0f <= *(f32 *)(hit + 0x2C) && *(u8 **)(hit + 0x20) != 0) {
                    vec_sub_ba(&knockback, &moby->pos, *(u8 **)(hit + 0x20) + 0x10);
                    knockback.z = 0.0f;
                    func_0038CF68(&knockback, &knockback, D_L23_001DE220 + D_L23_001DE248);
                    from = moby->pos;
                    from.z += 1.0f;
                    vec_add_ab(&to, &from, &knockback);
                    if (func_003D3CB0(&from, &to, 0, moby, 0) != 0) {
                        vec_sub_ba(&knockback, &D_L23_001E87A0, &moby->pos);
                        knockback.z = 0.0f;
                        length = func_0038CEA8(&knockback);
                        if (D_L23_001DE248 < length) {
                            func_0038CE20(&knockback, &knockback, (length - D_L23_001DE248) / length);
                        } else {
                            qzero(&knockback);
                        }
                    } else {
                        func_0038CE20(&knockback, &knockback, D_L23_001DE220 / (D_L23_001DE220 + D_L23_001DE248));
                    }
                    *(f32 *)(pvars + 0x2B8) = func_0038CEA8(&knockback);
                    *(f32 *)(pvars + 0x2B4) = func_0038D160(knockback.x, knockback.y);
                }
                func_L01_004450F0(moby, 20, -1);
            }
        }
        moby->xA8 = 0xFF;
    }
    if (moby->x95 == 0 && moby->pos.z < *(f32 *)(pvars + 0x298) - 10.0f) {
        *(s32 *)(pvars + 0x30) = 0;
        func_L01_004450F0(moby, 20, -1);
    }
    func_L01_0044ABD0(moby, pvars + 0x160);
    func_L01_00456BD0(moby, 3);
    *(struct Moby **)(pvars + 0x180) = D_001A4BE0.hero_moby;
    *(s16 *)(pvars + 0x184) = 1;
    *(u128_t *)(pvars + 0x170) = *(u128_t *)&D_001A4BE0.pos;
}
/* localdecomp:end func_L23_003AF6E8 */

/* localdecomp:start func_L23_003AF9B8 */
__asm__(".extern D_L23_001DE244, 4");
__asm__(".extern D_L23_001DE248, 4");
extern f32 D_L23_001DE244;
extern f32 D_L23_001DE248;
extern void func_L01_004450F0(void *, s32, s32);

/* Sets up the blade enemy's pvars: health (75 unless preset, scaled for the stronger variant),
   walker settings, home position and counters. Then moves to state 1 if it has a moby group,
   else to state 4. */
void func_L23_003AF9B8(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    *(f32 *)(pvars + 0x40) = 1.0f;
    pvars[0x39] = 0;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 0x4B;
        *(f32 *)(pvars + 0x30) = 75.0f;
    }
    if (*(s32 *)(pvars + 0x220) != 0) {
        *(f32 *)(pvars + 0x30) *= D_L23_001DE244;
        *(s16 *)(pvars + 0x34) = *(f32 *)(pvars + 0x30);
    }
    *(f32 *)(pvars + 0x70) = D_L23_001DE248;
    *(f32 *)(pvars + 0xA4) = 0.5f;
    *(f32 *)(pvars + 0x74) = *(f32 *)(pvars + 0x70);
    *(f32 *)(pvars + 0x78) = 1.0f;
    *(f32 *)(pvars + 0x7C) = 1.5f;
    *(f32 *)(pvars + 0x80) = 1.4835298f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    *(V4 *)(pvars + 0x250) = *(V4 *)(moby + 0x10);
    *(V4 *)(pvars + 0x290) = *(V4 *)(moby + 0x10);
    *(f32 *)(pvars + 0x24C) = *(f32 *)(moby + 0xF8);
    *(s32 *)(pvars + 0x218) = 0;
    *(s32 *)(pvars + 0x244) = 0;
    *(s32 *)(pvars + 0x21C) = 0;
    *(s32 *)(pvars + 0x240) = 0;
    *(s32 *)(pvars + 0x228) = 0;
    *(s32 *)(pvars + 0x2BC) = 0;
    *(s32 *)(pvars + 0x210) = 0;
    if (moby[0x21] != 0xFF)
        func_L01_004450F0(moby, 1, 0);
    else
        func_L01_004450F0(moby, 4, 2);
}
/* localdecomp:end func_L23_003AF9B8 */

/* localdecomp:start func_L23_003AFAF0 */
#include "vu0.h"
__asm__(".extern D_L23_001DE250, 4");
__asm__(".extern D_L23_001DE274, 4");
extern f32 D_L23_001DE250;
extern s32 D_L23_001DE274;
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00404808(void *, void *);
void func_L23_003B0480(void *);

/* Advances the blade trails: grows the blade length while the blades are out and shrinks it
   otherwise, records the base and tip of the blades at joints 1 and 3 in a ring buffer, and
   queues the draw callback while the length is above 0. */
void func_L23_003AFAF0(S_3AFAF0 *moby)
{
    P_3AFAF0 *pvars = moby->p;
    u8 joint_matrix[0x40];
    V4 blade;

    if (pvars->blades_out != 0) {
        func_003C4138(&pvars->blade_length, D_L23_001DE250, D_L23_001DE250 / 60.0f);
    } else {
        func_003C4138(&pvars->blade_length, 0.0f, D_L23_001DE250 / 30.0f);
    }
    if (++pvars->trail_head >= D_L23_001DE274) {
        pvars->trail_head = 0;
    }
    func_003C2EC0(moby, 0, joint_matrix);
    func_0038CF68(&blade, joint_matrix, pvars->blade_length);
    func_003C2F58(moby, 1, &pvars->first_base[pvars->trail_head]);
    func_003C2F58(moby, 3, &pvars->second_base[pvars->trail_head]);
    vec_add_ba(&pvars->first_tip[pvars->trail_head], &pvars->first_base[pvars->trail_head], &blade);
    vec_sub_ba(&pvars->second_tip[pvars->trail_head], &pvars->second_base[pvars->trail_head], &blade);
    if (0.0f < pvars->blade_length) {
        func_L01_00404808(func_L23_003B0480, moby);
    }
}
/* localdecomp:end func_L23_003AFAF0 */

/* localdecomp:start func_L23_003AFC40 */
#include "vu0.h"
__asm__(".extern D_L23_001DE238, 4");
extern f32 D_L23_001DE238;
extern H_3AFC40 D_L23_001E8780;
__asm__(".extern D_L23_001E8780, 16");
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L01_003303B8(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Checks the line of a blade for a hit during an attack, passing a damage record; when it meets
   something new it spawns a small burst at the contact point. */
void func_L23_003AFC40(S_3AFC40 *moby)
{
    P_3AFC40 *pvars;
    V4 push;
    V4 forward;
    B_3AFC40 damage;
    void *victim;
    s32 color;

    pvars = moby->p;
    func_0038CE20(&forward, (u8 *)moby + 0xC0, 3.0f);
    vec_sub_ab(&push, &forward, &pvars->a2C0[pvars->i2BC]);
    func_0038CF68(&push, &push, 2.5f);
    push.z = 1.0f;
    push.w = 5627.9248f;
    func_L01_00446760(&damage, moby, moby->b20 == 0xF ? 7 : 3, D_L23_001DE238 + D_L23_001DE238, &push);
    damage.b18 = 0;
    damage.b19 = 1;
    damage.h1A = moby->hAA;
    if (func_003D3CB0(&pvars->a2C0[pvars->i2BC], &pvars->a340[pvars->i2BC], 9, moby, &damage) != 0) {
        victim = D_L23_001E8780.p18;
        if (victim != pvars->p22C && victim != 0) {
            pvars->p22C = victim;
            color = pvars->w220 ? 0x60000080 : 0x60008080;
            func_L01_003303B8(D_L23_001E8780.a20, 0.4f, 0, 0, 0xF, 0, 1, 0xF, 0, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0, 0, color, color, color, color, color, color, color, color, 0, 0);
        }
    }
}
/* localdecomp:end func_L23_003AFC40 */

/* localdecomp:start func_L23_003AFE10 */
extern f32 D_L23_001DE224;
__asm__(".extern D_L23_001DE224, 4");
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L03_0043FC00(void *, s32, u8 *, s32, s32, f32, f32, f32, f32, u8, f32, f32, s32, s32, f32);
extern void func_L01_004443E8(void *, s32, s32);

/* The blade enemy's death: plays sound 0, throws its pieces along the knockback, starts the
   respawn timer, sheathes the blades, awards the kill when no respawns are left and spawns an
   explosion. */
void func_L23_003AFE10(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 velocity[4];

    velocity[0] = func_0038D098(*(f32 *)(pvars + 0x2B4)) *
           (D_L23_001DE224 < *(f32 *)(pvars + 0x2B8) ? D_L23_001DE224 * 0.5f : *(f32 *)(pvars + 0x2B8) * 0.5f);
    velocity[1] = func_0038D0B0(*(f32 *)(pvars + 0x2B4)) *
           (D_L23_001DE224 < *(f32 *)(pvars + 0x2B8) ? D_L23_001DE224 * 0.5f : *(f32 *)(pvars + 0x2B8) * 0.5f);
    velocity[2] = 0.0f;
    func_003A52A0(0, 0, moby);
    func_L03_0043FC00(moby, 0x3FF, (u8 *)velocity, 3, 3, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 1.0f);
    *(s32 *)(pvars + 0x210) = 200;
    *(s32 *)(pvars + 0x228) = 0;
    *(s32 *)(pvars + 0x244) = 0;
    if (*(s32 *)(pvars + 0x2B0) == 0)
        func_L01_004443E8(moby, 0, 3);
    func_L01_003303B8(moby + 0x10, 2.0f, 1, 10, 20, 0, 4, 20, 2, 0.0f, 0.0f, 0.0f,
                      1, 1, 1, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L23_003AFE10 */

/* localdecomp:start func_L23_003B0010 */
extern void func_L01_004450F0(void *, s32, s32);
extern u16 *D_L23_0021C0E0[];
extern u8 *D_L23_001DF15C;
extern s32 D_L23_001DF198;

/* Moves every member of moby group idx that is in state 1 to state 2, waking the group. */
void func_L23_003B0010(s32 moby_group) {
    u16 *member;
    u8 *moby;

    if (moby_group < 0) {
        return;
    }
    member = D_L23_0021C0E0[moby_group];
    while ((moby_group & 0xFF) != 0xFF && moby_group <= D_L23_001DF198 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L23_0021C0E0[moby_group])) {
        moby = D_L23_001DF15C + ((*member & 0x7FFF) << 8);
        if (moby == 0) {
            return;
        }
        if (moby[0x20] == 1) {
            func_L01_004450F0(moby, 2, 1);
        }
        member++;
    }
}
/* localdecomp:end func_L23_003B0010 */

/* localdecomp:start func_L23_003B0110 */
extern void func_L01_0045AA10(void *, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L01_0045A748(void *, void *);
extern s32 func_L23_003B0200(u8 *, s32, f32 *, void *, void *, s32);

/* Walks the blade enemy toward goal by way of its area's nodes. With mode 0 it only turns in
   place to the given yaw. Returns 0 if it is more than 1 from the goal (squared) and barely got
   closer or farther, that is, stuck; else 1. */
s32 func_L23_003B0110(u8 *moby, V4 *goal, f32 yaw, s32 move_mode) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4 waypoint;
    f32 distance_before;
    f32 distance_after;
    if (move_mode == 0) {
        func_L01_0045AA10(moby, yaw);
        func_L01_0045BD10(moby, yaw);
        return 1;
    }
    waypoint = *goal;
    func_L23_003B0200(moby, *(s32 *)(pvars + 0x23C), (f32 *)&waypoint, pvars + 0x280, pvars + 0x248, 0);
    distance_before = func_L01_0040E570(&waypoint, moby + 0x10);
    func_L01_0045A748(moby, &waypoint);
    distance_after = func_L01_0040E570(&waypoint, moby + 0x10);
    return !(distance_before > 1.0f && __builtin_fabsf(distance_after - distance_before) < 0.01f);
}
/* localdecomp:end func_L23_003B0110 */

/* localdecomp:start func_L23_003B0200 */
#include "common.h"
#include "vu0.h"
extern Paths_3B0200 *D_L23_001DED4C;
__asm__(".extern D_L23_001DED4C, 16");
extern Node_3B0200 *D_L23_001DF240;
__asm__(".extern D_L23_001DF240, 16");
extern f32 D_L23_001DE24C;
__asm__(".extern D_L23_001DE24C, 4");
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern int func_00382380(void *, int, int);

/* Picks where to walk next toward a goal within an area: the goal itself if the line to it is
   clear (unless flag is set), else the visible area node nearest the goal, written back to out.
   Returns 0 only when no node qualifies and out is already close to the last waypoint. */
s32 func_L23_003B0200(u8 *moby, s32 area_index, f32 *goal, void *waypoint_out, void *current_node_out, s32 skip_direct)
{
    V4_3B0200 *waypoint = waypoint_out;
    s32 *current_node = current_node_out;
    Path_3B0200 *area;
    V4_3B0200 from;
    V4_3B0200 to;
    V4_3B0200 dir;
    f32 distance_sq;
    f32 node_distance_sq;
    f32 best_distance_sq;
    s32 best;
    s32 i;
    s32 node;
    Node_3B0200 *cuboid;

    if (area_index >= 0 && area_index < D_L23_001DED4C->count) {
    area = &D_L23_001DED4C->paths[area_index];
    from = *(V4_3B0200 *)(moby + 0x10);
    to = *(V4_3B0200 *)goal;
    from.z += 1.0f;
    to.z += 1.0f;
    distance_sq = func_L01_0040E570(&from, &to);
    vec_sub_ab(&dir, &to, &from);
    func_0038CE20(&dir, &dir, sqrt_asm(distance_sq));
    if (skip_direct == 0 && func_003D3CB0(&from, &to, 0, moby, 0) == 0) {
        *current_node = -1;
        *waypoint = *(V4_3B0200 *)goal;
        return 1;
    }
    best_distance_sq = distance_sq * 4.0f;
    best = -1;
    for (i = 0; i < area->count; i++) {
        node = area->ids[i];
        cuboid = &D_L23_001DF240[node];
        if (node == *current_node)
            continue;
        if (func_00382380(&from, node, 0) != 0) {
            *current_node = area->ids[i];
            continue;
        }
        node_distance_sq = func_L01_0040E570(&to, &cuboid->pos);
        if (best_distance_sq < node_distance_sq)
            continue;
        if (func_003D3CB0(&from, &cuboid->pos, 0, moby, 0) != 0)
            continue;
        best_distance_sq = node_distance_sq;
        best = i;
    }
    if (best < 0) {
        if (func_L01_0040E570(goal, waypoint) > D_L23_001DE24C * D_L23_001DE24C)
            *(V4_3B0200 *)goal = *waypoint;
        else
            return 0;
    } else {
        *(V4_3B0200 *)goal = D_L23_001DF240[area->ids[best]].pos;
    }
    }
    return 1;
}
/* localdecomp:end func_L23_003B0200 */

/* localdecomp:start func_L23_003B0480 */
__asm__(".extern D_L23_001DE288, 4");
__asm__(".extern D_L23_001DE288, 4");
__asm__(".extern D_L23_001DE28C, 4");
__asm__(".extern D_L23_001DE290, 4");
__asm__(".extern D_L23_001DE294, 4");
__asm__(".extern D_L23_001DE274, 4");
extern s32 D_L23_001DE274;
extern s32 D_L23_001DE288;
extern f32 D_L23_001DE28C;
extern f32 D_L23_001DE290;
extern s32 D_L23_001DE294;
extern void func_L01_0040A8C0(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, f32);
extern void func_L23_003B0708(void *, void *, s32, s32, s32, s32, s32, s32, s32);

/* Draw callback of the blade enemy: draws each blade as two layered beams with a scrolling
   texture, then the ribbon trail behind each. The colors differ for the stronger variant. */
void func_L23_003B0480(void *moby)
{
    P_3B0480 *pvars = ((S_3B0480 *)moby)->p;
    V4 from;
    V4 to;
    s32 trail_color;
    u32 outer_color;
    u32 inner_color;

    outer_color = pvars->w220 ? 0x60000080 : 0x60008080;
    inner_color = pvars->w220 ? 0x70707080 : 0x70608080;
    trail_color = pvars->w220 ? 0x101080 : 0x6666;
    pvars->texture_scroll -= 0.1f;
    if (pvars->texture_scroll <= -8.0f) {
        pvars->texture_scroll += 8.0f;
    }
    from = *(pvars->first_base + pvars->trail_head);
    to = *(pvars->first_tip + pvars->trail_head);
    func_L01_0040A8C0(&from, &to, D_L23_001DE288, 1, D_L23_001DE290, 0.75f, outer_color, outer_color, outer_color, outer_color, pvars->texture_scroll);
    from = *(pvars->second_base + pvars->trail_head);
    to = *(pvars->second_tip + pvars->trail_head);
    func_L01_0040A8C0(&from, &to, D_L23_001DE288, 1, D_L23_001DE290, 0.75f, outer_color, outer_color, outer_color, outer_color, pvars->texture_scroll);
    from = *(pvars->first_base + pvars->trail_head);
    to = *(pvars->first_tip + pvars->trail_head);
    func_L01_0040A8C0(&from, &to, D_L23_001DE288, 1, D_L23_001DE28C, 0.75f, inner_color, inner_color, inner_color, inner_color, pvars->texture_scroll);
    from = *(pvars->second_base + pvars->trail_head);
    to = *(pvars->second_tip + pvars->trail_head);
    func_L01_0040A8C0(&from, &to, D_L23_001DE288, 1, D_L23_001DE28C, 0.75f, inner_color, inner_color, inner_color, inner_color, pvars->texture_scroll);
    func_L23_003B0708(pvars->first_tip, pvars->first_base, D_L23_001DE274, pvars->trail_head, 2, trail_color, 0x4C, 0x26, D_L23_001DE294);
    func_L23_003B0708(pvars->second_tip, pvars->second_base, D_L23_001DE274, pvars->trail_head, 2, trail_color, 0x4C, 0x26, D_L23_001DE294);
}
/* localdecomp:end func_L23_003B0480 */

