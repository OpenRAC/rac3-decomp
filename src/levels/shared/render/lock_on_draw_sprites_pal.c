#include "common.h"

/* localdecomp:start func_L01_0033D2B8 */
extern f32 D_L01_001DCFD8;
extern f32 func_00382538(void);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D750(u8 *, s32, f32);
extern void func_L01_0043A430(u8 *, s32, u8 *);

/* Spins a moby about its vertical axis at a rate set in degrees per second, while turning one of
   its joints the opposite way at twice that rate. */
void func_L01_0033D2B8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 step;

    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        moby[0x63] = 0x20;
        *(f32 *)(vars + 0x40) = func_00382538();
        func_L01_0043A430(moby, 1, vars);
        break;
    case 1:
        step = D_L01_001DCFD8 * 0.01745329238474369f * 0.020000001415610313f;
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), step);
        *(f32 *)(vars + 0x40) = func_0038DAB8(*(f32 *)(vars + 0x40), step * -2.0f);
        func_0038D750(vars + 0x10, 2, *(f32 *)(vars + 0x40));
        break;
    }
}
/* localdecomp:end func_L01_0033D2B8 */

/* localdecomp:start func_L01_0033D390 */
/* Does nothing. */
void func_L01_0033D390(void) {

}
/* localdecomp:end func_L01_0033D390 */

/* localdecomp:start func_L01_0033D398 */
#include "vu0.h"

typedef int u128_0033D398 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0xAA - 0x21];
    u16 xAA;
} O_0033D398;

typedef struct {
    u8 pad0[0x360];
    s32 w360;
    u8 pad364[0xAC0 - 0x364];
    u8 *target;
    u8 padAC4[0xC00 - 0xAC4];
    f32 fC00;
    u8 padC04[0x1210 - 0xC04];
    s32 w1210;
    u8 pad1214[0x25C4 - 0x1214];
    s32 w25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 b25ED;
} Hero_0033D398;

typedef struct {
    u128_0033D398 x0;
    void *source;
    s32 flags;
    u8 x18;
    u8 x19;
    u16 oclass;
    f32 amount;
    s32 x20;
    u8 pad24[0xC];
} S_0033D398;

typedef struct {
    u8 pad0[0x8C];
    s32 w8C;
    u8 pad90[0x10];
} E_0033D398;

typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0xF0 - 0x70];
} Row_0033D398;

