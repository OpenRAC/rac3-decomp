#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_floor_material_florana`. Constants changed from PAL to NTSC-U: 75 -> 90.
 */
/* localdecomp:start func_L02_004B97B8 */

extern struct Hero hero_us;
extern u8 gravity_boots_owned_us[];
__asm__(".extern D_00142CAD, 16");
extern s32 hero_max_health_us[];
__asm__(".extern D_00142668, 16");
extern void zero_qwords_us();
extern void hero_damage_us();
extern void hero_guise_end();
extern void hero_change_state_florana_us();

/* Handles a pending hit on the hero: saves and clears the hero block at 0x1470, then by the hit id
 * sets flags, may call hero_damage with a stored value divided by 8 and sets a damage timer of
 * 0x5A. */
void hero_floor_material_florana_us(void) {
    s16 id;
    u8 sv;
    s32 t;
    id = hero_us.ground_type;
    sv = hero_us.ground_sound_class;
    zero_qwords_us(&hero_us.ground_type, 0x10);
    hero_us.ground_sound_class = sv;
    hero_us.ground_type = id;
    hero_us.wading = 0;
    hero_us.gravity_boots_on = 0;
    if (hero_us.tilt_disabled != 0) return;
    t = 0;
    if (hero_us.ground_frames != 0 || (hero_us.state == 0x80 && hero_us.ground_clearance < 0.4f)) t = 1;
    if (id == -1) return;
    if (id == 2 || id == 0x11 || id == 0x12) {
        if (hero_us.unk_1DE == 0 && (hero_us.frames_off_any == 0 || hero_us.ground_clearance < 2.5f)) {
            hero_us.walk_slow_flag = 1;
            if (hero_us.body_kind == 0 && gravity_boots_owned_us[0] != 0) hero_us.gravity_boots_on = 1;
        }
    }
    if (id == 0x11) {
        if (hero_us.invulnerable_frames == 0 && hero_us.frames_off_any == 0 && hero_us.state_type != 7) {
            hero_damage_us(hero_max_health_us[0] / 8);
            hero_us.invulnerable_frames = 0x5A;
            hero_change_state_florana_us(0xB1, 1);
        }
    }
    if (id == 0xE) {
        hero_us.in_puddle = 1;
        hero_us.water_depth = 0.2f;
        hero_us.water_height = hero_us.ground_z + 0.2f;
    }
    if (id == 0) {
        f32 d = hero_us.water_height - hero_us.ground_z;
        hero_us.water_depth = d;
        if (d < 0.85f && 0.25f < d) hero_us.wading = 1;
        hero_us.in_puddle = 1;
    }
    if (id == 3) hero_us.on_material_3 = 1;
    if (id == 0xB) hero_us.on_material_11 = 1;
    if (id == 7) hero_us.strafe_flag_wade = 1;
    if (id == 0xD) hero_us.on_material_13 = 1;
    if (id == 1) hero_us.on_material_1 = id;
    if (id == 8 || id == 0x12) hero_us.on_no_jump_ground = 1;
    if (id == 0xC) hero_us.on_no_jump_ground = 1;
    if (hero_us.on_material_1 != 0 && t != 0 && (hero_us.state != 0x38 || hero_us.past_jump_apex != 0)) {
        hero_guise_end();
        if (hero_us.health != 0) { hero_change_state_florana_us(0x38, 1); return; }
        if (((HeroFloorMaterialFloranaView *)hero_us.body_moby->pclass)->unk_1A8 != 0) { hero_change_state_florana_us(0x7E, 1); return; }
        hero_change_state_florana_us(0x39, 1); return;
    }
    if (hero_us.body_kind == 1) {
        if (hero_us.on_material_13 != 0 && hero_us.state != 0x50) {
            f32 a = hero_us.pos.z; f32 b = hero_us.water_height;
            f32 e = __builtin_fabsf(b - (a + 0.15f));
            if (e < 0.5f && 0.0f < b - a && (hero_us.vel.z < 0.0f || hero_us.state == 0x80)) {
                hero_change_state_florana_us(0x50, 1); return;
            }
        }
    } else if (hero_us.on_material_13 != 0 && hero_us.state != 0x81) {
        f32 a = hero_us.pos.z; f32 b = hero_us.water_height;
        f32 e = __builtin_fabsf(b - (a + 0.25f));
        if (e < 1.0f && 0.0f < b - a && (hero_us.vel.z < 0.0f || hero_us.state == 0x80)) {
            hero_guise_end();
            hero_change_state_florana_us(0x81, 1); return;
        }
    }
    if (hero_us.on_material_3 != 0 && hero_us.state != 0x6A) {
        s32 c = hero_us.state;
        if (c != 0x7D) {
            f32 a = hero_us.pos.z; f32 b = hero_us.quicksand_height;
            f32 e = __builtin_fabsf(b - (a + 0.25f));
            if (e < 1.0f) {
                if (!(0.0f < b - a)) goto l10;
                if (!(c == 0x6B && hero_us.past_jump_apex == 0) && (hero_us.vel.z < 0.0f || c == 0x80)) {
                    hero_guise_end();
                    if (hero_us.health == 0) { hero_change_state_florana_us(0x7D, 1); return; }
                    hero_change_state_florana_us(0x6A, 1); return;
                }
            }
        }
    }
l10:
    if (hero_us.on_material_11 != 0 && hero_us.state != 0x7D && hero_us.state != 0x79) {
        f32 a = hero_us.pos.z; f32 b = hero_us.quicksand_height;
        f32 e = __builtin_fabsf(b - (a + 0.25f));
        if (e < 1.0f && 0.0f < b - a && (hero_us.vel.z < 0.0f || hero_us.state == 0x80)) {
            hero_guise_end();
            hero_change_state_florana_us(0x7D, 1);
        }
    }
}
/* localdecomp:end func_L02_004B97B8 */
