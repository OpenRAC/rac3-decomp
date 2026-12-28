#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"


#include "vu0.h"

static __inline__ void qcopy_00348A98(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_00348A38 */
typedef struct {
    f32 pos[4];
    s16 life;     /* 0x10: frames */
    s16 active;   /* 0x12 */
    f32 per_tick; /* 0x14: 1 / life */
    f32 roll;     /* 0x18 */
    f32 spin;     /* 0x1C: radians a frame */
    f32 size_a;   /* 0x20 */
    f32 grow_a;   /* 0x24 */
    f32 size_b;   /* 0x28 */
    f32 grow_b;   /* 0x2C */
    s32 age;      /* 0x30 */
    f32 swing;    /* 0x34: radians a frame */
    f32 unk_38;
    u8 pad3C[4];
} FluxTrailSprite;

__asm__(".extern D_L01_001DD3D8_00348A38, 4");
__asm__(".extern D_L01_001DD3DC_00348A38, 4");
__asm__(".extern D_L01_001DD3E0_00348A38, 4");
__asm__(".extern D_L01_001DD3E4_00348A38, 4");
__asm__(".extern D_L01_001DD3E8_00348A38, 4");
__asm__(".extern D_L01_001DD3EC_00348A38, 4");
__asm__(".extern D_L01_001DD3F0_00348A38, 4");
__asm__(".extern D_L01_001DD3F4_00348A38, 4");
__asm__(".extern D_L01_001DD408_00348A38, 4");
__asm__(".extern D_L01_001DD40C_00348A38, 4");
__asm__(".extern D_L01_001DD410_00348A38, 4");
__asm__(".extern D_L01_001DD414_00348A38, 4");
extern s32 D_L01_001DD3D8_00348A38;
extern s32 D_L01_001DD3DC_00348A38;
extern f32 D_L01_001DD3E0_00348A38;
extern f32 D_L01_001DD3E4_00348A38;
extern f32 D_L01_001DD3E8_00348A38;
extern f32 D_L01_001DD3EC_00348A38;
extern f32 D_L01_001DD3F0_00348A38;
extern f32 D_L01_001DD3F4_00348A38;
extern f32 D_L01_001DD408_00348A38;
extern f32 D_L01_001DD40C_00348A38;
extern f32 D_L01_001DD410_00348A38;
extern f32 D_L01_001DD414_00348A38;
extern char *entity_slot_data(s32, s32);
extern Info *entity_slot_header(s32, s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);

/*
 * Lays one of the Flux Rifle shot's trail sprites (twice a frame from V3) at pos, in the first
 * free of the gun's 120: a life of 45-60 frames (D_L01_001DD3D8_00348A38,
 * D_L01_001DD3DC_00348A38); a random roll, a spin of 1-4 degrees a frame either way, sizes 0.3-0.5
 * growing 0.75-1.25, a swing of 1-2 degrees a frame and 0.1-0.25 at 0x38.
 */
void flux_trail_sprite_add_us(struct Moby *shot, vu0_q *pos)
{
    ShockArcsUpdateVars *vars = shot->pvar;
    FluxTrailSprite *sprite;
    s32 i;

    FluxTrailSprite *base;

    base = (FluxTrailSprite *)(entity_slot_data(0xC04, vars->slot)
                               + entity_slot_header(0xC04, vars->slot)->offset);
    for (i = 0; i < 120; i++) {
        sprite = &base[i];
        if (sprite->active == 0) {
            sprite->active = 1;
            *(vu0_q *)sprite->pos = *pos;
            sprite->life = fe_func_00382498(D_L01_001DD3D8_00348A38, D_L01_001DD3DC_00348A38);
            sprite->per_tick = 1.0f / sprite->life;
            sprite->roll = rand_angle_us();
            sprite->spin = rand_range_signed_us(D_L01_001DD3E0_00348A38, D_L01_001DD3E4_00348A38) * DEG_TO_RAD(1.0f);
            sprite->size_a = rand_range_us(D_L01_001DD3E8_00348A38, D_L01_001DD3EC_00348A38);
            sprite->grow_a = rand_range_us(D_L01_001DD3F0_00348A38, D_L01_001DD3F4_00348A38);
            sprite->size_b = rand_range_us(D_L01_001DD3E8_00348A38, D_L01_001DD3EC_00348A38);
            sprite->grow_b = rand_range_us(D_L01_001DD3F0_00348A38, D_L01_001DD3F4_00348A38);
            sprite->age = 0;
            sprite->swing = rand_range_us(D_L01_001DD408_00348A38, D_L01_001DD40C_00348A38) * DEG_TO_RAD(1.0f);
            sprite->unk_38 = rand_range_us(D_L01_001DD410_00348A38, D_L01_001DD414_00348A38);
            return;
        }
    }
}
/* localdecomp:end func_L01_00348A38 */
