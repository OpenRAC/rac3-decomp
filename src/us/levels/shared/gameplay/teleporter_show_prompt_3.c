#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/particle.h"


extern struct Hero hero_us;
extern u8 particle_type_textures_florana_us[];
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
#include "vu0.h"
#include "structs/globals_weapons.h"
#include "structs/moby.h"
extern s32 teleporter_pad_spark_colors_us[] __attribute__((section(".sdata")));
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
#define F28_BURST(ang, r, lo, hi, NEWV) \
    { \
        pos.x = fast_cos_us(ang) * s->r; \
        pos.y = fast_sin_us(ang) * s->r; \
        pos.z = 0.0f; \
        vec_add_ba(&pos, &pos, &m->pos); \
        pos.z = pos.z + 0.15f; \
        a = (s32)rand_range_signed_us(2.0f, 5.0f); \
        f = rand_range_us(0.1f, 0.2f); \
        NEWV \
        particle_spawn_sprite_us(&pos, &v, (rand_int_us(lo, hi) * 5 + 2) / 6, teleporter_pad_spark_colors_us[0], a, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0012f, 1); \
        a = -(a * 2); \
        p = particle_spawn_sprite_us(&pos, &v, (rand_int_us(lo, hi) * 5 + 2) / 6, teleporter_pad_spark_colors_us[1], a, 0x30, 0x30, f * 2.0f * 210000.0f, 4200.0f, -0.0012f, 0); \
        if (p != 0) { \
            p[2] = *((struct ParticleTypeTextures *)particle_type_textures_florana_us)->texture; \
        } \
    }
#define F28_NEWV v = m->unk_E0; vec_set_length_us(&v, &v, 0.040000003f);
#define F28_SAMEV

/* localdecomp:start func_L02_00319540 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 hero_glow;
    /* 0x20 */ u8 unk_20[0x24];
    /* 0x44 */ f32 angle;
    /* 0x48 */ f32 angle2;
    /* 0x4C */ f32 unk_4C;
} TeleporterPadArrivalVars;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ TeleporterPadArrivalVars *s;
    /* 0x6C */ u8 unk_6C[0x74];
    /* 0xE0 */ vu0_v4 unk_E0;
} TeleporterPadArrivalMoby;

__asm__(".extern D_L02_001DC6F0, 8");
extern f32 angle_sub_us(f32, f32);

/* one burst at angle `ang` on the ring of radius s->r; NEWV recomputes the velocity */
#define BB0_BURST(ang, r, lo, hi, NEWV) \
    { \
        pos.x = fast_cos_us(ang) * s->r; \
        pos.y = fast_sin_us(ang) * s->r; \
        pos.z = 0.0f; \
        vec_add_ba(&pos, &pos, &m->pos); \
        pos.z = pos.z + 0.15f; \
        a = (s32)rand_range_signed_us(2.0f, 5.0f); \
        f = rand_range_us(0.1f, 0.2f); \
        NEWV \
        particle_spawn_sprite_us(&pos, &v, (s32)((f32)rand_int_us(lo, hi) * s->unk_14), teleporter_pad_spark_colors_us[0], a, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.00083333337f, 1); \
        a = -(a * 2); \
        p = particle_spawn_sprite_us(&pos, &v, (s32)((f32)rand_int_us(lo, hi) * s->unk_14), teleporter_pad_spark_colors_us[1], a, 0x30, 0x30, f * 2.0f * 210000.0f, 4200.0f, -0.00083333337f, 0); \
        if (p != 0) { \
            p->texture = *((struct ParticleTypeTextures *)particle_type_textures_florana_us)->texture; \
        } \
    }
#define BB0_NEWV v = m->unk_E0; vec_set_length_us(&v, &v, s->unk_14 * 0.033333335f);
#define BB0_SAMEV

/* Arrival effect of the teleporter pad, the reverse of the departure one: the rings turn back and
   slow down, grow to radius 0.8, and the sparks weaken as the strength at pvars +0x14 runs out,
   while the hero glow value rises to 1. */
void teleporter_pad_arrival_effect_us(TeleporterPadArrivalMoby *m) {
    vu0_v4 pos;
    vu0_v4 v;
    TeleporterPadArrivalVars *s;
    f32 b;
    s32 a;
    f32 f;
    struct Particle *p;

    s = m->s;
    if (m->mode_flags & 1) return;
    b = angle_add_us(s->angle, DEG_TO_RAD(45.0f));
    BB0_BURST(s->angle, unk_4C, 40, 45, BB0_NEWV)
    BB0_BURST(angle_add_us(s->angle, DEG_TO_RAD(180.0f)), unk_4C, 40, 45, BB0_SAMEV)
    BB0_BURST(angle_add_us(s->angle, DEG_TO_RAD(270.0f)), unk_4C, 40, 45, BB0_SAMEV)
    BB0_BURST(angle_add_us(s->angle, DEG_TO_RAD(90.0f)), unk_4C, 40, 45, BB0_SAMEV)
    BB0_BURST(b, unk_18, 20, 25, BB0_NEWV)
    BB0_BURST(angle_add_us(b, DEG_TO_RAD(180.0f)), unk_18, 20, 25, BB0_SAMEV)
    BB0_BURST(angle_add_us(b, DEG_TO_RAD(270.0f)), unk_18, 20, 25, BB0_SAMEV)
    BB0_BURST(angle_add_us(b, DEG_TO_RAD(90.0f)), unk_18, 20, 25, BB0_SAMEV)

    s->angle = angle_sub_us(s->angle, s->angle2);
    s->angle2 = s->angle2 - (DEG_TO_RAD(350.0f) * NTSC_FRAME_TIME_SQUARED);
    if (s->angle2 < 0.0f) s->angle2 = 0.0f;
    s->unk_4C = s->unk_4C + 0.0083333338f;
    s->unk_18 = s->unk_18 + 0.0025000001f;
    if (0.8f < s->unk_4C) s->unk_4C = 0.8f;
    if (0.8f < s->unk_18) s->unk_18 = 0.8f;
    hero_us.unk_2888 = 1;
    hero_us.unk_22D0 = hero_us.hero_glow = s->hero_glow;
    hero_us.unk_22D8 = 1.0f;
    s->hero_glow = s->hero_glow + 0.26666668f;
    if (1.0f < s->hero_glow) s->hero_glow = 1.0f;
    s->unk_14 = s->unk_14 - 0.038333334f;
    if (s->unk_14 < 0.0f) s->unk_14 = 0.0f;
}
/* localdecomp:end func_L02_00319540 */
