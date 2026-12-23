#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[4]; f32 f2C; } S_003BE830;

typedef struct { f32 x, y, z, w; } V4_003B5710;

/* localdecomp:start func_L03_003C1280 */
extern u8 D_L03_001E2440[];
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_0046B458(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);

/* Throws count pairs of yellow sparkles from a point, each pair flying within 60 degrees of the
   horizontal direction towards the camera with some upward speed, the two spinning opposite
   ways. Each round also moves the caller's point randomly by up to 0.15 on every axis. */
void func_L03_003C1280(f32 *center, s32 count) {
    f32 velocity[4], origin[4];
    V4_003B5710 to_camera;
    V4_003B5710 up_axis;
    f32 camera_offset[4];
    f32 size, zero, angle, speed_scale;
    s32 spin;
    s32 i;
    u8 *particle;
    vec_sub_ab(&to_camera, D_L03_001E2440, center);
    func_0038CF68(camera_offset, &to_camera, 0.3f);
    to_camera.z = 0;
    up_axis.x = 0;
    up_axis.y = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    i = 0;
    if (count > 0) {
    speed_scale = 0.020000001f;
    zero = to_camera.z;
    for (; i < count; i++) {
        size = func_003824E0(0.5f, 2.0f);
        spin = func_00382468(2);
        if (!spin) spin--;
        angle = func_003824E0(-1.0471976f, 1.0471976f);
        func_0038D890(velocity, &to_camera, &up_axis, angle);
        func_0038CF68(velocity, velocity, func_003824E0(0.05f, 3.0f) * speed_scale);
        velocity[2] = func_003824E0(1.0f, 5.0f) * speed_scale;
        vec_add_ab(origin, center, camera_offset);
        center[0] += func_L01_00443A18(zero, 0.15f);
        center[1] += func_L01_00443A18(zero, 0.15f);
        center[2] += func_L01_00443A18(zero, 0.15f);
        particle = func_L01_0046B458(origin, size * 0.1f, 0x32, size, 0.0028800003f, 0xDD10FFFF, 0, spin, velocity, 0);
        if (particle) particle[9] = 0x74;
        particle = func_L01_0046B458(origin, size * 0.07f, 0x32, size * 0.7f, 0.0028800003f, 0xDD10FFFF, 1, -spin, velocity, 0);
        if (particle) particle[9] = 0x74;
    }
    }
}
/* localdecomp:end func_L03_003C1280 */

/* localdecomp:start func_L03_003C1528 */
extern s32 D_L03_001DF4C0;
extern u8 D_L03_001E2440[];
extern f32 D_L03_001DEC74;
__asm__(".extern D_L03_001DEC74, 4");
extern f32 D_L03_001DEC78;
__asm__(".extern D_L03_001DEC78, 4");
extern f32 D_L03_001DEC7C;
__asm__(".extern D_L03_001DEC7C, 4");
extern f32 D_L03_001DEC80;
__asm__(".extern D_L03_001DEC80, 4");
extern s32 D_L03_001DEC84;
__asm__(".extern D_L03_001DEC84, 4");
extern s32 D_L03_001DEC88;
__asm__(".extern D_L03_001DEC88, 4");
extern s32 D_L03_001DEC8C;
__asm__(".extern D_L03_001DEC8C, 4");
extern f32 D_L03_001DEC90;
__asm__(".extern D_L03_001DEC90, 4");
extern f32 D_L03_001DEC94;
__asm__(".extern D_L03_001DEC94, 4");
extern s32 D_L03_001DEC98;
__asm__(".extern D_L03_001DEC98, 4");
extern s32 D_L03_001DEC9C;
__asm__(".extern D_L03_001DEC9C, 4");
extern f32 D_L03_001DECA0;
__asm__(".extern D_L03_001DECA0, 4");
extern f32 D_L03_001DECA4;
__asm__(".extern D_L03_001DECA4, 4");
extern s32 D_L03_001DECA8;
__asm__(".extern D_L03_001DECA8, 4");
extern s32 D_L03_001DECAC;
__asm__(".extern D_L03_001DECAC, 4");
extern s32 D_L03_001DECB0;
__asm__(".extern D_L03_001DECB0, 4");
extern void func_0038D000(void *, void *, void *);
extern s32 func_00382468(s32);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0046C2E8(void *, s32, s32, s32, s32, s32, s32, s32, f32);


/* Ring sprites of the PAL build: the ring brightness runs on (t * 5 + 2) / 6, the 50 Hz time
   of the NTSC-U (0xFF - t) / 255. The helpers are the original's: inline and macro scopes put the
   ring loop over haifa's 100-insn region limit (notes count), so sched1 keeps every block on its
   own (no interblock motion) and loop.c leaves 255 in the loop (the alpha flip stays a branch). */
static inline s32 pal_time(s32 t) { return (t * 5 + 2) / 6; }
/* Returns ring j's color blend weight (0 to 0.5): a triangle wave over an 8-bit phase of the
   frame counter, offset by 20 per ring and scaled to 50 Hz time. */
