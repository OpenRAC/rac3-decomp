#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/shared_effects_records.h"


/* declared by functions of L39_0051F740.c, which this file was cut from */

/* localdecomp:start func_L39_00521FE0 */
extern s32 timer_tick_short(void *);
extern void mp_twin_gun_flash_quad_draw(void *);
extern f32 rand_angle_mp(void);
extern f32 rand_range_mp(f32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for a live moby of class 0x1094: while the timer at pvar +0x50 runs, draws its
   quad twice (`mp_twin_gun_flash_quad_draw`) and layered orange and white billboards, probably a muzzle
   flash. The flag at pvar +0x64 picks which of two points they are drawn at. */
void muzzle_l39_flash_draw(struct Moby *moby)
{
    struct MuzzleFlashVars *pvars;

    if (moby == 0)
        return;
    if (moby->oclass != 0x1094)
        return;
    if (moby->state == 0xFE)
        return;
    if (moby->state == 0xFD)
        return;
    pvars = moby->pvar;
    if (pvars == 0)
        return;
    if (timer_tick_short(pvars->unk_50) != 0)
        return;
    mp_twin_gun_flash_quad_draw(moby);
    mp_twin_gun_flash_quad_draw(moby);
    if (pvars->unk_64 != 0) {
        fx_billboard(pvars, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle_mp());
        fx_billboard(pvars, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle_mp());
        fx_billboard(pvars, 0xB, 0x3F204090, 1, 0.6f, 0.08f, 0.0f);
        fx_billboard(pvars, 0x41, 0x3F909090, 1, 0.75f, 0.0f, rand_range_mp(30.0f, 60.0f) * 0.017453292f);
    } else {
        char *second_point = &pvars->unk_00[16];
        fx_billboard(second_point, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle_mp());
        fx_billboard(second_point, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle_mp());
        fx_billboard(second_point, 0xB, 0x3F204090, 1, 0.6f, 0.08f, 0.0f);
        fx_billboard(second_point, 0x41, 0x3F909090, 1, 0.75f, 0.0f, rand_range_mp(30.0f, 60.0f) * 0.017453292f);
    }
}
/* localdecomp:end func_L39_00521FE0 */

LINKER_REMNANT("asm/levels", func_L39_00522248);

/* localdecomp:start func_L39_00522260 */

/*
 * Answers a message of type 8 (msg[3]) with the moby's firing data: a position at msg +0xC (from
 * one of two pvar points, chosen by the flag), the vector at pvar +0x20 at msg +0x18, and the word
 * at msg +8. When pvar +0x70 holds a moby, the position is replaced by the offset from that moby
 * to the point at pvar +0x40.
 */
void muzzle_l39_flash_fire_data_reply(struct Moby *moby, struct MuzzleL39FlashFireDataReplyMsg *msg) {
    struct MuzzleFlashVars *pvars;
    u8 *linked_moby;
    vu0_v4 offset;

    if (msg->unk_03 == 8) {
        pvars = moby->pvar;
        if (pvars->unk_64 != 0) {
            {
                Vec3f *a = (Vec3f *)((u8 *)msg + 0xC);
                Vec3f *b = (Vec3f *)&pvars->unk_00[16];
                a->x = b->x;
                a->y = b->y;
                a->z = b->z;
            }
        } else {
            {
                Vec3f *a = (Vec3f *)((u8 *)msg + 0xC);
                Vec3f *b = (Vec3f *)pvars;
                a->x = b->x;
                a->y = b->y;
                a->z = b->z;
            }
        }
        {
            Vec3f *a = (Vec3f *)((u8 *)msg + 0x18);
            Vec3f *b = (Vec3f *)&pvars->unk_00[32];
            a->x = b->x;
            a->y = b->y;
            a->z = b->z;
        }
        msg->unk_08 = pvars->unk_5C;
        linked_moby = pvars->linked_moby;
        if (linked_moby != 0) {
            __asm__ __volatile__(
                "lqc2 $vf1, 0x40(%1)\n"
                "lqc2 $vf2, 0x10(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, 0(%0)\n"
                : : "r"(&offset), "r"(pvars), "r"(linked_moby) : "memory");
            {
                Vec3f *a = (Vec3f *)((u8 *)msg + 0xC);
                Vec3f *b = (Vec3f *)&offset;
                a->x = b->x;
                a->y = b->y;
                a->z = b->z;
            }
        }
    }
}
/* localdecomp:end func_L39_00522260 */
