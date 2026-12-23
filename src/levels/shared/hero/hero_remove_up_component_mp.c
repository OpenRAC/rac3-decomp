#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct { u8 pad[288]; u8 sub[4020 - 288]; f32 f; } S630;

typedef struct { u8 pad0[0xFB0]; f32 f0FB0; u8 pad1[0x2468 - 0xFB4]; f32 f2468; } HeroMoveSpeedView;

typedef struct {
    u8 pad0[0x474];
    s32 mode;
    s32 kind;
    u8 pad1[0x142F - 0x47C];
    u8 alternate;
    u8 pad2[0x1A07 - 0x1430];
    u8 special;
    u8 pad3[0x2468 - 0x1A08];
    f32 speed;
} HeroTurnView;

/* localdecomp:start func_L39_00632B68 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x230];
    Vec4 v230;
    Vec4 v240;
    Vec4 v250;
    u8 pad260[0x1A06 - 0x260];
    u8 mode;
} HeroUpAxisView;

extern void vec_set_length(void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);

/* Copies in to out with the component along the hero's up axis removed; the axis is world z, the
   ground normal or the down direction, by gravity mode. */
void hero_remove_up_component_mp(HeroUpAxisView *ratchet, Vec4 *out, Vec4 *in)
{
    Vec4 up_part;
    Vec4 *down;

    switch (ratchet->mode) {
    case 0:
        *out = *in;
        out->f[2] = 0;
        break;
    case 1:
        ((void (*)(void *, void *, f32))vec_set_length)(&up_part, &ratchet->v230, 1.0f);
        vec_scale(&up_part, &up_part, vec3_dot(&up_part, in));
        vec_sub_ab(out, in, &up_part);
        break;
    case 2:
        down = &ratchet->v250;
        vec_scale(&up_part, down, vec3_dot(down, in));
        vec_sub_ab(out, in, &up_part);
        break;
    }
}
/* localdecomp:end func_L39_00632B68 */