extern E_0033D398 D_L01_00278BC0_0033D398[];
extern vu0_v4 D_L01_001E18A0 __attribute__((section(".sdata")));
extern u8 D_L01_001E18B0;
extern vu0_v4 D_L01_001E29C0;
extern Hero_0033D398 D_001A4BE0;
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern s32 D_L01_001DCFDC;
__asm__(".extern D_L01_001DCFDC, 4");
extern u8 D_001425D2[];
extern Row_0033D398 D_L01_002C5600[];
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_005003D0(s32, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_004EA7D8(s32);
extern s32 func_0038CAD0(void *);
extern void func_0038CFB8(void *, void *, f32);
extern void func_L01_00446978(void *, void *);
extern void func_L01_0033D940(void *, void *, s32);
extern void func_L01_0033DBE8(void *);
extern void func_L01_00404A10_0033D398(void *, void *);
extern void func_L01_0033D780(void *);

/* Per-frame update of the moby for weapon item 18. Draws a reticle on the hero's target; on the
   fire button waits a short delay, queues the weapon row's damage on the target and starts three
   energy arcs to it, then waits out a cooldown. */
void func_L01_0033D398(O_0033D398 *weapon) {
    vu0_v4 direction;
    vu0_v4 muzzle_pos;
    vu0_v4 target_pos;
    S_0033D398 damage;
    s32 i;
    f32 distance_fraction;

    *(u128_0033D398 *)&direction = 0;
    if (weapon->b20 == 0) {
        for (i = 2; i >= 0; i--) {
            D_L01_00278BC0_0033D398[i].w8C = 0;
        }
        weapon->b20 = 1;
    }
    func_003C2F58(weapon, 1, &D_L01_001E18A0);
    func_003C2F58(weapon, 0, &D_L01_001E18B0);
    if (D_001A4BE0.w25C4 == 1) {
        func_L01_005003D0(0x1D, 1);
    }
    func_003C2F58(weapon, 0, &muzzle_pos);
    switch (weapon->b20) {
    case 0:
        weapon->b20 = 1;
        /* fall through */
    case 1:
        if (D_001A4BE0.b25ED == 0) {
            if (D_001A4BE0.target != 0) {
                distance_fraction = func_0038CF00(&D_L01_001E29C0, D_001A4BE0.target + 0x10) / 50.0f;
                *(u128_0033D398 *)&target_pos = *(u128_0033D398 *)(D_001A4BE0.target + 0x10);
                func_L01_003F6F20(0, weapon, 0xFF0FFF0F, &target_pos, 0x26, -1, 4, fabs_asm(0.9f - distance_fraction * 0.65f), 0.0f, 90.0f, 0.5f,
                                  0.5f, 40.0f, 40.0f);
                __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(direction) : "m"(*(vu0_v4 *)(D_001A4BE0.target + 0x10)), "m"(muzzle_pos) : "vf1", "vf2");
            }
            if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0.w1210) != 0 && D_001A4BE0.target != 0) {
                if (D_001A4BE0.w360 != 0) {
                    D_L01_001DCFDC = 10;
                } else {
                    D_L01_001DCFDC = 3;
                }
                weapon->b20 = 2;
                func_L01_004EA7D8(-1);
            }
        }
        break;
    case 2:
        if (func_0038CAD0(&D_L01_001DCFDC) != 0) {
            damage.flags = 0x10000;
            damage.x20 = 1;
            *(u128_0033D398 *)&damage = *(u128_0033D398 *)&direction;
            damage.amount = (D_L01_002C5600 + D_001425D2[0])->f6C;
            damage.source = weapon;
            D_001A4BE0.fC00 = 0.0f;
            func_0038CFB8(&damage, &damage, 1.0f);
            ((f32 *)&damage)[2] = 1.0f;
            ((f32 *)&damage)[3] = 5627.9248f;
            damage.x19 = 2;
            damage.oclass = weapon->xAA;
            damage.x18 = 3;
            func_L01_00446978(D_001A4BE0.target, &damage);
            weapon->b20 = 3;
            if (D_001A4BE0.w360 != 0) {
                D_L01_001DCFDC = 12;
                func_L01_0033D940(weapon, D_001A4BE0.target, 6);
                func_L01_0033D940(weapon, D_001A4BE0.target, 6);
                func_L01_0033D940(weapon, D_001A4BE0.target, 6);
            } else {
                D_L01_001DCFDC = 2;
                func_L01_0033D940(weapon, D_001A4BE0.target, 2);
                func_L01_0033D940(weapon, D_001A4BE0.target, 2);
                func_L01_0033D940(weapon, D_001A4BE0.target, 2);
            }
            D_001A4BE0.target = 0;
        }
        break;
    case 3:
        if (func_0038CAD0(&D_L01_001DCFDC) != 0) {
            D_001A4BE0.fC00 = 1.0f;
            D_L01_001DCFDC = 6;
            weapon->b20 = 4;
        }
        break;
    case 4:
        if (func_0038CAD0(&D_L01_001DCFDC) != 0) {
            weapon->b20 = 1;
        }
        break;
    }
    func_L01_0033DBE8(weapon);
    func_L01_00404A10_0033D398(func_L01_0033D780, weapon);
}
/* localdecomp:end func_L01_0033D398 */

/* localdecomp:start func_L01_0033D780 */
extern f32 D_L01_001DD010;
__asm__(".extern D_L01_001DD010, 4");
extern u8 D_L01_001E18B0;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern void func_L01_0033DED0(void *);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);

/* Draw callback for the weapon: pulses a three-layer glow at its muzzle point and draws its
   energy arcs. */
void func_L01_0033D780(void *weapon) {
    f32 wave;
    f32 pulse;
    f32 mid_size;
    f32 outer_size;
    f32 inner_size;
    s32 mid_color;
    s32 inner_color;
    s32 outer_color;

    D_L01_001DD010 = func_0038DAB8(D_L01_001DD010, 0.15f);
    wave = func_0038D098(D_L01_001DD010);
    pulse = (wave + 1.0f) * 0.5f;
    inner_size = pulse * 0.0625f + 0.0625f;
    outer_size = pulse * 0.19999999f + 0.15f;
    mid_size = pulse * 0.125f + 0.125f;
    mid_color = func_0038DBD8(pulse, 0x2F007F00, 0x3F007F00);
    inner_color = func_0038DBD8(pulse, 0x2F7F7F7F, 0x5F7F7F7F);
    outer_color = func_0038DBD8(pulse, 0x10003F00, 0x10003F00);
    func_L01_0033DED0(weapon);
    func_003D9508(&D_L01_001E18B0, 0x31, mid_color, 1, mid_size, 0.125f, 0.0f);
    func_003D9508(&D_L01_001E18B0, 0x31, inner_color, 1, inner_size, 0.124f, 0.0f);
    func_003D9508(&D_L01_001E18B0, 0xB, outer_color, 1, outer_size, 0.123f, 0.0f);
}
/* localdecomp:end func_L01_0033D780 */

