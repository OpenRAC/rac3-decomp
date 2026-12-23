#include "common.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
typedef struct { s32 id; u8 p4[0x2CC]; s32 w2D0; u8 p2D4[0x340 - 0x2D4]; } E_665D48;
extern E_665D48 D_L39_00337700[];

/* localdecomp:start func_L39_00668BD8 */
#include "vu0.h"
typedef struct {
    u32 id; u8 p4[0x26C]; u8 q270[0x10]; u8 q280[0x10]; u8 p290[0x40]; s32 moby; s32 w2D4; s32 driver; s32 gunner;
    u8 p2E0[0x18]; s32 flags; s16 type; u8 p2FE[6]; s16 h304; s16 h306; f32 health; f32 health_max; s32 w310;
    u8 p314[8]; s32 w31C; s32 w320; s32 w324; u8 p328[0x18];
} E_00668BD8;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18; } F_00668BD8;
extern F_00668BD8 D_L39_0033AB08_00668BD8[];
extern s32 D_001DAAE8_sda;
__asm__(".extern D_001DAAE8_sda, 4");

/* Resets the 16 vehicle records (no UID, no moby, 40 health and maximum) and clears the five
   rows of vehicle class callbacks, and zeroes the vehicle count. */
void func_L39_00668BD8(void) {
    s32 vehicle_addr;
    s32 row_addr;
    D_001DAAE8_sda = 0;
    vehicle_addr = (s32)D_L39_00337700;
    do {
        E_00668BD8 *e = (E_00668BD8 *)vehicle_addr;
        e->id = -1;
        qzero(e->q270);
        e->moby = 0;
        qzero(e->q280);
        e->w2D4 = 0;
        e->driver = 0;
        e->gunner = 0;
        e->flags = 0;
        e->health = 40.0f;
        e->health_max = 40.0f;
        e->w310 = 0;
        e->type = -1;
        e->h304 = -1;
        e->w31C = 0;
        e->w320 = 0;
        e->w324 = 0;
        e->h306 = 0;
        vehicle_addr += 0x340;
    } while (vehicle_addr < (s32)D_L39_00337700 + 0x3400);
    row_addr = (s32)D_L39_0033AB08_00668BD8;
    do {
        F_00668BD8 *g = (F_00668BD8 *)row_addr;
        g->w0 = 0; g->w4 = 0; g->w8 = 0; g->wC = 0; g->w10 = 0; g->w14 = 0; g->w18 = 0;
        row_addr += 0x1C;
    } while (row_addr < (s32)D_L39_0033AB08_00668BD8 + 0x8C);
}
/* localdecomp:end func_L39_00668BD8 */

/* localdecomp:start func_L39_00668C90 */
typedef struct { s32 a, b, c, d, e, f, g; } S_00668C90;
extern S_00668C90 D_L39_0033AB08[];
/* Stores the seven callbacks of vehicle type i in the class callback table. */
void func_L39_00668C90(s32 type, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    D_L39_0033AB08[type].a = a;
    D_L39_0033AB08[type].b = b;
    D_L39_0033AB08[type].c = c;
    D_L39_0033AB08[type].d = d;
    D_L39_0033AB08[type].e = e;
    D_L39_0033AB08[type].f = f;
    D_L39_0033AB08[type].g = g;
}
/* localdecomp:end func_L39_00668C90 */

/* localdecomp:start func_L39_00668CD8 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

extern Vec4 D_L39_0025F760;
extern s32 func_003D3CB0(Vec4 *, Vec4 *, s32, s32, s32);

/* Drops a position to the ground: casts a line from 10 units above to 10 below, skipping the
   given moby, and writes the hit point, or the lower end when nothing is hit. */
void func_L39_00668CD8(s32 skip_moby, Vec4 *pos)
{
    Vec4 from;
    Vec4 to;

    from.q = pos->q;
    to.q = from.q;
    to.f[2] -= 10.0f;
    from.f[2] += 10.0f;
    if (func_003D3CB0(&from, &to, 4, skip_moby, 0)) {
        pos->q = D_L39_0025F760.q;
    } else {
        pos->q = to.q;
    }
}
/* localdecomp:end func_L39_00668CD8 */
