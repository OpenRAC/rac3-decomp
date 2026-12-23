#include "common.h"

/* localdecomp:start func_L34_00350A90 */
typedef struct { s32 a; s32 b; } E_00350A90;
typedef struct { E_00350A90 e[14]; s32 f70; s32 timer; s32 shots_left; s32 burst_index; f32 shot_speed; s32 m84; } V_00350A90;
extern u8 D_001A4BE0[];
extern void func_L34_00350D80(u8 *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_L34_003515A0(s32, s32);

/* Update of a launcher that fires bursts of shots following a table of burst sizes and pauses.
   It holds its fire while the hero is inside a fixed box (x 108 to 120, z 83 to 100). */
void func_L34_00350A90(u8 *moby) {
    V_00350A90 *pvars = *(V_00350A90 **)(moby + 0x68);
    f32 hero_distance;
    s32 hero_in_safe_area;
    u8 *shot;
    s32 shots_left;
    u8 *hero;

    func_L34_00350D80(moby);
    hero_distance = func_0038CF38(moby + 0x10, D_001A4BE0 + 0x80);
    hero = D_001A4BE0;
    hero_in_safe_area = 0;
    if (*(f32 *)(hero + 0x88) > 83.0f && *(f32 *)(hero + 0x88) < 100.0f &&
        *(f32 *)(hero + 0x80) > 108.0f && *(f32 *)(hero + 0x80) < 120.0f) {
        hero_in_safe_area = 1;
    }
    switch (moby[0x20]) {
    case 0:
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (hero_in_safe_area) {
            break;
        }
        func_003A52A0(0, 0, moby);
        pvars->shots_left = pvars->e[0].a;
        if (moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, 6);
        }
        func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        if (func_0038CAD0(&pvars->timer)) {
            shot = (u8 *)func_L34_003515A0((s32)moby, 0);
            if (shot != 0) {
                shot = *(u8 **)(shot + 0x68);
                *(f32 *)(shot + 0xC) = pvars->shot_speed;
                if (pvars->m84 != 0) {
                    *(s32 *)shot = pvars->m84;
                }
            }
            shots_left = pvars->shots_left - 1;
            pvars->shots_left = shots_left;
            if (shots_left < 0) {
                pvars->shots_left = 0;
            }
            pvars->timer = 0xC;
        }
        if (pvars->shots_left == 0) {
            pvars->timer = pvars->e[pvars->burst_index].b;
            pvars->burst_index += 1;
            if (pvars->e[pvars->burst_index].a == 0) {
                pvars->burst_index = 0;
            }
            pvars->shots_left = pvars->e[pvars->burst_index].a;
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (hero_in_safe_area) {
            func_L01_004450F0(moby, 1, -1);
        }
        if (*(u16 *)(moby + 0x96) >= 0x1A && moby[0x43] != 0) {
            func_003A52A0(1, 0, moby);
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 6);
            }
        }
        if (func_0038CAD0(&pvars->timer) && hero_distance > 5.0f) {
            func_003A52A0(0, 0, moby);
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 6);
            }
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_00350A90 */

/* localdecomp:start func_L34_00350D80 */
extern u8 D_L34_001D66B0;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);

/* Advances the launcher's frame counter and destroys it, with an explosion and debris, when it
   is hit by a moby of class 0x15C6, 0x1363 or 0x1EF9. */
void func_L34_00350D80(u8 *moby) {
    u8 *hit;
    u8 *attacker;
    s16 attacker_class;
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
    hit = (u8 *)func_L01_00447490(moby, 0x10000, 0);
    if (hit == 0) {
        return;
    }
    moby[0xA8] = 0xFF;
    attacker = *(u8 **)(hit + 0x20);
    if (attacker == 0) {
        return;
    }
    attacker_class = *(s16 *)(attacker + 0xAA);
    if (attacker_class != 0x15C6 && attacker_class != 0x1363 && attacker_class != 0x1EF9) {
        return;
    }
    func_003A52A0(2, 0, moby);
    func_L01_003303B8(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.57f, 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0,
                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                      0x280000FF, 0x3064FF, 0);
    func_L01_00451FE0(moby, 0xF, &D_L34_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3);
    func_003C2880(moby);
}
/* localdecomp:end func_L34_00350D80 */
