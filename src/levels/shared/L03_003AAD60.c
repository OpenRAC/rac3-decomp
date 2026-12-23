#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003AAD60 */
typedef struct R_003AAD60 {
    f32 speed;
    s32 seed_offset;
    s32 interval_now;
    f32 speed_now;
    s32 interval;
    u8 pickup_percent;
    u8 hazard_percent;
    u8 blocker_percent;
    u8 ramp_mode;
    u8 max_per_wave;
    u8 min_per_wave;
    u8 hits_needed;
    u8 pad1B;
    s32 ramp_period;
} R_003AAD60;


typedef struct M_003AAD60 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x30 - 0x21];
    u8 x30;
    u8 x31;
    u8 pad32[0x34 - 0x32];
    u16 x34;
    u8 pad36[0x68 - 0x36];
    void *x68;
    u8 pad6C[0x78 - 0x6C];
    s32 x78;
    u8 pad7C[0x96 - 0x7C];
    u16 x96;
    u8 pad98[0xAA - 0x98];
    s16 xAA;
    u8 padAC[0xB2 - 0xAC];
    u16 xB2;
    u8 padB4[0xC0 - 0xB4];
    u8 xC0[0x30];
    u8 padF0[0xF8 - 0xF0];
    f32 xF8;
} M_003AAD60;

typedef struct W_003AAD60 {
    s32 x0;
    s32 x4;
    s32 x8;
} W_003AAD60;

typedef struct H_003AAD60 {
    u8 pad0[0x40];
    u8 x40[0x40];
    vu0_v4 pos;
    u8 pad90[0x98 - 0x90];
    u8 x98[0x100 - 0x98];
    vu0_v4 x100;
    u8 pad110[0x222 - 0x110];
    u16 x222;
    u8 pad224[0x238 - 0x224];
    s32 x238;
    u8 pad23C[0xC08 - 0x23C];
    s32 xC08;
    u8 padC0C[0x1228 - 0xC0C];
    s32 x1228;
    u8 pad122C[0x25C0 - 0x122C];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[0x25F8 - 0x25C8];
    s32 x25F8;
} H_003AAD60;

typedef struct G_003AAD60 {
    u8 pad0[0x14];
    u8 x14;
} G_003AAD60;

typedef struct T_003AAD60 {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0xF0 - 0x14];
} T_003AAD60;

typedef struct C_003AAD60 {
    u8 pad0[0x3C];
    s16 x3C;
    u8 pad3E[0x48 - 0x3E];
    s16 x48;
    u8 pad4A[0x76 - 0x4A];
    u16 x76;
    u8 pad78[0x9E - 0x78];
    u16 x9E;
} C_003AAD60;

typedef struct K_003AAD60 {
    u8 pad0[0xE04];
    u16 xE04;
    u8 padE06[0x10608 - 0xE06];
    u16 x10608;
} K_003AAD60;

typedef struct E_003AAD60 {
    s32 x0;
    u8 pad4[0x24 - 0x4];
    s32 x24;
} E_003AAD60;

typedef struct V_003AAD60 {
    M_003AAD60 *ring;
    s32 aim_joint;
    u8 pad8[0x14 - 0x8];
    f32 dim;
    s32 sound_slot;
    M_003AAD60 *pointer;
    u8 pad20[4];
    s32 seed;
    s32 round_count;
    s32 round_index;
    M_003AAD60 *cover;
    M_003AAD60 *tuning_panel;
    M_003AAD60 *next_ring;
    M_003AAD60 *next_pointer;
    M_003AAD60 *next_cover;
    s32 x44;
    s32 x48;
    s32 x4C;
    s32 hits;
    s32 round_frames;
    f32 x58;
    f32 x5C;
    u8 x60;
    u8 x61;
    u8 x62;
    u8 pad63;
    s32 x64;
    s32 x68;
    u8 pad6C[0x70 - 0x6C];
    u8 x70[0xD0 - 0x70];
    f32 xD0;
    u8 padD4[0x1F0 - 0xD4];
    R_003AAD60 rec[4];
    u8 pad270[0x830 - 0x270];
    s32 help_wait_frames;
    s32 assist_percent;
    s32 assist_on;
    u8 pad83C[4];
    s32 x840;
    s32 x844;
    s32 x848;
} V_003AAD60;

typedef struct { u8 pad[0x464]; u8 spent[1]; } S_003AAD60;
extern S_003AAD60 D_L03_00235A00;
extern u8 D_001BBE90[];
extern s32 D_001D545C;
extern u8 *D_001D52FC;
extern H_003AAD60 D_001A4BE0;
extern G_003AAD60 D_001425C0;
extern u8 D_00142CB4[];
extern u16 D_00143954[];
extern u8 D_001A30B0[];
extern C_003AAD60 D_001CCFD0;
extern K_003AAD60 D_001A7E18;
extern T_003AAD60 D_L03_002C49C0[];
extern E_003AAD60 D_L03_002E52F0;
extern f32 D_L03_001E9220[];
extern f32 D_L03_001E28E4[];
extern u8 D_L03_001E24C0[];
extern u8 D_L03_001DE630[];
extern u8 D_L03_001DE640[];
extern u8 D_L03_001DE650[];
extern u8 D_L03_001DE668[];
extern u8 D_L03_001DE678[];
extern u8 D_L03_001DE688[];
extern u8 D_L03_001DE698[];
extern u8 D_L03_001DE6A8[];
extern u8 D_L03_001DE6B8[];
extern u8 D_L03_001DE6C8[];
extern u8 D_L03_001DE6D8[];
extern u8 D_L03_001DE6E8[];
extern u8 D_L03_001DE6F8[];
extern u8 D_L03_001DE708[];
__asm__(".extern D_L03_001DE5C0, 4");
extern s32 D_L03_001DE5C0;
__asm__(".extern D_L03_001DE5C4, 4");
extern s32 D_L03_001DE5C4;
__asm__(".extern D_L03_001DE5D4, 4");
extern s32 D_L03_001DE5D4;
__asm__(".extern D_L03_001DE5DC, 4");
extern f32 D_L03_001DE5DC;
__asm__(".extern D_L03_001DE600, 4");
extern f32 D_L03_001DE600;
__asm__(".extern D_L03_001DE610, 8");
extern vu0_v4 D_L03_001DE610 __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DE620, 8");
extern vu0_v4 D_L03_001DE620 __attribute__((section(".sdata")));
extern f32 D_L03_001DF2D0[1];
extern f32 D_L03_001DF370;
extern f32 D_L03_001DF374;
extern u8 D_L03_001DF364;
extern u8 D_L03_001DF365;
extern u8 D_L03_001DF366;
extern s32 D_L03_001DF4C0;

extern void func_L03_003AE8E0(void);
extern void func_L03_003AEB30(void);
extern void func_L03_003AEC58(void);

