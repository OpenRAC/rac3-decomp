#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} DomeBlastOrientation;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* declared by functions of L39_0051F740.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_00521FE0 */
extern s32 timer_tick_short(void *);
extern void mp_twin_gun_flash_quad_draw(void *);
extern f32 rand_angle_mp(void);
extern f32 rand_range_mp(f32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for a live moby of class 0x1094: while the timer at pvar +0x50 runs, draws its
   quad twice (`mp_twin_gun_flash_quad_draw`) and layered orange and white billboards, probably a muzzle
   flash. The flag at pvar +0x64 picks which of two points they are drawn at. */
void muzzle_l39_flash_draw(char *moby)
{
    char *pvars;

    if (moby == 0)
        return;
    if (*(s16 *)(moby + 0xAA) != 0x1094)
        return;
    if (*(u8 *)(moby + 0x20) == 0xFE)
        return;
    if (*(u8 *)(moby + 0x20) == 0xFD)
        return;
    pvars = *(char **)(moby + 0x68);
    if (pvars == 0)
        return;
    if (timer_tick_short(pvars + 0x50) != 0)
        return;
    mp_twin_gun_flash_quad_draw(moby);
    mp_twin_gun_flash_quad_draw(moby);
    if (*(s16 *)(pvars + 0x64) != 0) {
        fx_billboard(pvars, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle_mp());
        fx_billboard(pvars, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle_mp());
        fx_billboard(pvars, 0xB, 0x3F204090, 1, 0.6f, 0.08f, 0.0f);
        fx_billboard(pvars, 0x41, 0x3F909090, 1, 0.75f, 0.0f, rand_range_mp(30.0f, 60.0f) * 0.017453292f);
    } else {
        char *second_point = pvars + 0x10;
        fx_billboard(second_point, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle_mp());
        fx_billboard(second_point, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle_mp());
        fx_billboard(second_point, 0xB, 0x3F204090, 1, 0.6f, 0.08f, 0.0f);
        fx_billboard(second_point, 0x41, 0x3F909090, 1, 0.75f, 0.0f, rand_range_mp(30.0f, 60.0f) * 0.017453292f);
    }
}
/* localdecomp:end func_L39_00521FE0 */

LINKER_REMNANT("asm/levels", func_L39_00522248);

/* localdecomp:start func_L39_00522260 */
typedef struct { f32 x, y, z; } MuzzleFlashVec3;
typedef struct { f32 x, y, z, w; } V4_00522248 __attribute__((aligned(16)));

/* Answers a message of type 8 (msg[3]) with the moby's firing data: a position at msg +0xC (from
   one of two pvar points, chosen by the flag at +0x64), the vector at pvar +0x20 at msg +0x18,
   and the word at +0x5C at msg +8. When pvar +0x70 holds a moby, the position is replaced by the
   offset from that moby to the point at pvar +0x40. */
void muzzle_l39_flash_fire_data_reply(u8 *moby, u8 *msg) {
    u8 *pvars;
    u8 *linked_moby;
    V4_00522248 offset;

    if (msg[3] == 8) {
        pvars = *(u8 **)(moby + 0x68);
        if (*(s16 *)(pvars + 0x64) != 0) {
            {
                MuzzleFlashVec3 *a = (MuzzleFlashVec3 *)(msg + 0xC);
                MuzzleFlashVec3 *b = (MuzzleFlashVec3 *)(pvars + 0x10);
                a->x = b->x;
                a->y = b->y;
                a->z = b->z;
            }
        } else {
            {
                MuzzleFlashVec3 *a = (MuzzleFlashVec3 *)(msg + 0xC);
                MuzzleFlashVec3 *b = (MuzzleFlashVec3 *)pvars;
                a->x = b->x;
                a->y = b->y;
                a->z = b->z;
            }
        }
        {
            MuzzleFlashVec3 *a = (MuzzleFlashVec3 *)(msg + 0x18);
            MuzzleFlashVec3 *b = (MuzzleFlashVec3 *)(pvars + 0x20);
            a->x = b->x;
            a->y = b->y;
            a->z = b->z;
        }
        *(s32 *)(msg + 8) = *(s32 *)(pvars + 0x5C);
        linked_moby = *(u8 **)(pvars + 0x70);
        if (linked_moby != 0) {
            __asm__ __volatile__(
                "lqc2 $vf1, 0x40(%1)\n"
                "lqc2 $vf2, 0x10(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, 0(%0)\n"
                : : "r"(&offset), "r"(pvars), "r"(linked_moby) : "memory");
            {
                MuzzleFlashVec3 *a = (MuzzleFlashVec3 *)(msg + 0xC);
                MuzzleFlashVec3 *b = (MuzzleFlashVec3 *)&offset;
                a->x = b->x;
                a->y = b->y;
                a->z = b->z;
            }
        }
    }
}
/* localdecomp:end func_L39_00522260 */
