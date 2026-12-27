#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L39_005247C0 */
#include "vu0.h"

extern void lava_pool_glow_draw(s32 unused, f32 *pos, f32 *dir, s32 color, f32 scale);
extern unsigned long texture_tex0_get(s32);
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x23A0];
    /* 0x23A0 */ vu0_v4 unk_23A0;
} DrawEffectSlotsPlayer;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ unsigned long unk_70;
    /* 0x78 */ unsigned long tex0;
    /* 0x80 */ unsigned long unk_80;
    /* 0x88 */ unsigned long unk_88;
} DrawEffectSlotsQuadEntry;



/* Draws the weapon's active splats: a two-part glow lying on the surface, and two scrolling
   textured quads turned toward the camera, with the splat's opacity. */
void draw_effect_slots(struct Moby *moby)
{
    s32 i, j, alpha;
    struct LavaPoolGlowNormal *splat;
    u8 *src;
    u8 *quads;
    struct LavaGunVars *data = moby->pvar;
    DrawEffectSlotsPlayer *player = data->player;
    f32 *v, *scroll, *t;
    s32 *flip;
    s32 a;
    f32 matrix[4][4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 up[4] __attribute__((aligned(16)));

    for (i = 0; i < 10; i++) {
        splat = (struct LavaPoolGlowNormal *)(i * 0x530 + data->unk_60);
        if (splat->unk_514 != 1)
            continue;
        if (splat->unk_518 == 1)
            alpha = (s32)(splat->scale * 64.0f * 2.0f);
        else
            alpha = 0x40;
        a = alpha << 24;
        lava_pool_glow_draw((s32)moby, (f32 *)splat->pos, (f32 *)splat, a | 0x103080, 0.35f);
        lava_pool_glow_draw((s32)moby, (f32 *)splat->pos, (f32 *)splat, a | 0xFFFFFF, 0.075f);
        flip = (s32 *)&splat->pos[1216];
        scroll = (f32 *)&splat->pos[1248];
        quads = &splat->pos[640];
        for (j = 0; j < 2; j++) {
            t = &scroll[j];
            v = (f32 *)((u8 *)splat->pos + j * 0x10);
            ((DrawEffectSlotsQuadEntry *)quads)[j].tex0 = texture_tex0_get(0x17);
            ((DrawEffectSlotsQuadEntry *)quads)[j].unk_80 = 0xFF9000000260UL;
            ((DrawEffectSlotsQuadEntry *)quads)[j].unk_70 = 0;
            ((DrawEffectSlotsQuadEntry *)quads)[j].unk_48 = (alpha << 24) + 0x103080;
            ((DrawEffectSlotsQuadEntry *)quads)[j].unk_40 = (alpha << 24) + 0x103080;
            ((DrawEffectSlotsQuadEntry *)quads)[j].unk_4C = 0x103080;
            ((DrawEffectSlotsQuadEntry *)quads)[j].unk_44 = 0x103080;
            ((DrawEffectSlotsQuadEntry *)quads)[j].unk_88 = ((long)(j % 2 + 1) << 2) | 0x8000000040UL;
            src = (u8 *)splat + j * 0x90 + 0x60;
            if (flip[j]) {
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_50 = *t + 0.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_54 = 0.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_58 = *t + 1.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_5C = 0.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_60 = *t + 0.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_64 = 1.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_68 = *t + 1.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_6C = 1.0f;
            } else {
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_50 = *t + 0.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_54 = 1.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_58 = *t + 1.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_5C = 1.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_60 = *t + 0.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_64 = 0.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_68 = *t + 1.0f;
                ((DrawEffectSlotsQuadEntry *)quads)[j].unk_6C = 0.0f;
            }
            {
                vu0_q qv, qc;
                __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(player->unk_23A0));
                __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(*(vu0_v4 *)v));
                __asm__("vsub.xyz %0, %1, %2" : "=j"(qc) : "j"(qc), "j"(qv));
                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)to_camera) : "j"(qc));
            }
            gravity_up_at_mp(v, up, 1);
            vec_set_length(matrix[0], to_camera, 1.0f);
            vec3_cross(matrix[1], matrix[0], up);
            vec_set_length(matrix[1], matrix[1], 1.0f);
            vec3_cross(matrix[2], matrix[1], matrix[0]);
            matrix[3][0] = v[0];
            matrix[3][1] = v[1];
            matrix[3][2] = v[2];
            matrix[3][3] = 1.0f;
            if (splat->unk_518 == 1) {
                vec_scale(quads + j * 0x90, src, 0.5f);
                vec_scale((u8 *)splat + j * 0x90 + 0x2B0, (u8 *)splat + j * 0x90 + 0x70, 0.5f);
                vec_scale((u8 *)splat + j * 0x90 + 0x2C0, (u8 *)splat + j * 0x90 + 0x80, 0.5f);
                vec_scale((u8 *)splat + j * 0x90 + 0x2D0, (u8 *)splat + j * 0x90 + 0x90, 0.5f);
            } else {
                vec_scale(quads + j * 0x90, src, splat->scale);
                vec_scale((u8 *)splat + j * 0x90 + 0x2B0, (u8 *)splat + j * 0x90 + 0x70, splat->scale);
                vec_scale((u8 *)splat + j * 0x90 + 0x2C0, (u8 *)splat + j * 0x90 + 0x80, splat->scale);
                vec_scale((u8 *)splat + j * 0x90 + 0x2D0, (u8 *)splat + j * 0x90 + 0x90, splat->scale);
            }
            fx_quad_draw(quads + j * 0x90, matrix, 0);
        }
    }
}
/* localdecomp:end func_L39_005247C0 */
