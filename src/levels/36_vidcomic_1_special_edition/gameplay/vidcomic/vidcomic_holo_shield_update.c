#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L36_0037BDF0 */
typedef struct { u8 pad0[0x10]; vu0_v4 pos; } Mover_37BDF0;
typedef struct { u8 pad[0x18]; u8 kind, count; u16 id; u8 tail[0x14]; } Hit_37BDF0;
typedef struct { vu0_v4 point; vu0_v4 pad; vu0_v4 surface_normal; } Contact_37BDF0;
typedef struct { f32 r,g,b,zero; vu0_v4 pos; } Light_37BDF0;
extern Contact_37BDF0 D_L36_001E9560[];
extern Light_37BDF0 D_L36_001F0580[];
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00424D88(s32);
extern void func_L01_0037C758(void *);
extern void func_003C2880(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_L01_00424CB0(void *, f32, f32, f32, f32, f32);
extern s32 func_0038DC20(void *, f32);
extern void func_L01_00404A10(void *, u8 *);
extern void func_L36_0037C880(u8 *);
extern void func_L36_0037CA40(u8 *, vu0_v4 *, vu0_v4 *);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_0037C720(void);
extern void func_L01_0037C6E8(void *);
extern void func_L36_0037C740(u8 *, s32);
extern s32 func_0038CAD0(void *);
/* Updates the vid-comic's Holo Shield. State 0 flies until it hits something, 1 scatters the 28
   wall points and takes a shield slot, 2 stands, 3 reacts to a hit until a short timer runs out,
   and 4 removes it after 17 more frames. */
void func_L36_0037BDF0(u8 *shield) {
    vu0_v4 old_position, point, velocity;
    Hit_37BDF0 damage;
    u8 *pvars = *(u8 **)(shield + 0x68);
    s32 i;
    f32 speed;
    Mover_37BDF0 *body = (Mover_37BDF0 *)shield;

    switch (shield[0x20]) {
    case 0:
        old_position = body->pos;
        speed = func_0038CEA8(pvars);
        vec_add_ab(&body->pos, pvars, &body->pos);
        *(f32 *)(pvars + 0x40) = func_0038DAB8(*(f32 *)(pvars + 0x40), 0.69813174f);
        func_0038CF68(pvars + 0x10, pvars + 0x10, func_0038D0B0(*(f32 *)(pvars + 0x40)) * 0.05f);
        func_0038CF68(pvars + 0x20, pvars + 0x20, func_0038D0B0(*(f32 *)(pvars + 0x40)) * 0.05f);
        vec_add_ab(pvars, pvars + 0x10, pvars);
        vec_add_ab(pvars, pvars + 0x20, pvars);
        func_0038CF68(pvars, pvars, speed);
        /* The speed decays to 0.76 of its old value every frame. */
        func_0038CF68(pvars, pvars, speed * 0.76f);
        if (body->pos.x < 2.0f || body->pos.x > 1021.0f ||
            body->pos.y < 2.0f || body->pos.y > 1021.0f ||
            body->pos.z < 2.0f || body->pos.z > 1021.0f) {
            if (*(s32 *)(pvars + 0x48) != -1) func_L01_00424D88(*(s32 *)(pvars + 0x48));
            *(s32 *)(pvars + 0x48) = -1;
            func_L01_0037C758(shield);
            func_003C2880(shield);
            break;
        }
        (*(s32 *)(pvars + 0x34))++;
        if (func_003D3CB0(&old_position, &body->pos, 0, shield, 0)) {
            body->pos = D_L36_001E9560[0].point;
            point = D_L36_001E9560[0].surface_normal;
            func_0038CF68(&point, &point, 0.5f);
            vec_add_ab(&body->pos, &body->pos, &point);
            *(s32 *)(pvars + 0x34) = 0;
            func_L01_004450F0(shield, 1, -1);
            velocity = *(vu0_v4 *)pvars;
            func_0038CE20(&velocity, &velocity, 3.0f);
            velocity.w = 5627.925f;
            func_L01_00446760(&damage, shield, 0x10000, 5.0f, &velocity);
            damage.count = 1;
            damage.id = *(u16 *)(shield + 0xAA);
            damage.kind = 0;
            if (*(s32 *)((u8 *)D_L36_001E9560 - 8) != 0) {
                if (*(s32 *)((u8 *)D_L36_001E9560 - 8) != *(s32 *)(pvars + 0x38)) {
                    func_003D4D00(D_L36_001E9560, 0, shield, &damage, 1.0f);
                }
            } else {
                func_003D4D00(D_L36_001E9560, 0, shield, &damage, 1.0f);
            }
        }
        if (*(s32 *)(pvars + 0x48) == -1) {
            *(s32 *)(pvars + 0x48) = func_L01_00424CB0(&body->pos, 5.0f, 0.0f, 0.5f, 0.25f, 0.125f);
        } else {
            Light_37BDF0 *light = &D_L36_001F0580[*(s32 *)(pvars + 0x48)];
            light->pos = body->pos;
            light->pos.w = 5.0f;
            light->r = 0.5f;
            light->g = 0.25f;
            light->b = 0.125f;
            light->zero = 0.0f;
        }
        point = body->pos;
        point.w = 0.5f;
        if (func_0038DC20(&point, 96.0f) > 0) {
            func_L01_00404A10(func_L36_0037C880, shield);
            velocity = body->pos;
            func_L36_0037CA40(shield, &velocity, &old_position);
        }
        if (*(s32 *)(pvars + 0x34) > 100) {
            *(s32 *)(pvars + 0x34) = 0;
            func_L01_004450F0(shield, 1, -1);
        }
        break;
    case 1:
        for (i = 0; i < 28; i++) {
            point.x = body->pos.x + func_003824E0(-0.5f, 0.5f);
            point.y = body->pos.y + func_003824E0(-0.5f, 0.5f);
            point.z = body->pos.z + func_003824E0(-0.5f, 0.5f);
            ((vu0_v4 *)(pvars + 0x60))[i] = point;
            ((f32 *)(pvars + 0x220))[i] = func_003824E0(0.10471976f, 0.19198623f);
        }
        if (!func_L01_0037C720()) func_L01_0037C6E8(shield);
        func_L01_004450F0(shield, 2, -1);
        break;
    case 2:
        if (++*(s32 *)(pvars + 0x34) > 2500) {
            *(s32 *)(pvars + 0x34) = 0;
            func_L01_004450F0(shield, 4, -1);
        }
        point = body->pos;
        point.w = 0.5f;
        if (func_0038DC20(&point, 96.0f) > 0) func_L36_0037C740(shield, 0);
        break;
    case 3:
        if (++*(s32 *)(pvars + 0x34) > 2500) {
            *(s32 *)(pvars + 0x34) = 0;
            func_L01_004450F0(shield, 4, -1);
        }
        if (func_0038CAD0(pvars + 0x58)) {
            func_L01_004450F0(shield, 2, -1);
            *(s32 *)(pvars + 0x58) = 25;
        }
        point = body->pos;
        point.w = 0.5f;
        if (func_0038DC20(&point, 96.0f) > 0) func_L36_0037C740(shield, 1);
        break;
    case 4:
        if (++*(s32 *)(pvars + 0x34) > 17) {
            if (*(s32 *)(pvars + 0x48) != -1) func_L01_00424D88(*(s32 *)(pvars + 0x48));
            *(s32 *)(pvars + 0x48) = -1;
            func_L01_0037C758(shield);
            func_003C2880(shield);
        }
        break;
    }
}

/* localdecomp:end func_L36_0037BDF0 */

/* localdecomp:start func_L36_0037C440 */
extern long func_00389598(s32);
extern f32 func_0038D0B0(f32);
extern void func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern void func_L36_0037CF50(u8 *, u8 *, s32, s32, f32, f32, f32, f32);
/* Draw callback for the standing Holo Shield: at each of its 28 wall points draws two billboards
   rolled in opposite directions and a quad that distorts the picture behind it. */
void func_L36_0037C440(u8 *shield) {
    u8 *pvars = *(u8 **)(shield + 0x68);
    u8 *point;
    f32 *angle;
    s32 i;
    *(long *)(pvars + 0x50) = func_00389598(-1);
    angle = (f32 *)(pvars + 0x290);
    point = pvars + 0x60;
    i = 0x1B;
    do {
        i--;
        func_003D9508(point, 0x39, 0x207F7F8F, 1, func_0038D0B0(angle[0]) * 0.25f + 0.5f, -0.1f, angle[0]);
        func_003D9508(point, 0x39, 0x207F7F8F, 1, func_0038D0B0(angle[0]) * 0.25f + 0.5f, -0.1f, -angle[0]);
        func_L36_0037CF50(shield, point, 0x3B, 1, (func_0038D0B0(angle[0]) * 0.7f + 0.75f) * 0.1f, 0.2f, 0.0f, 0.005f);
        angle++;
        point += 0x10;
    } while (i >= 0);
}
/* localdecomp:end func_L36_0037C440 */

/* localdecomp:start func_L36_0037C5C0 */
extern long func_00389598(s32);
extern f32 func_0038D0B0(f32);
extern void func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern void func_L36_0037CF50(u8 *, u8 *, s32, s32, f32, f32, f32, f32);
/* The same draw as func_L36_0037C440 with a different billboard color, used while the Holo
   Shield reacts to a hit. */
void func_L36_0037C5C0(u8 *shield) {
    u8 *pvars = *(u8 **)(shield + 0x68);
    u8 *point;
    f32 *angle;
    s32 i;
    *(long *)(pvars + 0x50) = func_00389598(-1);
    angle = (f32 *)(pvars + 0x290);
    point = pvars + 0x60;
    i = 0x1B;
    do {
        i--;
        func_003D9508(point, 0x39, 0x207F7FFF, 1, func_0038D0B0(angle[0]) * 0.25f + 0.5f, -0.1f, angle[0]);
        func_003D9508(point, 0x39, 0x207F7FFF, 1, func_0038D0B0(angle[0]) * 0.25f + 0.5f, -0.1f, -angle[0]);
        func_L36_0037CF50(shield, point, 0x3B, 1, (func_0038D0B0(angle[0]) * 0.7f + 0.75f) * 0.1f, 0.2f, 0.0f, 0.005f);
        angle++;
        point += 0x10;
    } while (i >= 0);
}
/* localdecomp:end func_L36_0037C5C0 */

/* localdecomp:start func_L36_0037C740 */
#include "vu0.h"
extern void func_L01_004C7D98(u8 *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00404A10(void *, u8 *);
extern void func_L36_0037C5C0(u8 *);
extern void func_L36_0037C440(u8 *);
/* Animates the Holo Shield's 28 wall points (turns each 5 degrees about the up axis through the
   shield and bobs it) and queues the draw callback; hit picks the hit-reaction color. */
void func_L36_0037C740(u8 *shield, s32 hit) {
    u8 *pvars = *(u8 **)(shield + 0x68);
    vu0_v4 up, offset, turned;
    u8 *point;
    f32 *angle;
    s32 i;
    f32 bob;
    func_L01_004C7D98(shield + 0x10, &up);
    angle = (f32 *)(pvars + 0x290);
    point = pvars + 0x60;
    i = 0x1B;
    do {
        vec_sub_ab(&offset, point, shield + 0x10);
        func_0038D890(&turned, &offset, &up, 0.0872664626f);
        i--;
        vec_add_ab(point, &turned, shield + 0x10);
        /* The 28 floats just before the angles are each point's turn rate. */
        *angle = func_0038DAB8(angle[0], angle[-28]);
        bob = func_0038D0B0(*angle);
        angle++;
        bob = bob * func_003824E0(0.01f, 0.015f);
        *(f32 *)(point + 8) += bob;
        point += 0x10;
    } while (i >= 0);
    if (hit != 0) {
        func_L01_00404A10(func_L36_0037C5C0, shield);
    } else {
        func_L01_00404A10(func_L36_0037C440, shield);
    }
}
/* localdecomp:end func_L36_0037C740 */

/* localdecomp:start func_L36_0037C880 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_00382538(void);
extern void func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
/* Draws the Holo Shield in flight: six billboards on top of each other, rolling at different
   rates from a phase in its pvars that it advances each call. */
void func_L36_0037C880(u8 *shield) {
    u8 *pvars = *(u8 **)(shield + 0x68);
    f32 phase;
    u8 *position;
    phase = func_0038DAB8(*(f32 *)(pvars + 0x30), 0.017453292f);
    *(f32 *)(pvars + 0x30) = phase;
    position = shield + 0x10;
    func_003D9508(position, 0x39, 0x40505050, 1, 0.5f, 0.08f, func_0038DAB8(phase * 2.5f, 0.0f));
    func_003D9508(position, 0x2A, 0x2040207F, 1, 0.5f, 0.08f, func_0038DAB8(-*(f32 *)(pvars + 0x30) * 1.5f, 0.0f));
    func_003D9508(position, 0x2C, 0x2040207F, 1, 0.5f, 0.08f, func_0038DAB8(*(f32 *)(pvars + 0x30), 0.0f));
    func_003D9508(position, 0x31, 0x20007FFF, 1, 0.36f, 0.08f, *(f32 *)(pvars + 0x30) * 0.5f);
    func_003D9508(position, 0x31, 0x20007FFF, 1, 0.36f, 0.08f, *(f32 *)(pvars + 0x30) * -0.5f);
    func_003D9508(position, 0x2F, 0x507F7F7F, 1, 0.11f, 0.08f, func_00382538());
}
/* localdecomp:end func_L36_0037C880 */

/* localdecomp:start func_L36_0037CA40 */
#include "vu0.h"
__asm__(".extern D_L36_001DE1D0, 4");
__asm__(".extern D_L36_001DE1D4, 4");
__asm__(".extern D_L36_001DE1E0, 4");
extern vu0_v4 D_001A4EC0;
__asm__(".extern D_L36_001DE1A0, 4");
extern vu0_v4 D_L36_001DE1A0[] __attribute__((section(".sdata")));
extern f32 D_L36_001DE1D0;
extern f32 D_L36_001DE1D4;
extern f32 D_L36_001DE1E0;
extern f32 D_L36_001DE1E4;
extern f32 D_L36_001DE1E8;
extern f32 D_L36_001E1BE0[] __attribute__((section(".sdata")));
extern u8 *D_L36_0021F4D8[];
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern s32 func_0013D3E0(void);
extern void func_003C4C18(void *, f32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Emits the flying Holo Shield's particles: embers every 0.1 units between its old and new
   positions, an occasional fire puff in its first 50 frames, and three sprites on a turning
   triangle around it. */
void func_L36_0037CA40(u8 *shield, vu0_v4 *new_position, vu0_v4 *old_position) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 drift;
    vu0_v4 basis[3];
    vu0_v4 spot;
    u8 *pvars;
    f32 travelled;
    s32 steps;
    s32 i;
    s32 k = 0;

    from = *new_position;
    pvars = *(u8 **)(shield + 0x68);
    to = *old_position;
    travelled = func_0038CEA8(pvars);
    pos = to;
    vec_sub_ab(&step, &from, &to);
    steps = travelled / 0.1f;
    func_0038CF68(&step, &step, travelled / (f32)steps);
    for (i = 0; i < steps; i++) {
        s32 spin = (s32)func_L01_00443A18(1.0f, 3.0f);
        s32 life;
        s32 alpha;
        s32 color;
        u8 *particle;
        f32 speed_roll = func_003824E0(0.1f, 0.2f);
        func_0038CE20(&vel, &D_001A4EC0, -(speed_roll * 0.020000001f));
        life = func_00382498(3, 6);
        if (func_0013D3E0() & 2) {
            alpha = 0x40;
            color = 0x407FFF;
        } else {
            alpha = 0x60;
            color = 0x4040FF;
        }
        particle = func_L01_0046A610(&pos, &vel, (life * 5 + 2) / 6, alpha, color, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (particle != 0) {
            particle[2] = *D_L36_0021F4D8[0x5C / 4];
            particle[3] = (alpha == 0x40) ? 0x48 : 0x44;
        }
    }
    if (*(s32 *)(pvars + 0x34) < 0x32 && func_00382468(2)) {
        s32 puff_color;
        u8 *particle;
        func_0038CE20(&drift, pvars, -0.040000003f);
        puff_color = 0x7F80DFFF;
        func_003C4C18(&drift, 0.120000005f);
        drift.z += 0.060000002f;
        if (func_00382468(2)) {
            puff_color = 0x7F407FFF;
        }
        particle = func_L01_00465738(shield + 0x10, &drift, puff_color, 0xFF, func_00382498(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            *(f32 *)(particle + 0x2C) = 0.0024f;
            particle[2] = *D_L36_0021F4D8[0xD4 / 4];
        }
    }
    D_L36_001E1BE0[0] = func_0038DAB8(D_L36_001E1BE0[0], D_L36_001DE1E0 * 0.017453292f * 0.020000001f);
    D_L36_001E1BE0[1] = func_0038DAB8(D_L36_001E1BE0[1], D_L36_001DE1E4 * 0.017453292f * 0.020000001f);
    D_L36_001E1BE0[2] = func_0038DAB8(D_L36_001E1BE0[2], D_L36_001DE1E8 * 0.017453292f * 0.020000001f);
    func_0038D308(basis, D_L36_001E1BE0);
    for (k = 0; k < 3; k++) {
        u8 *particle;
        func_0038D000(&spot, &D_L36_001DE1A0[k], basis);
        if (*(s32 *)(pvars + 0x34) >= 6) {
            func_0038CF68(&spot, &spot, D_L36_001DE1D0);
        } else {
            func_0038CF68(&spot, &spot, 0.0f);
        }
        vec_add_ab(&spot, &spot, shield + 0x10);
        vec_sub_ab(&drift, &spot, shield + 0x10);
        func_0038CF68(&drift, &drift, D_L36_001DE1D4 * 0.020000001f);
        particle = func_L01_004713C8(&spot, &drift, 0xC, 0x204080, (s32)func_L01_00443A18(2.0f, 5.0f), 0x6F,
                              0, 63000.004f, func_003824E0(0.119999997f, 0.180000007f) * 210000.0f, 0.0f, 6);
        if (particle != 0) {
            particle[3] = func_00382468(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L36_0037CA40 */

/* localdecomp:start func_L36_0037CF50 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} Q_37CF50;
extern vu0_v4 D_L36_001E2780;
extern vu0_v4 D_001A4EC0;
extern vu0_v4 D_L36_001D7AD0[4];
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003A9440(s32, unsigned long);
extern void func_003D2DA0(void *, s32, s32);
extern void func_00389478(void *, f32 *, f32 *);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);

/* Draws a textured quad of the given size at pos, facing the point D_L36_001E2780 (probably the
   camera) and moved lift units towards it, then draws it again with the frame copy as its
   texture to distort what is behind. A nonzero widen samples an area twice the quad's size;
   jitter randomly offsets the sample points. */
void func_L36_0037CF50(u8 *shield, u8 *pos, s32 texture, s32 widen, f32 size, f32 lift, f32 roll, f32 jitter)
{
    Q_37CF50 quad;
    vu0_v4 to_camera;
    vu0_v4 right;
    vu0_v4 up;
    vu0_v4 position;
    vu0_v4 tmp;
    vu0_v4 c;
    vu0_v4 corner;
    vu0_v4 w;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    func_003D93B0(&quad, texture, 1, 0x80);
    quad.gif = (0x8000L << 24) | 0x4A;
    position = *(vu0_v4 *)pos;
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    vec_sub_ab(&to_camera, &D_L36_001E2780, &position);
    func_0038CF68(&to_camera, &to_camera, 1.0f);
    func_0038CE90(&right, &to_camera, &D_001A4EC0);
    func_0038CF68(&right, &right, 1.0f);
    func_0038CE90(&up, &right, &to_camera);
    if (roll != 0.0f) {
        *(vu0_q *)&tmp = 0;
        tmp.x = roll;
        func_0038D308(&c, &tmp);
        func_0038D5F0(&to_camera, &to_camera, &c);
    }
    func_0038CE20(&tmp, &to_camera, lift);
    vec_add_ab(&position, &position, &tmp);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&quad.v[i], &D_L36_001D7AD0[i], size);
        func_0038D028(&quad.v[i], &quad.v[i], &to_camera);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&quad, 0, 0);
    if (widen != 0) {
        c = quad.v[0];
        for (k = 1; k < 4; k++) {
            vec_add_ba(&c, &c, &quad.v[k]);
        }
        func_0038CE20(&c, &c, 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ba(&corner, &quad.v[j], &c);
            func_0038CE20(&corner, &corner, 2.0f);
            vec_add_ab(&corner, &c, &corner);
            func_00389478(&corner, &quad.uv[j][0], &quad.uv[j][1]);
            if (func_00382468(1) == 0) {
                quad.uv[j][0] += func_003824E0(-jitter, jitter);
                quad.uv[j][1] += func_003824E0(-jitter, jitter);
            }
            if (1.0f < quad.uv[j][0]) {
                quad.uv[j][0] = 1.0f;
            } else if (quad.uv[j][0] < 0.0f) {
                quad.uv[j][0] = 0.0f;
            }
            if (1.0f < quad.uv[j][1]) {
                quad.uv[j][1] = 1.0f;
            } else if (quad.uv[j][1] < 0.0f) {
                quad.uv[j][1] = 0.0f;
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            func_00389478(&quad.v[n], &quad.uv[n][0], &quad.uv[n][1]);
            if (func_00382468(1) == 0) {
                quad.uv[n][0] += func_003824E0(-jitter, jitter);
                quad.uv[n][1] += func_003824E0(-jitter, jitter);
            }
            if (1.0f < quad.uv[n][0]) {
                quad.uv[n][0] = 1.0f;
            } else if (quad.uv[n][0] < 0.0f) {
                quad.uv[n][0] = 0.0f;
            }
            if (1.0f < quad.uv[n][1]) {
                quad.uv[n][1] = 1.0f;
            } else if (quad.uv[n][1] < 0.0f) {
                quad.uv[n][1] = 0.0f;
            }
        }
    }
    /* The second pass uses the texture register the caller saved in the pvars (the frame copy). */
    quad.u78 = *(unsigned long *)(*(u8 **)(shield + 0x68) + 0x50);
    quad.u80 = (0xFF90L << 32) | 0x260;
    quad.gif = (0x8000L << 24) | 0x54;
    quad.u70 = 0;
    func_003A9440(0x47, 0x53001);
    func_003D2DA0(&quad, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L36_0037CF50 */
