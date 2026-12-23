#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003C4C60();
extern void func_003C4C60(f32 *, f32 *);
/* --- end of declarations from other files --- */

/* declarations of 3C3280.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } V4_3BDAC8;
typedef struct { f32 m[12]; V4_3BDAC8 v; } M_3BDAC8;
typedef int Q_3BDAC8 __attribute__((mode(TI)));
extern void func_003CA858();
extern void func_0038D200(f32 *, void *, f32);
extern void func_0038D950();
extern void func_0038DA20();
extern int D_001DA050_003C3478;
extern int D_001DA490_003C3478;
extern s32 D_001D4BB0_003C3478;
extern void func_003CB408();
extern void func_003A99D0();
typedef struct { s16 a; s16 b; } T_BDC90;
typedef struct { u8 c[0xC]; s32 fC; } E_BDC90;
typedef struct { u8 p0[0x20]; E_BDC90 *f20; } O_BDC90;
extern s32 D_002DDFF0[];
extern O_BDC90 *D_002DA740[];
extern T_BDC90 D_002DD830[];
extern int D_001DA4E4_003C3640;
extern s32 D_001DA4E0;
extern s32 D_001D9D34_003C3640;
extern s32 D_001D5BA8_003C3640;
extern void func_003D1AC0();
extern void func_003D1768();
typedef struct { u8 pB_[0xB]; u8 bB; u8 pC[0x14]; s32 f20; } T_3BDEA8;
typedef struct { u8 p0[0x24]; T_3BDEA8 *f24; } O_3BDEA8;
extern u8 *D_001DA530;
extern u8 D_002FC1A0[];
extern u8 D_00380120[];
extern u8 D_001D7830[];
extern void func_0038D108();
extern u8 D_00380250[];
extern s32 D_001D9D30;
extern s32 D_001D9D38;
extern void func_11F0A0(s32);
extern void func_0038D108(u32 *, s32, s32);
extern void func_003CB6B8();
extern void func_0038CF58();
extern void func_0038D108();
extern u8 D_002DA380[];
extern void func_0038D108();
extern u8 D_002DA380[];
extern void func_003A9348(void *);
extern u8 D_002FC1A0[];
extern void func_003A96F0();
extern void func_003A97F8(s32, unsigned long);
extern u8 D_00110790[];
extern u8 D_00100080[];
extern u16 D_00110780[];
extern s32 D_001D9D1C_003C3A78;
extern s32 D_001DA050_003C3A78;
extern s32 D_001D9D38_003C3A78;
extern s32 D_001D9D30_003C3A78;
extern s32 D_001DA490_003C3A78;
extern u8 *D_001DA530_003C3A78;
extern s32 D_001DA054_003C3A78;
extern s32 D_001DA498_003C3A78;
extern s32 D_001DA4E4_003C3A78;
extern void *D_001DA498_003C3B38;
extern void func_003A97F8(s32, unsigned long);
extern void func_11F0A0(s32);
extern void func_003C3A48(void);
extern void *func_003CB798(s32, void *, s32, s32);
extern void func_003C3A18(void);
extern void func_003C3478(void);
extern void func_003C39A8(void);
extern void func_003C3640(void);
extern void func_003C3780(void);
extern s32 D_001DA4E4[];
extern u8 *D_001DA530;
extern u8 D_002FC1A0[];
extern void func_003C39F0();
extern void func_003C3A78();
extern void func_003C3BB8();
s32 func_003CB798_003C3C18(s32, s32, s32, s32);
extern s32 D_001DA498;
extern s32 D_001DA49C;
extern s32 D_001DA4D4;
extern int D_001DA49C;
extern int D_001DA4A4;
typedef struct { u8 p10[0x10]; u8 n; u8 f11; } T_3BE418;
typedef struct { u8 p0[0x48]; T_3BE418 *e[1]; } Q_3BE418;
typedef struct {
    u8 p0[0x24]; Q_3BE418 *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; s32 f44; f32 f48; f32 f4C; u8 p50[8]; f32 *f58; u8 p5c[4]; u8 f60; u8 p61[0xB]; u8 f6C;
} S_3BE418;
extern void func_003C2D68();
extern f32 func_0038D478(f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BE7F0;
extern V_3BE7F0 D_00227660;
s32 func_003D4068(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
typedef int Q_3BE860 __attribute__((mode(TI)));
extern V_3BE7F0 D_001A4C90;
extern void func_003C5538_003C4158();
extern s32 D_001D99C0;
extern s32 D_001D99A8;
extern f32 D_001D99B8;
extern f32 D_001D99BC;
extern f32 D_001D99B0[];
extern s32 func_00381C60();
extern f32 func_0038D318();
extern void func_0038DA68();
extern void func_0038DB30(void *, s32, f32);
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector_003BEB58;
extern f32 func_003C4440(f32, f32, f32);
typedef struct { s32 v[3]; } N3_3BF058;
extern N3_3BF058 D_001D9118;
extern void func_0038D950(void *, void *);
extern void func_003C4958(void *, void *);
extern void func_0038D970(void *, void *);
extern f32 func_0038D490(f32);
extern f32 func_0038D478(f32);
extern void func_0038D200(f32 *, void *, f32);

/* localdecomp:start func_003C4C60 */
#include "vu0.h"
extern f32 func_0038D2B8(f32 *);
extern f32 func_0038D540(f32, f32);
/* Extracts the three Euler angles of the matrix p into out: yaw and pitch from the first row,
   then roll from the second row with the other two removed. */