static inline f32 pulse(s32 ring) {
    s32 phase = (D_L03_001DF4C0 + ring * 20) & 0xFF;
    {
        s32 remaining = 212 - pal_time(phase);
        {
            f32 wave = 0.5f - (f32)remaining / 212.0f;
            return fabs_asm(wave);
        }
    }
}
/* Returns ring j's sprite size: a base plus a step per ring, scaled by the moby's scale over its
   class's scale. */
static inline f32 ring_scale(S_003BE830 *moby, s32 ring) {
    f32 base = D_L03_001DECA0 + (f32)ring * D_L03_001DECA4;
    {
        f32 scale_ratio = moby->f2C / *(f32 *)(moby->p24 + 0x24);
        return base * scale_ratio;
    }
}
#define LERPCOL(a, b, t) ({ s32 _a = (a), _b = (b); f32 _t = (t); func_0038DBD8(_a, _b, _t); })
#define SPRITE(p, c, al, x, y, s) ({ s32 _c = (c), _al = (al); f32 _s = (s); func_L01_0046C2E8(p, _c, _al, x, y, 2, 0, 0, _s); })
/* Adds the vector b to a in place. */
static inline void vstep(vu0_v4 *position, vu0_v4 *step) { vec_add_ab(position, position, step); }
/* Returns ring j's alpha from the low byte of the frame counter: rings 2 and 3 cycle twice as
   fast and odd rings run backwards. */
static inline s32 ring_alpha(s32 ring) {
    s32 alpha = (u8)D_L03_001DF4C0;
    if (ring & 2) alpha = alpha << 1;
    if (ring & 1) alpha = 255 - alpha;
    return alpha & 0xFF;
}

/* Draws the collectible's glow: now and then a burst of four drifting sparkles at a point fixed
   in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as
   seen from the camera, scaled with the moby. */
