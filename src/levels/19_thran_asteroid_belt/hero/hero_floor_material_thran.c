#include "common.h"

/* localdecomp:start func_L19_004DC2E8 */
typedef struct B_4DC2E8 { char p0[0x1A8]; s32 x1A8; } B_4DC2E8;
typedef struct A_4DC2E8 { char p0[0x24]; B_4DC2E8 *x24; } A_4DC2E8;
typedef struct S_4DC2E8 {
    char p0[0x88]; f32 pos_z;
    char p1[0x118 - 0x8C]; f32 x118;
    char p2[0x1DC - 0x11C]; s16 hurt_repeat_timer; s16 x1DE;
    char p3[0x338 - 0x1E0]; f32 x338; f32 height_above_ground;
    char p4[0x350 - 0x340]; f32 water_height; f32 x354;
    char p5[0x360 - 0x358]; s32 ground_frames;
    char p6[4]; s16 x368;
    char p7[2]; s16 x36C;
    char p8[0x46E - 0x36E]; u8 past_jump_apex;
    char p9[0x1470 - 0x46F]; s16 floor_material;
    char p10[0x1474 - 0x1472]; u8 on_material_7; u8 on_slide; u8 in_water; u8 on_lava; u8 x1478; u8 x1479;
    u8 x147A; u8 x147B; u8 x147C; u8 x147D; u8 x147E; u8 x147F;
    char p11[0x25C0 - 0x1480]; A_4DC2E8 *hero_moby; s32 move_state;
    char p12[4]; s32 state_type;
    char p13[0x25E4 - 0x25D0]; u8 body_kind;
    char p14[0x25EA - 0x25E5]; u8 wading;
    char p15[3]; u8 x25EE;
    char p16[0x2848 - 0x25EF]; f32 water_depth;
    char p17[4]; s32 health;
} S_4DC2E8;

extern S_4DC2E8 D_001A4BE0;
extern u8 D_00142CAD[];
extern s32 D_00142668[];
extern void func_0038CBA0(void *, s32);
extern void func_L01_004DFEA0(s32);
extern void func_L01_004E7C88(void);
extern s32 func_L19_004F32A0(s32, s32);

/* Reacts to the floor material under the hero: clears the per-frame material flags, sets those
   for the current material (water, puddle, slide, lava, hazard and others), and changes his
   state where the material calls for it, hurting him on material 0x11 for an eighth of his
   maximum health. */
void func_L19_004DC2E8(void) {
    s16 material;
    u8 kept_byte;
    s32 on_ground;
    material = D_001A4BE0.floor_material;
    kept_byte = D_001A4BE0.x147F;
    func_0038CBA0(&D_001A4BE0.floor_material, 0x10);
    D_001A4BE0.x147F = kept_byte;
    D_001A4BE0.floor_material = material;
    D_001A4BE0.wading = 0;
    D_001A4BE0.x368 = 0;
    if (D_001A4BE0.x25EE != 0) return;
    on_ground = 0;
    if (D_001A4BE0.ground_frames != 0 || (D_001A4BE0.move_state == 0x80 && D_001A4BE0.height_above_ground < 0.4f)) on_ground = 1;
    if (material == -1) return;
    if (material == 2 || material == 0x11 || material == 0x12) {
        if (D_001A4BE0.x1DE == 0 && (D_001A4BE0.x36C == 0 || D_001A4BE0.height_above_ground < 2.5f)) {
            D_001A4BE0.x1479 = 1;
            if (D_001A4BE0.body_kind == 0 && D_00142CAD[0] != 0) D_001A4BE0.x368 = 1;
        }
    }
    if (material == 0x11) {
        if (D_001A4BE0.hurt_repeat_timer == 0 && D_001A4BE0.x36C == 0 && D_001A4BE0.state_type != 7) {
            func_L01_004DFEA0(D_00142668[0] / 8);
            D_001A4BE0.hurt_repeat_timer = 0x4B;
            func_L19_004F32A0(0xB1, 1);
        }
    }
    if (material == 0xE) {
        D_001A4BE0.in_water = 1;
        D_001A4BE0.water_depth = 0.2f;
        D_001A4BE0.water_height = D_001A4BE0.x338 + 0.2f;
    }
    if (material == 0) {
        f32 depth = D_001A4BE0.water_height - D_001A4BE0.x338;
        D_001A4BE0.water_depth = depth;
        if (depth < 0.85f && 0.25f < depth) D_001A4BE0.wading = 1;
        D_001A4BE0.in_water = 1;
    }
    if (material == 0xB) D_001A4BE0.x147D = 1;
    if (material == 4) D_001A4BE0.on_slide = 1;
    if (material == 7) D_001A4BE0.on_material_7 = 1;
    if (material == 0xD) D_001A4BE0.x147E = 1;
    if (material == 1) D_001A4BE0.on_lava = material;
    if (material == 8 || material == 0x12) D_001A4BE0.x147C = 1;
    if (material == 0xC) D_001A4BE0.x147C = 1;
    if (D_001A4BE0.on_slide != 0 && on_ground != 0 && D_001A4BE0.state_type != 0x10 && D_001A4BE0.state_type != 0x14 && D_001A4BE0.state_type != 7) {
        func_L19_004F32A0(0x30, 1); return;
    }
    if (D_001A4BE0.on_lava != 0 && on_ground != 0 && D_001A4BE0.body_kind == 1 && D_001A4BE0.move_state != 0x7F) {
        func_L19_004F32A0(0x7F, 1); return;
    }
    if (D_001A4BE0.on_lava != 0 && on_ground != 0 && (D_001A4BE0.move_state != 0x38 || D_001A4BE0.past_jump_apex != 0)) {
        func_L01_004E7C88();
        if (D_001A4BE0.health != 0) { func_L19_004F32A0(0x38, 1); return; }
        if (D_001A4BE0.hero_moby->x24->x1A8 != 0) { func_L19_004F32A0(0x7E, 1); return; }
        func_L19_004F32A0(0x39, 1); return;
    }
    if (D_001A4BE0.body_kind == 1) {
        if (D_001A4BE0.x147E != 0 && D_001A4BE0.move_state != 0x50) {
            f32 hero_z = D_001A4BE0.pos_z; f32 surface_z = D_001A4BE0.water_height;
            f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.15f));
            if (gap < 0.5f && 0.0f < surface_z - hero_z && (D_001A4BE0.x118 < 0.0f || D_001A4BE0.move_state == 0x80)) {
                func_L19_004F32A0(0x50, 1); return;
            }
        }
    } else if (D_001A4BE0.x147E != 0 && D_001A4BE0.move_state != 0x81) {
        f32 hero_z = D_001A4BE0.pos_z; f32 surface_z = D_001A4BE0.water_height;
        f32 gap = __builtin_fabsf(surface_z - (hero_z + 0.25f));
        if (gap < 1.0f && 0.0f < surface_z - hero_z && (D_001A4BE0.x118 < 0.0f || D_001A4BE0.move_state == 0x80)) {
            func_L01_004E7C88();
            func_L19_004F32A0(0x81, 1); return;
        }
    }
}
/* localdecomp:end func_L19_004DC2E8 */
