#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x30];
    u8 v30[0x0E];
    u8 b3E;
    u8 p3F[0x5E - 0x3F];
    u8 b5E;
    u8 b5F;
    u8 p60[0x160 - 0x60];
    u8 v160[0x304 - 0x160];
    s32 i304;
    f32 f308;
} S_Vars3A1638;
typedef struct {
    u8 p0[0x20]; u8 state;
    u8 p21[0x68 - 0x21]; S_Vars3A1638 *vars;
} S_Moby3A1638;
typedef struct {
    u8 pad0[16];
    u8 pos[33];
    u8 b49;
    u8 pad32[61];
    u8 b111;
    u8 pad70[38];
    u16 h150;
} Moby_3A1DD8;

/* declared by functions of L08_003A16C8.c, which this file was cut from */
extern s32 func_L08_003A34C8(S_Moby3A1638 *);
extern void func_L08_003A37A0(S_Moby3A1638 *);

/* localdecomp:start func_L08_003A34C8 */
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 p20[4]; u8 *p24; u8 p28[4]; f32 f2C; u8 p30[4]; u16 h34; u8 p36[0xD]; u8 b43; u8 p44[0x24]; u8 *p68;
    u8 p6C[0x2C]; s32 w98; u8 p9C[0x16]; u16 hB2;
} M_003A34C8;
typedef struct {
    u8 p0[0x30]; f32 f30; s16 h34; u8 p36[3]; u8 b39; u8 p3A[4]; u8 b3E; u8 b3F; f32 f40;
    u8 p44[0x14]; u8 b58; u8 p59; u8 b5A; u8 p5B[9]; u8 b64; u8 p65[0xB]; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80;
    u8 p84[0x18]; f32 f9C; f32 fA0; u8 pA4[0xCC]; u8 b170; u8 b171; u8 p172[4]; u8 b176; u8 p177[0x19];
    f32 f190; f32 f194; u8 p198[4]; f32 f19C; u8 p1A0[8]; u8 b1A8;
    u8 p1A9[0x2E]; u8 b1D7; u8 b1D8; u8 b1D9; u8 b1DA; u8 b1DB; u8 p1DC[0x3C]; s32 w218;
    u8 p21C[0xA4]; vu0_v4 v2C0; u8 p2D0[0x10]; s32 w2E0; u8 p2E4[0x14]; s32 w2F8; u8 p2FC[0x24];
    s32 w320; s32 w324;
} P_003A34C8;
typedef struct { u8 pad[0x464]; u8 spent[1]; } S_003A34C8;
extern S_003A34C8 D_L08_00235280;
extern u8 D_001BBE90[];
extern s32 D_001D545C;
extern u8 *D_L08_001DF21C;
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_004443E8(u8 *, s32, s32);
extern void func_003C2880(u8 *);

/* Sets up this enemy's damage record, walking limits and animation; one with a linked moby
   starts hidden. Returns 1 if it was already killed (after removing the linked mobys), else 0
   after saving its starting position. */
