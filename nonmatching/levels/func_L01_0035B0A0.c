/* w13p (2026-12-03): MATCH at all 34, but not landed: it keeps identical colour arms (`if ((u32)(b1 - 2) < 2) col = 0x803010; else if (b1 >= 4) col = 0x803010;`; every single test folds to b1 >= 2 and gives 295-314) and two always-equal counters k/m (pointer increment order). Both are rejected forms; find an honest shape for these two spots. Was 108. */
/* func_L01_0035B0A0: MATCH at all 34 places (w13p, 2026-12-03), file line of src/levels/shared/L01_003589B0.c, no divs row.
 * From the r70 draft: alpha << 24 written at its uses (no a24 local); one biv k for the packet/source/r[]
 * indices with j = k + 4 (two k*144 multiplies keep the 144 constant hoisted, so all arm givs sit in one
 * giv list = retail spill-slot order); a second counter m for pos[]/off[] (retail giv increment order);
 * no pos/src/source locals (rec->pos[m], rec->pk[j].p[n], rec->pk[k].p[n]) and alpha declared before i:
 * these set the gcse table size (127) and alpha regno so the alpha<<24 PRE pseudo gets slot 0x6c. */
#include "common.h"
/* localdecomp:start func_L01_0035B0A0 */
#include "vu0.h"
typedef struct { u8 b0; u8 b1; u8 p2[0xEE]; } Row_0035B0A0;
typedef struct { vu0_v4 p[4]; s32 c[4]; f32 uv[8]; long l70, l78, l80, l88; } Pk_0035B0A0;
typedef struct {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 pos[2];
    u8 pad40[0x20];
    Pk_0035B0A0 pk[8];
    s32 r[4];
    f32 vel[4];
    f32 off[4];
    f32 x510;
    s32 x514;
    s32 x518;
    s32 x51C;
    u8 pad520[0x10];
} Rec_0035B0A0;
extern u8 D_001425C0[];
extern Row_0035B0A0 D_L01_002C5600_0035B0A0[];
extern u8 D_L01_00284500_0035B0A0[];
extern u8 D_L01_001E29C0_0035B0A0[];
extern void func_L01_0035B5A0(s32, f32 *, f32 *, s32, f32);
extern long func_00389598(s32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003D2DA0();

void func_L01_0035B0A0(u8 *obj) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    Rec_0035B0A0 *rec;
    Pk_0035B0A0 *pk;
    s32 alpha;
    s32 i;
    s32 k;
    s32 j;
    s32 m;
    s32 b1;
    s32 col;

    b1 = (D_001425C0[0x7F] + D_L01_002C5600_0035B0A0)->b1;
    col = 0x103080;
    if ((u32)(b1 - 2) < 2) {
        col = 0x803010;
    } else if (b1 >= 4) {
        col = 0x803010;
    }
    for (i = 0; i < 0x19; i++) {
        rec = (Rec_0035B0A0 *)(D_L01_00284500_0035B0A0 + i * 0x530);
        if (rec->x514 != 1) {
            continue;
        }
        if (rec->x518 == 1) {
            alpha = (s32)(rec->x510 * 64.0f * 2.0f);
        } else {
            alpha = 0x40;
        }
        func_L01_0035B5A0((s32)obj, (f32 *)rec->pos, (f32 *)rec, col + (alpha << 24), 0.35f);
        func_L01_0035B5A0((s32)obj, (f32 *)rec->pos, (f32 *)rec, (alpha << 24) | 0xFFFFFF, 0.075f);
        for (k = 0, m = 0; k < 2; k++, m++) {
            j = k + 4;
            pk = &rec->pk[j];
            pk->l78 = func_00389598(0x17);
            pk->l88 = ((long)(k % 2 + 1) << 2) | 0x8000000040L;
            pk->l80 = 0xFF9000000260L;
            pk->l70 = 0;
            pk->c[2] = col + (alpha << 24);
            pk->c[0] = col + (alpha << 24);
            pk->c[3] = col;
            pk->c[1] = col;
            if (rec->r[k] != 0) {
                pk->uv[0] = rec->off[m] + 0.0f;
                pk->uv[1] = 0.0f;
                pk->uv[2] = rec->off[m] + 1.0f;
                pk->uv[3] = 0.0f;
                pk->uv[4] = rec->off[m] + 0.0f;
                pk->uv[5] = 1.0f;
                pk->uv[6] = rec->off[m] + 1.0f;
                pk->uv[7] = 1.0f;
            } else {
                pk->uv[0] = rec->off[m] + 0.0f;
                pk->uv[1] = 1.0f;
                pk->uv[2] = rec->off[m] + 1.0f;
                pk->uv[3] = 1.0f;
                pk->uv[4] = rec->off[m] + 0.0f;
                pk->uv[5] = 0.0f;
                pk->uv[6] = rec->off[m] + 1.0f;
                pk->uv[7] = 0.0f;
            }
            vec_sub_ab(&v40, D_L01_001E29C0_0035B0A0, &rec->pos[m]);
            func_003C5180(&rec->pos[m], &v50, 1);
            func_0038CF68(&v0, &v40, 1.0f);
            func_0038CE90(&v10, &v0, &v50);
            func_0038CF68(&v10, &v10, 1.0f);
            func_0038CE90(&v20, &v10, &v0);
            v30.x = rec->pos[m].x;
            v30.y = rec->pos[m].y;
            v30.z = rec->pos[m].z;
            v30.w = 1.0f;
            if (rec->x518 == 1) {
                func_0038CE20((f32 *)&rec->pk[j].p[0], &rec->pk[k].p[0], 0.5f);
                func_0038CE20((f32 *)&rec->pk[j].p[1], &rec->pk[k].p[1], 0.5f);
                func_0038CE20((f32 *)&rec->pk[j].p[2], &rec->pk[k].p[2], 0.5f);
                func_0038CE20((f32 *)&rec->pk[j].p[3], &rec->pk[k].p[3], 0.5f);
            } else {
                func_0038CE20((f32 *)&rec->pk[j].p[0], &rec->pk[k].p[0], rec->x510);
                func_0038CE20((f32 *)&rec->pk[j].p[1], &rec->pk[k].p[1], rec->x510);
                func_0038CE20((f32 *)&rec->pk[j].p[2], &rec->pk[k].p[2], rec->x510);
                func_0038CE20((f32 *)&rec->pk[j].p[3], &rec->pk[k].p[3], rec->x510);
            }
            func_003D2DA0(pk, &v0, 0);
        }
    }
}
/* localdecomp:end func_L01_0035B0A0 */
