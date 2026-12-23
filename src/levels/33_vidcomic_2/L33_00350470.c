#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L33_00350470 */
extern f32 func_0038DAB8(f32, f32);
extern void func_L30_0034C8A8(void *, void *);
extern s32 func_L01_003FB640(void *, s32, f32, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_00446BC8(void *, void *, s32, void *, f32);
extern void func_L33_00350188(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);

typedef struct {
    u8 obj[0x10];
    s32 val;
} E_00350470;

typedef struct {
    u8 pad0[0x18];
    u8 *hit_moby;
    u8 pad1C[4];
    vu0_v4 hit_position;
} T_00350470;

typedef struct {
    u8 pad[0x25C0];
    u8 *moby;
} H_00350470;

extern E_00350470 D_L33_001E1830_00350470 __attribute__((section(".sdata")));
extern T_00350470 D_L33_001E9600;
extern H_00350470 D_001A4BE0;

/* State 1 of a glob, flying: moves under gravity and spins; on running into something other than
   its owner or a splitting blob it damages the hero if that is what it hit, splits and bursts. */
void func_L33_00350470(u8 *moby) {
    u8 *pvars;
    u8 *hit_moby;
    vu0_v4 to_hit;

    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(pvars + 0x8) += *(f32 *)(pvars + 0x14);
    vec_add_ba(moby + 0x10, moby + 0x10, pvars);
    *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x28));
    func_L30_0034C8A8(D_L33_001E1830_00350470.obj, moby);
    if (func_L01_003FB640(moby + 0x10, 0x10, *(f32 *)(pvars + 0x20), *(void **)(pvars + 0x1C)) == 0) {
        return;
    }
    vec_sub_ba(&to_hit, &D_L33_001E9600.hit_position, moby + 0x10);
    if (!(0.0f < func_0038CE68(&to_hit, pvars))) {
        return;
    }
    hit_moby = D_L33_001E9600.hit_moby;
    if (hit_moby != 0) {
        if (hit_moby == *(void **)(pvars + 0x1C)) {
            return;
        }
        if (*(s16 *)(hit_moby + 0xAA) == 0x1761) {
            return;
        }
        if (*(s16 *)(hit_moby + 0xAA) == 0x1760) {
            return;
        }
        if (*(s16 *)(hit_moby + 0xAA) == 0x175F) {
            return;
        }
        if (hit_moby != 0 && hit_moby == D_001A4BE0.moby) {
            func_L01_00446BC8(hit_moby, moby, 0x30001, &D_L33_001E9600.hit_position, 20.0f);
        }
    }
    func_L33_00350188(moby, &D_L33_001E9600.hit_position);
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)&D_L33_001E9600.hit_position;
    func_L01_004450F0(moby, 0, -1);
}
/* localdecomp:end func_L33_00350470 */

/* localdecomp:start func_L33_003505D8 */
extern f32 func_0038DB48(f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L02_003BA9F8(void *, void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern u8 D_L33_001E1830[] __attribute__((section(".sdata")));
extern u8 D_001A30B0[];
extern u8 *D_001A71A0[];
extern f32 D_L33_001DD84C;
__asm__(".extern D_L33_001DD84C, 4");
extern f32 D_L33_001DD850;
__asm__(".extern D_L33_001DD850, 4");

/* the target was reached: stop the looping sound if it is still this moby's, then burst */
static __inline__ void explode_003505D8(u8 *self, u8 *p) {
    s32 h = *(s32 *)(p + 0x24);
    u8 *e;

    if (h != -1) {
        e = D_001A30B0 + h * 128;
        if (*(u8 **)(e + 0xDC) == self && e[0xD0] != 0) {
            func_003A4F28(h);
        }
    }
    *(s32 *)(p + 0x24) = -1;
    func_L33_00350188(self, &D_L33_001E9600.hit_position);
    func_L01_004450F0(self, 0, -1);
}

/* State 2 of a glob, bouncing: falls with gravity, loops a sound and reflects off floors. It
   splits and bursts on running into a wall, or into a moby of the same class as the one in
   D_001A71A0 (probably the hero), stopping the sound first. */
void func_L33_003505D8(u8 *moby) {
    vu0_v4 gravity;
    vu0_v4 to_hit;
    vu0_v4 reflected;
    vu0_v4 unused_part;
    vu0_v4 push_out;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit_moby;

    qzero(&gravity);
    gravity.z = D_L33_001DD84C;
    func_L30_0034C8A8(D_L33_001E1830, moby);
    vec_add_ba(moby + 0x10, moby + 0x10, pvars);
    *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), func_0038DB48(*(f32 *)pvars / *(f32 *)(pvars + 0x20)));
    {
        s32 handle = *(s32 *)(pvars + 0x24);
        u8 *sound_slot;
        if (handle == -1 || (sound_slot = D_001A30B0 + handle * 128, *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
            *(s32 *)(pvars + 0x24) = func_003A52A0(1, 4, moby);
        }
    }
    if (func_L01_003FB640(moby + 0x10, 0, *(f32 *)(pvars + 0x20), moby) != 0) {
        vec_sub_ba(&to_hit, &D_L33_001E9600.hit_position, moby + 0x10);
        to_hit.y = 0.0f;
        hit_moby = D_L33_001E9600.hit_moby;
        if (hit_moby != 0) {
            if (*(s16 *)(hit_moby + 0xAA) == *(s16 *)(D_001A71A0[0] + 0xAA)) {
                explode_003505D8(moby, pvars);
            }
        } else if (D_L33_001DD850 * fabs_asm(to_hit.z) < fabs_asm(to_hit.x)) {
            explode_003505D8(moby, pvars);
        } else {
            func_L02_003BA9F8(pvars, &to_hit, &unused_part, &reflected);
            *(vu0_q *)pvars = *(vu0_q *)&reflected;
            if (func_0038CEA8(&to_hit) < *(f32 *)(pvars + 0x20)) {
                func_0038CF68(&push_out, &to_hit, func_0038CEA8(&to_hit) - *(f32 *)(pvars + 0x20));
                vec_add_ab(moby + 0x10, moby + 0x10, &push_out);
            }
        }
    } else {
        vec_add_ab(pvars, pvars, &gravity);
    }
}
/* localdecomp:end func_L33_003505D8 */
