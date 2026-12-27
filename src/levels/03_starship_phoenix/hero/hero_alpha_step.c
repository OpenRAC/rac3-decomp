#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/hero/hero_alpha_step.h"
#include "structs/hero.h"
#include "structs/starship_phoenix_records.h"
#include "structs/effects_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003A2A10 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u8 unk_50[0x11B0];
    /* 0x1200 */ struct Moby *p[3];
    /* 0x120C */ u8 pad1[0x50 - 12];
} HeroAttachmentSlot;
typedef struct {
    /* 0x0000 */ u8 pad0[0x25C0];
    /* 0x25C0 */ struct Moby *q;
} H_003A2A10;
extern struct Hero hero_003A2A10;
extern struct Hero hero_003A2A10h;
__asm__(".extern D_001A4BE0_003A2A10, 16");
__asm__(".extern D_001A4BE0_003A2A10h, 16");

/* Adds 'd' to the opacity of the hero's body and attached mobys, keeping it at 12 or more (a
   value that goes negative as a signed byte becomes 0x7F). */
void hero_alpha_step(s32 delta) {
    s32 i;
    HeroAttachmentSlot *slot;
    int j;
    H_003A2A10 *hero_body = &hero_003A2A10h;
    *(s8 *)&hero_body->q->opacity += delta;
    if (*(s8 *)&hero_body->q->opacity < 0) *(s8 *)&hero_body->q->opacity = 0x7F;
    else if ((u8)*(s8 *)&hero_body->q->opacity < 12) *(s8 *)&hero_body->q->opacity = 12;
    slot = &hero_003A2A10;
    for (i = 0; i < 7; i++, slot = (HeroAttachmentSlot *)(slot->unk_50)) {
        struct Moby *part;
        part = slot->p[0];
        if (part != 0) {
            *(s8 *)&part->opacity += delta;
            part = slot->p[0];
            if (*(s8 *)&part->opacity < 0) *(s8 *)&part->opacity = 0x7F;
            else if ((u8)*(s8 *)&part->opacity < 12) *(s8 *)&part->opacity = 12;
        }
        part = slot->p[1];
        if (part != 0) {
            *(s8 *)&part->opacity += delta;
            part = slot->p[1];
            if (*(s8 *)&part->opacity < 0) *(s8 *)&part->opacity = 0x7F;
            else if ((u8)*(s8 *)&part->opacity < 12) *(s8 *)&part->opacity = 12;
        }
        part = slot->p[2];
        if (part != 0) {
            *(s8 *)&part->opacity += delta;
            part = slot->p[2];
            if (*(s8 *)&part->opacity < 0) *(s8 *)&part->opacity = 0x7F;
            else if ((u8)*(s8 *)&part->opacity < 12) *(s8 *)&part->opacity = 12;
        }
    }
}
/* localdecomp:end func_L03_003A2A10 */

/* localdecomp:start func_L03_003A2B48 */
typedef struct S_003A2B48 {
    u8 pad0[0x23];
    u8 unk_23;
    u8 pad24[0x10];
    u16 unk_34;
} S_003A2B48;
extern struct Hero hero;

typedef struct {
    /* 0x0000 */ u8 pad_00[0x1200];
    /* 0x1200 */ void *unk_1200;
    /* 0x1204 */ void *unk_1204;
    /* 0x1208 */ void *unk_1208;
} HeroAlphaStepSlot;


/* Restores the hero and his attached mobys to full opacity and clears bit 0x2000 of the body's
   mode flags. */
void hero_alpha_restore(void) {
    s32 i;

    ((struct S_003A2B48 *)hero.body_moby)->unk_23 = 0x7F;
    ((struct S_003A2B48 *)hero.body_moby)->unk_34 &= 0xDFFF;
    for (i = 0; i < 7; i++) {
        HeroAlphaStepSlot *slot = (u8 *)&hero + i * 0x50;

        if ((slot->unk_1200) != 0) {
            (((S_003A2B48 *)slot->unk_1200))->unk_23 = 0x7F;
        }
        if ((slot->unk_1204) != 0) {
            (((S_003A2B48 *)slot->unk_1204))->unk_23 = 0x7F;
        }
        if ((slot->unk_1208) != 0) {
            (((S_003A2B48 *)slot->unk_1208))->unk_23 = 0x7F;
        }
    }
}
/* localdecomp:end func_L03_003A2B48 */

/* localdecomp:start func_L03_003A2BB8 */
#include "vu0.h"
#include "structs/globals_gameplay.h"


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
            p[2] = *((struct PhoenixParticleTextures *)D_L03_0021F298)->unk_D4; \
        } \
    }
#define BB8_NEWV v = m->unk_E0; func_0038CF68(&v, &v, 0.040000003f);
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
    inner_angle = angle_add(s->angle2, 0.7853982f);
    BB8_BURST(s->angle2, unk_1C, 40, 45, BB8_NEWV)
    BB8_BURST(angle_add(s->angle2, 3.1415927f), unk_1C, 40, 45, BB8_SAMEV)
    BB8_BURST(angle_add(s->angle2, 4.712389f), unk_1C, 40, 45, BB8_SAMEV)
    BB8_BURST(angle_add(s->angle2, 1.5707964f), unk_1C, 40, 45, BB8_SAMEV)
    BB8_BURST(inner_angle, unk_20, 20, 25, BB8_NEWV)
    BB8_BURST(angle_add(inner_angle, 3.1415927f), unk_20, 20, 25, BB8_SAMEV)
    BB8_BURST(angle_add(inner_angle, 4.712389f), unk_20, 20, 25, BB8_SAMEV)
    BB8_BURST(angle_add(inner_angle, 1.5707964f), unk_20, 20, 25, BB8_SAMEV)

    s->angle2 = angle_add(s->angle2, s->angle);
    s->unk_1C = s->unk_1C - 0.008f;
    s->angle = s->angle + 0.0017453294f;
    if (s->unk_1C < 0.1f) s->unk_1C = 0.1f;
    s->unk_20 = s->unk_20 - 0.002f;
    if (s->unk_20 < 0.2f) s->unk_20 = 0.2f;
    if (s->unk_1C < 0.3f) {
        hero.unk_2888 = 1;
        hero.unk_22D0 = hero.hero_glow = s->hero_glow;
        hero.unk_22D8 = 1.0f;
        s->hero_glow = s->hero_glow - 0.030000001f;
    }
}
/* localdecomp:end func_L03_003A2BB8 */