void func_L03_003C1528(S_003BE830 *moby) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 velocity_jitter;
    vu0_v4 ring_position;
    vu0_v4 ring_step;
    s32 i;
    s32 j;

    func_0038D000(&pos, &D_L03_001DECB0, (u8 *)moby + 0xC0);
    vec_add_ab(&pos, &pos, (u8 *)moby + 0x10);
    if (func_00382468(4) == 0) {
        func_L01_00443B88(&vel, D_L03_001DEC74 * 0.020000001f, D_L03_001DEC78 * 0.020000001f);
        func_L01_0046C470(&pos, &vel, D_L03_001DEC88, D_L03_001DEC90, D_L03_001DEC84, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            func_L01_00443B88(&velocity_jitter, D_L03_001DEC7C * 0.020000001f, D_L03_001DEC80 * 0.020000001f);
            vec_add_ab(&vel, &vel, &velocity_jitter);
            func_L01_0046C470(&pos, &vel, D_L03_001DEC8C, D_L03_001DEC94, D_L03_001DEC84, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&ring_position, D_L03_001E2440, &pos);
    func_0038CF68(&ring_position, &ring_position, -0.300000012f);
    func_0038CF68(&ring_step, &ring_position, 0.100000001f);
    vec_add_ab(&ring_position, &ring_position, &pos);
    for (j = 0; j < 4; j++) {
        s32 color = LERPCOL(D_L03_001DEC98, D_L03_001DEC9C, pulse(j));
        SPRITE(&ring_position, color, ring_alpha(j), D_L03_001DECAC, D_L03_001DECA8, ring_scale(moby, j));
        vstep(&ring_position, &ring_step);
    }
}
/* localdecomp:end func_L03_003C1528 */

/* localdecomp:start func_L03_003C17F8 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 D_001A4BE0[];
extern u8 D_001D5469;
extern s32 D_L03_001DF2DC;
#include "structs/phoenix_class.h"
extern void func_003C7C38(void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038A238(s32);
extern void func_L01_004ED658(s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_003A2B68(s32, s32);
extern void func_003A1798(void);
/* Starts picking up the collectible: moves the hero 2.5 units in front of its resting spot,
   facing it, in hero state 0x74, sets a scripted camera off to one side, puts the moby on the
   hero and switches it to state 2 with a 50-tick timer. If no message is up it probably also
   starts a speech line. */
void func_L03_003C17F8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 hero_position[4];
    f32 hero_angles[4];
    f32 camera_position[4];
    f32 camera_angles[4];
    u8 *hero;
    *(s32 *)(moby + 0x98) = 0;
    func_003C7C38(moby);
    hero_position[0] = func_0038D098(*(f32 *)(pvars + 0x2C)) * 2.5f;
    hero_position[1] = func_0038D0B0(*(f32 *)(pvars + 0x2C)) * 2.5f;
    hero_position[2] = 0.0f;
    vec_add_ab(hero_position, hero_position, pvars + 0x20);
    qzero(hero_angles);
    hero_angles[2] = func_0038DAB8(*(f32 *)(pvars + 0x2C), 3.1415927f);
    func_0038A238(8);
    hero = D_001A4BE0;
    if (hero[0x25E4] == 3) {
        func_L01_004ED658(0);
    }
    func_L01_004F50C8(hero_position, hero_angles, 0x74, 0);
    func_003A52A0(0, 0, moby);
    camera_position[0] = func_0038D098(*(f32 *)(pvars + 0x2C)) * 1.25f;
    camera_position[1] = func_0038D0B0(*(f32 *)(pvars + 0x2C)) * 1.25f;
    camera_position[2] = 0.0f;
    camera_position[0] = camera_position[0] + func_0038D098(func_0038DAB8(*(f32 *)(pvars + 0x2C), 1.5707964f)) * 4.0f;
    camera_position[1] = camera_position[1] + func_0038D0B0(func_0038DAB8(*(f32 *)(pvars + 0x2C), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_position, camera_position, pvars + 0x20);
    camera_position[2] = camera_position[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = func_0038DB00(*(f32 *)(pvars + 0x2C), 1.5707964f);
    func_L01_003EB438(0, camera_position, camera_angles, 1, 0, 0);
    func_L01_003EB350(0, camera_position);
    func_L01_003EB3C0(0, camera_angles);
    *(u128_t *)(moby + 0x10) = *(u128_t *)(hero + 0x80);
    *(u128_t *)(moby + 0xF0) = *(u128_t *)(hero + 0x90);
    if (moby[0x43] != 1) {
        func_003C3A10(moby, 1, 0, 0);
    }
    func_L01_0050FB40(0x66, 0, 0.0f);
    if (D_001D5469 != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    hero[0x25F0] = 1;
    D_L03_001DF2DC = 1;
    moby[0x20] = 2;
    *(s32 *)(pvars + 0x7C) = 0x32;
    if (D_001CCFD0.i6C == 0) {
        if (D_001CCFD0.i24 == -1 && D_001CCFD0.i94 == 0) {
            func_003A2B68(0xEB8, 0);
        }
    }
    if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
        func_003A1798();
    }
}
/* localdecomp:end func_L03_003C17F8 */

/* localdecomp:start func_L03_003C1AF0 */
typedef struct { s32 pad[0x14 / 4]; s32 start_cuboid; s32 end_cuboid; } S_003C1AF0;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; S_003C1AF0 *p68; } O_003C1AF0;
typedef struct { u8 pad[0x70]; u128_t v70; } E_003C1AF0;
extern u8 D_001A4BE0[];
extern E_003C1AF0 *D_L03_001DFA80;
extern f32 func_L01_004395E0(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
/* Moves the scripted camera during the pickup, driven by the moby's animation frame out of 170
   (the end position when it is not playing sequence 1). With two cuboids named at pvars+0x14 and
   +0x18 it blends position and angles from one to the other; without them it swings 40 degrees
   around the hero at 5 units, 1 unit up. */
void func_L03_003C1AF0(O_003C1AF0 *moby) {
    S_003C1AF0 *pvars = moby->p68;
    f32 camera_position[4];
    f32 camera_angles[4];
    f32 start_angles[4];
    f32 end_angles[4];
    f32 progress;
    f32 frame;
    if (moby->f42 == 1) {
        frame = func_L01_004395E0(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    if (pvars->start_cuboid == -1 || pvars->end_cuboid == -1) {
        u8 *hero = D_001A4BE0;
        f32 orbit_yaw = func_0038DAB8(progress * 0.6981317f - 0.34906584f, *(f32 *)(hero + 0x98));
        camera_position[0] = func_0038D098(orbit_yaw) * 5.0f;
        camera_position[1] = func_0038D0B0(orbit_yaw) * 5.0f;
        camera_position[2] = 0.0f;
        vec_add_ba(camera_position, camera_position, hero + 0x80);
        camera_position[2] = camera_position[2] + 1.0f;
        qzero(camera_angles);
        camera_angles[2] = func_0038DAB8(orbit_yaw, 3.14159f);
        camera_angles[1] = progress * -0.17f;
    } else {
        func_0038CDF8(camera_position, (f32 *)((u8 *)D_L03_001DFA80 + (pvars->start_cuboid << 7) + 0x30), (f32 *)((u8 *)D_L03_001DFA80 + (pvars->end_cuboid << 7) + 0x30), progress);
        *(u128_t *)start_angles = D_L03_001DFA80[pvars->start_cuboid].v70;
        *(u128_t *)end_angles = D_L03_001DFA80[pvars->end_cuboid].v70;
        camera_angles[2] = func_0038DAB8(func_0038DB00(end_angles[2], start_angles[2]) * progress, start_angles[2]);
        camera_angles[1] = func_0038DAB8(func_0038DB00(end_angles[1], start_angles[1]) * progress, start_angles[1]);
        camera_angles[0] = func_0038DAB8(func_0038DB00(end_angles[0], start_angles[0]) * progress, start_angles[0]);
    }
    func_L01_003EB350(0, camera_position);
    func_L01_003EB3C0(0, camera_angles);
}
/* localdecomp:end func_L03_003C1AF0 */
