#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* localdecomp:start func_L09_005012D8 */
/* rac3 src/levels/02_florana/hero/hero_floor_material_florana.c: `hero_floor_material_tyhrranosis`, matched on master */


extern struct Hero hero;
extern u8 gravity_boots_owned[];
__asm__(".extern D_00142CAD, 16");
extern s32 hero_max_health[];
__asm__(".extern D_00142668, 16");
extern void zero_qwords();
extern void hero_damage();
extern void hero_guise_end();
extern void hero_change_state_tyhrranosis();

/* Reacts to the collision material under the hero: clears and then sets the per-material flags,
   hurts him on material 0x11 for an eighth of maximum health, and changes hero state on other
   materials (probably bouncy surfaces and water). */
void hero_floor_material_tyhrranosis(void) {
    s16 material;
    u8 saved_flag;
    material = hero.ground_type;
    saved_flag = hero.ground_sound_class;
    zero_qwords(&hero.ground_type, 0x10);
    hero.ground_sound_class = saved_flag;
    hero.ground_type = material;
    hero.wading = 0;
    hero.gravity_boots_on = 0;
    if (hero.tilt_disabled != 0) return;
    /* BUG: both branches do the same. */
    if (hero.ground_frames != 0) {
        if (material == -1) return;
    } else {
        if (material == -1) return;
    }
    if (material == 2 || material == 0x11 || material == 0x12) {
        if (hero.unk_1DE == 0 && (hero.frames_off_any == 0 || hero.ground_clearance < 2.5f)) {
            hero.walk_slow_flag = 1;
            if (hero.body_kind == 0 && gravity_boots_owned[0] != 0) hero.gravity_boots_on = 1;
        }
    }
    if (material == 0x11) {
        if (hero.invulnerable_frames == 0 && hero.frames_off_any == 0 && hero.state_type != 7) {
            hero_damage(hero_max_health[0] / 8);
            hero.invulnerable_frames = 0x4B;
            hero_change_state_tyhrranosis(0xB1, 1);
        }
    }
    if (material == 0xE) {
        hero.in_puddle = 1;
        hero.water_depth = 0.2f;
        hero.water_height = hero.ground_z + 0.2f;
    }
    if (material == 0) {
        f32 d = hero.water_height - hero.ground_z;
        hero.water_depth = d;
        if (d < 0.85f && 0.25f < d) hero.wading = 1;
        hero.in_puddle = 1;
    }
    if (material == 3) hero.on_material_3 = 1;
    if (material == 0xB) hero.on_material_11 = 1;
    if (material == 7) hero.strafe_flag_wade = 1;
    if (material == 0xD) hero.on_material_13 = 1;
    if (material == 8 || material == 0x12) hero.on_no_jump_ground = 1;
    if (material == 0xC) hero.on_no_jump_ground = 1;
    if (hero.body_kind == 1) {
        if (hero.on_material_13 != 0 && hero.state != 0x50) {
            f32 a = hero.pos.z; f32 b = hero.water_height;
            f32 e = __builtin_fabsf(b - (a + 0.15f));
            if (e < 0.5f && 0.0f < b - a && (hero.vel.z < 0.0f || hero.state == 0x80)) {
                hero_change_state_tyhrranosis(0x50, 1); return;
            }
        }
    } else if (hero.on_material_13 != 0 && hero.state != 0x81) {
        f32 a = hero.pos.z; f32 b = hero.water_height;
        f32 e = __builtin_fabsf(b - (a + 0.25f));
        if (e < 1.0f && 0.0f < b - a && (hero.vel.z < 0.0f || hero.state == 0x80)) {
            hero_guise_end();
            hero_change_state_tyhrranosis(0x81, 1); return;
        }
    }
    if (hero.on_material_3 != 0 && hero.state != 0x6A) {
        s32 c = hero.state;
        if (c != 0x7D) {
            f32 a = hero.pos.z; f32 b = hero.quicksand_height;
            f32 e = __builtin_fabsf(b - (a + 0.25f));
            if (e < 1.0f) {
                if (!(0.0f < b - a)) goto l10;
                if (!(c == 0x6B && hero.past_jump_apex == 0) && (hero.vel.z < 0.0f || c == 0x80)) {
                    hero_guise_end();
                    if (hero.health == 0) { hero_change_state_tyhrranosis(0x7D, 1); return; }
                    hero_change_state_tyhrranosis(0x6A, 1); return;
                }
            }
        }
    }
l10:
    if (hero.on_material_11 != 0 && hero.state != 0x7D && hero.state != 0x79) {
        f32 a = hero.pos.z; f32 b = hero.quicksand_height;
        f32 e = __builtin_fabsf(b - (a + 0.25f));
        if (e < 1.0f && 0.0f < b - a && (hero.vel.z < 0.0f || hero.state == 0x80)) {
            hero_guise_end();
            hero_change_state_tyhrranosis(0x7D, 1);
        }
    }
}
/* localdecomp:end func_L09_005012D8 */
