#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/hero/hero_floor_material_florana.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L02_004BDA00 */
typedef struct A_4BDA00 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ HeroFloorMaterialFloranaView *unk_24;
} A_4BDA00;

extern struct Hero hero;
extern u8 gravity_boots_owned[];
__asm__(".extern D_00142CAD_4BDA00, 16");
extern s32 hero_max_health[];
__asm__(".extern D_00142668_4BDA00, 16");
extern void zero_qwords();
extern void hero_damage();
extern void hero_guise_end();
extern s32 hero_change_state_florana();

/* Florana's floor material check: clears the per-frame material flags, sets those for the
   material under the hero, hurts him on material 0x11 for an eighth of the value at `hero_max_health`
   (probably maximum health), and changes his state for liquid or hazard surfaces. */
void hero_floor_material_florana(void) {
    s16 material;
    u8 saved_byte;
    s32 grounded;
    material = hero.ground_type;
    saved_byte = hero.ground_sound_class;
    zero_qwords(&hero.ground_type, 0x10);
    hero.ground_sound_class = saved_byte;
    hero.ground_type = material;
    hero.wading = 0;
    hero.gravity_boots_on = 0;
    if (hero.tilt_disabled != 0) return;
    grounded = 0;
    if (hero.ground_frames != 0 || (hero.state == 0x80 && hero.ground_clearance < 0.4f)) grounded = 1;
    if (material == -1) return;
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
            hero_change_state_florana(0xB1, 1);
        }
    }
    if (material == 0xE) {
        hero.in_puddle = 1;
        hero.water_depth = 0.2f;
        hero.water_height = hero.ground_z + 0.2f;
    }
    if (material == 0) {
        f32 water_depth = hero.water_height - hero.ground_z;
        hero.water_depth = water_depth;
        if (water_depth < 0.85f && 0.25f < water_depth) hero.wading = 1;
        hero.in_puddle = 1;
    }
    if (material == 3) hero.on_material_3 = 1;
    if (material == 0xB) hero.on_material_11 = 1;
    if (material == 7) hero.strafe_flag_wade = 1;
    if (material == 0xD) hero.on_material_13 = 1;
    if (material == 1) hero.on_material_1 = material;
    if (material == 8 || material == 0x12) hero.on_no_jump_ground = 1;
    if (material == 0xC) hero.on_no_jump_ground = 1;
    if (hero.on_material_1 != 0 && grounded != 0 && (hero.state != 0x38 || hero.past_jump_apex != 0)) {
        hero_guise_end();
        if (hero.health != 0) { hero_change_state_florana(0x38, 1); return; }
        if (((struct A_4BDA00 *)hero.body_moby)->unk_24->unk_1A8 != 0) { hero_change_state_florana(0x7E, 1); return; }
        hero_change_state_florana(0x39, 1); return;
    }
    if (hero.body_kind == 1) {
        if (hero.on_material_13 != 0 && hero.state != 0x50) {
            f32 hero_z = hero.pos.z; f32 surface_z = hero.water_height;
            f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.15f));
            if (gap < 0.5f && 0.0f < surface_z - hero_z && (hero.vel.z < 0.0f || hero.state == 0x80)) {
                hero_change_state_florana(0x50, 1); return;
            }
        }
    } else if (hero.on_material_13 != 0 && hero.state != 0x81) {
        f32 hero_z = hero.pos.z; f32 surface_z = hero.water_height;
        f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.25f));
        if (gap < 1.0f && 0.0f < surface_z - hero_z && (hero.vel.z < 0.0f || hero.state == 0x80)) {
            hero_guise_end();
            hero_change_state_florana(0x81, 1); return;
        }
    }
    if (hero.on_material_3 != 0 && hero.state != 0x6A) {
        s32 state = hero.state;
        if (state != 0x7D) {
            f32 hero_z = hero.pos.z; f32 surface_z = hero.quicksand_height;
            f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.25f));
            if (gap < 1.0f) {
                if (!(0.0f < surface_z - hero_z)) goto l10;
                if (!(state == 0x6B && hero.past_jump_apex == 0) && (hero.vel.z < 0.0f || state == 0x80)) {
                    hero_guise_end();
                    if (hero.health == 0) { hero_change_state_florana(0x7D, 1); return; }
                    hero_change_state_florana(0x6A, 1); return;
                }
            }
        }
    }
l10:
    if (hero.on_material_11 != 0 && hero.state != 0x7D && hero.state != 0x79) {
        f32 hero_z = hero.pos.z; f32 surface_z = hero.quicksand_height;
        f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.25f));
        if (gap < 1.0f && 0.0f < surface_z - hero_z && (hero.vel.z < 0.0f || hero.state == 0x80)) {
            hero_guise_end();
            hero_change_state_florana(0x7D, 1);
        }
    }
}
/* localdecomp:end func_L02_004BDA00 */