/* localdecomp:start func_L01_0033D940 */
#include "vu0.h"

typedef struct {
    f32 start_offset[4];
    f32 end_offset[4];
    vu0_v4 start;
    vu0_v4 pos;
    f32 start_angle[3];
    f32 start_spin[3];
    f32 start_radius[3];
    f32 end_angle[3];
    f32 end_spin[3];
    f32 end_radius[3];
    s32 linger_frames;
    void *weapon;
    void *target;
    s32 timer;
    s32 duration;
    s32 arrived;
} Ent_0033D940;

extern Ent_0033D940 D_L01_00278BC0_0033D940[];
extern u8 D_L01_001E18B0;
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 *func_00382348(void *);
extern void func_L01_00451290(void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);

/* Starts an energy arc in the first of three free slots, from the weapon (key) to the target
   (parent), reaching it after the given number of frames. Orbit angles, spin speeds and radii
   are random; the end point is the target's position, raised when it has a damage record. */
void func_L01_0033D940(void *weapon, void *target, s32 travel_frames) {
    s32 i;
    vu0_v4 up;
    Ent_0033D940 *arcs = D_L01_00278BC0_0033D940;

    for (i = 0; i < 3; i++) {
        Ent_0033D940 *arc = &arcs[i];
        f32 *damage_record;
        vu0_v4 *zero = (vu0_v4 *)&D_L01_001E18B0;

        if (arc->weapon != 0) {
            continue;
        }
        arc->weapon = weapon;
        arc->start = *zero;
        arc->start_angle[0] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->start_angle[1] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->start_angle[2] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->end_angle[0] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->end_angle[1] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->end_angle[2] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->start_spin[0] = func_L01_00443A18(0.001f, 0.005f);
        arc->start_spin[1] = func_L01_00443A18(0.001f, 0.005f);
        arc->start_spin[2] = func_L01_00443A18(0.001f, 0.005f);
        arc->end_spin[0] = func_L01_00443A18(0.001f, 0.005f);
        arc->end_spin[1] = func_L01_00443A18(0.001f, 0.005f);
        arc->end_spin[2] = func_L01_00443A18(0.001f, 0.005f);
        arc->start_radius[0] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->start_radius[1] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->start_radius[2] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->end_radius[0] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->end_radius[1] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->end_radius[2] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->timer = travel_frames;
        qzero(arc->start_offset);
        arc->duration = travel_frames;
        qzero(arc->end_offset);
        arc->linger_frames = 0xC;
        arc->target = target;
        arc->arrived = 0;
        damage_record = func_00382348(target);
        if (damage_record != 0) {
            func_L01_00451290(target, &up, 1);
            func_0038CE20(&up, &up, damage_record[4]);
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(arc->pos) : "m"(up), "m"(*(vu0_v4 *)((u8 *)target + 0x10)) : "vf1", "vf2");
        } else {
            arc->pos = *(vu0_v4 *)((u8 *)target + 0x10);
        }
        return;
    }
}
/* localdecomp:end func_L01_0033D940 */

/* localdecomp:start func_L01_0033DBE8 */
#include "vu0.h"

typedef struct {
    f32 start_offset[4];
    f32 end_offset[4];
    vu0_v4 start;
    vu0_v4 pos;
    f32 start_angle[3];
    f32 start_spin[3];
    f32 start_radius[3];
    f32 end_angle[3];
    f32 end_spin[3];
    f32 end_radius[3];
    s32 linger_frames;
    void *weapon;
    void *target;
    s32 timer;
    s32 duration;
    s32 arrived;
} Ent_0033DBE8;

