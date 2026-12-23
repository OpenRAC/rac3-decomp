#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_00356318 */
typedef int u128_t_356318 __attribute__((mode(TI)));
extern u8 D_001A4BE0[];
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C;

extern u8 *D_L04_001E9598[];
extern u8 D_L04_001D66B0[8];
__asm__(".extern D_L04_001D66B0, 16");
__asm__(".extern D_L04_001DD310, 4");
__asm__(".extern D_L04_001DD314, 4");
__asm__(".extern D_L04_001DD318, 4");
extern f32 D_L04_001DD310;
extern f32 D_L04_001DD314;
extern f32 D_L04_001DD318;
extern s32 func_L01_0044C108(void *);
extern f32 func_00382538(void);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_004EDE10(void);
extern f32 func_0038CF38(void *, void *);
extern void func_003C2880(void *);
extern void func_0038CE50(f32 *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L04_00356690(void *);
extern f32 func_003C4138(f32 *, f32, f32);

/* Update of an animated effect that only runs while its chunk of the level is current and is
   removed once the hero comes within 8 units. On level 16, running or leaning into it kills the
   hero. Each frame it advances the turning and scrolling values and queues its draw callback. */
void func_L04_00356318(u8 *moby) {
    f32 *pvars = *(f32 **)(moby + 0x68);
    vu0_v4 point;
    vu0_v4 reach;
    u8 damage[0x30];
    vu0_v4 push;
    u8 *hero_data;
    u8 *hero_now;
    f32 frame_time;
    s32 i;
    f32 scroll_step;
    f32 *scroll;

    if (func_L01_0044C108(moby + 0x10) == 0)
        return;
    switch (moby[0x20]) {
    case 0:
        pvars[0] = 1.0f;
        pvars[8] = func_00382538();
        pvars[2] = 0.5f;
        pvars[1] = 0.0f;
        pvars[0] = 1.0f;
        for (i = 0; i < 4; i++)
            pvars[4 + i] = 1.0f;
        moby[0x30] = 0xFF;
        func_L01_004450F0(moby, 1, -1);
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        break;
    case 1:
        if (D_001D545C == 0x10) {
            *(u128_t_356318 *)&point = *(u128_t_356318 *)(D_001A4BE0 + 0x80);
            hero_data = D_001A4BE0;
            func_0038CF68(&reach, *(u8 **)(hero_data + 0x25C0) + 0xE0, 0.75f);
            vec_add_ab(&point, &point, &reach);
            if (func_L01_003FB640(&point, 0, *(u8 **)(hero_data + 0x25C0), 0.5f) != 0 && D_L04_001E9598[0] != 0 && D_L04_001E9598[0] == moby) {
                func_L01_00446760(damage, moby, 1, 100.0f, D_L04_001D66B0);
                *(u16 *)(damage + 0x1A) = *(u16 *)(moby + 0xAA);
                func_L01_004EDE10();
            }
            hero_now = D_001A4BE0;
            if (*(u8 **)(hero_now + 0x35C) != 0 && *(u8 **)(hero_now + 0x35C) == moby && *(s32 *)(hero_now + 0x360) != 0) {
                push.x = 0.0f;
                push.y = 1.0f;
                push.z = 0.0f;
                push.w = 1.0f;
                func_0038CF68(&push, &push, 10.0f);
                func_L01_00446760(damage, moby, 1, 10.0f, &push);
                *(u16 *)(damage + 0x1A) = *(u16 *)(moby + 0xAA);
                func_L01_004EDE10();
            }
        }
        break;
    case 2:
        break;
    }
    if (func_0038CF38(moby + 0x10, D_001A4BE0 + 0x80) < 8.0f) {
        func_003C2880(moby);
        return;
    }
    if (pvars[0] == 0.0f)
        return;
    frame_time = 0.020000001f;
    func_0038CE50(&point.x, moby, 0.0009765625f);
    pvars[8] = func_0038DAB8(pvars[8], D_L04_001DD310 * 0.017453292f * frame_time);
    pvars[3] = pvars[3] + (D_L04_001DD314 + func_L01_00443A18(0.25f, 0.5f)) * frame_time;
    if (1.0f < pvars[3])
        pvars[3] = pvars[3] - 1.0f;
    scroll_step = D_L04_001DD318 * frame_time;
    scroll = pvars + 1;
    for (i = 0; i < 2; i++) {
        *scroll = *scroll + scroll_step;
        if (1.0f < *scroll)
            *scroll = *scroll - 1.0f;
        scroll++;
    }
    func_L01_00404808(func_L04_00356690, moby);
    func_003C4138(pvars, 1.0f, 0.010000001f);
}
/* localdecomp:end func_L04_00356318 */

/* localdecomp:start func_L04_00356690 */
#include "vu0.h"
typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    u8 pad10[0x10];
    f32 f20;
} P_00356690;
extern u8 D_L04_001E27C0[];
__asm__(".extern D_L04_001DD370, 4");
__asm__(".extern D_L04_001DD320, 4");
__asm__(".extern D_L04_001DD330, 4");
__asm__(".extern D_L04_001DD350_00356690, 4");
__asm__(".extern D_L04_001DD390, 4");
__asm__(".extern D_L04_001DD3D0, 4");
__asm__(".extern D_L04_001DD410, 4");
__asm__(".extern D_L04_001DD450, 4");
__asm__(".extern D_L04_001DD454, 4");
__asm__(".extern D_L04_001DD458, 4");
__asm__(".extern D_L04_001DD45C, 4");
__asm__(".extern D_L04_001DD460, 4");
extern s32 D_L04_001DD370;
extern s32 D_L04_001DD374;
extern s32 D_L04_001DD378[2];
extern s32 D_L04_001DD320;
extern s32 D_L04_001DD324;
extern u8 D_L04_001DD330[] __attribute__((section(".sdata")));
extern u8 D_L04_001DD350_00356690[] __attribute__((section(".sdata")));
extern vu0_v4 D_L04_001DD390[] __attribute__((section(".sdata")));
extern vu0_v4 D_L04_001DD3D0[] __attribute__((section(".sdata")));
extern vu0_v4 D_L04_001DD410[] __attribute__((section(".sdata")));
extern f32 D_L04_001DD450;
extern f32 D_L04_001DD454;
extern f32 D_L04_001DD458;
extern s32 D_L04_001DD45C;
extern s32 D_L04_001DD460;

