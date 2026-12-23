#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_003C2C90 */

extern u128_t D_L30_001E1CD0;
extern u128_t D_L30_001E1CC0;
extern void func_0038CF68(u8 *, u8 *, f32);
extern void func_0038CE90(u8 *, u8 *, u8 *);

/* Sets a camera's rotation matrix from the two stored direction vectors: row 0 from
   D_L30_001E1CD0, row 2 from D_L30_001E1CC0, both normalized, and row 1 as their cross product. */
void func_L30_003C2C90(u8 *matrix) {
    u8 *row2;

    *(u128_t *)matrix = D_L30_001E1CD0;
    func_0038CF68(matrix, matrix, 1.0f);
    row2 = matrix + 32;
    *(u128_t *)row2 = D_L30_001E1CC0;
    func_0038CF68(row2, row2, 1.0f);
    func_0038CE90(matrix + 16, matrix, row2);
}
/* localdecomp:end func_L30_003C2C90 */

/* localdecomp:start func_L30_003C2D18 */

extern u8 *D_L30_001DEF84[];
extern void func_L30_003A8E10(s32, u128_t *, u128_t *, s32);

/* Vid-comic camera update: runs the camera controller's position function on the camera's
   position (+0x30) and stores the result. */
void func_L30_003C2D18(u8 *camera) {
    u128_t position;
    u128_t input;
    u8 *data = *(u8 **)(D_L30_001DEF84[0] + *(s16 *)(camera + 132) * 32 + 28);

    input = *(u128_t *)(camera + 48);
    func_L30_003A8E10(*(s32 *)(data + 252), &position, &input, *(s32 *)(data + 36));
    *(u128_t *)(camera + 48) = position;
}
/* localdecomp:end func_L30_003C2D18 */

/* localdecomp:start func_L30_003C2D78 */
/* Always returns -1. */
s32 func_L30_003C2D78(void) {
    return -1;
}
/* localdecomp:end func_L30_003C2D78 */

/* localdecomp:start func_L30_003C2D80 */
extern u8 *func_L01_003F34E0(s32, s32);
extern void func_L01_003BE3A0(void *);
extern void func_00382E10(void *, s32);
extern u8 *D_L30_001DF728;
__asm__(".extern D_L30_001DF728, 16");
extern u8 D_001A4C60[];

typedef struct {
    char pad0[0x1D];
    u8 f1D;
    char pad1E[2];
    s32 f20;
    u8 *override_moby;
    f32 f28;
    u8 *list[52];
    u8 *controller_moby;
} S_003C2D80;

/* Switches to the level's class 0x1E camera: stores the two direction vectors, finds the
   override moby (class 0x184C), the camera controller (0x1B55) and up to 52 mobys of class
   0x1667, and starts the camera at the hero's position. The float argument is stored and then
   overwritten with 15. */
void func_L30_003C2D80(u128_t *dir_row2, u128_t *dir_row0, s32 c, f32 f) {
    u8 *camera;
    S_003C2D80 *data;
    u8 *moby;
    s32 i;
    s32 found = 0;

    camera = func_L01_003F34E0(0, 0x1E);
    data = *(S_003C2D80 **)(D_L30_001DEF84[0] + *(s16 *)(camera + 0x84) * 32 + 0x1C);
    data->f1D = 0;
    data->f20 = c;
    moby = D_L30_001DF728;
    if (moby != 0) {
        do {
            if (*(s16 *)(moby + 0xAA) == 0x184C) {
                data->override_moby = moby;
            }
            moby = *(u8 **)(moby + 0x28);
        } while (moby != 0);
    }
    moby = D_L30_001DF728;
    if (moby != 0) {
        do {
            if (*(s16 *)(moby + 0xAA) == 0x1B55) {
                data->controller_moby = moby;
            }
            moby = *(u8 **)(moby + 0x28);
        } while (moby != 0);
    }
    D_L30_001E1CC0 = *dir_row2;
    D_L30_001E1CD0 = *dir_row0;
    data->f28 = f;
    for (i = 0x33; i >= 0; i--) {
        data->list[i] = 0;
    }
    moby = D_L30_001DF728;
    if (moby != 0) {
        do {
            if (*(s16 *)(moby + 0xAA) == 0x1667 && found < 0x34) {
                data->list[found] = moby;
                found++;
            }
            moby = *(u8 **)(moby + 0x28);
        } while (moby != 0);
    }
    data->f28 = 15.0f;
    *(u128_t *)(camera + 0x30) = *(u128_t *)D_001A4C60;
    func_L01_003BE3A0(camera);
    func_00382E10(camera, 0);
}
/* localdecomp:end func_L30_003C2D80 */
