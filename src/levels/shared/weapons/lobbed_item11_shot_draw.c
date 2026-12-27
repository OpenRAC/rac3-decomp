#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"

LINKER_REMNANT("asm/levels", func_L01_003107A8);

/* localdecomp:start func_L01_003107C8 */
typedef union {
    vu0_q q;
    f32 f[4];
} LobbedShotVec;
typedef struct {
    u8 pad0[0x10];
    LobbedShotVec pos;
    u8 state;
    u8 pad21[0x2C - 0x21];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    u8 *pvars;
} LobbedShotMoby;
extern void fx_ribbon_trail_draw(f32, f32, f32, LobbedShotVec *, u8 *, s32, s32);
extern void fx_sprite_draw_facing_camera(LobbedShotVec *, f32, s32, s32, f32, f32, s32, s32);
extern void fx_sprite_draw_on_surface(LobbedShotVec *, f32, s32, s32, f32, s32, s32, u8 *);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
/* Draw callback of the item 0x11 projectile. In flight it draws the trail ribbon and a glow
   facing the camera; after impact it draws the fading ribbon and, unless it hit a moby, two
   glows lying flat on the surface. */
void lobbed_item11_shot_draw(LobbedShotMoby *moby) {
    struct LobbedItem11ShotVars *pvars = moby->pvars;
    LobbedShotVec head;
    switch (moby->state) {
    case 1: {
        f32 glow_size;
        s32 glow_alpha;
        head = moby->pos;
        fx_ribbon_trail_draw(0.0f, 0.85f, 0.25f, &head, &pvars->phase, 0x103080, 4);
        glow_size = moby->scale * 95.0f;
        glow_alpha = rand_int(0x5F, 0x6F) >> 2;
        fx_sprite_draw_facing_camera(&moby->pos, glow_size, 0x103080, glow_alpha, rand_angle(), -1.0f, 0xB, 2);
        break;
    }
    case 2: {
        s32 t = *(s32 *)pvars->unk_6C - 1;
        *(s32 *)pvars->unk_6C = t;
        if (t <= 0) {
            *(s32 *)pvars->unk_6C = 0;
        }
        head = moby->pos;
        fx_ribbon_trail_draw(0.0f, 0.85f, 0.25f, &head, &pvars->phase, 0x103080, 4);
        if (pvars->unk_7C == 0) {
            fx_sprite_draw_on_surface(&moby->pos, moby->scale * 45.0f, 0x103080, *(s32 *)pvars->unk_6C, 0.0f, 0xB, 2, &pvars->roll2);
            fx_sprite_draw_on_surface(&moby->pos, moby->scale * 45.0f * 0.75f, 0x3F3F3F, *(s32 *)pvars->unk_6C, 0.0f, 0xB, 2, &pvars->roll2);
        }
        break;
    }
    }
}
/* localdecomp:end func_L01_003107C8 */
