#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003A0DA0 (src/levels/03_starship_phoenix/L03_0039E470.c): 0.0432 -> 0.03; 0.432 -> 0.3 */
void draw_callback2_add(void *, void *);
void challenge_enemy_death_burst(void *, s32, s32);
void challenge_enemy_kill(void *);
void func_003A52A0(s32, s32, void *);
void challenge_enemy_think(void *);
void func_003C2F58(void *, s32, void *);
void func_003C2EC0(void *, s32, void *);
void func_0038D590(void *, void *);
void func_0038CF68(void *, void *, f32);
void func_003C7C38(void *);
f32 func_0038D160(f32, f32);
f32 func_0038DB00(f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
extern u8 game_camera_position_us[];
void func_003C7C38(void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
void draw_callback2_add(void *, void *);
void func_L03_0032D348_0039F5B8(void *);
void challenge_enemy_death_burst(void *, s32, s32);
void challenge_enemy_kill(void *);
void func_003A52A0(s32, s32, void *);
void challenge_enemy_think(void *);
void func_003C2F58(void *, s32, void *);
void func_003C2EC0(void *, s32, void *);
void func_0038D590(void *, void *);
void func_0038CF68(void *, void *, f32);
void func_003C7C38(void *);
f32 func_0038D160(f32, f32);
f32 func_0038DB00(f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
extern u8 game_camera_position_us[];
void func_003C7C38(void *);
f32 func_0038D160(f32, f32);
f32 func_0038DB00(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);

/* localdecomp:start func_L03_0039F5B8 */
typedef struct {
    u8 pad0[0x30]; f32 f30;
    u8 pad34[0x3E - 0x34]; u8 b3E; u8 pad3F[0x5E - 0x3F]; u8 b5E; u8 pad5F; u8 b60;
    u8 pad61[0x70 - 0x61]; u8 a70[0xC0];
    f32 f130; f32 f134;
    u8 pad138[0x228 - 0x138]; s32 i228;
    u8 pad22C[0x270 - 0x22C]; u8 a270[0x68];
    f32 f2D8; u8 pad2DC[0x300 - 0x2DC]; u8 *p300; u8 pad304[0x312 - 0x304]; u8 b312;
} LobberTickVars;
typedef struct {
    u8 pad0[0x10]; f32 x; f32 y; u8 pad18[0x8]; u8 st; u8 pad21[0x10]; u8 f31;
    u8 pad32[0x68 - 0x32]; LobberTickVars *p; u8 pad6C[3]; u8 b6F; u8 pad70[0x88]; f32 fF8;
} LobberTickMoby;
void draw_callback2_add(void *, void *);
s32 func_L01_0044FCD0(void *, void *, s32, s32, s32);
void func_L03_0032D348_0039F5B8(void *);
void challenge_enemy_death_burst(void *, s32, s32);
void challenge_enemy_kill(void *);
void func_003A52A0(s32, s32, void *);
void challenge_enemy_think(void *);
void func_003C2F58(void *, s32, void *);
void func_003C2EC0(void *, s32, void *);
void func_0038D590(void *, void *);
void func_0038CF68(void *, void *, f32);
void func_003C7C38(void *);
f32 func_0038D160(f32, f32);
f32 func_0038DB00(f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
void func_L03_0039FEF0_0039F5B8(void *);
extern u8 game_camera_position_us[];

/* Updates an enemy moby each frame: handles hit checks, death at zero health, joint aiming toward
 * the target with clamped angle, drives joint layers, and triggers `moby_ground_probe` when the hero
 * is within 24 units. */
void lobber_enemy_tick(LobberTickMoby *s) {
    LobberTickVars *p;
    char buf[0x40];
    f32 one;
    f32 a;
    p = s->p;
    if (s->st == 1) return;
    if (p->i228 == 1) {
        draw_callback2_add(func_L03_0039FEF0_0039F5B8, s);
        if (p->b312 < 15) p->b312++;
    } else if (p->b312 != 0) {
        draw_callback2_add(func_L03_0039FEF0_0039F5B8, s);
        p->b312--;
    }
    if (func_L01_0044FCD0(s, p->a70, 0, 0, 0)) func_L03_0032D348_0039F5B8(s);
    if (p->f30 <= 0.0f) {
        challenge_enemy_death_burst(s, 15, 2);
        challenge_enemy_kill(s);
        func_003A52A0(6, 0, s);
        return;
    }
    if (p->b5E != 0 || p->b60 != 0 || p->b3E == 2) {
        challenge_enemy_kill(s);
        return;
    }
    challenge_enemy_think(s);
    if (p->p300 != 0) {
        one = 1.0f;
        func_003C2F58(s, 0, p->p300 + 0x10);
        func_003C2EC0(s, 0, buf);
        func_0038D590(p->p300 + 0xC0, buf);
        func_0038CF68(p->p300 + 0xC0, p->p300 + 0xC0, one);
        func_0038CF68(p->p300 + 0xD0, p->p300 + 0xD0, one);
        func_0038CF68(p->p300 + 0xE0, p->p300 + 0xE0, one);
        func_003C7C38(p->p300);
    }
    if (s->st >= 6) {
        a = func_0038DB00(func_0038D160(p->f130 - s->x, p->f134 - s->y), s->fF8);
        p->f2D8 = a;
        if (a > 1.04719758f) p->f2D8 = 1.04719758f; else if (a < -1.04719758f) p->f2D8 = -1.04719758f;
    }
    joint_layer_drive(s, p->a270, 1, 0.0299999993f, 0.300000012f);
    if (s->f31 != 0) {
        if (vec_distance_squared(game_camera_position_us, &s->x) < 576.0f) {
            moby_ground_probe(s);
            s->b6F = 22;
        }
    }
}
/* localdecomp:end func_L03_0039F5B8 */
