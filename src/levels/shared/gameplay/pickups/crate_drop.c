#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/globals_ui.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0033C030 */


extern s32 crate_debris_count;
__asm__(".extern D_L01_001DCFB0, 4");
extern u8 help_slots[];
extern struct Hero hero;
extern u8 *particle_type_textures[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u16 crate_1fa_help_count[];

extern s32 rand_below(s32);
extern void moby_killed(void *, s32, s32);
extern s32 help_show(s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern f32 rand_range_signed(f32, f32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void rand_direction(void *, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void particle_spawn_ray(void *, void *, s32, f32);
extern s32 ammo_crate_pick(void *, s32 *);
extern void ammo_pickup_spawn(void *, s32, s32, s32);


/* Gives out what a broken crate holds: bolts, the 0x1F7 crate's doubled-bolts timer and its
   effects, or ammo pickups for a gun chosen at random, preferring the one in pvars +0xFB. */
void crate_drop(struct Moby *crate) {
    struct CrateVars *vars;
    s32 recent_debris;
    s32 k;
    s32 n;
    s32 count;
    s32 x;
    s32 wanted_item;
    struct HelpSlots *sv;
    struct Particle *p;
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    f32 size;

    vars = crate->pvar;
    x = vars->unk_F6 == 0;
    if (crate->oclass == 0x1F5 || crate->oclass == 0x200 ||
        crate->oclass == 0x1F7 || crate->oclass == 0x1FA) {
        x = 0;
    }
    if (x != 0) {
        recent_debris = crate_debris_count;
        if (recent_debris >= 21) {
            k = 0;
        } else if (recent_debris >= 11) {
            k = 1;
        } else {
            k = 2;
        }
        moby_killed(crate, 0x100, rand_below(2) + k);
        return;
    }
    if (crate->oclass == 0x1F5 || crate->oclass == 0x200) {
        goto tail;
    }
    if (crate->oclass == 0x1F7) {
        sv = help_slots;
        if (((CrateDropData *)sv)->unk_F048 == 0) {
            help_show(0x1406, 0x108);
            if (((CrateDropData *)sv)->unk_F048 == 0) {
                ((CrateDropData *)sv)->unk_F048 = 1;
            }
        }
        hero.bolt_mult_exp = hero.bolt_mult_exp + 1;
        size = 157500.0f;
        hero.bolt_mult_timer = hero.bolt_mult_timer + 1500;
        bolts_drop_level(crate, 1, 0.0f);
        k = 1;
        v0 = crate->position;
        v0.z = v0.z + 0.5f;
        do {
            p = particle_spawn_ember(&v0, zero_vector, 50, 6, 0x904020, (s32)rand_range_signed(1.0f, -1.0f),
                                  size * 6.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
            if (p != 0) {
                p->texture = particle_type_textures[0x170 / 4][1];
            }
            k--;
        } while (k >= 0);
        k = 1;
        do {
            p = particle_spawn_ember(&v0, zero_vector, 50, 0x7F, 0x804020, (s32)rand_range_signed(1.0f, -1.0f),
                                  size * 5.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
            if (p != 0) {
                p->texture = particle_type_textures[0x170 / 4][0];
            }
            k--;
        } while (k >= 0);
        n = 0x1D;
        do {
            rand_direction(&v1, 1.5f, 2.0f);
            vec_add_ab(&v1, &v1, &v0);
            vec_sub_ab(&v2, &v0, &v1);
            vec_set_length(&v2, &v2, 0.40000004f);
            particle_spawn_ray(&v1, &v2, 0x25, 5.0f);
            n--;
        } while (n >= 0);
        goto tail;
    }
    if (crate->oclass == 0x1FA) {
        vars->linked->class_byte = 1;
        vars->linked->parent = 0;
        if (crate_1fa_help_count[0] == 0) {
            help_show(0x1409, 0x10B);
        }
        goto tail;
    }
    switch (vars->state) {
    case 1: wanted_item = 0x27; break;
    case 2: wanted_item = 0x2F; break;
    case 3: wanted_item = 0x47; break;
    case 4: wanted_item = 0x37; break;
    case 5: wanted_item = 0x6F; break;
    case 6: wanted_item = 0x3F; break;
    case 7: wanted_item = 0x5F; break;
    case 8: wanted_item = 0x11; break;
    case 9: wanted_item = 0x7F; break;
    case 10: wanted_item = 0x77; break;
    case 11: wanted_item = 0x57; break;
    case 12: wanted_item = 0x4F; break;
    case 13: wanted_item = 0x67; break;
    case 14: wanted_item = 0x97; break;
    case 15: wanted_item = 0x13; break;
    case 16: wanted_item = 0x16; break;
    case 0:
    default: wanted_item = -1; break;
    }
    x = wanted_item;
    count = ammo_crate_pick(crate, &x);
    for (k = 0; k < count; k++) {
        ammo_pickup_spawn(&crate->position, x, -1, 0);
    }
tail:
    if (crate->bolts != 0) {
        crate->bolts = 0;
    }
    moby_killed(crate, 0x100, 0);
}
/* localdecomp:end func_L01_0033C030 */
