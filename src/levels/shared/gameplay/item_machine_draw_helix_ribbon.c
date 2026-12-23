#include "common.h"

typedef struct {
    u8 pad0[16];
    s32 unk10;
} C39E3B8;
typedef struct {
    u8 pad0[220];
    s32 unkDC;
} V39E3B8;
typedef struct {
    u8 pad0[36];
    C39E3B8 *unk24;
    u8 pad28[52 - 40];
    u16 unk34;
    u8 pad36[104 - 54];
    V39E3B8 *pVars;
    u8 pad6C[152 - 108];
    s32 unk98;
    u8 pad9C[256 - 156];
} M39E3B8;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} V_003A0200;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} C_003A0200;
typedef struct {
    u8 pad0[0x36];
    s16 f36;
    u8 pad38[0x100 - 0x38];
} M_003A0200;
typedef struct {
    u8 pad0[0x24];
    C_003A0200 *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x43 - 0x30];
    u8 f43;
    u8 pad44[0x68 - 0x44];
    V_003A0200 *f68;
} O_003A0200;

/* declared by functions of L02_003A0158.c, which this file was cut from */
extern void func_L02_003A04D0(u8 *o, s32 a);

/* localdecomp:start func_L02_003A04D0 */
#include "vu0.h"
typedef int u128_003A04D0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A04D0;
typedef struct { u8 pad0[8]; f32 progress; f32 helix_tighten; f32 helix_angle; u8 red; u8 green; u8 blue; } M_003A04D0;
typedef struct { f32 x, y, z; } P_003A04D0;
typedef struct { f32 u, v; } T_003A04D0;
extern P_003A04D0 D_L02_002A1650[];
extern u32 D_L02_002A18A8[];
extern T_003A04D0 D_L02_002A1970[];
extern void func_0038C750(void);
extern long func_00389598(s32);
extern void func_003A9440(s32, unsigned long);
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

/* Draws a helix ribbon rising around the machine as far as the current progress, with a glow at
   its tip. When the second argument is set it draws the thin white version. */
