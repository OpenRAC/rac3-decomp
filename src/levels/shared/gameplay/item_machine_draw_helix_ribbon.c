#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/item_machine_draw_helix_ribbon.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particle.h"


typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} ItemMachineVars;

/* declared by functions of L02_003A0158.c, which this file was cut from */
extern void item_machine_draw_helix_ribbon(struct Moby *o, s32 a);

/* localdecomp:start func_L02_003A04D0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 u, v;
} HelixRibbonUv;
extern Vec3f item_machine_helix_positions[];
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
void item_machine_draw_helix_ribbon(struct Moby *moby, s32 white_core) {
    struct ItemMachineVars *pvars = moby->pvar;
    vu0_v4 center;
    vu0_v4 off;
    vu0_v4 v;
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
    center = *(vu0_v4 *)&moby->position;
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
        angle = angle_wrap_front(pvars->helix_angle + frac * DEG_TO_RAD(1440.0f));
        *(vu0_q *)&v = 0;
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
            color = ((s32)(frac / pvars->progress * 128.0f) << 24) | (pvars->blue << 16) | (pvars->green << 8) | pvars->unk_14;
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
    *(vu0_q *)&v = 0;
    v.x = item_machine_helix_positions[vertex_count - 1].x;
    v.y = item_machine_helix_positions[vertex_count - 1].y;
    v.z = item_machine_helix_positions[vertex_count - 1].z + half_width;
    off = v;
    if (white_core != 0) {
        fx_billboard(&off, 0x31, 0x7FFFFFFF, 1, 0.3f, 0.08f, DEG_TO_RAD(45.0f));
    } else {
        fx_billboard(&off, 0x31, (pvars->blue << 16) | 0x40000000 | (pvars->green << 8) | pvars->unk_14, 1, 0.75f, 0.08f, 0.0f);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L02_003A04D0 */

/* localdecomp:start func_L02_003A0978 */
#include "vu0.h"


extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 zero_vector;
__asm__(".extern D_L02_001D66B0, 16");
extern u8 *particle_type_89_textures_florana[];

/* Spawns a pair of particles at a random point of the machine's helix, one in the helix color
   and a smaller pale one. */
void item_machine_spawn_helix_sparks(struct Moby *moby) {
    vu0_v4 pos;
    vu0_v4 v10;
    struct ItemMachineVars *pvars;
    struct Particle *particle;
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

    pvars = moby->pvar;
    frac = rand_range(0.0f, pvars->progress);
    start_radius = pvars->helix_tighten * -0.79999995f + 0.9f;
    radius = start_radius + (0.1f - start_radius) * frac;
    angle = rand_angle();
    height = pvars->progress - 0.5f;
    if (height < 0.0f) {
        height = 0.0f;
    }
    *(vu0_q *)&v10 = 0;
    height *= 3.0f;
    height += frac * 3.0f;
    v10.x = radius * fast_sin(angle);
    v10.y = radius * fast_cos(angle);
    v10.z = height;
    pos = v10;
    vec_add_ab(&pos, &moby->position, &pos);
    lifetime = rand_int(-10, 10) + 30;
    size = rand_range(-0.1f, 0.1f) + 0.3f;
    color = pvars->blue << 16 | pvars->green << 8 | pvars->unk_14;
    b5 = 0;
    r = rand_below(2);
    particle = particle_spawn_flame(&pos, &zero_vector, lifetime, color, r ? -1 : 1, 0x40, 0x20,
                          size * 210000.0f, size * 210000.0f, 0.0016000001f, 0);
    if (particle != 0) {
        b5 = particle->spin + 0x20;
        particle->texture = *particle_type_89_textures_florana[0];
    }
    r = rand_below(2);
    particle = particle_spawn_flame(&pos, &zero_vector, lifetime, 0xF7F7F7, r ? -1 : 1, 0x30, 0x30,
                          size * 0.4f * 210000.0f, size * 0.4f * 210000.0f, 0.0016000001f, 0);
    if (particle != 0) {
        particle->texture = *particle_type_89_textures_florana[0];
        particle->spin = b5;
    }
}
/* localdecomp:end func_L02_003A0978 */

/* localdecomp:start func_L02_003A0C18 */
#include "vu0.h"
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

extern u8 particle_type_textures[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C_003A0C18, 16");
extern void vec_set_length(void *, void *, f32);
extern f32 angle_add(f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x164];
    /* 0x164 */ u8 *unk_164;
} ItemMachineDrawHelixRibbonFxTable;


/* Returns the moby with the given index; each moby record is 0x100 bytes. */
static __inline__ struct Moby *moby_003A0C18(s32 index) {
    return (struct Moby *)(moby_array + (index << 8));
}

/* Spawns a burst of 40 particle pairs in a ring around the item being produced, moving outward. */
void item_machine_spawn_ring_burst(struct Moby *moby) {
    ItemMachineBurstVars *pvars = moby->pvar;
    struct Moby *item;
    vu0_v4 velocity;
    vu0_v4 pos;
    f32 angle;
    f32 size;
    f32 b;
    s32 i;
    s32 lifetime;
    s32 color;
    s32 first_byte8;
    ItemMachineDrawHelixRibbonFxTable *fx_table;
    s32 d1;
    struct Particle *particle;

    item = pvars->use_alt != 0 ? moby_003A0C18(pvars->alt_item_index) : moby_003A0C18(pvars->item_index);
    angle = 0.0f;
    fx_table = particle_type_textures;
    for (i = 0; i < 40; i++) {
        *(vu0_q *)&pos = 0;
        first_byte8 = 0;
        pos.x = fast_sin(angle) * 0.4f;
        pos.y = fast_cos(angle) * 0.4f;
        pos.z = 1.75f;
        velocity = pos;
        vec_add_ba(&pos, &item->position, &velocity);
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
            first_byte8 = particle->spin + 0x20;
            particle->texture = *fx_table->unk_164;
        }
        particle = particle_spawn_flame(&pos, &velocity, lifetime, 0xF7F7F7, rand_below(2) != 0 ? -1 : 1, 0x30, 0x30,
                              size * 0.4f * 210000.0f, size * 0.4f * 210000.0f, b, 0);
        if (particle != 0) {
            particle->texture = *fx_table->unk_164;
            particle->spin = first_byte8;
        }
        angle = angle_add(angle, 0.15707964f);
    }
}
/* localdecomp:end func_L02_003A0C18 */
