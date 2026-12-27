#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/* NTSC-U version of `hero_floor_material_thran`. Constants changed from PAL to NTSC-U: 75 -> 90. */
/* localdecomp:start func_L19_004D7DE8 */
typedef struct A_4DC2E8 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ FloorThranMobyClass *unk_24;
} A_4DC2E8;

extern struct Hero hero_us;
extern u8 gravity_boots_owned_us[];
extern s32 hero_max_health_us[];
extern void zero_qwords_us(void *, s32);
extern void hero_damage_us(s32);
extern void hero_guise_end(void);
extern s32 hero_change_state_thran_us(s32, s32);

/* Per-frame hero reaction to the damage or hit id stored in its record: clears the record, sets
 * per-kind flags, deals hero_damage for id 0x11, and for some ids switches the hero to another
 * state. */
void hero_floor_material_thran_us(void) {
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
            hero_change_state_thran_us(0xB1, 1);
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
    if (id == 0xB) hero_us.on_material_11 = 1;
    if (id == 4) hero_us.on_burning_ground = 1;
    if (id == 7) hero_us.strafe_flag_wade = 1;
    if (id == 0xD) hero_us.on_material_13 = 1;
    if (id == 1) hero_us.on_material_1 = id;
    if (id == 8 || id == 0x12) hero_us.on_no_jump_ground = 1;
    if (id == 0xC) hero_us.on_no_jump_ground = 1;
    if (hero_us.on_burning_ground != 0 && t != 0 && hero_us.state_type != 0x10 && hero_us.state_type != 0x14 && hero_us.state_type != 7) {
        hero_change_state_thran_us(0x30, 1); return;
    }
    if (hero_us.on_material_1 != 0 && t != 0 && hero_us.body_kind == 1 && hero_us.state != 0x7F) {
        hero_change_state_thran_us(0x7F, 1); return;
    }
    if (hero_us.on_material_1 != 0 && t != 0 && (hero_us.state != 0x38 || hero_us.past_jump_apex != 0)) {
        hero_guise_end();
        if (hero_us.health != 0) { hero_change_state_thran_us(0x38, 1); return; }
        if (((struct A_4DC2E8 *)hero_us.body_moby)->unk_24->unk_1A8 != 0) { hero_change_state_thran_us(0x7E, 1); return; }
        hero_change_state_thran_us(0x39, 1); return;
    }
    if (hero_us.body_kind == 1) {
        if (hero_us.on_material_13 != 0 && hero_us.state != 0x50) {
            f32 a = hero_us.pos.z; f32 b = hero_us.water_height;
            f32 e = __builtin_fabsf(b - (a + 0.15f));
            if (e < 0.5f && 0.0f < b - a && (hero_us.vel.z < 0.0f || hero_us.state == 0x80)) {
                hero_change_state_thran_us(0x50, 1); return;
            }
        }
    } else if (hero_us.on_material_13 != 0 && hero_us.state != 0x81) {
        f32 a = hero_us.pos.z; f32 b = hero_us.water_height;
        f32 e = __builtin_fabsf(b - (a + 0.25f));
        if (e < 1.0f && 0.0f < b - a && (hero_us.vel.z < 0.0f || hero_us.state == 0x80)) {
            hero_guise_end();
            hero_change_state_thran_us(0x81, 1); return;
        }
    }
}
/* localdecomp:end func_L19_004D7DE8 */
