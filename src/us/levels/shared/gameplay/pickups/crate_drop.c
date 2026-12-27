#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/globals_ui.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_0033B940 */


extern s32 crate_debris_count_us;
__asm__(".extern D_L01_001DCFF0, 4");
extern u8 help_slots_us[];
extern struct Hero hero_us;
extern u8 *particle_type_textures_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u16 crate_1fa_help_count_us[];

extern s32 rand_below_us(s32);
extern void moby_killed_us(void *, s32, s32);
extern s32 help_show(s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void rand_direction_us(void *, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void particle_spawn_ray_us(void *, void *, s32, f32);
extern s32 ammo_crate_pick(void *, s32 *);
extern void ammo_pickup_spawn_us(void *, s32, s32, s32);


/* Gives out what a broken crate holds: bolts, the 0x1F7 crate's doubled-bolts timer and its
   effects, or ammo pickups for a gun chosen at random, preferring the one in pvars +0xFB. */
void crate_drop_us(struct Moby *self) {
    struct CrateVars *t;
    s32 lv;
    s32 k;
    s32 n;
    s32 cnt;
    s32 x;
    s32 sel;
    struct HelpSlots *sv;
    struct Particle *p;
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    f32 big;

    t = self->pvar;
    x = t->unk_F6 == 0;
    if (self->oclass == 0x1F5 || self->oclass == 0x200 ||
        self->oclass == 0x1F7 || self->oclass == 0x1FA) {
        x = 0;
    }
    if (x != 0) {
        lv = crate_debris_count_us;
        if (lv >= 21) {
            k = 0;
        } else if (lv >= 11) {
            k = 1;
        } else {
            k = 2;
        }
        moby_killed_us(self, 0x100, rand_below_us(2) + k);
        return;
    }
    if (self->oclass == 0x1F5 || self->oclass == 0x200) {
        goto tail;
    }
    if (self->oclass == 0x1F7) {
        sv = help_slots_us;
        if (((CrateDropData *)sv)->unk_F048 == 0) {
            help_show(0x1406, 0x108);
            if (((CrateDropData *)sv)->unk_F048 == 0) {
                ((CrateDropData *)sv)->unk_F048 = 1;
            }
        }
        hero_us.bolt_mult_exp = hero_us.bolt_mult_exp + 1;
        big = 157500.0f;
        hero_us.bolt_mult_timer = hero_us.bolt_mult_timer + 1800;
        bolts_drop_level(self, 1, 0.0f);
        k = 1;
        v0 = self->position;
        v0.z = v0.z + 0.5f;
        do {
            p = particle_spawn_ember_us(&v0, zero_vector_us_l01, 60, 6, 0x904020, (s32)rand_range_signed_us(1.0f, -1.0f),
                                  big * 6.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
            if (p != 0) {
                p->texture = particle_type_textures_us[0x170 / 4][1];
            }
            k--;
        } while (k >= 0);
        k = 1;
        do {
            p = particle_spawn_ember_us(&v0, zero_vector_us_l01, 60, 0x7F, 0x804020, (s32)rand_range_signed_us(1.0f, -1.0f),
                                  big * 5.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
            if (p != 0) {
                p->texture = particle_type_textures_us[0x170 / 4][0];
            }
            k--;
        } while (k >= 0);
        n = 0x1D;
        do {
            rand_direction_us(&v1, 1.5f, 2.0f);
            vec_add_ab(&v1, &v1, &v0);
            vec_sub_ab(&v2, &v0, &v1);
            vec_set_length_us(&v2, &v2, 0.333333343f);
            particle_spawn_ray_us(&v1, &v2, 0x2D, 5.0f);
            n--;
        } while (n >= 0);
        goto tail;
    }
    if (self->oclass == 0x1FA) {
        t->linked->class_byte = 1;
        t->linked->parent = 0;
        if (crate_1fa_help_count_us[0] == 0) {
            help_show(0x1409, 0x10B);
        }
        goto tail;
    }
    switch (t->state) {
    case 1: sel = 0x27; break;
    case 2: sel = 0x2F; break;
    case 3: sel = 0x47; break;
    case 4: sel = 0x37; break;
    case 5: sel = 0x6F; break;
    case 6: sel = 0x3F; break;
    case 7: sel = 0x5F; break;
    case 8: sel = 0x11; break;
    case 9: sel = 0x7F; break;
    case 10: sel = 0x77; break;
    case 11: sel = 0x57; break;
    case 12: sel = 0x4F; break;
    case 13: sel = 0x67; break;
    case 14: sel = 0x97; break;
    case 15: sel = 0x13; break;
    case 16: sel = 0x16; break;
    case 0:
    default: sel = -1; break;
    }
    x = sel;
    cnt = ammo_crate_pick(self, &x);
    for (k = 0; k < cnt; k++) {
        ammo_pickup_spawn_us(&self->position, x, -1, 0);
    }
tail:
    if (self->bolts != 0) {
        self->bolts = 0;
    }
    moby_killed_us(self, 0x100, 0);
}
/* localdecomp:end func_L01_0033B940 */