extern Ent_0033DBE8 D_L01_00278BC0_0033DBE8[];
extern u8 D_L01_001E18B0_0033DBE8;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 *func_00382348(void *);
extern void func_L01_00451290_0033DBE8(void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern s32 func_0038CAD0(void *);

/* Advances the weapon's energy arcs: keeps their start on the muzzle, spins their two orbit
   offsets (twice as fast while still traveling) and moves their end toward the target. An arc
   that has arrived lingers for a few frames and then frees its slot. */
void func_L01_0033DBE8(void *weapon) {
    s32 i;
    vu0_v4 up;
    vu0_v4 *zero = (vu0_v4 *)&D_L01_001E18B0_0033DBE8;
    Ent_0033DBE8 *arcs = D_L01_00278BC0_0033DBE8;

    for (i = 0; i < 3; i++) {
        Ent_0033DBE8 *arc = &arcs[i];

        if (arc->weapon != weapon) {
            continue;
        }
        arc->start = *zero;
        if (arc->timer != 0) {
            arc->start_angle[0] = func_0038DAB8(arc->start_angle[0], arc->start_spin[0] * 100.0f);
            arc->start_angle[1] = func_0038DAB8(arc->start_angle[1], arc->start_spin[1] * 100.0f);
            arc->start_angle[2] = func_0038DAB8(arc->start_angle[2], arc->start_spin[2] * 100.0f);
            arc->end_angle[0] = func_0038DAB8(arc->end_angle[0], arc->end_spin[0] * 100.0f);
            arc->end_angle[1] = func_0038DAB8(arc->end_angle[1], arc->end_spin[1] * 100.0f);
            arc->end_angle[2] = func_0038DAB8(arc->end_angle[2], arc->end_spin[2] * 100.0f);
        } else {
            arc->start_angle[0] = func_0038DAB8(arc->start_angle[0], arc->start_spin[0] * 50.0f);
            arc->start_angle[1] = func_0038DAB8(arc->start_angle[1], arc->start_spin[1] * 50.0f);
            arc->start_angle[2] = func_0038DAB8(arc->start_angle[2], arc->start_spin[2] * 50.0f);
            arc->end_angle[0] = func_0038DAB8(arc->end_angle[0], arc->end_spin[0] * 50.0f);
            arc->end_angle[1] = func_0038DAB8(arc->end_angle[1], arc->end_spin[1] * 50.0f);
            arc->end_angle[2] = func_0038DAB8(arc->end_angle[2], arc->end_spin[2] * 50.0f);
        }
        arc->start_offset[0] = func_0038D098(arc->start_angle[0]) * arc->start_radius[0];
        arc->start_offset[1] = func_0038D0B0(arc->start_angle[1]) * arc->start_radius[1];
        arc->start_offset[2] = -func_0038D0B0(arc->start_angle[2]) * arc->start_radius[2];
        arc->end_offset[0] = func_0038D098(arc->end_angle[0]) * arc->end_radius[0];
        arc->end_offset[1] = func_0038D0B0(arc->end_angle[1]) * arc->end_radius[1];
        arc->end_offset[2] = -func_0038D0B0(arc->end_angle[2]) * arc->end_radius[2];
        if (arc->target != 0) {
            f32 *damage_record = func_00382348(arc->target);

            if (damage_record != 0) {
                func_L01_00451290_0033DBE8(arc->target, &up, 1);
                func_0038CE20(&up, &up, damage_record[4]);
                __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(arc->pos) : "m"(up), "m"(*(vu0_v4 *)((u8 *)arc->target + 0x10)) : "vf1", "vf2");
            } else {
                arc->pos = *(vu0_v4 *)((u8 *)arc->target + 0x10);
            }
            func_0038CDF8(&arc->pos, &arc->start, &arc->pos, 1.0f - (f32)arc->timer / (f32)arc->duration);
        }
        if (func_0038CAD0(&arc->timer)) {
            if (arc->arrived == 0) {
                arc->arrived = 1;
            }
            if (func_0038CAD0(&arc->linger_frames)) {
                arc->weapon = 0;
            }
        }
    }
}
/* localdecomp:end func_L01_0033DBE8 */

/* localdecomp:start func_L01_0033DED0 */
typedef struct {
    u8 pad0[0x30];
    u8 head[0x5C];
    void *weapon;
    u8 pad8[4];
    s32 arrived;
    u8 pad9[8];
} Ent_0033DED0;

extern Ent_0033DED0 D_L01_00278BC0[];
extern void func_L01_0033E0C8(void *a, Ent_0033DED0 *b);
extern void func_003D9508(void *o, s32 a1, s32 a2, s32 a3, f32 f12, f32 f13, f32 f14);
extern f32 func_003824E0(f32 a, f32 b);

/* Draws every energy arc belonging to the weapon, with a flickering three-layer glow at the head
   of each one that has not arrived yet. */
void func_L01_0033DED0(void *weapon) {
    s32 i;

    for (i = 0; i < 3; i++) {
        Ent_0033DED0 *arc = &D_L01_00278BC0[i];

        if (arc->weapon == weapon) {
            func_L01_0033E0C8(weapon, arc);
            if (arc->arrived == 0) {
                func_003D9508(arc->head, 0x31, 0x3F007F00, 1, func_003824E0(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                func_003D9508(arc->head, 0x31, 0x5F7F7F7F, 1, func_003824E0(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                func_003D9508(arc->head, 0xB, 0x10003F00, 1, func_003824E0(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_0033DED0 */
