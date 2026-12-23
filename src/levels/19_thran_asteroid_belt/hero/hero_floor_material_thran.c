#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_004DC2E8 */
typedef struct FloorThranMobyClass { char p0[0x1A8]; s32 x1A8; } FloorThranMobyClass;
typedef struct FloorThranHeroMoby { char p0[0x24]; FloorThranMobyClass *x24; } FloorThranHeroMoby;
typedef struct FloorThranHeroView {
    char p0[0x88]; f32 pos_z;
    char p1[0x118 - 0x8C]; f32 x118;
    char p2[0x1DC - 0x11C]; s16 hurt_repeat_timer; s16 x1DE;
    char p3[0x338 - 0x1E0]; f32 x338; f32 ground_clearance;
    char p4[0x350 - 0x340]; f32 water_height; f32 x354;
    char p5[0x360 - 0x358]; s32 ground_frames;
    char p6[4]; s16 x368;
    char p7[2]; s16 x36C;
    char p8[0x46E - 0x36E]; u8 past_jump_apex;
    char p9[0x1470 - 0x46F]; s16 floor_material;
    char p10[0x1474 - 0x1472]; u8 on_material_7; u8 on_slide; u8 in_water; u8 on_lava; u8 x1478; u8 x1479;
    u8 x147A; u8 x147B; u8 x147C; u8 x147D; u8 x147E; u8 x147F;
    char p11[0x25C0 - 0x1480]; FloorThranHeroMoby *body_moby; s32 move_state;
    char p12[4]; s32 state_type;
    char p13[0x25E4 - 0x25D0]; u8 body_kind;
    char p14[0x25EA - 0x25E5]; u8 wading;
    char p15[3]; u8 x25EE;
    char p16[0x2848 - 0x25EF]; f32 water_depth;
    char p17[4]; s32 health;
} FloorThranHeroView;

extern FloorThranHeroView hero;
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
    material = hero.floor_material;
    kept_byte = hero.x147F;
    zero_qwords(&hero.floor_material, 0x10);
    hero.x147F = kept_byte;
    hero.floor_material = material;
    hero.wading = 0;
    hero.x368 = 0;
    if (hero.x25EE != 0) return;
    on_ground = 0;
    if (hero.ground_frames != 0 || (hero.move_state == 0x80 && hero.ground_clearance < 0.4f)) on_ground = 1;
    if (material == -1) return;
    if (material == 2 || material == 0x11 || material == 0x12) {
        if (hero.x1DE == 0 && (hero.x36C == 0 || hero.ground_clearance < 2.5f)) {
            hero.x1479 = 1;
            if (hero.body_kind == 0 && gravity_boots_owned[0] != 0) hero.x368 = 1;
        }
    }
    if (material == 0x11) {
        if (hero.hurt_repeat_timer == 0 && hero.x36C == 0 && hero.state_type != 7) {
            hero_damage(hero_max_health[0] / 8);
            hero.hurt_repeat_timer = 0x4B;
            hero_change_state_thran(0xB1, 1);
        }
    }
    if (material == 0xE) {
        hero.in_water = 1;
        hero.water_depth = 0.2f;
        hero.water_height = hero.x338 + 0.2f;
    }
    if (material == 0) {
        f32 depth = hero.water_height - hero.x338;
        hero.water_depth = depth;
        if (depth < 0.85f && 0.25f < depth) hero.wading = 1;
        hero.in_water = 1;
    }
    if (material == 0xB) hero.x147D = 1;
    if (material == 4) hero.on_slide = 1;
    if (material == 7) hero.on_material_7 = 1;
    if (material == 0xD) hero.x147E = 1;
    if (material == 1) hero.on_lava = material;
    if (material == 8 || material == 0x12) hero.x147C = 1;
    if (material == 0xC) hero.x147C = 1;
    if (hero.on_slide != 0 && on_ground != 0 && hero.state_type != 0x10 && hero.state_type != 0x14 && hero.state_type != 7) {
        hero_change_state_thran(0x30, 1); return;
    }
    if (hero.on_lava != 0 && on_ground != 0 && hero.body_kind == 1 && hero.move_state != 0x7F) {
        hero_change_state_thran(0x7F, 1); return;
    }
    if (hero.on_lava != 0 && on_ground != 0 && (hero.move_state != 0x38 || hero.past_jump_apex != 0)) {
        hero_guise_end();
        if (hero.health != 0) { hero_change_state_thran(0x38, 1); return; }
        if (hero.body_moby->x24->x1A8 != 0) { hero_change_state_thran(0x7E, 1); return; }
        hero_change_state_thran(0x39, 1); return;
    }
    if (hero.body_kind == 1) {
        if (hero.x147E != 0 && hero.move_state != 0x50) {
            f32 hero_z = hero.pos_z; f32 surface_z = hero.water_height;
            f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.15f));
            if (gap < 0.5f && 0.0f < surface_z - hero_z && (hero.x118 < 0.0f || hero.move_state == 0x80)) {
                hero_change_state_thran(0x50, 1); return;
            }
        }
    } else if (hero.x147E != 0 && hero.move_state != 0x81) {
        f32 hero_z = hero.pos_z; f32 surface_z = hero.water_height;
        f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.25f));
        if (gap < 1.0f && 0.0f < surface_z - hero_z && (hero.x118 < 0.0f || hero.move_state == 0x80)) {
            hero_guise_end();
            hero_change_state_thran(0x81, 1); return;
        }
    }
}
/* localdecomp:end func_L19_004DC2E8 */
