#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
#include "vu0.h"
#include "structs/moby.h"
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* localdecomp:start func_L02_0039EE78 */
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

extern u8 particle_type_textures_florana_us[];
extern u8 *D_L02_001DEA1C_0039EE78;
__asm__(".extern D_L02_001DEA1C_0039EE78, 16");
extern void vec_set_length_us(void *, void *, f32);
extern f32 angle_add_us(f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x164];
    /* 0x164 */ u8 *unk_164;
} ItemMachineDrawHelixRibbon2Data;


static __inline__ struct Moby *moby_003A0C18(s32 idx) {
    return (struct Moby *)(D_L02_001DEA1C_0039EE78 + (idx << 8));
}

/* Spawns a burst of 40 particle pairs in a ring around the item being produced, moving outward.
   */
void item_machine_spawn_ring_burst_us(struct Moby *o) {
    ItemMachineBurstVars *m = o->pvar;
    struct Moby *e;
    vu0_v4 v0;
    vu0_v4 v10;
    f32 ang;
    f32 a;
    f32 b;
    s32 i;
    s32 c1;
    s32 col;
    s32 keep;
    ItemMachineDrawHelixRibbon2Data *tb;
    s32 d1;
    struct Particle *p;

    e = m->use_alt != 0 ? moby_003A0C18(m->alt_item_index) : moby_003A0C18(m->item_index);
    ang = 0.0f;
    tb = particle_type_textures_florana_us;
    for (i = 0; i < 40; i++) {
        *(vu0_q *)&v10 = 0;
        keep = 0;
        v10.x = fast_sin_us(ang) * 0.4f;
        v10.y = fast_cos_us(ang) * 0.4f;
        v10.z = 1.75f;
        v0 = v10;
        vec_add_ba(&v10, &e->position, &v0);
        v0.z = 0.0f;
        vec_set_length_us(&v0, &v0, (rand_range_us(-1.0f, 1.0f) + 10.0f) * (1.0f / 60.0f));
        c1 = rand_int_us(0xF, 0x19);
        a = rand_range_us(-0.1f, 0.1f) + 0.5f;
        b = rand_range_us(-4.0f, 4.0f) + 15.0f;
        col = (m->blue << 16) | (m->green << 8) | m->red;
        d1 = rand_below_us(2);
        b = b * (0.4f / 1440.0f);
        p = particle_spawn_flame(&v10, &v0, c1, col, d1 != 0 ? -1 : 1, 0x40, 0x20, a * 210000.0f,
                              a * 210000.0f, b, 0);
        if (p != 0) {
            keep = p->spin + 0x20;
            p->texture = *tb->unk_164;
        }
        p = particle_spawn_flame(&v10, &v0, c1, 0xF7F7F7, rand_below_us(2) != 0 ? -1 : 1, 0x30, 0x30,
                              a * 0.4f * 210000.0f, a * 0.4f * 210000.0f, b, 0);
        if (p != 0) {
            p->texture = *tb->unk_164;
            p->spin = keep;
        }
        ang = angle_add_us(ang, 0.15707964f);
    }
}
/* localdecomp:end func_L02_0039EE78 */