extern void func_0013C1A0(s32);
extern void func_0013C1D0(s32);
extern void func_0013D3D0(s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_0039AA38(s32);
extern s32 func_0039AC08(s32);
extern s32 func_003A0EC0(s32, s32, void *, s32, s32);
extern void func_003A0F98(s32, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_003C4BB0(void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_L01_003F1740_003AAD60(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L01_004048D0_003AAD60(void *, void *);
extern s32 func_L01_0041A5B0(s32, s32);
extern void func_L01_0041A6E0(void);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_00448690(void *, void *, f32, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L01_00456230(void *, s32);
extern void func_L01_0045F1E8(s32, s32);
extern void func_L01_004606A8(void *);
extern s32 func_L01_00479200(void);
extern void func_L01_00479280(void);
extern s32 func_L01_0047B3D8(void);
extern s32 func_L01_0047B420(void);
extern s32 func_L01_0047B948(void);
extern void func_L01_0047B990(void);
extern void func_L01_005003D0(s32, s32);
extern void func_L01_00504E38(s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_L01_00511A40(void *, s32, f32);
extern s32 func_L01_00511A98(void);
extern u8 *func_L03_00348B88(void *);
extern void func_L03_00348C18(void *, void *, void *, s32, s32, s32);
extern u8 *func_L03_003AC868(u8 *, f32);
extern u8 *func_L03_003AC998(u8 *, void *, s32);
extern u8 *func_L03_003ACAD0(u8 *, u8 *);
extern void func_L03_003ACB68(u8 *);
extern s32 func_L03_003AD098_003AAD60(u8 *);
extern void func_L03_003AD580(void);
extern void func_L03_003AD740(s32);
extern void func_L03_003AD8C8(void *, s32);
extern s32 func_L03_003AD910_003AAD60(u8 *, s32, s32, s32, s32);
extern void func_L03_003ADA98(u8 *);
extern void func_L03_003ADB80(u8 *);
extern void func_L03_003ADBC8(u8 *);
extern void func_L03_003ADC00(void *);
extern void func_L03_003ADC48(void);
extern void func_L03_003ADCD8(u8 *);
extern void func_L03_003ADDA0(u8 *);
extern void func_L03_003ADE98(u8 *, s32, s32);
extern void func_L03_003ADF58(u8 *);
extern void func_L03_003AE480(s32);
extern void func_L03_003AE4C0(s32);
extern void func_L03_003AE5F0(s32);
extern void func_L03_003AE810(u8 *);
extern void func_L03_003AE880(void *);
extern void func_L03_003AE9A0(u8 *);
extern void func_L03_003AEA48(u8 *);
extern void func_L03_003AEB98(u8 *);
extern s32 func_L03_0043F5D0(s32, s32, f32);

/* Update of the controller of the ring minigame: waits for the hero, runs the intro, plays each
   round (spawning hazards and pickups around the ring), and handles round changes, pausing,
   winning, failing and teardown. */
void func_L03_003AAD60(M_003AAD60 *moby) {
    V_003AAD60 *vars = moby->x68;
    vu0_v4 b;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    R_003AAD60 *round;
    s32 i;
    s32 k;

    switch (moby->x20) {
    case 0: {
        s32 id; s32 bits;
        vars->x48 = 0;
        func_L03_003ADC00(moby);
        id = moby->xB2;
        if (D_L03_00235A00.spent[(s16)id] != 0
            || (bits = D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)],
                (id & 1) ? (bits >> 4) & 7 : bits & 7)) {
            func_L03_003ADA98((u8 *)moby);
        }
        func_L03_003AEB98((u8 *)moby);
        *(vu0_q *)&a = *(vu0_q *)&b = *(vu0_q *)&moby->pos;
        a.z += 1.0f;
        b.z -= 1.0f;
        if (func_003D3CB0(&a, &b, 2, moby, 0) != 0) {
            moby->pos.z = D_L03_001E9220[2];
        }
        vars->round_index = 0;
        vars->sound_slot = -1;
        if (vars->seed == -1) {
            vars->seed = func_00382468(1000);
        }
        vars->assist_percent = 0;
        func_L01_004450F0((u8 *)moby, 1, -1);
        break;
    }
    case 1: {
        s32 bits; T_003AAD60 *tab;
        if (func_0038CF38(&D_001A4BE0.pos, &moby->pos) <= 2.5f
            && func_0038DBA0(moby->xF8, func_0038D160(D_001A4BE0.pos.x - moby->pos.x, D_001A4BE0.pos.y - moby->pos.y)) < 1.5707964f
            && D_00142CB4[0] != 0) {
            if (!(D_L03_00235A00.spent[(s16)moby->xB2] != 0
                  || (bits = D_001BBE90[((s16)moby->xB2 >> 1) + (D_001D545C << 10)],
                      (moby->xB2 & 1) ? (bits >> 4) & 7 : bits & 7))
                || ((D_L03_00235A00.spent[(s16)moby->xB2] != 0
                     || (bits = D_001BBE90[((s16)moby->xB2 >> 1) + (D_001D545C << 10)],
                         (moby->xB2 & 1) ? (bits >> 4) & 7 : bits & 7))
                    && (*(s32 *)(D_001D52FC + 0x1A0) & 8))
                || (D_001D545C == 0x18 && vars->x68 == 1)) {
                func_L01_00452560(0, 0xD, 0x87A, 1, 0, 0, 0);
                if (D_001D545C == 0x18 && vars->x64 == 1) {
                    func_L01_004048D0_003AAD60(func_L03_003AE8E0, moby);
                }
                tab = D_L03_002C49C0;
                if (func_0039AC08(tab[D_001425C0.x14].x10) == 0) {
                    func_0039AA38(tab[D_001425C0.x14].x10);
                    func_L01_0047B948();
                    break;
                }
                if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                    if (D_001D545C == 0x18 || (*(s32 *)(D_001D52FC + 0x1A0) & 8)) {
                        vars->assist_on = 0;
                    } else {
                        vars->assist_on = 1;
                    }
                    vars->x4C = D_001A4BE0.x1228;
                    D_001A4BE0.x25F8 = 0x14;
                    func_L01_0047B948();
                    D_001A4BE0.x238 = 0x25;
                    func_L01_004450F0((u8 *)moby, 0xD, -1);
                    break;
                }
                if (D_001D545C == 0x18) {
                    if (*(s32 *)(D_001D52FC + 0x1A0) & 1) {
                        if (*(s32 *)(D_001D52FC + 0x1A0) & 2) {
                            if (vars->x64 == 1) {
                                func_L01_004450F0((u8 *)moby, 0xA, -1);
                            }
                        }
                    }
                }
            }
        }
        break;
    }
    /* Playing a round. */
    case 4: {
        s32 n;
        round = &vars->rec[vars->round_index];
        if (func_L01_004561B8(moby)) {
            round->interval_now = round->interval;
            round->speed_now = round->speed;
        }
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x800) {
            func_L03_003ADCD8((u8 *)moby);
            break;
        }
        n = vars->seed + vars->round_index + vars->round_frames * vars->seed;
        if (round->seed_offset != -1) {
            n += round->seed_offset;
        }
        func_0013D3D0(n);
        vars->ring->x34 &= 0xFF7F;
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
            func_L01_004450F0((u8 *)moby, 9, -1);
            break;
        }
        switch (round->ramp_mode) {
        case 1:
            if (vars->round_frames % round->interval == 1) {
                s32 cnt = vars->round_frames / round->ramp_period;
                if (round->max_per_wave < cnt) {
                    cnt = round->max_per_wave;
                } else if (cnt < round->min_per_wave) {
                    cnt = round->min_per_wave;
                }
                func_L03_003AD910_003AAD60((u8 *)moby, func_00382498(cnt - 1, cnt), round->pickup_percent, round->hazard_percent, round->blocker_percent);
            }
            break;
        case 0:
        default:
            if (vars->round_frames % round->interval_now == 1) {
                func_L03_003AD910_003AAD60((u8 *)moby, func_00382498(round->min_per_wave, round->max_per_wave), round->pickup_percent, round->hazard_percent, round->blocker_percent);
            }
            if (vars->round_frames % round->ramp_period == 1) {
                round->interval_now -= 20;
                if (round->interval_now < 60) {
                    round->interval_now = 60;
                }
            }
            break;
        }
        if (((W_003AAD60 *)vars->ring->x68)->x8 == 4 || func_L03_003AD098_003AAD60((u8 *)moby)) {
            func_L03_003ACB68((u8 *)moby);
        }
        func_L03_003AD8C8(vars->pointer, vars->round_index);
        func_L03_003AD580();
        func_L03_003ADE98((u8 *)moby, 0x604040, 0x403030);
        vars->round_frames++;
        func_L03_003AE9A0((u8 *)moby);
        if (vars->hits >= round->hits_needed) {
            func_L01_004450F0((u8 *)moby, 5, -1);
        }
        break;
    }
    case 16: {
        if (func_L01_004561B8(moby)) {
            func_L03_003AE480(0);
            vars->next_ring = (M_003AAD60 *)func_L03_003AC868((u8 *)moby, D_L03_001DE5D4 * 2);
            vars->next_cover = (M_003AAD60 *)func_L03_003ACAD0((u8 *)moby, (u8 *)vars->next_ring);
            vars->next_pointer = (M_003AAD60 *)func_L03_003AC998((u8 *)moby, vars->next_ring, vars->aim_joint);
            vars->x44 = 0x55200000;
            vars->aim_joint = 0x20;
            func_L03_003AD740(0);
        }
        func_003C2F58(vars->next_ring, 0x42, &a);
        *(vu0_q *)&b = *(vu0_q *)D_L03_001E24C0;
        func_0038CF68(&c, vars->next_ring->xC0, D_L03_001DE5D4);
        vec_add_ab(&b, &c, &b);
        if (func_0038CF00(&a, &b) <= 0.5f) {
            func_003C2880(vars->ring);
            func_003C2880(vars->cover);
            func_003C2880(vars->pointer);
            vars->ring = vars->next_ring;
            vars->cover = vars->next_cover;
            vars->pointer = vars->next_pointer;
            vars->next_ring = 0;
            vars->next_cover = 0;
            vars->next_pointer = 0;
            vars->round_frames = 0;
            vars->hits = 0;
            func_L03_003AE810((u8 *)moby);
            func_L03_003AE480(1);
            func_L01_004450F0((u8 *)moby, 4, -1);
            break;
        }
        vec_sub_ab(&d, &b, &a);
        func_0038CF68(&d, &d, D_L03_001DE5DC * (1.0f / 60.0f * 1.2f));
        func_0038CF68(&e, &d, (D_L03_001DE5DC + 2.0f) * (1.0f / 60.0f * 1.2f));
        vec_add_ab(&vars->ring->pos, &vars->ring->pos, &e);
        vec_add_ab(&vars->next_ring->pos, &vars->next_ring->pos, &d);
        vec_add_ab(&vars->cover->pos, &vars->cover->pos, &e);
        vec_add_ab(&vars->next_cover->pos, &vars->next_cover->pos, &d);
        vec_add_ab(&vars->pointer->pos, &vars->pointer->pos, &e);
        vec_add_ab(&vars->next_pointer->pos, &vars->next_pointer->pos, &d);
        func_L03_003AD8C8(vars->pointer, vars->round_index - 1);
        func_L03_003AD8C8(vars->next_pointer, vars->round_index);
        func_L03_003AD580();
        break;
    }
    case 5: {
        s32 id;
        if (func_L01_004561B8(moby)) {
            func_003A52A0(8, 0, moby);
            func_L01_00456230(vars->cover, 1);
            func_L03_003ADC48();
            vars->round_index++;
            func_L03_003AE880(moby);
            if (vars->round_index >= vars->round_count) {
                id = moby->xB2;
                if (id & 1) {
                    if (((D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)] >> 4) & 7) != 7)
                        D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)] += 0x10;
                } else {
                    if ((D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)] & 7) != 7)
                        D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)] += 1;
                }
                func_L03_003ADA98((u8 *)moby);
                func_L01_004450F0((u8 *)moby, 6, -1);
            } else {
                if (vars->assist_on == 1) {
                    vars->assist_percent = 0;
                }
                func_L01_004450F0((u8 *)moby, 0x10, -1);
            }
            return;
        }
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
            func_L01_004450F0((u8 *)moby, 9, -1);
            break;
        }
        func_L03_003AD8C8(vars->pointer, vars->round_index);
        func_L03_003AD580();
        func_L03_003ADE98((u8 *)moby, 0x406040, 0x304030);
        break;
    }
    case 6: {
        if (func_L01_004561B8(moby)) {
            func_L03_003AE480(0);
            func_L03_003AD740(0);
        }
        func_003C2F58(vars->ring, 0x40, &a);
        *(vu0_q *)&b = *(vu0_q *)D_L03_001E24C0;
        if (func_0038CF00(&a, &b) <= 0.5f) {
            func_L01_004450F0((u8 *)moby, 9, -1);
        } else {
            vec_sub_ab(&c, &b, &a);
            func_0038CF68(&c, &c, (D_L03_001DE5DC + D_L03_001DE5DC) * (1.0f / 60.0f * 1.2f));
            vec_add_ab(&vars->ring->pos, &vars->ring->pos, &c);
            vec_add_ab(&vars->cover->pos, &vars->cover->pos, &c);
            vec_add_ab(&vars->pointer->pos, &vars->pointer->pos, &c);
            func_L03_003AD580();
        }
        func_L03_003ADE98((u8 *)moby, 0x406040, 0x304030);
        break;
    }
    case 19: {
        if (func_L01_004561B8(moby)) {
            func_L03_003AEA48((u8 *)moby);
        }
        func_003C2F58(vars->ring, 0x41, &b);
        func_L01_00404808(func_L03_003AEB30, moby);
        break;
    }
    case 7: {
        if (func_L01_004561B8(moby)) {
            func_003A52A0(9, 0, moby);
            func_L03_003AE4C0(1);
            if (vars->assist_on == 1) {
                vars->assist_percent += 10;
                if (vars->assist_percent > 50) {
                    vars->assist_percent = 50;
                } else if (vars->assist_percent < 0) {
                    vars->assist_percent = 0;
                }
            }
            if (D_001D545C == 3) {
                if (D_L03_001DE5C4 >= 3) {
                    func_L01_0041A5B0(0x10A9, 0xE6);
                    D_L03_001DF2D0[0] = 0.5f;
                    func_L03_003AE5F0(1);
                    D_L03_001DE5C4 = 0;
                } else if (D_L03_001DE5C0 >= 3) {
                    func_L01_0041A5B0(0x10A8, 0xE5);
                    D_L03_001DF2D0[0] = 0.5f;
                    func_L03_003AE5F0(1);
                    D_L03_001DE5C0 = 0;
                }
            }
        }
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
            func_L01_0041A6E0();
            func_L01_004450F0((u8 *)moby, 9, -1);
            break;
        }
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x40) {
            W_003AAD60 *w;
            func_L01_0041A6E0();
            func_L03_003AE5F0(0);
            D_L03_001DF2D0[0] = 0.0f;
            func_L03_003AD740(0);
            func_L03_003ADB80((u8 *)moby);
            w = vars->ring->x68;
            w->x8 = func_00382468(2);
            func_L01_004606A8(D_001D52FC);
            func_L03_003AE4C0(0);
            func_L01_004450F0((u8 *)moby, 8, -1);
            break;
        }
        func_L03_003AD8C8(vars->pointer, vars->round_index);
        func_L03_003AD580();
        func_L01_00404808(func_L03_003AEC58, moby);
        func_L03_003ADE98((u8 *)moby, 0x202060, 0x202040);
        break;
    }
    case 8: {
        if (func_L03_003AD098_003AAD60((u8 *)moby)) {
            func_003C4138(&vars->dim, 1.0f, D_L03_001DE600 * (1.0f / 60.0f * 1.2f));
            D_L03_001DF2D0[0] = vars->dim;
            if (1.0f <= vars->dim) {
                func_L03_003ADBC8((u8 *)moby);
                func_L01_004450F0((u8 *)moby, 3, -1);
            }
        }
        func_L03_003AD8C8(vars->pointer, vars->round_index);
        func_L03_003AD580();
        func_L03_003ADE98((u8 *)moby, 0x604040, 0x403030);
        break;
    }
    case 9: {
        s32 t;
        func_L03_003ADC00(moby);
        moby->x30 = 0x40;
        D_L03_001DF370 = vars->x58;
        D_L03_001DF374 = vars->x5C;
        D_L03_001DF364 = vars->x60;
        D_L03_001DF365 = vars->x61;
        D_L03_001DF366 = vars->x62;
        vars->round_index = 0;
        func_L03_003AE880(moby);
        func_L03_003AD740(1);
        func_L01_00504E38(0);
        func_003C2F58(moby, 0, &D_001A4BE0.pos);
        if (vars->sound_slot >= 0x34) {
            vars->sound_slot = -1;
        }
        t = vars->sound_slot;
        if (t != -1) {
            u8 *s = D_001A30B0 + t * 0x80;
            if (*(M_003AAD60 **)(s + 0xDC) == moby && s[0xD0] != 0) {
                func_003A4F28(t);
            }
        }
        vars->sound_slot = -1;
        func_003C2880(vars->ring);
        func_003C2880(vars->pointer);
        func_003C2880(vars->cover);
        D_L03_001DE5C4 = 0;
        D_001A4BE0.x25F8 = vars->x4C;
        D_L03_001DE5C0 = 0;
        func_L01_003F1740_003AAD60(moby);
        func_L01_0045F1E8(vars->x848, vars->x844);
        func_0013C1D0(0x4D);
        func_L01_004450F0((u8 *)moby, 0xB, -1);
        break;
    }
    case 11: {
        func_003A0F98(0, 0);
        func_L01_0047B420();
        func_L01_0047B990();
        func_L01_00479280();
        func_L01_004450F0((u8 *)moby, 1, -1);
        break;
    }
    case 13: {
        s32 r;
        D_001A4BE0.x238 = 0x25;
        if (func_L01_004561B8(moby)) {
            func_0038D000(&b, &D_L03_001DE610, moby->xC0);
            vec_add_ab(&b, &b, &moby->pos);
            func_L01_00511A40(&b, 0, func_0038DAB8(moby->xF8, 3.1415927f));
        }
        r = func_L01_00511A98();
        if (r == 2 && D_001A4BE0.x25C0[0x42] == D_001A4BE0.x25C0[0x43]) {
            T_003AAD60 *tab = D_L03_002C49C0;

            if (func_0039AC08(tab[D_001425C0.x14].x10) == 0) {
                func_0039AA38(tab[D_001425C0.x14].x10);
            }
            D_001A4BE0.x25F8 = 0x14;
            func_L01_0047B948();
            func_L01_004450F0((u8 *)moby, 0xE, -1);
            break;
        }
        if (moby->x96++ >= 0xFB) {
            func_L01_00504E38(0);
            D_001A4BE0.x25F8 = vars->x4C;
            func_L01_004450F0((u8 *)moby, 1, -1);
            break;
        }
        if (r == 0) {
            D_001A4BE0.x25F8 = vars->x4C;
            func_L01_004450F0((u8 *)moby, 1, -1);
        }
        break;
    }
    case 14: {
        D_001A4BE0.x238 = 0x25;
        if (func_L01_004561B8(moby)) {
            func_L01_00479200();
            func_L01_0047B948();
            func_L01_0047B3D8();
            func_L01_005003D0(0x74, 1);
            func_L01_0050FB40(0x4B, 0, 0.0f);
            vec_sub_ab(&b, D_L03_001E24C0, &D_001A4BE0.pos);
            func_0038D000(&b, &b, D_001A4BE0.x40);
            func_L01_003EB438(0, D_L03_001E24C0, D_L03_001E24C0, 3, 100, 0);
            func_003A52A0(0xC, 0, moby);
            vars->dim = 0.0f;
        }
        func_0038D000(&b, &D_L03_001DE610, moby->xC0);
        vec_add_ab(&b, &b, &moby->pos);
        vec_sub_ab(&D_001A4BE0.x100, &b, &D_001A4BE0.pos);
        D_001A4BE0.x100.z = 0.0f;
        func_003C4BB0(&D_001A4BE0.x100, 0.0125f * 1.2f);
        func_L01_00448690(D_001A4BE0.x98, 0, func_0038DAB8(moby->xF8, 3.1415927f), 0.020943953f);
        D_001A4BE0.x222 = 3;
        if (D_001A4BE0.xC08 & 2) {
            func_L01_0050FB40(0x4C, 0, 6.0f);
        }
        if (D_001A4BE0.x25C4 != 0x74) {
            func_L01_003EB5E0(0, 3);
            D_001A4BE0.x25F8 = vars->x4C;
            func_L01_004450F0((u8 *)moby, 1, -1);
        }
        func_0038D000(&a, &D_L03_001DE620, &D_001A4BE0);
        vec_add_ab(&a, &a, &D_001A4BE0.pos);
        qzero(&c);
        func_003C2F58(moby, 1, &d);
        c.z = func_0038D160(d.x - a.x, d.y - a.y);
        c.y = -func_0038D160(func_0038CF38(&a, &d), d.z - a.z);
        func_L01_003EB350(0, &a);
        func_L01_003EB3C0(0, &c);
        if (moby->x96++ >= 0x33) {
            func_L01_004450F0((u8 *)moby, 0xF, -1);
        }
        break;
    }
    case 15: {
        D_001A4BE0.x238 = 0x25;
        func_003C2F58(moby, 0, &b);
        if (D_001A4BE0.xC08 & 2) {
            func_L01_0050FB40(0x4C, 0, 0.0f);
        }
        if (func_L01_004561B8(moby)) {
            D_L03_001E28E4[0] = 0.017453292f;
            func_00382810(0, 0x21, 1, 0.017453292f, 0.005f, 0.2f, 0.0f);
        }
        D_001A4BE0.x222 = 3;
        if (moby->x96++ < 0x12) break;
        func_003C4138(&vars->dim, 1.0f, 0.14000001f);
        D_L03_001DF2D0[0] = vars->dim;
        if (moby->x96 < 0x22) break;
        D_L03_001E28E4[0] = 1.1100293f;
        func_00382810(0, 1, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
        func_L01_003EB5E0(0, 3);
        func_L01_004450F0((u8 *)moby, 2, -1);
        break;
    }
    case 3: {
        if (func_L01_004561B8(moby)) {
            vars->help_wait_frames = 0;
            if (D_001CCFD0.x76 != 6 && D_001CCFD0.x76 != 7) {
                D_001CCFD0.x76 = 5;
            }
            if (D_001CCFD0.x9E != 6 && D_001CCFD0.x9E != 7) {
                D_001CCFD0.x9E = 5;
            }
            func_L01_0041A6E0();
        }
        vars->ring->x34 &= 0xFF7F;
        vars->pointer->x34 &= 0xFF7F;
        func_L03_003ADE98((u8 *)moby, 0x604040, 0x403030);
        func_L03_003AD8C8(vars->pointer, vars->round_index);
        func_L03_003AD580();
        func_003C4138(&vars->dim, 0.0f, D_L03_001DE600 * (1.0f / 60.0f * 1.2f));
        D_L03_001DF2D0[0] = vars->dim;
        if (vars->dim == 0.0f) {
            if (D_001D545C == 3 && D_001A7E18.xE04 == 0 && D_00143954[0] != 0) {
                if (func_L01_0041A5B0(0x15D6, 0x12B)) {
                    if (D_001A7E18.x10608 == 0) {
                        D_001A7E18.x10608 = 1;
                    }
                    func_L03_003AE5F0(1);
                    func_L01_004450F0((u8 *)moby, 0x11, -1);
                } else if (++vars->help_wait_frames >= 0x1A) {
                    func_L01_004450F0((u8 *)moby, 4, -1);
                }
            } else {
                func_L01_004450F0((u8 *)moby, 4, -1);
            }
        }
        break;
    }
    case 17: {
        if ((D_L03_002E52F0.x0 == 0 && D_L03_002E52F0.x24 == -1)
            || (*(unsigned long *)(D_001D52FC + 0x1A0) & 0xF000000000)) {
            func_L01_0041A6E0();
            func_L01_004606A8(D_001D52FC);
            func_L03_003AE5F0(0);
            D_L03_001DF2D0[0] = 0.0f;
            func_L01_004450F0((u8 *)moby, 4, -1);
        }
        break;
    }
    case 2: {
        if (func_003A0EC0(7, 1, moby, 4, 0) == 0) {
            moby->x30 = 0xFF;
            moby->x34 &= 0xFF7F;
            vars->ring = (M_003AAD60 *)func_L03_003AC868((u8 *)moby, D_L03_001DE5D4);
            vars->cover = (M_003AAD60 *)func_L03_003ACAD0((u8 *)moby, (u8 *)vars->ring);
            vars->aim_joint = 0x20;
            vars->pointer = (M_003AAD60 *)func_L03_003AC998((u8 *)moby, vars->ring, 0x20);
            vars->x58 = D_L03_001DF370;
            vars->x5C = D_L03_001DF374;
            D_L03_001DF370 = 100.0f;
            D_L03_001DF374 = 255.0f;
            vars->x60 = D_L03_001DF364;
            vars->x61 = D_L03_001DF365;
            vars->x62 = D_L03_001DF366;
            D_L03_001DF364 = 0x3C;
            D_L03_001DF365 = 0x3F;
            D_L03_001DF366 = 0x41;
            func_L03_003ADF58((u8 *)moby);
            vars->x848 = D_001CCFD0.x3C == -1 ? D_001CCFD0.x48 : D_001CCFD0.x3C;
            func_L01_0045F1E8(vars->x840, vars->x844);
            func_0013C1A0(0x4D);
            func_L01_004450F0((u8 *)moby, 3, -1);
        } else {
            D_L03_001DF2D0[0] = 0.0f;
            func_L01_004450F0((u8 *)moby, 1, -1);
        }
        break;
    }
    case 18: {
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x800) {
            func_L03_003ADDA0((u8 *)moby);
        }
        break;
    }
    case 10: {
        M_003AAD60 *m;
        if (func_L01_004561B8(moby)) {
            vars->tuning_panel = (M_003AAD60 *)func_L03_00348B88(moby);
            func_L03_00348C18(vars->tuning_panel, &vars->seed, D_L03_001DE630, 0, 1, 1000000);
            func_L03_00348C18(vars->tuning_panel, &vars->round_count, D_L03_001DE640, 0, 1, 4);
            for (i = 0; i < 4; i++) {
                s32 *p = &vars->rec[i].interval;
                func_L03_00348C18(vars->tuning_panel, p, D_L03_001DE650, 4, *p, *p);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].speed, D_L03_001DE668, 1, 1, 4);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].seed_offset, D_L03_001DE678, 0, -1, 1000000);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].interval, D_L03_001DE688, 0, 1, 1000);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].pickup_percent, D_L03_001DE698, 2, 0, 100);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].hazard_percent, D_L03_001DE6A8, 2, 10, 100);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].blocker_percent, D_L03_001DE6B8, 2, 0, 100);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].ramp_mode, D_L03_001DE6C8, 2, 0, 1);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].max_per_wave, D_L03_001DE6D8, 2, 1, 8);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].min_per_wave, D_L03_001DE6E8, 2, 0, 7);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].hits_needed, D_L03_001DE6F8, 2, 0, 100);
                func_L03_00348C18(vars->tuning_panel, &vars->rec[i].ramp_period, D_L03_001DE708, 0, 0, 1000);
            }
        }
        func_L01_00452560(0, 1, 0, 1, 0, 0, 0);
        m = vars->tuning_panel;
        if (m == 0 || m->xAA != 0x118A || m->x20 == 0xFE || m->x20 == 0xFD) {
            func_L01_004450F0((u8 *)moby, 1, -1);
        }
        break;
    }
    }
    vars->xD0 = (D_L03_001DF4C0 % 359) * 0.017453292f;
    func_L01_0044E850(moby, vars->x70, 3, 0.036f * 1.2f, 0.36f * 1.2f);
    if (moby->x31 != 0) {
        s32 period = 100;
        k = D_L03_001DF4C0 % period;
        moby->x78 = func_L03_0043F5D0(0x404040, 0x202020, k * 6.2831855f / period - 3.1415927f);
    }
    moby->x96++;
}
/* localdecomp:end func_L03_003AAD60 */