/* Draw callback of the effect above: builds seven textured strips facing the camera side, with
   colors pulsing between tuning values and fading with the two scrolling phases, then draws them
   as a ring of quads in two passes. */
void func_L04_00356690(void *moby_arg) {
    extern void func_0038D570(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003C5060(void *, void *, void *, s32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern void func_003D9450(void *, s32, s32, void *, void *, s32);
    extern void func_0038D308(void *, void *);
    extern void func_L04_0041AE18(void *, s32, void *, s32, void *);
    extern void *func_0011A264(void *, s32, s32);
    u8 *moby = moby_arg;
    P_00356690 *pvars;
    vu0_v4 frame[4];
    vu0_v4 to_camera;
    vu0_v4 mesh[7][9];
    s32 fade_colors[2];
    vu0_v4 ring_step;
    vu0_v4 offset;
    vu0_v4 start_offset;
    vu0_v4 k0;
    vu0_v4 k1;
    vu0_v4 z[2];
    vu0_v4 rotation[3];
    s32 core_color, outer_color;
    f32 f, pulse;
    s32 k, i;

    pvars = *(P_00356690 **)(moby + 0x68);
    func_0038D570(&frame[0], moby + 0xC0);
    frame[3] = *(vu0_v4 *)(moby + 0x10);
    frame[3].w = 1.0f;
    func_0038CF68(&frame[0], &frame[0], 4.0f);
    func_0038CF68(&frame[1], &frame[1], 10.0f);
    vec_sub_ba(&to_camera, D_L04_001E27C0, moby + 0x10);
    func_003C5060(moby, &to_camera, &to_camera, 0);
    if (to_camera.x < 0.0f) {
        func_0038CE20(&frame[0], &frame[0], -1.0f);
    }
    pulse = func_0038D0B0(pvars->f20) * 0.5f + 0.5f;
    core_color = func_0038DBD8(D_L04_001DD370, D_L04_001DD374, pulse);
    outer_color = func_0038DBD8(D_L04_001DD378[0], D_L04_001DD378[1], pulse);
    f = pvars->f04;
    f = (f < 0.2f) ? 1.0f - f * 5.0f : f;
    fade_colors[0] = func_0038DBD8(D_L04_001DD378[1], D_L04_001DD378[1] & 0xFFFFFF, f);
    f = pvars->f08;
    f = (f < 0.2f) ? 1.0f - f * 5.0f : f;
    fade_colors[1] = func_0038DBD8(D_L04_001DD378[1], D_L04_001DD378[1] & 0xFFFFFF, f);
    if (pvars->f00 < 1.0f) {
        core_color = func_0038DBD8(core_color & 0xFFFFFF, core_color, pvars->f00);
        outer_color = func_0038DBD8(outer_color & 0xFFFFFF, outer_color, pvars->f00);
        fade_colors[0] = func_0038DBD8(fade_colors[0] & 0xFFFFFF, fade_colors[0], pvars->f00);
        fade_colors[1] = func_0038DBD8(fade_colors[1] & 0xFFFFFF, fade_colors[1], pvars->f00);
    }
    func_003D9450(mesh[0], D_L04_001DD320, core_color, D_L04_001DD330, D_L04_001DD390, 1);
    func_003D9450(mesh[1], D_L04_001DD324, outer_color, D_L04_001DD350_00356690, D_L04_001DD3D0, 1);
    func_003D9450(mesh[2], D_L04_001DD324, outer_color, D_L04_001DD350_00356690, D_L04_001DD410, 1);
    func_003D9450(mesh[3], D_L04_001DD324, fade_colors[0], D_L04_001DD350_00356690, D_L04_001DD3D0, 1);
    func_003D9450(mesh[4], D_L04_001DD324, fade_colors[0], D_L04_001DD350_00356690, D_L04_001DD410, 1);
    func_003D9450(mesh[5], D_L04_001DD324, fade_colors[1], D_L04_001DD350_00356690, D_L04_001DD3D0, 1);
    func_003D9450(mesh[6], D_L04_001DD324, fade_colors[1], D_L04_001DD350_00356690, D_L04_001DD410, 1);
    for (k = 0; k < 4; k++) {
        ((f32 *)&mesh[1][5])[2 * k] += pvars->f0C;
        ((f32 *)&mesh[2][5])[2 * k] -= pvars->f0C;
        ((f32 *)&mesh[3][5])[2 * k] += pvars->f0C;
        ((f32 *)&mesh[4][5])[2 * k] -= pvars->f0C;
        ((f32 *)&mesh[5][5])[2 * k] += pvars->f0C;
        ((f32 *)&mesh[6][5])[2 * k] -= pvars->f0C;
        mesh[3][k].z -= pvars->f04 * D_L04_001DD454;
        mesh[4][k].z += pvars->f04 * D_L04_001DD454;
        mesh[5][k].z -= pvars->f08 * D_L04_001DD454;
        mesh[6][k].z += pvars->f08 * D_L04_001DD454;
    }
    *(vu0_q *)&offset = 0;
    *(vu0_q *)&start_offset = 0;
    start_offset.z = D_L04_001DD450;
    offset.z = -3.1415927f / D_L04_001DD458;
    ring_step = offset;
    offset = start_offset;
    func_0011A264(z, 0, 0x20);
    z[0].z = pvars->f04 * D_L04_001DD454;
    z[1].z = pvars->f08 * D_L04_001DD454;
    k0 = z[0];
    k1 = z[1];
    func_0038D308(rotation, &ring_step);
    func_L04_0041AE18(mesh, D_L04_001DD45C, rotation, D_L04_001DD460, frame);
    for (i = 0; i < 4; i++) {
        vec_add_ba(&mesh[0][i], &D_L04_001DD390[i], &offset);
        vec_add_ba(&mesh[1][i], &D_L04_001DD3D0[i], &offset);
        vec_add_ba(&mesh[2][i], &D_L04_001DD410[i], &offset);
        vec_add_ba(&mesh[3][i], &D_L04_001DD3D0[i], &offset);
        vec_add_ba(&mesh[4][i], &D_L04_001DD410[i], &offset);
        vec_add_ba(&mesh[5][i], &D_L04_001DD3D0[i], &offset);
        vec_add_ba(&mesh[6][i], &D_L04_001DD410[i], &offset);
        vec_sub_ab(&mesh[3][i], &mesh[3][i], &k0);
        vec_add_ab(&mesh[4][i], &mesh[4][i], &k0);
        vec_sub_ab(&mesh[5][i], &mesh[5][i], &k1);
        vec_add_ab(&mesh[6][i], &mesh[6][i], &k1);
    }
    func_0038D308(rotation, &ring_step);
    func_L04_0041AE18(mesh, D_L04_001DD45C, rotation, D_L04_001DD460, frame);
}
/* localdecomp:end func_L04_00356690 */
