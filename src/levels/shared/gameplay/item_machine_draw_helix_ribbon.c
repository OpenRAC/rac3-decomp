#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/item_machine_draw_helix_ribbon.h"

typedef struct {
    u8 pad0[16];
    s32 unk10;
} ItemMachineItemClass;
typedef struct {
    u8 pad0[220];
    s32 unkDC;
} ItemMachineItemVars;
typedef struct {
    u8 pad0[36];
    ItemMachineItemClass *unk24;
    u8 pad28[52 - 40];
    u16 unk34;
    u8 pad36[104 - 54];
    ItemMachineItemVars *pVars;
    u8 pad6C[152 - 108];
    s32 unk98;
    u8 pad9C[256 - 156];
} ItemMachineItemMoby;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} ItemMachineVars;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} ItemMachineClass;
typedef struct {
    u8 pad0[0x36];
    s16 f36;
    u8 pad38[0x100 - 0x38];
} M_003A0200;
typedef struct {
    u8 pad0[0x24];
    ItemMachineClass *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x43 - 0x30];
    u8 f43;
    u8 pad44[0x68 - 0x44];
    ItemMachineVars *f68;
} ItemMachineMoby;

/* declared by functions of L02_003A0158.c, which this file was cut from */
extern void item_machine_draw_helix_ribbon(u8 *o, s32 a);