void func_L02_003A04D0(u8 *moby, s32 white_core) {
    M_003A04D0 *pvars = *(M_003A04D0 **)(moby + 0x68);
    V_003A04D0 center;
    V_003A04D0 off;
    V_003A04D0 v;
    f32 half_width;
    f32 z;
    f32 start_radius;
    f32 frac;
    f32 radius;
    f32 angle;
    f32 zz;
    f32 step;
    f32 dr;
    s32 done;
    s32 vertex_count;
    s32 color;
    s32 i;
    s32 k;

    func_0038C750();
    func_003A9440(6, func_00389598(0x17));
    func_003A9440(0x14, 0xFF9000000260);
    func_003A9440(8, 0);
    func_003A9440(0x42, 0x4000000044);
    center = *(V_003A04D0 *)(moby + 0x10);
    z = pvars->progress - 0.5f;
    if (z < 0.0f) {
        z = 0.0f;
    }
    z *= 3.0f;
    center.z += z;
    done = 0;
    vertex_count = 0;
    step = 0.05f;
    half_width = 0.2f;
    frac = -step;
    start_radius = 0.9f + pvars->helix_tighten * (0.1f - 0.9f);
    if (white_core != 0) {
        half_width *= 0.2f;
    }
    dr = 0.1f - start_radius;
    do {
        frac += step;
        if (pvars->progress <= frac) {
            frac = pvars->progress;
            done = 1;
        }
        radius = start_radius + dr * frac;
        zz = frac * 3.0f;
        angle = func_0038DB48(pvars->helix_angle + frac * 25.1327419f);
        *(u128_003A04D0 *)&v = 0;
        v.x = func_0038D098(angle) * radius;
        v.y = func_0038D0B0(angle) * radius;
        v.z = zz;
        off = v;
        k = vertex_count + 1;
        vec_add_ab(&v, &center, &off);
        D_L02_002A1650[vertex_count + 1].x = v.x;
        D_L02_002A1650[vertex_count + 1].y = v.y;
        D_L02_002A1650[vertex_count].x = v.x;
        D_L02_002A1650[vertex_count].y = v.y;
        D_L02_002A1650[vertex_count].z = v.z + half_width;
        D_L02_002A1650[vertex_count + 1].z = v.z - half_width;
        if (white_core != 0) {
            color = ((s32)(frac / pvars->progress * 127.0f) << 24) | 0xFFFFFF;
            D_L02_002A18A8[vertex_count + 1] = color;
            D_L02_002A18A8[vertex_count] = color;
        } else {
            color = ((s32)(frac / pvars->progress * 128.0f) << 24) | (pvars->blue << 16) | (pvars->green << 8) | pvars->red;
            D_L02_002A18A8[k] = color;
            D_L02_002A18A8[vertex_count] = color;
        }
        vertex_count += 2;
        if (done) {
            break;
        }
    } while (vertex_count < 40);
    for (i = 0; i < vertex_count; i++) {
        D_L02_002A1970[i].u = i / 2;
        D_L02_002A1970[i].v = !(i & 1) ? 1.0f : 0.0f;
    }
    func_003D3A24(vertex_count, D_L02_002A1650, D_L02_002A18A8, D_L02_002A1970, 1);
    *(u128_003A04D0 *)&v = 0;
    v.x = D_L02_002A1650[vertex_count - 1].x;
    v.y = D_L02_002A1650[vertex_count - 1].y;
    v.z = D_L02_002A1650[vertex_count - 1].z + half_width;
    off = v;
    if (white_core != 0) {
        func_003D9508(&off, 0x31, 0x7FFFFFFF, 1, 0.3f, 0.08f, 0.7853982f);
    } else {
        func_003D9508(&off, 0x31, (pvars->blue << 16) | 0x40000000 | (pvars->green << 8) | pvars->red, 1, 0.75f, 0.08f, 0.0f);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L02_003A04D0 */

/* localdecomp:start func_L02_003A0978 */
#include "vu0.h"

typedef int u128_003A0978 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003A0978;

extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 D_L02_001D66B0;
__asm__(".extern D_L02_001D66B0, 16");
extern u8 *D_L02_0021E23C[];

/* Spawns a pair of particles at a random point of the machine's helix, one in the helix color
   and a smaller pale one. */
void func_L02_003A0978(u8 *moby) {
    V4_003A0978 pos;
    V4_003A0978 v10;
    u8 *pvars;
    u8 *particle;
    f32 frac;
    f32 radius;
    f32 start_radius;
    f32 angle;
    f32 height;
    f32 size;
    s32 lifetime;
    s32 color;
    s32 b5;
    s32 r;

    pvars = *(u8 **)(moby + 0x68);
    frac = func_003824E0(0.0f, *(f32 *)(pvars + 8));
    start_radius = *(f32 *)(pvars + 0xC) * -0.79999995f + 0.9f;
    radius = start_radius + (0.1f - start_radius) * frac;
    angle = func_00382538();
    height = *(f32 *)(pvars + 8) - 0.5f;
    if (height < 0.0f) {
        height = 0.0f;
    }
    *(u128_003A0978 *)&v10 = 0;
    height *= 3.0f;
    height += frac * 3.0f;
    v10.x = radius * func_0038D0B0(angle);
    v10.y = radius * func_0038D098(angle);
    v10.z = height;
    *(u128_003A0978 *)&pos = *(u128_003A0978 *)&v10;
    vec_add_ab(&pos, moby + 0x10, &pos);
    lifetime = func_00382498(-10, 10) + 30;
    size = func_003824E0(-0.1f, 0.1f) + 0.3f;
    color = pvars[0x16] << 16 | pvars[0x15] << 8 | pvars[0x14];
    b5 = 0;
    r = func_00382468(2);
    particle = func_L01_0046FB40(&pos, &D_L02_001D66B0, lifetime, color, r ? -1 : 1, 0x40, 0x20,
                          size * 210000.0f, size * 210000.0f, 0.0016000001f, 0);
    if (particle != 0) {
        b5 = particle[8] + 0x20;
        particle[2] = *D_L02_0021E23C[0];
    }
    r = func_00382468(2);
    particle = func_L01_0046FB40(&pos, &D_L02_001D66B0, lifetime, 0xF7F7F7, r ? -1 : 1, 0x30, 0x30,
                          size * 0.4f * 210000.0f, size * 0.4f * 210000.0f, 0.0016000001f, 0);
    if (particle != 0) {
        particle[2] = *D_L02_0021E23C[0];
        particle[8] = b5;
    }
}
/* localdecomp:end func_L02_003A0978 */

/* localdecomp:start func_L02_003A0C18 */
#include "vu0.h"
typedef int u128_003A0C18 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A0C18;
typedef struct {
    s32 item_index;
    s32 alt_item_index;
    u8 pad8[0x14 - 0x8];
    u8 red;
    u8 green;
    u8 blue;
    u8 pad17;
    u8 use_alt;
} M_003A0C18;
typedef struct { u8 pad0[0x10]; V_003A0C18 pos; u8 pad20[0xE0]; } E_003A0C18;
typedef struct { u8 pad0[0x68]; M_003A0C18 *x68; } O_003A0C18;

extern u8 D_L02_0021E0D8[];
extern u8 *D_L02_001DE99C_003A0C18;
__asm__(".extern D_L02_001DE99C_003A0C18, 16");
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Returns the moby with the given index; each moby record is 0x100 bytes. */
static __inline__ E_003A0C18 *moby_003A0C18(s32 index) {
    return (E_003A0C18 *)(D_L02_001DE99C_003A0C18 + (index << 8));
}

/* Spawns a burst of 40 particle pairs in a ring around the item being produced, moving outward. */
void func_L02_003A0C18(O_003A0C18 *moby) {
    M_003A0C18 *pvars = moby->x68;
    E_003A0C18 *item;
    V_003A0C18 velocity;
    V_003A0C18 pos;
    f32 angle;
    f32 size;
    f32 b;
    s32 i;
    s32 lifetime;
    s32 color;
    s32 first_byte8;
    u8 *fx_table;
    s32 d1;
    u8 *particle;

    item = pvars->use_alt != 0 ? moby_003A0C18(pvars->alt_item_index) : moby_003A0C18(pvars->item_index);
    angle = 0.0f;
    fx_table = D_L02_0021E0D8;
    for (i = 0; i < 40; i++) {
        *(u128_003A0C18 *)&pos = 0;
        first_byte8 = 0;
        pos.x = func_0038D0B0(angle) * 0.4f;
        pos.y = func_0038D098(angle) * 0.4f;
        pos.z = 1.75f;
        *(u128_003A0C18 *)&velocity = *(u128_003A0C18 *)&pos;
        vec_add_ba(&pos, &item->pos, &velocity);
        velocity.z = 0.0f;
        func_0038CF68(&velocity, &velocity, (func_003824E0(-1.0f, 1.0f) + 10.0f) * (1.2f / 60.0f));
        lifetime = func_00382498(0xF, 0x19);
        size = func_003824E0(-0.1f, 0.1f) + 0.5f;
        b = func_003824E0(-4.0f, 4.0f) + 15.0f;
        color = (pvars->blue << 16) | (pvars->green << 8) | pvars->red;
        d1 = func_00382468(2);
        b = b * (0.4f / 1000.0f);
        particle = func_L01_0046FB40(&pos, &velocity, lifetime, color, d1 != 0 ? -1 : 1, 0x40, 0x20, size * 210000.0f,
                              size * 210000.0f, b, 0);
        if (particle != 0) {
            first_byte8 = particle[8] + 0x20;
            particle[2] = **(u8 **)(fx_table + 0x164);
        }
        particle = func_L01_0046FB40(&pos, &velocity, lifetime, 0xF7F7F7, func_00382468(2) != 0 ? -1 : 1, 0x30, 0x30,
                              size * 0.4f * 210000.0f, size * 0.4f * 210000.0f, b, 0);
        if (particle != 0) {
            particle[2] = **(u8 **)(fx_table + 0x164);
            particle[8] = first_byte8;
        }
        angle = func_0038DAB8(angle, 0.15707964f);
    }
}
/* localdecomp:end func_L02_003A0C18 */
