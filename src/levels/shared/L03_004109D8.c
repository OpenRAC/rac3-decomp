#include "common.h"

/* localdecomp:start func_L03_004109D8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q0;
    u8 pad10[0x10];
    u128_t *list;
    f32 x24;
    f32 x28;
    u8 pad2C[0x14];
    s32 x40[4];
} S_L03_002E5CA0;
typedef struct {
    u8 pad0[0x34];
    s32 frame;
    u8 pad38[0x18];
    S_L03_002E5CA0 *cur;
    u8 pad54[0x1A0 - 0x54];
    s32 tab[1];
} G_004109D8;
typedef struct {
    u128_t v[4];
    u128_t x40;
    s32 start;
    s32 end;
    s32 idx[4];
} A_004109D8;
extern G_004109D8 D_L03_001E6800;
extern S_L03_002E5CA0 D_L03_002E5CA0;
extern u8 D_L03_001D6AD0;
extern u8 D_L03_001D6AC5;
extern f32 func_0038CF38(void *, void *);
extern void func_L01_004234E8(u128_t *, s32 *);
extern void func_L01_00423530(u128_t *, void *);
extern void func_L01_00423580(void);
extern void func_L01_00423690(void);
extern void func_L01_00404808(void *, s32);

/* Sets up the quad effect for the current sequence frame: while the frame is inside the quad's
   window it copies the corners and UV aspect into D_L03_002E5CA0, queues the optional picture
   and noise draws, and fills the four texture slots. The active pointer is cleared when outside
   the window or when a queued draw takes its place. */
void func_L03_004109D8(A_004109D8 *quad, s32 *picture, void *noise, void *d) {
    s32 visible = 1;
    f32 width;
    f32 height;
    s32 i;
    s32 j;

    if (D_L03_001E6800.frame >= (quad->start * 5 + 2) / 6 &&
        (quad->end * 5 + 2) / 6 >= D_L03_001E6800.frame) {
        width = (func_0038CF38(quad, &quad->v[2]) + func_0038CF38(&quad->v[1], &quad->v[3])) * 0.5f;
        height = (func_0038CF38(quad, &quad->v[1]) + func_0038CF38(&quad->v[1], &quad->v[2])) * 0.5f;
        if (D_L03_002E5CA0.list == 0) {
            D_L03_002E5CA0.list = (u128_t *)&D_L03_001D6AD0;
        }
        if (height < width) {
            D_L03_002E5CA0.x24 = 1.0f;
            D_L03_002E5CA0.x28 = height / width;
        } else {
            D_L03_002E5CA0.x28 = 1.0f;
            D_L03_002E5CA0.x24 = width / height;
        }
        D_L03_002E5CA0.q0 = quad->x40;
        for (i = 0; i < 4; i++) {
            D_L03_002E5CA0.list[i] = quad->v[i];
        }
        if (picture != 0 && D_L03_001E6800.frame >= (picture[0] * 5 + 2) / 6 &&
            (picture[1] * 5 + 2) / 6 >= D_L03_001E6800.frame) {
            func_L01_004234E8(D_L03_002E5CA0.list, picture);
            func_L01_00404808(func_L01_00423580, 0);
            if (picture[5] == 0) {
                visible = 0;
            }
        }
        if (noise != 0 && d != 0) {
            func_L01_00423530(D_L03_002E5CA0.list, noise);
            func_L01_00404808(func_L01_00423690, 0);
            if (D_L03_001D6AC5 != 0) {
                visible = 0;
            }
        }
    } else {
        visible = 0;
    }
    if (visible && quad->idx[0] >= 0) {
        D_L03_001E6800.cur = &D_L03_002E5CA0;
        for (j = 0; j < 4; j++) {
            if (quad->idx[j] >= 0) {
                D_L03_001E6800.cur->x40[j] = D_L03_001E6800.tab[quad->idx[j]];
            } else {
                D_L03_001E6800.cur->x40[j] = 0;
            }
        }
    } else {
        D_L03_001E6800.cur = 0;
    }
}
/* localdecomp:end func_L03_004109D8 */
