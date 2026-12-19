#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0028DF38(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028DF38 */
typedef struct {
    u8 p0[0x198]; s32 f198; u8 p19C[0x54C - 0x19C]; u8 b54C; u8 p54D[3]; u8 b550; u8 p551[6]; u8 b557;
    u8 p558[0x14]; s32 f56C; s32 f570; u8 p574[0x5C0 - 0x574];
} Pad_3A2E80;
extern Pad_3A2E80 D_00225780_0028DF38[];
extern void *D_00241164;
extern void *D_00241168;
extern void *D_0024116C;
extern void func_0013BF90(void);
extern s32 func_0013C268(s32);
extern s32 func_0013C0B0(s32);
extern s32 func_0013C190(s32);
extern s32 func_0013C690(s32, s32, void *);
extern void func_0028E050_0028DF38(Pad_3A2E80 *);
void func_0028DF38(void) {
    s32 mt[2];
    s32 i, port, slot;
    Pad_3A2E80 *p;
    func_0013BF90();
    func_0013C268(0);
    func_0013C0B0(0);
    mt[0] = func_0013C190(0);
    func_0013C0B0(1);
    mt[1] = func_0013C190(1);
    for (i = 0; i < 8; i++) {
        p = &D_00225780_0028DF38[i];
        port = i >= 4;
        slot = i % 4;
        func_0028E050_0028DF38(p);
        func_0013C690(port, slot, p);
        p->b557 = slot;
        p->b54C = port;
        p->f198 = 0;
        p->b550 = mt[port];
        p->f56C = 0;
        p->f570 = 0;
    }
    D_00241164 = D_00225780_0028DF38;
    D_00241168 = &D_00225780_0028DF38[4];
    D_0024116C = &D_00225780_0028DF38[4];
}
/* localdecomp:end func_0028DF38 */

/* localdecomp:start func_0028E050 */
typedef struct {
    u8 pad0[0x100];
    f32 cur[16];
    f32 prev[16];
    u8 pad180[0x20];
    s32 x1A0;
    s32 x1A4;
    s32 x1A8;
    s32 x1AC;
    s32 x1B0;
    s32 x1B4;
    s32 x1B8;
    s32 x1BC;
    s32 x1C0;
    s32 x1C4;
    s32 x1C8;
    s32 x1CC;
    s32 x1D0;
    s32 x1D4;
    s32 x1D8;
    u8 pad1DC[0x34C - 0x1DC];
    s32 idx;
    s32 count;
    s32 btn[7];
    s32 btn2[7];
    f32 an[7][16];
} Pad_3A2F98;

void func_0028E050(Pad_3A2F98 *o) {
    s32 i, j, k, n;

    for (i = 0; i < o->count; i++) {
        k = (o->idx - i + 7) % 7;
        o->btn[k] = 0;
        o->btn2[k] = 0;
        for (j = 15; j >= 0; j--) o->an[k][j] = 0.0f;
    }
    o->x1B0 = 0;
    o->x1A0 = 0;
    o->x1A4 = 0;
    o->x1A8 = 0;
    o->x1D0 = 1;
    o->x1D4 = 1;
    o->x1B4 = 0;
    o->x1B8 = 0;
    o->x1C0 = 0;
    o->x1C4 = 0;
    o->x1C8 = 0;
    o->x1D8 = 0;
    for (n = 0; n < 16; n++) {
        o->cur[n] = 0.0f;
        o->prev[n] = 0.0f;
    }
}
/* localdecomp:end func_0028E050 */
