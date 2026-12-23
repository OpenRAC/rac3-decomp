#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/hero/hero_alpha_step.h"

/* localdecomp:start func_L03_003A2A10 */
typedef struct { u8 pad[0x23]; s8 v; } OpacityMoby;
typedef struct { u8 pad0[0x1200]; OpacityMoby *p[3]; u8 pad1[0x50 - 12]; } HeroAttachmentSlot;
typedef struct { u8 pad0[0x25C0]; OpacityMoby *q; } H_003A2A10;
extern HeroAttachmentSlot hero_003A2A10;
extern H_003A2A10 hero_003A2A10h;
__asm__(".extern D_001A4BE0_003A2A10, 16");
__asm__(".extern D_001A4BE0_003A2A10h, 16");

/* Adds 'd' to the opacity of the hero's body and attached mobys, keeping it at 12 or more (a
   value that goes negative as a signed byte becomes 0x7F). */
void hero_alpha_step(s32 delta) {
    s32 i;
    HeroAttachmentSlot *slot;
    int j;
    H_003A2A10 *hero_body = &hero_003A2A10h;
    hero_body->q->v += delta;
    if (hero_body->q->v < 0) hero_body->q->v = 0x7F;
    else if ((u8)hero_body->q->v < 12) hero_body->q->v = 12;
    slot = &hero_003A2A10;
    for (i = 0; i < 7; i++, slot = (HeroAttachmentSlot *)((u8 *)slot + 0x50)) {
        OpacityMoby *part;
        part = slot->p[0];
        if (part != 0) {
            part->v += delta;
            part = slot->p[0];
            if (part->v < 0) part->v = 0x7F;
            else if ((u8)part->v < 12) part->v = 12;
        }
        part = slot->p[1];
        if (part != 0) {
            part->v += delta;
            part = slot->p[1];
            if (part->v < 0) part->v = 0x7F;
            else if ((u8)part->v < 12) part->v = 12;
        }
        part = slot->p[2];
        if (part != 0) {
            part->v += delta;
            part = slot->p[2];
            if (part->v < 0) part->v = 0x7F;
            else if ((u8)part->v < 12) part->v = 12;
        }
    }
}
/* localdecomp:end func_L03_003A2A10 */

/* localdecomp:start func_L03_003A2B48 */
typedef struct S_003A2B48 {
    u8 pad0[0x23];
    u8 b23;
    u8 pad24[0x10];
    u16 h34;
} S_003A2B48;
typedef struct G_003A2B48 {
    u8 pad0[0x25C0];
    S_003A2B48 *q;
} G_003A2B48;
extern G_003A2B48 hero;

/* Restores the hero and his attached mobys to full opacity and clears bit 0x2000 of the body's
   mode flags. */
void hero_alpha_restore(void) {
    s32 i;

    hero.q->b23 = 0x7F;
    hero.q->h34 &= 0xDFFF;
    for (i = 0; i < 7; i++) {
        u8 *slot = (u8 *)&hero + i * 0x50;

        if (*(S_003A2B48 **)(slot + 0x1200) != 0) {
            (*(S_003A2B48 **)(slot + 0x1200))->b23 = 0x7F;
        }
        if (*(S_003A2B48 **)(slot + 0x1204) != 0) {
            (*(S_003A2B48 **)(slot + 0x1204))->b23 = 0x7F;
        }
        if (*(S_003A2B48 **)(slot + 0x1208) != 0) {
            (*(S_003A2B48 **)(slot + 0x1208))->b23 = 0x7F;
        }
    }
}
/* localdecomp:end func_L03_003A2B48 */

/* localdecomp:start func_L03_003A2BB8 */
#include "vu0.h"

typedef struct { u8 p0[0xC]; f32 fC; u8 p10[4]; f32 f14; f32 f18; f32 f1C; f32 f20; } TeleportRingVars;
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x14]; u16 f34; u8 p36[0x32]; TeleportRingVars *s; u8 p6C[0x74]; vu0_q vE0; } TeleportPadMoby;


extern u8 phoenix_particle_textures[];
extern s32 teleport_spark_colors[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DE3F0, 8");
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

#define BB8_FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
/* one burst at angle `ang` on the ring of radius s->r; NEWV recomputes the velocity */
#define BB8_BURST(ang, r, lo, hi, NEWV) \
    { \
        pos.x = func_0038D098(ang) * s->r; \
        pos.y = func_0038D0B0(ang) * s->r; \
        pos.z = 0.0f; \
        vec_add_ba(&pos, &pos, &m->pos); \
        pos.z = pos.z + 0.15f; \
        a = (s32)func_L01_00443A18(2.0f, 5.0f); \
        f = func_003824E0(0.1f, 0.2f); \
        NEWV \
        func_L01_004713C8(&pos, &v, (func_00382498(lo, hi) * 5 + 2) / 6, D_L03_001DE3F0[0], a, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0012f, 1); \
        a = -(a * 2); \
        p = func_L01_004713C8(&pos, &v, (func_00382498(lo, hi) * 5 + 2) / 6, D_L03_001DE3F0[1], a, 0x30, 0x30, f * 2.0f * 210000.0f, 4200.0f, -0.0012f, 0); \
        if (p != 0) { \
            p[2] = **(u8 **)(D_L03_0021F298 + 0xD4); \
        } \
    }
#define BB8_NEWV v = m->vE0; func_0038CF68(&v, &v, 0.040000003f);
#define BB8_SAMEV

/* Teleport effect for one frame: sparks at eight points on two turning rings around the pad,
   which shrink. Once the outer ring is small it also squeezes the hero thinner. */
void teleport_ring_effect(TeleportPadMoby *m) {
    vu0_v4 pos;
    vu0_q v;
    TeleportRingVars *s;
    f32 inner_angle;
    s32 a;
    f32 f;
    u8 *p;

    s = m->s;
    inner_angle = angle_add(s->f18, 0.7853982f);
    BB8_BURST(s->f18, f1C, 40, 45, BB8_NEWV)
    BB8_BURST(angle_add(s->f18, 3.1415927f), f1C, 40, 45, BB8_SAMEV)
    BB8_BURST(angle_add(s->f18, 4.712389f), f1C, 40, 45, BB8_SAMEV)
    BB8_BURST(angle_add(s->f18, 1.5707964f), f1C, 40, 45, BB8_SAMEV)
    BB8_BURST(inner_angle, f20, 20, 25, BB8_NEWV)
    BB8_BURST(angle_add(inner_angle, 3.1415927f), f20, 20, 25, BB8_SAMEV)
    BB8_BURST(angle_add(inner_angle, 4.712389f), f20, 20, 25, BB8_SAMEV)
    BB8_BURST(angle_add(inner_angle, 1.5707964f), f20, 20, 25, BB8_SAMEV)

    s->f18 = angle_add(s->f18, s->f14);
    s->f1C = s->f1C - 0.008f;
    s->f14 = s->f14 + 0.0017453294f;
    if (s->f1C < 0.1f) s->f1C = 0.1f;
    s->f20 = s->f20 - 0.002f;
    if (s->f20 < 0.2f) s->f20 = 0.2f;
    if (s->f1C < 0.3f) {
        BB8_FLD(&hero, s16, 0x2888) = 1;
        BB8_FLD(&hero, f32, 0x22D0) = BB8_FLD(&hero, f32, 0x22D4) = s->fC;
        BB8_FLD(&hero, f32, 0x22D8) = 1.0f;
        s->fC = s->fC - 0.030000001f;
    }
}
/* localdecomp:end func_L03_003A2BB8 */
