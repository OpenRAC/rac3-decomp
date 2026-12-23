#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003493C8 (src/levels/shared/L01_00348620.c): sprite life not scaled by 5/6 */
typedef struct {
    char pad0[0x10];
    char pos[0x2];
    s16 active;
    char pad14[0x18 - 0x14];
    f32 unk18;
    f32 unk1C;
    char pad20[0x40 - 0x20];
} Entry;
typedef struct {
    char pad0[0x1A];
    s16 unk1A;
} Vars;
typedef struct {
    char pad0[0x68];
    Vars *vars;
} Moby;
typedef struct {
    s32 unk0;
    s32 offset;
} Info;
typedef struct {
    u8 pad0[24];
    s32 x18;
    u8 pad1[20];
} S_27F600;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    u8 f10[16];
} ShockDrawTarget;
typedef struct {
    u8 pad0[24];
    ShockDrawTarget *src;
    u8 pad1C[20];
} ShockDrawSlot;
typedef struct {
    u8 pad0[124];
    s32 f124;
    u8 pad128[8];
    s32 f136;
    u8 pad140[20];
} ShockArcTip;
typedef struct {
    u8 pad0[48];
    ShockArcTip sub;
} Entry_0034CC80;
typedef int s128 __attribute__((mode(TI)));

#include "vu0.h"

static __inline__ void qcopy_00348A98(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

#include "vu0.h"
typedef struct {
    vu0_v4 vertices[4];
    u32 colors[4];
    f32 uv[4][2];
    long mode, texture, alpha, bits;
} FluxRibbonPacket;
typedef struct { vu0_v4 pos; u8 rest[0x20]; } FluxRibbonPoint;
typedef struct { u8 pad0[0x16B0]; s32 mode; u8 pad16B4[0x25C4-0x16B4]; s32 state; } FluxTrailHero;
#include "vu0.h"
typedef struct { vu0_q a, b; vu0_v4 c; vu0_q d, e; s16 active, timer; f32 u, v, inv; } Row_00348A98;
#include "vu0.h"
typedef struct { vu0_q a,b; vu0_v4 c; vu0_q d,e; s16 active,timer; f32 u,v; s32 tail; } Row_00348C88;
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00348E30;
typedef struct { Vec_00348E30 a, normal, b, center; } FluxTubeMatrix;
typedef struct { Vec_00348E30 point[3]; Vec_00348E30 a, b; s16 active, life; f32 uv, uv2, fade; } FluxTrailTube;
typedef struct { Vec_00348E30 point[4]; s32 color[4]; f32 uv[4][2]; u8 rest[32]; } FluxTubePacket;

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
    f32 x38;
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
extern f32 fe_func_00382538(void);
extern f32 fe_func_003824E0(f32, f32);
extern f32 rand_range_signed(f32, f32);

/* flux_trail_sprite_add: lays one of the Flux Rifle shot's trail sprites (twice a frame from
   V3) at pos, in the first free of the gun's 120: a life of 45-60 frames (D_L01_001DD3D8_00348A38,
   D_L01_001DD3DC_00348A38); a random roll, a spin of 1-4 degrees a
   frame either way, sizes 0.3-0.5 growing 0.75-1.25, a swing of 1-2 degrees a frame and
   0.1-0.25 at 0x38. */
void flux_trail_sprite_add_us(Moby *shot, s128 *pos)
{
    Vars *vars = shot->vars;
    FluxTrailSprite *sprite;
    s32 i;

    FluxTrailSprite *base;

    base = (FluxTrailSprite *)(entity_slot_data(0xC04, vars->unk1A)
                               + entity_slot_header(0xC04, vars->unk1A)->offset);
    for (i = 0; i < 120; i++) {
        sprite = &base[i];
        if (sprite->active == 0) {
            sprite->active = 1;
            *(s128 *)sprite->pos = *pos;
            sprite->life = fe_func_00382498(D_L01_001DD3D8_00348A38, D_L01_001DD3DC_00348A38);
            sprite->per_tick = 1.0f / sprite->life;
            sprite->roll = fe_func_00382538();
            sprite->spin = rand_range_signed(D_L01_001DD3E0_00348A38, D_L01_001DD3E4_00348A38) * 0.017453292f;
            sprite->size_a = fe_func_003824E0(D_L01_001DD3E8_00348A38, D_L01_001DD3EC_00348A38);
            sprite->grow_a = fe_func_003824E0(D_L01_001DD3F0_00348A38, D_L01_001DD3F4_00348A38);
            sprite->size_b = fe_func_003824E0(D_L01_001DD3E8_00348A38, D_L01_001DD3EC_00348A38);
            sprite->grow_b = fe_func_003824E0(D_L01_001DD3F0_00348A38, D_L01_001DD3F4_00348A38);
            sprite->age = 0;
            sprite->swing = fe_func_003824E0(D_L01_001DD408_00348A38, D_L01_001DD40C_00348A38) * 0.017453292f;
            sprite->x38 = fe_func_003824E0(D_L01_001DD410_00348A38, D_L01_001DD414_00348A38);
            return;
        }
    }
}
/* localdecomp:end func_L01_00348A38 */