/* localdecomp:start func_L02_003A04D0 */
#include "vu0.h"
typedef int u128_003A04D0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A04D0;
typedef struct { u8 pad0[8]; f32 progress; f32 helix_tighten; f32 helix_angle; u8 red; u8 green; u8 blue; } ItemMachineHelixVars;
typedef struct { f32 x, y, z; } HelixRibbonVertex;
typedef struct { f32 u, v; } HelixRibbonUv;
extern HelixRibbonVertex item_machine_helix_positions[];
extern u32 item_machine_helix_colors[];
extern HelixRibbonUv item_machine_helix_uvs[];
extern void fx_strip_vu1_setup(void);
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void fx_strip(s32, void *, void *, void *, s32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draws a helix ribbon rising around the machine as far as the current progress, with a glow at
   its tip. When the second argument is set it draws the thin white version. */
void item_machine_draw_helix_ribbon(u8 *moby, s32 white_core) {
    ItemMachineHelixVars *pvars = *(ItemMachineHelixVars **)(moby + 0x68);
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

    fx_strip_vu1_setup();
    packet_set_gs_register(6, fx_tex0(0x17));
    packet_set_gs_register(0x14, 0xFF9000000260);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x42, 0x4000000044);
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
        angle = angle_wrap_front(pvars->helix_angle + frac * 25.1327419f);
        *(u128_003A04D0 *)&v = 0;
        v.x = fast_cos(angle) * radius;
        v.y = fast_sin(angle) * radius;
        v.z = zz;
        off = v;
        k = vertex_count + 1;
        vec_add_ab(&v, &center, &off);
        item_machine_helix_positions[vertex_count + 1].x = v.x;
        item_machine_helix_positions[vertex_count + 1].y = v.y;
        item_machine_helix_positions[vertex_count].x = v.x;
        item_machine_helix_positions[vertex_count].y = v.y;
        item_machine_helix_positions[vertex_count].z = v.z + half_width;
        item_machine_helix_positions[vertex_count + 1].z = v.z - half_width;
        if (white_core != 0) {
            color = ((s32)(frac / pvars->progress * 127.0f) << 24) | 0xFFFFFF;
            item_machine_helix_colors[vertex_count + 1] = color;
            item_machine_helix_colors[vertex_count] = color;
        } else {
            color = ((s32)(frac / pvars->progress * 128.0f) << 24) | (pvars->blue << 16) | (pvars->green << 8) | pvars->red;
            item_machine_helix_colors[k] = color;
            item_machine_helix_colors[vertex_count] = color;
        }
        vertex_count += 2;
        if (done) {
            break;
        }
    } while (vertex_count < 40);
    for (i = 0; i < vertex_count; i++) {
        item_machine_helix_uvs[i].u = i / 2;
        item_machine_helix_uvs[i].v = !(i & 1) ? 1.0f : 0.0f;
    }
    fx_strip(vertex_count, item_machine_helix_positions, item_machine_helix_colors, item_machine_helix_uvs, 1);
    *(u128_003A04D0 *)&v = 0;
    v.x = item_machine_helix_positions[vertex_count - 1].x;
    v.y = item_machine_helix_positions[vertex_count - 1].y;
    v.z = item_machine_helix_positions[vertex_count - 1].z + half_width;
    off = v;
    if (white_core != 0) {
        fx_billboard(&off, 0x31, 0x7FFFFFFF, 1, 0.3f, 0.08f, 0.7853982f);
    } else {
        fx_billboard(&off, 0x31, (pvars->blue << 16) | 0x40000000 | (pvars->green << 8) | pvars->red, 1, 0.75f, 0.08f, 0.0f);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L02_003A04D0 */

/* localdecomp:start func_L02_003A0978 */
#include "vu0.h"

typedef int u128_003A0978 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003A0978;

extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 zero_vector;
__asm__(".extern D_L02_001D66B0, 16");
extern u8 *particle_type_89_textures_florana[];

/* Spawns a pair of particles at a random point of the machine's helix, one in the helix color
   and a smaller pale one. */
void item_machine_spawn_helix_sparks(u8 *moby) {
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
    frac = rand_range(0.0f, *(f32 *)(pvars + 8));
    start_radius = *(f32 *)(pvars + 0xC) * -0.79999995f + 0.9f;
    radius = start_radius + (0.1f - start_radius) * frac;
    angle = rand_angle();
    height = *(f32 *)(pvars + 8) - 0.5f;
    if (height < 0.0f) {
        height = 0.0f;
    }
    *(u128_003A0978 *)&v10 = 0;
    height *= 3.0f;
    height += frac * 3.0f;
    v10.x = radius * fast_sin(angle);
    v10.y = radius * fast_cos(angle);
    v10.z = height;
    *(u128_003A0978 *)&pos = *(u128_003A0978 *)&v10;
    vec_add_ab(&pos, moby + 0x10, &pos);
    lifetime = rand_int(-10, 10) + 30;
    size = rand_range(-0.1f, 0.1f) + 0.3f;
    color = pvars[0x16] << 16 | pvars[0x15] << 8 | pvars[0x14];
    b5 = 0;
    r = rand_below(2);
    particle = particle_spawn_flame(&pos, &zero_vector, lifetime, color, r ? -1 : 1, 0x40, 0x20,
                          size * 210000.0f, size * 210000.0f, 0.0016000001f, 0);
    if (particle != 0) {
        b5 = particle[8] + 0x20;
        particle[2] = *particle_type_89_textures_florana[0];
    }
    r = rand_below(2);
    particle = particle_spawn_flame(&pos, &zero_vector, lifetime, 0xF7F7F7, r ? -1 : 1, 0x30, 0x30,
                          size * 0.4f * 210000.0f, size * 0.4f * 210000.0f, 0.0016000001f, 0);
    if (particle != 0) {
        particle[2] = *particle_type_89_textures_florana[0];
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
} ItemMachineBurstVars;
typedef struct { u8 pad0[0x10]; V_003A0C18 pos; u8 pad20[0xE0]; } ItemMachineBurstItemMoby;
typedef struct { u8 pad0[0x68]; ItemMachineBurstVars *x68; } ItemMachineBurstMoby;

extern u8 particle_type_textures[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C_003A0C18, 16");
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void vec_set_length(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Returns the moby with the given index; each moby record is 0x100 bytes. */
static __inline__ ItemMachineBurstItemMoby *moby_003A0C18(s32 index) {
    return (ItemMachineBurstItemMoby *)(moby_array + (index << 8));
}

/* Spawns a burst of 40 particle pairs in a ring around the item being produced, moving outward. */
void item_machine_spawn_ring_burst(ItemMachineBurstMoby *moby) {
    ItemMachineBurstVars *pvars = moby->x68;
    ItemMachineBurstItemMoby *item;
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
    fx_table = particle_type_textures;
    for (i = 0; i < 40; i++) {
        *(u128_003A0C18 *)&pos = 0;
        first_byte8 = 0;
        pos.x = fast_sin(angle) * 0.4f;
        pos.y = fast_cos(angle) * 0.4f;
        pos.z = 1.75f;
        *(u128_003A0C18 *)&velocity = *(u128_003A0C18 *)&pos;
        vec_add_ba(&pos, &item->pos, &velocity);
        velocity.z = 0.0f;
        vec_set_length(&velocity, &velocity, (rand_range(-1.0f, 1.0f) + 10.0f) * (1.2f / 60.0f));
        lifetime = rand_int(0xF, 0x19);
        size = rand_range(-0.1f, 0.1f) + 0.5f;
        b = rand_range(-4.0f, 4.0f) + 15.0f;
        color = (pvars->blue << 16) | (pvars->green << 8) | pvars->red;
        d1 = rand_below(2);
        b = b * (0.4f / 1000.0f);
        particle = particle_spawn_flame(&pos, &velocity, lifetime, color, d1 != 0 ? -1 : 1, 0x40, 0x20, size * 210000.0f,
                              size * 210000.0f, b, 0);
        if (particle != 0) {
            first_byte8 = particle[8] + 0x20;
            particle[2] = **(u8 **)(fx_table + 0x164);
        }
        particle = particle_spawn_flame(&pos, &velocity, lifetime, 0xF7F7F7, rand_below(2) != 0 ? -1 : 1, 0x30, 0x30,
                              size * 0.4f * 210000.0f, size * 0.4f * 210000.0f, b, 0);
        if (particle != 0) {
            particle[2] = **(u8 **)(fx_table + 0x164);
            particle[8] = first_byte8;
        }
        angle = angle_add(angle, 0.15707964f);
    }
}
/* localdecomp:end func_L02_003A0C18 */
