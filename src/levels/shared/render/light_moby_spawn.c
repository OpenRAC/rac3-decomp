#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* declared by functions of L01_003002A8.c, which this file was cut from */
extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern void moby_update_bounds(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void moby_remove(u8 *);

/* localdecomp:start func_L01_003006C0 */
extern u8 *moby_spawn(s32, s32);
extern void moby_lights_from_hero(u8 *);
extern void moby_update_bounds(u8 *);
/* Spawns a light moby (class 0x27F) at pos, copying its settings (radius and color animation,
   timings and flags) from template_data. It follows parent, offset by the vector in offset, or
   by the template's own when offset is 0. Returns the moby, or 0 when none is free. */
u8 *light_moby_spawn(u8 *template_data, u128_t *position, s32 parent, u128_t *offset) {
    u8 *moby;
    u8 *pvars;
    moby = moby_spawn(639, 128);
    if (moby != 0) {
        moby[48] = 255;
        moby[49] = 1;
        *(u16 *)(moby + 52) |= 1;
        moby[32] = 0;
        moby[188] = 0;
        pvars = *(u8 **)(moby + 104);
        *(u128_t *)(moby + 16) = *position;
        if (offset != 0)
            *(u128_t *)pvars = *offset;
        else
            *(u128_t *)pvars = *(u128_t *)template_data;
        *(s32 *)(pvars + 32) = parent;
        *(s16 *)(moby + 50) = template_data[60];
        pvars[36] = template_data[16];
        pvars[37] = template_data[17];
        pvars[38] = template_data[18];
        pvars[39] = template_data[19];
        pvars[40] = template_data[20];
        pvars[41] = template_data[21];
        pvars[104] = template_data[61];
        *(u16 *)(pvars + 108) = *(u16 *)(template_data + 64);
        pvars[42] = template_data[22];
        pvars[43] = template_data[23];
        pvars[44] = template_data[24];
        pvars[45] = template_data[25];
        pvars[46] = template_data[26];
        pvars[105] = template_data[62];
        *(u16 *)(pvars + 110) = *(u16 *)(template_data + 66);
        pvars[47] = template_data[27];
        pvars[48] = template_data[28];
        pvars[49] = template_data[29];
        pvars[50] = template_data[30];
        pvars[51] = template_data[31];
        pvars[106] = template_data[63];
        *(u16 *)(pvars + 112) = *(u16 *)(template_data + 68);
        *(f32 *)(pvars + 52) = *(f32 *)(template_data + 32);
        *(f32 *)(pvars + 56) = *(f32 *)(template_data + 36);
        *(f32 *)(pvars + 60) = *(f32 *)(template_data + 40);
        *(f32 *)(pvars + 64) = *(f32 *)(template_data + 44);
        *(f32 *)(pvars + 68) = *(f32 *)(template_data + 48);
        pvars[107] = template_data[72];
        *(u16 *)(pvars + 114) = *(u16 *)(template_data + 70);
        *(s32 *)(pvars + 72) = *(s32 *)(template_data + 52);
        *(s32 *)(pvars + 76) = *(s32 *)(template_data + 56);
        pvars[28] = template_data[73];
        *(s32 *)(pvars + 100) = -1;
        moby_update_bounds(moby);
        moby_lights_from_hero(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_003006C0 */