/* localdecomp:start func_L03_003AC868 */
extern u8 *func_003C24B0(s32, s32);
extern void func_0038D308(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C6F90(void *, s32, s32, s32, s32);
extern void func_003C7C38(void *);
extern u8 D_L03_001E24C0[];
__asm__(".extern D_L03_001DE5E0, 8");
extern u8 D_L03_001DE5E0[8];
__asm__(".extern D_L03_001DE5F0, 8");
extern u8 D_L03_001DE5F0[8];
extern u8 D_L03_001F02C0[];

/* Spawns the minigame's ring (class 0x1C01) at the fixed point D_L03_001E24C0, moved along its
   own axis by the given distance, sets up its turn state and two light records, and returns it
   (0 if no moby is free). */
u8 *func_L03_003AC868(u8 *owner, f32 distance) {
    u8 *ring = func_003C24B0(0x1C01, 0x80);
    u8 *ring_vars;
    vu0_v4 offset;
    u8 *matrix;
    if (ring != 0) {
        ring[0x30] = 0xFF;
        *(s16 *)(ring + 0x32) = 0xFF;
        ring[0x31] = 1;
        ring_vars = *(u8 **)(ring + 0x68);
        matrix = ring + 0xC0;
        *(long *)(ring + 0x38) = *(long *)(owner + 0x38);
        *(vu0_q *)(ring + 0x10) = *(vu0_q *)(D_L03_001E24C0 + 0x00);
        *(vu0_q *)(ring + 0xF0) = *(vu0_q *)(D_L03_001E24C0 + 0x10);
        *(s32 *)(ring + 0xF0) = 0;
        *(f32 *)(ring_vars + 4) = *(f32 *)(ring_vars + 0) = *(f32 *)(ring + 0xF0);
        *(s32 *)(ring_vars + 8) = 4;
        func_0038D308(matrix, ring + 0xF0);
        func_0038CF68(&offset, matrix, distance);
        vec_add_ba(ring + 0x10, &offset, ring + 0x10);
        *(vu0_q *)(D_L03_001F02C0 + 0x10) = *(vu0_q *)D_L03_001DE5E0;
        qzero(D_L03_001F02C0 + 0x30);
        *(vu0_q *)(D_L03_001F02C0 + 0x00) = *(vu0_q *)D_L03_001DE5F0;
        qzero(D_L03_001F02C0 + 0x20);
        func_003C6F90(ring, 0x604040, 0xE, 0xE, 0xE);
        *(u16 *)(ring + 0x34) &= 0xFF7F;
        func_003C7C38(ring);
    }
    return ring;
}
/* localdecomp:end func_L03_003AC868 */

/* localdecomp:start func_L03_003AC998 */
extern u8 *func_003C24B0(s32, s32);
extern void func_0038D308(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C6F90(void *, s32, s32, s32, s32);
extern void func_003C7C38(void *);
extern u8 D_L03_001E24C0[];

/* Spawns the ring's pointer moby (class 0x1C40), places it three quarters of the way from the
   ring joint 32 below the given one to the given joint, and returns it. */
u8 *func_L03_003AC998(u8 *owner, void *ring, s32 joint) {
    u8 *pointer = func_003C24B0(0x1C40, 0x80);
    vu0_v4 inner;
    vu0_v4 outer;
    vu0_v4 offset;
    if (pointer != 0) {
        if (ring != 0) {
            func_003C2F58(ring, 0x20, pointer + 0x10);
        }
        *(vu0_q *)(pointer + 0xF0) = *(vu0_q *)(D_L03_001E24C0 + 0x10);
        func_0038D308(pointer + 0xC0, pointer + 0xF0);
        pointer[0x30] = 0xFF;
        *(s16 *)(pointer + 0x32) = 0xFF;
        pointer[0x31] = 1;
        *(u8 **)(pointer + 0xB8) = owner;
        *(long *)(pointer + 0x38) = *(long *)(owner + 0x38);
        *(u16 *)(pointer + 0x34) &= 0xFF7F;
        func_003C6F90(pointer, 0x505050, 0xE, 0xE, 0xE);
        func_003C2F58(ring, joint - 0x20, &inner);
        func_003C2F58(ring, joint, &outer);
        vec_sub_ba(&offset, &outer, &inner);
        func_0038CF68(&offset, &offset, 0.75f);
        vec_add_ab(pointer + 0x10, pointer + 0x10, &offset);
        func_003C7C38(pointer);
    }
    return pointer;
}
/* localdecomp:end func_L03_003AC998 */

/* localdecomp:start func_L03_003ACAD0 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern void func_0038D308(void *, void *);

/* Spawns the cover moby (class 0x1C4F) on top of the ring, with the ring's position and
   rotation, and remembers the ring in its pvars. */
u8 *func_L03_003ACAD0(u8 *owner, u8 *ring) {
    u8 *cover = func_003C24B0(0x1C4F, 0x80);
    if (cover != 0) {
        *(u8 **)(cover + 0xB8) = owner;
        cover[0x30] = 0xFF;
        *(s16 *)(cover + 0x32) = 0xFF;
        cover[0x31] = 1;
        cover[0x20] = 0;
        *(long *)(cover + 0x38) = *(long *)(ring + 0x38);
        *(u8 **)(*(u8 **)(cover + 0x68) + 0x20) = ring;
        *(u128_t *)(cover + 0x10) = *(u128_t *)(ring + 0x10);
        *(u128_t *)(cover + 0xF0) = *(u128_t *)(ring + 0xF0);
        func_0038D308(cover + 0xC0, cover + 0xF0);
    }
    return cover;
}
/* localdecomp:end func_L03_003ACAD0 */

/* localdecomp:start func_L03_003ACB68 */
extern s32 func_L01_004606E8_003ACB68(s32, s32, s32, s32);
extern void func_L01_004AAC98_003ACB68(s32, s32, s32, s32);
extern void func_L03_003B8DF8_003ACB68(u8 *, s32, f32);
extern void func_L03_003B9688_003ACB68(u8 *, s32, f32);
extern void func_L01_004606A8_003ACB68(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern u8 D_1A30B0[];
extern u8 *D_001D52FC;
__asm__(".extern D_L03_001DE608_003ACB68, 4");
extern f32 D_L03_001DE608_003ACB68;
__asm__(".extern D_L03_001DE60C_003ACB68, 4");
extern f32 D_L03_001DE60C_003ACB68;

static inline void sel_sound(s32 *s, u8 *a0, s32 dir) {
    s32 h = s[6];
    u8 *e;
    if (h == -1 || (e = D_1A30B0 + h * 0x80, *(u8 **)(e + 0xDC) != a0) || e[0xD0] == 0) {
        s[6] = func_003A52A0(dir, 4, a0);
    }
}

/* Reads the pad during a round: fires a shot (circle or cross) or the grabber (square) down the
   aimed lane, and turns the ring by one, two or four lanes from the stick or the d-pad and
   shoulder buttons, keeping the turning sound playing. */
void func_L03_003ACB68(u8 *moby) {
    s32 *vars = *(s32 **)(moby + 0x68);
    u8 *pad;
    s32 *ring_vars;
    f32 stick_x;
    s32 flags;
    s32 slot;

    if (func_L01_004606E8_003ACB68(0x60, 0x3C, 0, 0)) {
        func_L01_004AAC98_003ACB68(3, 0, vars[0], 0x1AE0);
        func_L03_003B8DF8_003ACB68(moby, vars[1], D_L03_001DE608_003ACB68);
        func_L01_004606A8_003ACB68((s32)D_001D52FC);
    } else if (func_L01_004606E8_003ACB68(0x80, 0x3C, 0, 0)) {
        func_L01_004AAC98_003ACB68(5, 0, vars[0], 0x1AE0);
        func_L03_003B9688_003ACB68(moby, vars[1], D_L03_001DE60C_003ACB68);
        func_L01_004606A8_003ACB68((s32)D_001D52FC);
    }
    pad = D_001D52FC;
    ring_vars = *(s32 **)(vars[0] + 0x68);
    stick_x = *(f32 *)(pad + 0x148);
    if (*(s32 *)(pad + 0x1D8) != 0) {
        /* vars[1] is the aimed lane's joint, 0x20 to 0x3C in steps of 4; each lane is 45
           degrees. */
        if (stick_x < -0.699999988f) {
            sel_sound(vars, moby, 0);
            vars[1] += 4;
            if (vars[1] >= 0x40) vars[1] -= 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 1;
        } else if (0.699999988f < stick_x) {
            sel_sound(vars, moby, 1);
            vars[1] -= 4;
            if (vars[1] < 0x20) vars[1] += 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 0;
        }
    } else {
        flags = *(s32 *)(pad + 0x1A0);
        if (flags & 0x2000) {
            sel_sound(vars, moby, 1);
            vars[1] -= 4;
            if (vars[1] < 0x20) vars[1] += 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 0;
        } else if (flags & 0x8000) {
            sel_sound(vars, moby, 0);
            vars[1] += 4;
            if (vars[1] >= 0x40) vars[1] -= 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 1;
        } else if (flags & 8) {
            sel_sound(vars, moby, 1);
            vars[1] -= 0x10;
            if (vars[1] < 0x20) vars[1] += 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 2;
        } else if (flags & 4) {
            sel_sound(vars, moby, 0);
            vars[1] += 0x10;
            if (vars[1] >= 0x40) vars[1] -= 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 3;
        } else {
            if (vars[6] >= 0x34) vars[6] = -1;
            slot = vars[6];
            if (slot != -1) {
                u8 *e = D_1A30B0 + slot * 0x80;
                if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                    func_003A4F28(slot);
                }
            }
            vars[6] = -1;
        }
    }
}
/* localdecomp:end func_L03_003ACB68 */

/* localdecomp:start func_L03_003AD030 */
/* Adds two angles in degrees and wraps the sum by one turn. */
f32 func_L03_003AD030(f32 angle, f32 step) {
    angle = angle + step;
    if (angle < 0.0f) {
        angle += 360.0f;
    } else if (359.0f < angle) {
        angle -= 360.0f;
    }
    return angle;
}
/* localdecomp:end func_L03_003AD030 */

/* localdecomp:start func_L03_003AD098 */
typedef struct B_003AD098 {
    u8 pad0[0xC0];
    u8 xC0[0x30];
    f32 fF0;
} B_003AD098;

typedef struct A_003AD098 {
    B_003AD098 *x0;
    u8 pad4[0x14];
    s32 x18;
    void *x1C;
    u8 pad20[0x48 - 0x20];
    f32 f48;
    u8 pad4C[0x150 - 0x4C];
    f32 f150;
    u8 pad154[0x1D0 - 0x154];
    f32 f1D0;
} A_003AD098;

typedef struct C_003AD098 {
    f32 f0;
    f32 f4;
    s32 x8;
} C_003AD098;

typedef struct G_003AD098 {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xDC - 0xD1];
    void *xDC;
} G_003AD098;

typedef struct O_003AD098 {
    u8 pad0[0x68];
    A_003AD098 *x68;
} O_003AD098;

extern u8 D_1A30B0[];
extern f32 D_L03_001DE5C8_003AD098;
__asm__(".extern D_L03_001DE5C8_003AD098, 4");
extern f32 func_L03_003AD030_003AD098(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_0044E850_003AD098(void *, void *, s32, f32, f32);
extern void func_0038D308(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);

/* Steps the ring's turn toward its target angle (the mode picks direction and single or double
   speed), spinning the pointer's two joint layers with it. Returns 1 and plays a sound on
   arrival. */
s32 func_L03_003AD098(O_003AD098 *moby) {
    A_003AD098 *vars = moby->x68;
    C_003AD098 *ring_vars = *(C_003AD098 **)((u8 *)vars->x0 + 0x68);

    switch (ring_vars->x8) {
    case 0:
        if (vars->x18 == -1 || ((G_003AD098 *)(D_1A30B0 + (vars->x18 << 7)))->xDC != moby || ((G_003AD098 *)(D_1A30B0 + (vars->x18 << 7)))->bD0 == 0) {
            vars->x18 = func_003A52A0(1, 4, moby);
        }
        vars->f48 = func_L03_003AD030_003AD098(vars->f48, 10.0f) ;
        vars->f150 = func_0038DAB8(0.0f, vars->f48 * 0.017453292f);
        func_L01_0044E850_003AD098(vars->x1C, (u8 *)vars + 0xF0, 0, 2.88f, 2.88f);
        vars->f1D0 = func_0038DAB8(0.0f, vars->f48 * 0.017453292f);
        func_L01_0044E850_003AD098(vars->x1C, (u8 *)vars + 0x170, 1, 2.88f, 2.88f);
        ring_vars->f4 = func_L03_003AD030_003AD098(ring_vars->f4, -D_L03_001DE5C8_003AD098);
        break;
    case 1:
        if (vars->x18 == -1 || ((G_003AD098 *)(D_1A30B0 + (vars->x18 << 7)))->xDC != moby || ((G_003AD098 *)(D_1A30B0 + (vars->x18 << 7)))->bD0 == 0) {
            vars->x18 = func_003A52A0(0, 4, moby);
        }
        vars->f48 = func_L03_003AD030_003AD098(vars->f48, -10.0f) ;
        vars->f150 = func_0038DAB8(0.0f, vars->f48 * 0.017453292f);
        func_L01_0044E850_003AD098(vars->x1C, (u8 *)vars + 0xF0, 0, 2.88f, 2.88f);
        vars->f1D0 = func_0038DAB8(0.0f, vars->f48 * 0.017453292f);
        func_L01_0044E850_003AD098(vars->x1C, (u8 *)vars + 0x170, 1, 2.88f, 2.88f);
        ring_vars->f4 = func_L03_003AD030_003AD098(ring_vars->f4, D_L03_001DE5C8_003AD098);
        break;
    case 2:
        if (vars->x18 == -1 || ((G_003AD098 *)(D_1A30B0 + (vars->x18 << 7)))->xDC != moby || ((G_003AD098 *)(D_1A30B0 + (vars->x18 << 7)))->bD0 == 0) {
            vars->x18 = func_003A52A0(1, 4, moby);
        }
        vars->f48 = func_L03_003AD030_003AD098(vars->f48, 20.0f) ;
        vars->f150 = func_0038DAB8(0.0f, vars->f48 * 0.017453292f);
        func_L01_0044E850_003AD098(vars->x1C, (u8 *)vars + 0xF0, 0, 2.88f, 2.88f);
        vars->f1D0 = func_0038DAB8(0.0f, vars->f48 * 0.017453292f);
        func_L01_0044E850_003AD098(vars->x1C, (u8 *)vars + 0x170, 1, 2.88f, 2.88f);
        ring_vars->f4 = func_L03_003AD030_003AD098(ring_vars->f4, -D_L03_001DE5C8_003AD098 * 2.0f);
        break;
    case 3:
        if (vars->x18 == -1 || ((G_003AD098 *)(D_1A30B0 + (vars->x18 << 7)))->xDC != moby || ((G_003AD098 *)(D_1A30B0 + (vars->x18 << 7)))->bD0 == 0) {
            vars->x18 = func_003A52A0(0, 4, moby);
        }
        vars->f48 = func_L03_003AD030_003AD098(vars->f48, -20.0f) ;
        vars->f150 = func_0038DAB8(0.0f, vars->f48 * 0.017453292f);
        func_L01_0044E850_003AD098(vars->x1C, (u8 *)vars + 0xF0, 0, 2.88f, 2.88f);
        vars->f1D0 = func_0038DAB8(0.0f, vars->f48 * 0.017453292f);
        func_L01_0044E850_003AD098(vars->x1C, (u8 *)vars + 0x170, 1, 2.88f, 2.88f);
        ring_vars->f4 = func_L03_003AD030_003AD098(ring_vars->f4, D_L03_001DE5C8_003AD098 * 2.0f);
        break;
    default:
        break;
    }
    vars->x0->fF0 = func_0038DAB8(0.0f, ring_vars->f4 * 0.017453292f);
    func_0038D308((u8 *)vars->x0 + 0xC0, (u8 *)vars->x0 + 0xF0);
    if (ring_vars->f4 == ring_vars->f0) {
        ring_vars->x8 = 4;
        func_003A52A0(2, 0, moby);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L03_003AD098 */

/* localdecomp:start func_L03_003AD510 */
extern void func_L03_003ADC48(void);
extern void func_L01_004450F0(u8 *o, s32 a, s32 b);

/* Fails the round: unless the hit target is already met, stops all projectiles and puts the
   controller (class 0x1AE0) into state 7. Returns 1 if it did. */
s32 func_L03_003AD510(u8 *moby) {
    u8 *vars;
    if (*(s16 *)(moby + 170) != 6880) {
        return 0;
    }
    vars = *(u8 **)(moby + 104);
    if (*(s32 *)(vars + 80) >= vars[*(s32 *)(vars + 44) * 32 + 522]) {
        return 0;
    }
    func_L03_003ADC48();
    func_L01_004450F0(moby, 7, -1);
    return 1;
}
/* localdecomp:end func_L03_003AD510 */

/* localdecomp:start func_L03_003AD580 */
extern void func_003C7C38(void *);
extern u8 *D_L03_001DF9A0;
extern u8 *D_L03_001DF9A4;
typedef struct { void (*a)(void); void (*b)(void); } Cb_3AD580;
typedef struct { u8 pad[0x24E10]; Cb_3AD580 cb[3]; } G_3AD580;
extern G_3AD580 *D_001D67C8;

/* Calls the update function of every live minigame moby, followed by func_003C7C38 when the moby
   has a class, then calls the three callback pairs held at +0x24E10 of D_001D67C8. */
void func_L03_003AD580(void) {
    u8 *moby;
    s32 i;
    u16 class_id;
    for (moby = D_L03_001DF9A0; moby <= D_L03_001DF9A4; moby += 0x100) {
        if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFF) {
            class_id = *(u16 *)(moby + 0xAA);
            if ((u32)(class_id - 0x1C04) < 3 || (s16)class_id == 0x1C16 || (s16)class_id == 0x1C19 || (s16)class_id == 0x1C01 || (s16)class_id == 0x1C40 || (s16)class_id == 0x1C3F || (s16)class_id == 0x1C3E || (s16)class_id == 0x1C4F) {
                (*(void (**)(u8 *))(moby + 0x64))(moby);
                if (*(s32 *)(moby + 0x24) != 0) {
                    func_003C7C38(moby);
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_001D67C8->cb[i].a != 0) {
            (&D_001D67C8->cb[i])->a();
        }
        if (D_001D67C8->cb[i].b != 0) {
            (&D_001D67C8->cb[i])->b();
        }
    }
}
/* localdecomp:end func_L03_003AD580 */

/* localdecomp:start func_L03_003AD740 */
extern u8 *D_L03_001DF9A0_003AD740;
extern u8 *D_L03_001DF9A4_003AD740;
extern void func_003C2880(void *);

/* Clears the minigame's mobys: removes the projectiles and shots, sets grabbers to state 1 and
   keeps the ring, pointer and cover pieces; class 0x1C3E is removed only when the argument is 1. */
void func_L03_003AD740(s32 remove_segments) {
    u8 *moby;
    for (moby = D_L03_001DF9A0_003AD740; moby <= D_L03_001DF9A4_003AD740; moby += 0x100) {
        if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFF) {
            if (*(s16 *)(moby + 0xAA) == 0x1C04 || *(s16 *)(moby + 0xAA) == 0x1C05 || *(s16 *)(moby + 0xAA) == 0x1C06 || *(s16 *)(moby + 0xAA) == 0x1C16 || *(s16 *)(moby + 0xAA) == 0x1C19 || *(s16 *)(moby + 0xAA) == 0x1C01 || *(s16 *)(moby + 0xAA) == 0x1C40 || *(s16 *)(moby + 0xAA) == 0x1C3F || *(s16 *)(moby + 0xAA) == 0x1C3E || *(s16 *)(moby + 0xAA) == 0x1C4F) {
                if (*(s16 *)(moby + 0xAA) == 0x1C19) {
                    moby[0x20] = 1;
                } else if (*(s16 *)(moby + 0xAA) != 0x1C01 && *(s16 *)(moby + 0xAA) != 0x1C40 && *(s16 *)(moby + 0xAA) != 0x1C3F && *(s16 *)(moby + 0xAA) != 0x1C4F && (*(s16 *)(moby + 0xAA) != 0x1C3E || remove_segments == 1)) {
                    func_003C2880(moby);
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003AD740 */