void func_003C4C60(f32 *matrix, f32 *angles) {
    f32 a, b, c, s, x, y, z, r;
    angles[1] = func_0038D540(func_0038D2B8(matrix), -matrix[2]);
    angles[2] = func_0038D540(matrix[0], matrix[1]);
    if (__builtin_fabsf(angles[2]) > 1e-5f) {
        c = func_0038D478(-angles[2]);
        s = func_0038D490(-angles[2]);
        x = c * matrix[4] - s * matrix[5];
        y = s * matrix[4] + c * matrix[5];
    } else {
        x = matrix[4];
        y = matrix[5];
    }
    if (__builtin_fabsf(angles[1]) > 1e-5f) {
        c = func_0038D478(-angles[1]);
        s = func_0038D490(-angles[1]);
        z = -s * x + c * matrix[6];
        x = c * x + s * matrix[6];
    } else {
        z = matrix[6];
    }
    {
        f32 q;
        q = sqrt_asm(x * x + y * y);
        r = func_0038D540(q, z);
    }
    angles[0] = r;
    if (y < 0.0f) {
        if (r < 0.0f) angles[0] = -3.14159274f - r;
        else angles[0] = 3.14159274f - r;
    }
}
/* localdecomp:end func_003C4C60 */

/* localdecomp:start func_003C4DF8 */
typedef struct State_003C4DF8 {
    s16 count, pending;
    u8 r,g,b,pad[5];
    s16 duration, previous;
} State_003C4DF8;
/* Starts or retimes the flash recorded at st, converting its duration from 60 to 50 ticks a
   second. A new flash first saves the object's color; a running one keeps the same fraction of
   its time left. */
void func_003C4DF8(void *moby, State_003C4DF8 *flash) {
    extern void func_003C7368(void *, s32 *, s32 *, s32 *);
    s32 r,g,b;
    s32 old_count=flash->count;
    if (old_count && !flash->pending) return;
    flash->pending=0;
    flash->count=(flash->duration*5+2)/6;
    if (old_count) {
        flash->count=(s16)((f32)((flash->duration*5+2)/6)*((f32)old_count/(f32)((flash->previous*5+2)/6)));
        if (flash->count<=0) flash->count=1;
    } else {
        func_003C7368(moby,&r,&g,&b);
        flash->r=r;
        flash->g=g;
        flash->b=b;
    }
}
/* localdecomp:end func_003C4DF8 */