s32 func_L08_003A34C8(S_Moby3A1638 *self) {
    M_003A34C8 *moby = (M_003A34C8 *)self;
    P_003A34C8 *pvars = (P_003A34C8 *)moby->p68;
    s32 id;
    s32 b;

    pvars->b170 = 10;
    pvars->b1A8 = 2;
    pvars->b171 = 7;
    pvars->b176 = 7;
    pvars->f19C = 0.15f;
    pvars->b1D7 = 1;
    pvars->b1DB = 0xFF;
    pvars->f190 = 0.5f;
    pvars->f194 = 0.5f;
    pvars->b1D8 = 0;
    pvars->b1D9 = 0;
    pvars->b1DA = 0;
    pvars->w218 = 1;
    moby->f2C = *(f32 *)(moby->p24 + 0x24) * 1.25f;
    pvars->f70 = 2.6f;
    pvars->f74 = 0.5f;
    pvars->f78 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->f80 = 0.7853982f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    func_L01_0045BD78(moby, 0.016f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->h34 == 0) {
        pvars->h34 = 20;
        pvars->f30 = 20.0f;
    }
    pvars->f40 = 2.0f;
    pvars->b39 = 1;
    pvars->b3F = 0;
    pvars->b64 = 0;
    pvars->b3E = 1;
    func_L01_004450F0(moby, 1, 0);
    if (moby->b43 != 1) func_003C3A10(moby, 1, 0, 8);
    if (pvars->w2E0 != -1 || pvars->w2F8 != -1) {
        func_L01_004450F0(moby, 11, 3);
        moby->w98 = 0;
        moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    }
    /* Killed earlier: either its UID is flagged as gone or its kill count for this level is
       above zero. */
    id = moby->hB2;
    if (D_L08_00235280.spent[(s16)id] || (b = D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)], (id & 1) ? (b >> 4) & 7 : b & 7)) {
        if (pvars->w2E0 != -1) {
            u8 *linked = D_L08_001DF21C + (pvars->w2E0 << 8);
            func_L01_004443E8(linked, 0, 3);
            func_003C2880(linked);
        }
        if (pvars->w2F8 != -1) {
            u8 *linked = D_L08_001DF21C + (pvars->w2F8 << 8);
            func_L01_004443E8(linked, 0, 3);
            func_003C2880(linked);
        }
        return 1;
    }
    pvars->v2C0 = moby->pos;
    pvars->w320 = 0;
    pvars->w324 = 0;
    return 0;
}
/* localdecomp:end func_L08_003A34C8 */

/* localdecomp:start func_L08_003A37A0 */
extern u8 D_L08_001D66B0[8];
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_00451FE0(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32,
                              s32, s32, s32, s32, f32, f32, s32, s32);

/* Death routine of this enemy: the first time, spawns a moby of class 0x8C4 and adds to the
   UID's kill count; then breaks up and removes the two linked mobys and reports the kill. */
void func_L08_003A37A0(S_Moby3A1638 *self) {
    u8 *moby = (u8 *)self;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *spawned;
    s32 uid;
    s32 uid_again;
    s32 kill_count;

    uid = *(u16 *)(moby + 0xB2);
    if (D_L08_00235280.spent[(s16)uid] == 0) {
        kill_count = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)];
        if (uid & 1)
            kill_count = (kill_count >> 4) & 7;
        else
            kill_count = kill_count & 7;
        if (kill_count == 0) {
            spawned = func_003C24B0(0x8C4, 0x80);
            func_L01_00456160(spawned, moby);
            *(f32 *)(spawned + 0x18) += 1.5f;
            *(f32 *)(spawned + 0x2C) = *(f32 *)(*(u8 **)(spawned + 0x24) + 0x24) * 0.5f;
            uid_again = *(u16 *)(moby + 0xB2);
            if (uid_again & 1) {
                if (((D_001BBE90[((s16)uid_again >> 1) + (D_001D545C << 10)] >> 4) & 7) != 7)
                    D_001BBE90[((s16)uid_again >> 1) + (D_001D545C << 10)] += 0x10;
            } else {
                if ((D_001BBE90[((s16)uid_again >> 1) + (D_001D545C << 10)] & 7) != 7)
                    D_001BBE90[((s16)uid_again >> 1) + (D_001D545C << 10)] += 1;
            }
        }
    }
    if (*(s32 *)(pvars + 0x2E0) != -1) {
        u8 *m = D_L08_001DF21C + (*(s32 *)(pvars + 0x2E0) << 8);
        func_L01_00451FE0(m, 0x4FFF, D_L08_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                          -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        func_L01_00451FE0(m, 0x4FFF, D_L08_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                          -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        func_L01_004443E8(m, 0, 3);
        func_003C2880(m);
        *(s32 *)(pvars + 0x2E0) = -1;
    }
    if (*(s32 *)(pvars + 0x2F8) != -1) {
        u8 *m = D_L08_001DF21C + (*(s32 *)(pvars + 0x2F8) << 8);
        func_L01_00451FE0(m, 0x4FFF, D_L08_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                          -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        func_L01_00451FE0(m, 0x4FFF, D_L08_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                          -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        func_L01_004443E8(m, 0, 3);
        func_003C2880(m);
        *(s32 *)(pvars + 0x2F8) = -1;
    }
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L08_003A37A0 */
