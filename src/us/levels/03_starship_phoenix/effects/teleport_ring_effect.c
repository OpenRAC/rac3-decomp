#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/effects_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L03_003A1370 */
#include "vu0.h"
#include "structs/globals_gameplay.h"
typedef struct S_003A2B48 S_003A2B48;
extern struct Hero hero_us;


extern u8 particle_texture_lists_l03_us[];
extern s32 D_L03_001DE430[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DE430, 8");
extern f32 func_U_003FA0E8(f32, f32);
extern f32 func_U_003F95E8(f32);
extern f32 func_U_003F9600(f32);
extern void func_U_003F9310(void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 func_U_0042DBF0(f32, f32);
extern s32 func_U_0042DBA8(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* one burst at angle `ang` on the ring of radius s->r; NEWV recomputes the velocity */
#define BB8_BURST(ang, r, lo, hi, NEWV) \
    { \
        pos.x = func_U_003F95E8(ang) * s->r; \
        pos.y = func_U_003F9600(ang) * s->r; \
        pos.z = 0.0f; \
        vec_add_ba(&pos, &pos, &m->pos); \
        pos.z = pos.z + 0.15f; \
        a = (s32)rand_range_signed_us(2.0f, 5.0f); \
        f = func_U_0042DBF0(0.1f, 0.2f); \
        NEWV \
        particle_spawn_sprite_us(&pos, &v, func_U_0042DBA8(lo, hi), D_L03_001DE430[0], a, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0008333333535119891f, 1); \
        a = -(a * 2); \
        p = particle_spawn_sprite_us(&pos, &v, func_U_0042DBA8(lo, hi), D_L03_001DE430[1], a, 0x30, 0x30, f * 2.0f * 210000.0f, 4200.0f, -0.0008333333535119891f, 0); \
        if (p != 0) { \
            p->texture = *((struct PhoenixParticleTextures *)particle_texture_lists_l03_us)->unk_D4; \
        } \
    }
#define BB8_NEWV v = m->unk_E0; func_U_003F9310(&v, &v, 0.03333333507180214f);
#define BB8_SAMEV
/*
 * Teleport effect for one frame: sparks at eight points on two turning rings around the pad, which
 * shrink. Once the outer ring is small it also squeezes the hero thinner.
 */
void teleport_ring_effect_us(TeleportPadMoby *m) {
    vu0_v4 pos;
    vu0_q v;
    TeleportRingVars *s;
    f32 b;
    s32 a;
    f32 f;
    struct Particle *p;

    s = m->s;
    b = func_U_003FA0E8(s->angle2, DEG_TO_RAD(45.0f));
    BB8_BURST(s->angle2, unk_1C, 40, 45, BB8_NEWV)
    BB8_BURST(func_U_003FA0E8(s->angle2, DEG_TO_RAD(180.0f)), unk_1C, 40, 45, BB8_SAMEV)
    BB8_BURST(func_U_003FA0E8(s->angle2, DEG_TO_RAD(270.0f)), unk_1C, 40, 45, BB8_SAMEV)
    BB8_BURST(func_U_003FA0E8(s->angle2, DEG_TO_RAD(90.0f)), unk_1C, 40, 45, BB8_SAMEV)
    BB8_BURST(b, unk_20, 20, 25, BB8_NEWV)
    BB8_BURST(func_U_003FA0E8(b, DEG_TO_RAD(180.0f)), unk_20, 20, 25, BB8_SAMEV)
    BB8_BURST(func_U_003FA0E8(b, DEG_TO_RAD(270.0f)), unk_20, 20, 25, BB8_SAMEV)
    BB8_BURST(func_U_003FA0E8(b, DEG_TO_RAD(90.0f)), unk_20, 20, 25, BB8_SAMEV)

    s->angle2 = func_U_003FA0E8(s->angle2, s->angle);
    s->unk_1C = s->unk_1C - 0.0066666672937572f;
    s->angle = s->angle + (DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME_SQUARED);
    if (s->unk_1C < 0.1f) s->unk_1C = 0.1f;
    s->unk_20 = s->unk_20 - 0.0016666668234393f;
    if (s->unk_20 < 0.2f) s->unk_20 = 0.2f;
    if (s->unk_1C < 0.3f) {
        hero_us.unk_2888 = 1;
        hero_us.unk_22D0 = hero_us.hero_glow = s->hero_glow;
        hero_us.unk_22D8 = 1.0f;
        s->hero_glow = s->hero_glow - 0.02500000223517418f;
    }
}
/* localdecomp:end func_L03_003A1370 */
