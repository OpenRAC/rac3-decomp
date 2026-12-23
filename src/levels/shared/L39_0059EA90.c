#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    char pad0[0xC];
    void *buf;
    int used;
    char pad14[0x30 - 0x14];
} Slot_59EBC8;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 sphere[4];
} Info_59EBC8;

/* localdecomp:start func_L39_0059EA90 */
extern s32 *D_00241120;
__asm__(".extern D_00241120, 16");
extern Slot_59EBC8 D_L39_002668C0[];
extern Info_59EBC8 D_L39_002667C0[];
extern char D_L39_00266A40[][0x400];
extern void func_0038CBA0(void *, s32);

/* Adds a point light at pos with the given radius, its color taken from the packed bytes of
   color (128 is 1.0). Returns the light's index, or -1 with more than one player or when all 8
   are in use. */
s32 func_L39_0059EA90(void *pos, s32 color, f32 radius, f32 intensity)
{
    s32 i;
    Info_59EBC8 *light;
    Slot_59EBC8 *slot;

    if (*D_00241120 >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (D_L39_002668C0[i].used == 0)
            break;
    }
    if (i == 8)
        return -1;
    slot = &D_L39_002668C0[i];
    light = &D_L39_002667C0[i];
    *(u128_t *)light->sphere = *(u128_t *)pos;
    light->sphere[3] = radius;
    light->f0 = (f32)(color & 0xFF) / 128.0f;
    light->f4 = (f32)((color >> 8) & 0xFF) / 128.0f;
    light->f8 = (f32)((color >> 16) & 0xFF) / 128.0f;
    light->fC = intensity;
    func_0038CBA0(slot, 0x30);
    slot->used = 1;
    slot->buf = D_L39_00266A40[i];
    return i;
}
/* localdecomp:end func_L39_0059EA90 */

/* localdecomp:start func_L39_0059EBC8 */
extern s32 *D_00241120;
__asm__(".extern D_00241120, 16");
extern Slot_59EBC8 D_L39_002668C0[];
extern Info_59EBC8 D_L39_002667C0[];
extern char D_L39_00266A40[][0x400];
extern void func_0038CBA0(void *, s32);

/* Adds a point light at pos with radius a and color components c, d and e. Returns the light's
   index, or -1 with more than one player or when all 8 are in use. */
s32 func_L39_0059EBC8(void *pos, f32 radius, f32 intensity, f32 red, f32 green, f32 blue)
{
    s32 i;
    Info_59EBC8 *light;
    Slot_59EBC8 *slot;

    if (*D_00241120 >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (D_L39_002668C0[i].used == 0)
            break;
    }
    if (i == 8)
        return -1;
    slot = &D_L39_002668C0[i];
    light = &D_L39_002667C0[i];
    *(u128_t *)light->sphere = *(u128_t *)pos;
    light->sphere[3] = radius;
    light->f0 = red;
    light->f4 = green;
    light->f8 = blue;
    light->fC = intensity;
    func_0038CBA0(slot, 0x30);
    slot->used = 1;
    slot->buf = D_L39_00266A40[i];
    return i;
}
/* localdecomp:end func_L39_0059EBC8 */
