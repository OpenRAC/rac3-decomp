/* NTSC-U counterpart of func_L30_00357570 (src/levels/shared/L30_00357570.c). */
#include "common.h"

/* localdecomp:start func_L30_00356468 */
typedef struct State_00357570 {
    u8 pad0[0xD0];
    f32 ratio;
    s32 waiting;
    s32 timer, timer2;
    s32 e0, score;
    u8 padE8[0x50];
    void *buffer;
    s32 countdown;
} State_00357570;
typedef struct Moby_00357570 {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x47];
    State_00357570 *data;
    u8 pad6C[0x28];
    u8 mode;
} Moby_00357570;
typedef struct Save_00357570 {
    u8 pad0[0x60];
    s32 a,b,c,d;
    u16 time, value;
    u8 e,f,g;
} Save_00357570;
typedef struct Stats_00357570 {
    u8 pad0[0x84];
    f32 value;
    u8 pad88[0x1A8C];
    s32 score, time, code;
} Stats_00357570;
extern s32 D_001D545C;
extern s32 D_L30_001E1428_00356468;
__asm__(".extern D_L30_001E1428_00356468, 16");
__asm__(".extern D_L30_001DDB14_00356468, 4");
__asm__(".extern D_L30_001DDAF8, 4");
__asm__(".extern D_L30_001DDB1C_00356468, 4");
extern s32 D_001A66D8[];
extern u8 D_001426E0[];
extern Save_00357570 D_00142660;
extern u8 D_001A71D2[];
extern s32 D_L30_001DDB14_00356468, D_L30_001DDAF8, D_L30_001DDB1C_00356468;
#include "vu0.h"
extern u8 D_L30_001E2240_00356468[];
__asm__(".extern D_L30_001E1440_00356468, 16");
extern vu0_v4 D_L30_001E1440_00356468 __attribute__((section(".sdata")));
extern Stats_00357570 D_001A4BE0;
extern s32 D_L30_002E47B4[];
void func_L30_00356468(Moby_00357570 *m) {
    State_00357570 *d = m->data;
    u32 v;
    s32 n;
    s32 slot;
    void func_L30_0035A650(Moby_00357570 *);
    void func_L30_00357150(Moby_00357570 *);
    void func_L30_00357108(Moby_00357570 *);
    void func_L01_003EA088(Moby_00357570 *);
    void func_L01_003EC6F8(Moby_00357570 *);
    void func_L01_003EC708(Moby_00357570 *);
    void func_L01_004D4ED8(Moby_00357570 *);
    void func_L30_00358900(Moby_00357570 *);
    void func_L30_00357278(Moby_00357570 *);
    void func_L01_003AF748(Moby_00357570 *);
    void func_L01_003E1558(Moby_00357570 *);
    void func_L30_00358298(Moby_00357570 *);
    void func_L30_003584B8(Moby_00357570 *);
    void func_L30_003585E0(Moby_00357570 *);
    void func_L30_00358700(Moby_00357570 *);
    s32 func_L30_00358878(Moby_00357570 *);
    void func_L30_00358D18(Moby_00357570 *);
    void func_L30_003575A0(Moby_00357570 *);
    void func_L30_0035A678(Moby_00357570 *);
    void func_L30_00357510(Moby_00357570 *);
    void func_L01_003B6CE8(Moby_00357570 *);
    void func_L01_003D31A0(Moby_00357570 *);
    void func_L01_003E1560(Moby_00357570 *);
    void func_L30_00357F50(Moby_00357570 *);
    void func_L01_003E8B20(Moby_00357570 *);
    void func_L30_00358310(Moby_00357570 *);
    void func_L01_003EBE40(Moby_00357570 *);
    void func_L30_00358540(Moby_00357570 *);
    void func_L01_003EC700(Moby_00357570 *);
    void func_L30_00358658(Moby_00357570 *);
    void func_L01_004D4D90(Moby_00357570 *);
    void func_L30_00358770(Moby_00357570 *);
    void func_L01_004DEA00(Moby_00357570 *);
    void func_L30_00358C70(Moby_00357570 *);
    void func_L30_00357910(Moby_00357570 *);
    void func_L30_00357CA0(Moby_00357570 *);
    s32 func_L01_00452EC8(Moby_00357570 *);
    s32 func_00388398(s32 *);
    void func_L30_0034C1A8(s32,s32,s32);
    void func_00385B60(s32);
    s32 func_L30_00357258(Moby_00357570 *);
    extern void func_L30_00356A80(void *);
    s32 func_L30_004CB6E0(s32,s32);
    void func_0039CBA0(void);
    void func_0039C8A8(void *,s32,s32);
    void func_L01_004026A0(void (*)(Moby_00357570 *), Moby_00357570 *);
    s32 func_L30_00356B70(s32);
    void func_L22_0041D4C8(s32,s32);
    s32 func_L01_004B6C68(void);
    void func_L01_00441FB8(Moby_00357570 *,s32,s32);
    switch (m->state) {
    case 1:
        func_L01_00452EC8(m);
        func_L30_0035A650(m);
        func_L30_00357150(m);
        if (func_00388398(&d->timer2)) func_L30_00357108(m);
        if (D_001D545C == 32) func_L01_003EA088(m);
        if (D_001D545C == 33) func_L01_003EC6F8(m);
        if (D_001D545C == 34) func_L01_003EC708(m);
        if (D_001D545C == 35) func_L01_004D4ED8(m);
        if (D_001D545C == 36) func_L30_00358900(m);
        break;
    case 2:
        D_001A66D8[0] = 1;
        func_L30_0034C1A8(0,d->score,36000);
        break;
    case 0:
        func_L30_00357278(m);
        if (m->mode != 6) func_L01_003AF748(m);
        if (D_001D545C == 30) func_L01_003E1558(m);
        if (D_001D545C == 31) func_L30_00358298(m);
        if (D_001D545C == 32) func_L30_003584B8(m);
        if (D_001D545C == 33) func_L30_003585E0(m);
        if (D_001D545C == 34) func_L30_00358700(m);
        if (D_001D545C == 35) func_L30_00358878(m);
        if (D_001D545C == 36) func_L30_00358D18(m);
        if (d->waiting) func_L01_00441FB8(m,7,-1);
        else func_L01_00441FB8(m,6,-1);
        break;
    case 4:
        slot = D_001D545C + 44;
        if ((u32)(D_001D545C - 30) < 6) {
            if (D_001426E0[slot] < d->score)
                D_001426E0[slot] = d->score;
        }
        D_00142660.e = 0;
        D_00142660.f = 0;
        D_00142660.g = 0;
        D_00142660.d = 0;
        D_00142660.c = 0;
        D_00142660.b = 0;
        D_00142660.a = 0;
        D_00142660.time = 0;
        D_00142660.value = 0;
        func_00385B60(16);
        D_001A71D2[0] = 1;
        break;
    case 5:
        if (func_L01_00452EC8(m)) {
            D_L30_001E1428_00356468 = func_L30_00357258(m);
            func_L30_00356A80(m);
            func_L30_004CB6E0(116,1);
            d->timer2 = D_L30_001DDB14_00356468;
            d->timer = D_L30_001DDAF8;
            func_0039CBA0();
            func_0039C8A8(d->buffer,0,1024);
        }
        *(vu0_q *)&D_L30_001E1440_00356468 = *(vu0_q *)D_L30_001E2240_00356468;
        D_L30_001E1440_00356468.y = D_001A4BE0.value;
        func_00388398(&d->timer2);
        func_00388398(&d->timer);
        d->ratio = 1.0f - (f32)d->timer / (f32)D_L30_001DDAF8;
        func_L01_004026A0(func_L30_00357910,m);
        if (*(long *)&d->timer == 0) {
            if (D_001D545C == 31) D_001426E0[11] = 1;
            D_001426E0[0x54] |= 1 << (D_001D545C - 30);
            D_001A4BE0.time = func_L30_00357258(m);
            D_001A4BE0.score = d->score;
            D_001A4BE0.code = func_L30_00356B70(d->score);
            v = func_L30_00356B70(D_001A4BE0.score);
            D_001426E0[0x56] = v >> 8;
            D_001426E0[0x55] = v;
            D_001426E0[0x57] = v >> 16;
            if (D_001A4BE0.score >= 100) D_001426E0[0x53] |= 1 << (D_001D545C - 30);
            func_L01_00441FB8(m,8,-1);
        }
        break;
    case 6:
        func_L01_00452EC8(m);
        if (!D_L30_002E47B4[0]) func_L22_0041D4C8(D_L30_001DDB1C_00356468,1000);
        if (!func_00388398(&d->countdown)) func_L01_004026A0(func_L30_00357CA0,m);
        n = D_00142660.time + 1;
        if (n > 35999) n = 35999;
        D_00142660.time = n;
        func_L30_003575A0(m);
        func_L30_0035A678(m);
        func_L30_00357510(m);
        if (D_001D545C == 30) { func_L01_003B6CE8(m); func_L01_003D31A0(m); }
        else if (D_001D545C == 31) { func_L01_003E1560(m); func_L30_00357F50(m); }
        else if (D_001D545C == 32) { func_L01_003E8B20(m); func_L30_00358310(m); }
        else if (D_001D545C == 33) { func_L01_003EBE40(m); func_L30_00358540(m); }
        else if (D_001D545C == 34) { func_L01_003EC700(m); func_L30_00358658(m); }
        else if (D_001D545C == 35) { func_L01_004D4D90(m); func_L30_00358770(m); }
        else if (D_001D545C == 36) { func_L01_004DEA00(m); func_L30_00358C70(m); }
        D_00142660.value = func_L30_00357258(m);
        break;
    case 7:
        if (!func_L01_004B6C68()) {
            d->waiting = 0;
            func_L01_00441FB8(m,6,-1);
        }
        break;
    case 8:
        v = func_L30_00357258(m);
        func_L30_0034C1A8(1,d->score,v);
        break;
    }
}
/* localdecomp:end func_L30_00356468 */
