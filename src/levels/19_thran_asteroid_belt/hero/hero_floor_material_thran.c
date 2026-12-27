#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L19_004DC2E8 */

extern struct Hero hero;
extern u8 gravity_boots_owned[];
extern s32 hero_max_health[];
extern void zero_qwords(void *, s32);
extern void hero_damage(s32);
extern void hero_guise_end(void);
extern s32 hero_change_state_thran(s32, s32);

/* Reacts to the floor material under the hero: clears the per-frame material flags, sets those
   for the current material (water, puddle, slide, lava, hazard and others), and changes his
   state where the material calls for it, hurting him on material 0x11 for an eighth of his
   maximum health. */
void hero_floor_material_thran(void) {
    s16 material;
    u8 kept_byte;
    s32 on_ground;
    material = hero.ground_type;
    kept_byte = hero.ground_sound_class;
    zero_qwords(&hero.ground_type, 0x10);
    hero.ground_sound_class = kept_byte;
    hero.ground_type = material;
    hero.wading = 0;
    hero.gravity_boots_on = 0;
    if (hero.tilt_disabled != 0) return;
    on_ground = 0;
    if (hero.ground_frames != 0 || (hero.state == 0x80 && hero.ground_clearance < 0.4f)) on_ground = 1;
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
            hero_change_state_thran(0xB1, 1);
        }
    }
    if (material == 0xE) {
        hero.in_puddle = 1;
        hero.water_depth = 0.2f;
        hero.water_height = hero.ground_z + 0.2f;
    }
    if (material == 0) {
        f32 depth = hero.water_height - hero.ground_z;
        hero.water_depth = depth;
        if (depth < 0.85f && 0.25f < depth) hero.wading = 1;
        hero.in_puddle = 1;
    }
    if (material == 0xB) hero.on_material_11 = 1;
    if (material == 4) hero.on_burning_ground = 1;
    if (material == 7) hero.strafe_flag_wade = 1;
    if (material == 0xD) hero.on_material_13 = 1;
    if (material == 1) hero.on_material_1 = material;
    if (material == 8 || material == 0x12) hero.on_no_jump_ground = 1;
    if (material == 0xC) hero.on_no_jump_ground = 1;
    if (hero.on_burning_ground != 0 && on_ground != 0 && hero.state_type != 0x10 && hero.state_type != 0x14 && hero.state_type != 7) {
        hero_change_state_thran(0x30, 1); return;
    }
    if (hero.on_material_1 != 0 && on_ground != 0 && hero.body_kind == 1 && hero.state != 0x7F) {
        hero_change_state_thran(0x7F, 1); return;
    }
    if (hero.on_material_1 != 0 && on_ground != 0 && (hero.state != 0x38 || hero.past_jump_apex != 0)) {
        hero_guise_end();
        if (hero.health != 0) { hero_change_state_thran(0x38, 1); return; }
        if (((FloorThranMobyClass *)hero.body_moby->pclass)->unk_1A8 != 0) { hero_change_state_thran(0x7E, 1); return; }
        hero_change_state_thran(0x39, 1); return;
    }
    if (hero.body_kind == 1) {
        if (hero.on_material_13 != 0 && hero.state != 0x50) {
            f32 hero_z = hero.pos.z; f32 surface_z = hero.water_height;
            f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.15f));
            if (gap < 0.5f && 0.0f < surface_z - hero_z && (hero.vel.z < 0.0f || hero.state == 0x80)) {
                hero_change_state_thran(0x50, 1); return;
            }
        }
    } else if (hero.on_material_13 != 0 && hero.state != 0x81) {
        f32 hero_z = hero.pos.z; f32 surface_z = hero.water_height;
        f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.25f));
        if (gap < 1.0f && 0.0f < surface_z - hero_z && (hero.vel.z < 0.0f || hero.state == 0x80)) {
            hero_guise_end();
            hero_change_state_thran(0x81, 1); return;
        }
    }
}
/* localdecomp:end func_L19_004DC2E8 */
