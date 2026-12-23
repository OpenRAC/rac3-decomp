#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003D7AE8 */
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);

/* Draw callback of the pad: two scrolling beams rising from it along the level's up direction. */
void func_L19_003D7AE8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 top;
    vu0_v4 base;
    f32 scroll;

    if (pvars == 0)
        return;
    scroll = *(f32 *)(pvars + 0x10) - 0.021f;
    *(f32 *)(pvars + 0x10) = scroll;
    if (scroll <= -8.0f)
        *(f32 *)(pvars + 0x10) = scroll + 8.0f;
    func_L01_004C7D98(moby + 0x10, &top);
    func_0038CE20(&top, &top, 1.9f);
    vec_add_ba(&top, moby + 0x10, &top);
    base = *(vu0_v4 *)(moby + 0x10);
    func_L01_0040A8C0(&base, &top, 0x1A, 1, 0.55f, 1.0f, *(f32 *)(pvars + 0x10), 0x53FF7F40, 0x53FF7F40, 0xFF7F40, 0xFF7F40);
    func_L01_004C7D98(moby + 0x10, &top);
    func_0038CE20(&top, &top, 2.5f);
    vec_add_ba(&top, moby + 0x10, &top);
    base = *(vu0_v4 *)(moby + 0x10);
    func_L01_0040A8C0(&base, &top, 0x1A, 1, 0.65f, 1.0f, *(f32 *)(pvars + 0x10), 0x53FF7F40, 0x53FF7F40, 0xFF7F40, 0xFF7F40);
}
/* localdecomp:end func_L19_003D7AE8 */

/* localdecomp:start func_L19_003D7C88 */
typedef struct { u8 pad[0x28]; f32 x28; f32 x2C; } D_3D7C88;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; D_3D7C88 *x68; u8 pad6C[0x74]; vu0_v4 xE0; } M_3D7C88;
__asm__(".extern D_L19_001DECE0, 4");
__asm__(".extern D_L19_001DECE4, 4");
__asm__(".extern D_L19_001DECE8, 4");
__asm__(".extern D_L19_001DECEC, 4");
__asm__(".extern D_L19_001DECF0, 4");
__asm__(".extern D_L19_001DECF4, 4");
extern f32 D_L19_001DECE0;
extern f32 D_L19_001DECE4;
extern f32 D_L19_001DECE8;
extern s32 D_L19_001DECEC;
extern s32 D_L19_001DECF0;
extern f32 D_L19_001DECF4;
extern s32 D_L19_001E1B08;
extern f32 D_L19_001E1B0C;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038D328(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D9740(void *, s32, s32, s32, s32, f32);

/* Draws two counter-turning fans of strips around the pad, brighter the longer it has been
   active. */
void func_L19_003D7C88(M_3D7C88 *moby) {
    vu0_v4 matrix[4];
    vu0_v4 pos;
    vu0_v4 up;
    vu0_v4 angles;
    vu0_v4 offset;
    D_3D7C88 *pvars;

    pvars = moby->x68;
    if (pvars == 0)
        return;
    pos = moby->pos;
    pos.z = pos.z - 0.25f;
    up = moby->xE0;
    pvars->x28 = func_0038DAB8(pvars->x28, 0.017453292f);
    angles.x = 0.0f;
    angles.y = -func_0038D160(func_0038CED8(&up), up.z) + -1.5707964f;
    angles.z = pvars->x28;
    angles.w = 1.0f;
    func_0038D328(matrix, &angles);
    offset = moby->xE0;
    func_0038CE20(&offset, &offset, D_L19_001DECE0);
    vec_add_ab(&pos, &pos, &offset);
    matrix[3] = pos;
    func_0038CE20(&matrix[0], &matrix[0], D_L19_001DECE8);
    func_0038CE20(&matrix[1], &matrix[1], D_L19_001DECE4);
    func_0038CE20(&matrix[2], &matrix[2], D_L19_001DECE0);
    D_L19_001E1B0C = D_L19_001E1B0C + 0.05f;
    if (7.0f <= D_L19_001E1B0C)
        D_L19_001E1B0C = D_L19_001E1B0C - 7.0f;
    func_003D9740(matrix, D_L19_001DECEC, ((D_L19_001E1B08 * 3) << 24) | 0xFF8080, 5, 1, D_L19_001E1B0C);

    up = moby->xE0;
    pvars->x2C = func_0038DAB8(pvars->x2C, -0.0130899697f);
    angles.x = 0.0f;
    angles.y = -func_0038D160(func_0038CED8(&up), up.z) + -1.5707964f;
    angles.z = pvars->x2C;
    angles.w = 1.0f;
    func_0038D328(matrix, &angles);
    matrix[3] = pos;
    func_0038CE20(&matrix[0], &matrix[0], D_L19_001DECE8 * 1.25f);
    func_0038CE20(&matrix[1], &matrix[1], D_L19_001DECE4 * 1.25f);
    func_0038CE20(&matrix[2], &matrix[2], D_L19_001DECE0);
    D_L19_001DECF4 = D_L19_001DECF4 + 0.03f;
    if (7.0f <= D_L19_001DECF4)
        D_L19_001DECF4 = D_L19_001DECF4 - 7.0f;
    func_003D9740(matrix, D_L19_001DECF0, ((D_L19_001E1B08 * 3) << 24) | 0xFF8080, 4, 1, D_L19_001DECF4);
}
/* localdecomp:end func_L19_003D7C88 */

/* localdecomp:start func_L19_003D7F80 */
typedef int u128_t_3D7F80 __attribute__((mode(TI)));
extern u8 D_L19_001D66F0;
__asm__(".extern D_L19_001DECF8, 4");
__asm__(".extern D_L19_001DECFC, 4");
extern f32 D_L19_001DECF8;
extern f32 D_L19_001DECFC;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* When the moby takes a hit it plays its sound, throws debris and particles, sets off a small
   explosion and is removed. */
void func_L19_003D7F80(u8 *moby) {
    vu0_v4 point;
    vu0_v4 gravity;
    f32 inverse_scale;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, &D_L19_001D66F0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        inverse_scale = 1.0f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(u128_t_3D7F80 *)&point = 0;
        func_0038CE20(&point, &point, inverse_scale);
        *(u128_t_3D7F80 *)&gravity = 0;
        gravity.z = -0.14000002f;
        func_L02_003E2E38(moby, &point, 0.1f, &gravity, 0x14, 0, 0.18f, D_L19_001DECFC * inverse_scale * *(f32 *)(moby + 0x2C), 20.0f, 1.0f, 0);
        func_0038CE20(&point, &point, *(f32 *)(moby + 0x2C));
        func_0038D000(&point, &point, moby + 0xC0);
        vec_add_ab(&point, &point, moby + 0x10);
        func_L01_003303B8(&point, 0, 0, 0, 0, 2, 5, 0, D_L19_001DECF8 * inverse_scale * *(f32 *)(moby + 0x2C), 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L19_003D7F80 */

/* localdecomp:start func_L19_003D81D0 */
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_L19_004044B0(void *, void *, void *);

/* Rebuilds the moby's matrix axes by turning the direction at +0xF0 about its up axis by the
   yaw, in degrees, at +0xFC. */
void func_L19_003D81D0(u8 *moby) {
    f32 quaternion[4];
    f32 half_angle;

    half_angle = *(f32 *)(moby + 0xFC) * 0.5f * 0.017453292f;
    func_0038CE20(quaternion, moby + 0xE0, func_0038D0B0(half_angle));
    quaternion[3] = func_0038D098(half_angle);
    func_L19_004044B0(moby + 0xC0, moby + 0xF0, quaternion);
    func_0038CE90(moby + 0xD0, moby + 0xE0, moby + 0xC0);
    *(s32 *)(moby + 0xCC) = 0;
    *(s32 *)(moby + 0xDC) = 0;
}
/* localdecomp:end func_L19_003D81D0 */

/* localdecomp:start func_L19_003D8280 */
typedef struct { u8 pad[0x24]; f32 scale; } A_3D8280;
typedef struct {
    u8 pad00[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    A_3D8280 *info;
    u8 pad28[4];
    f32 x2C;
    u8 pad30[4];
    u16 flags;
    u8 pad36[0x60];
    u16 timer;
    u8 pad98[0x28];
    vu0_v4 rot;
    u8 padD0[0x10];
    vu0_v4 axis;
    vu0_v4 aim;
} M_3D8280;
extern u8 D_L19_001A30B0[];
extern vu0_v4 D_L19_001A4C60;
__asm__(".extern D_L19_001DED00, 4");
__asm__(".extern D_L19_001DED04, 4");
__asm__(".extern D_L19_001DED08, 4");
__asm__(".extern D_L19_001DED0C, 4");
__asm__(".extern D_L19_001DED10, 4");
__asm__(".extern D_L19_001DED14, 4");
__asm__(".extern D_L19_001DED18, 4");
extern f32 D_L19_001DED00;
extern f32 D_L19_001DED04;
extern s32 D_L19_001DED08;
extern f32 D_L19_001DED0C;
extern f32 D_L19_001DED10;
extern f32 D_L19_001DED14;
extern f32 D_L19_001DED18;
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003A4F28(s32);
extern void func_L01_0040EE50(void *, void *);
extern s32 func_L02_003E6F38(f32, f32, f32);

/* Update of a swiveling moby: it sweeps left and right within a limit, and while the hero is
   near turns to face him as far as the limit allows, looping a sound whenever it turns. A hit
   destroys it with debris and an explosion. */
void func_L19_003D8280(M_3D8280 *moby) {
    vu0_v4 to_hero;
    vu0_v4 base;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 local;
    f32 bearing, goal_yaw, old_yaw, hero_distance, inverse_scale, start_yaw;
    s32 *sound_slot;
    u8 *sound_entry;

    sound_slot = (s32 *)((u8 *)moby + 0x48);
    vec_sub_ab(&to_hero, &D_L19_001A4C60, &moby->pos);
    switch (moby->state) {
    case 0:
        *(s32 *)((u8 *)moby + 0x48) = -1;
        moby->flags |= 0x100;
        moby->aim = moby->rot;
        start_yaw = func_003824E0(-D_L19_001DED0C, D_L19_001DED0C);
        moby->aim.w = start_yaw;
        if (start_yaw < 0.0f)
            func_L01_004450F0(moby, 2, -1);
        else
            func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if ((D_L19_001DED08 * 5 + 2) / 6 < moby->timer) {
            f32 limit, yaw;
            if (*sound_slot == -1 || *(u8 **)((sound_entry = D_L19_001A30B0 + (*sound_slot << 7)) + 0xDC) != (void *)moby || !sound_entry[0xD0])
                *sound_slot = func_003A52A0(1, 4, moby);
            yaw = moby->aim.w - (D_L19_001DED10 * 5.0f + 2.0f) / 6.0f;
            limit = -D_L19_001DED0C;
            moby->aim.w = yaw;
            if (yaw < limit) {
                if (*sound_slot != -1) {
                    sound_entry = D_L19_001A30B0 + (*sound_slot << 7);
                    if (*(u8 **)(sound_entry + 0xDC) == (void *)moby && sound_entry[0xD0])
                        func_003A4F28(*sound_slot);
                }
                *sound_slot = -1;
                moby->aim.w = -D_L19_001DED0C;
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        if ((D_L19_001DED08 * 5 + 2) / 6 < moby->timer) {
            f32 limit, yaw;
            if (*sound_slot == -1 || *(u8 **)((sound_entry = D_L19_001A30B0 + (*sound_slot << 7)) + 0xDC) != (void *)moby || !sound_entry[0xD0])
                *sound_slot = func_003A52A0(1, 4, moby);
            limit = D_L19_001DED0C;
            yaw = moby->aim.w + (D_L19_001DED10 * 5.0f + 2.0f) / 6.0f;
            moby->aim.w = yaw;
            if (limit < yaw) {
                if (*sound_slot != -1) {
                    sound_entry = D_L19_001A30B0 + (*sound_slot << 7);
                    if (*(u8 **)(sound_entry + 0xDC) == (void *)moby && sound_entry[0xD0])
                        func_003A4F28(*sound_slot);
                }
                *sound_slot = -1;
                moby->aim.w = D_L19_001DED0C;
                func_L01_004450F0(moby, 1, -1);
            }
        }
        break;
    case 3:
        if ((D_L19_001DED08 * 5 + 2) / 6 < moby->timer) {
            up = moby->axis;
            base = moby->aim;
            old_yaw = moby->aim.w;
            func_0038CE90(&side, &up, &base);
            func_L01_0040EE50(&base, &base);
            func_0038D000(&local, &to_hero, &base);
            local.z = 0.0f;
            func_0038CF68(&local, &local, 1.0f);
            goal_yaw = 0.0f;
            if (local.x < goal_yaw) {
                if (local.y < goal_yaw)
                    goal_yaw = -D_L19_001DED0C;
                else
                    goal_yaw = D_L19_001DED0C;
            } else {
                bearing = local.y * 180.0f / 3.1415927f;
                if (bearing < -D_L19_001DED0C)
                    goal_yaw = -D_L19_001DED0C;
                else if (D_L19_001DED0C < bearing)
                    goal_yaw = D_L19_001DED0C;
                else
                    goal_yaw = bearing;
            }
            if (goal_yaw < moby->aim.w) {
                moby->aim.w -= (D_L19_001DED10 * 5.0f + 2.0f) / 6.0f;
                if (moby->aim.w < goal_yaw)
                    moby->aim.w = goal_yaw;
            } else {
                moby->aim.w += (D_L19_001DED10 * 5.0f + 2.0f) / 6.0f;
                if (goal_yaw < moby->aim.w)
                    moby->aim.w = goal_yaw;
            }
            if (func_L02_003E6F38(old_yaw, moby->aim.w, 0.01f)) {
                if (*sound_slot != -1) {
                    sound_entry = D_L19_001A30B0 + (*sound_slot << 7);
                    if (*(u8 **)(sound_entry + 0xDC) == (void *)moby && sound_entry[0xD0])
                        func_003A4F28(*sound_slot);
                }
                *sound_slot = -1;
            } else {
                if (*sound_slot == -1 || *(u8 **)((sound_entry = D_L19_001A30B0 + (*sound_slot << 7)) + 0xDC) != (void *)moby || !sound_entry[0xD0])
                    *sound_slot = func_003A52A0(1, 4, moby);
            }
        }
        break;
    default:
        break;
    }
    to_hero.z = 0.0f;
    hero_distance = func_0038CE68(&to_hero, &to_hero);
    if (moby->state != 3) {
        if (hero_distance < D_L19_001DED14) {
            func_L01_004450F0(moby, 3, -1);
            if (*sound_slot != -1) {
                sound_entry = D_L19_001A30B0 + (*sound_slot << 7);
                if (*(u8 **)(sound_entry + 0xDC) == (void *)moby && sound_entry[0xD0])
                    func_003A4F28(*sound_slot);
            }
            *sound_slot = -1;
        }
    } else {
        if (D_L19_001DED18 < hero_distance) {
            if (*sound_slot != -1) {
                sound_entry = D_L19_001A30B0 + (*sound_slot << 7);
                if (*(u8 **)(sound_entry + 0xDC) == (void *)moby && sound_entry[0xD0])
                    func_003A4F28(*sound_slot);
            }
            *sound_slot = -1;
            if (0.0f < moby->aim.w)
                func_L01_004450F0(moby, 1, -1);
            else
                func_L01_004450F0(moby, 2, -1);
        }
    }
    func_L19_003D81D0((u8 *)moby);
    if (moby->timer <= 0xFFFE)
        moby->timer = moby->timer + 1;
    if (func_L01_00447490(moby, -1, 0) != 0) {
        if (*sound_slot != -1) {
            sound_entry = D_L19_001A30B0 + (*sound_slot << 7);
            if (*(u8 **)(sound_entry + 0xDC) == (void *)moby && sound_entry[0xD0])
                func_003A4F28(*sound_slot);
        }
        *sound_slot = -1;
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, &D_L19_001D66F0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        inverse_scale = 1.0f / moby->info->scale;
        *(u128_t_3D7F80 *)&base = 0;
        base.x = 0.1f;
        base.z = 0.4f;
        func_0038CE20(&base, &base, inverse_scale);
        *(u128_t_3D7F80 *)&side = 0;
        side.z = -0.14000002f;
        func_L02_003E2E38(moby, &base, 0.1f, &side, 0x14, 0, 0.18f, D_L19_001DED04 * inverse_scale * moby->x2C, 20.0f, 1.0f, 0);
        func_0038CE20(&base, &base, moby->x2C);
        func_0038D000(&base, &base, &moby->rot);
        vec_add_ab(&base, &base, &moby->pos);
        func_L01_003303B8(&base, 0, 0, 0, 0, 2, 5, 0, D_L19_001DED00 * inverse_scale * moby->x2C, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L19_003D8280 */

/* localdecomp:start func_L19_003D8BC0 */
typedef int u128_t_3D8BC0 __attribute__((mode(TI)));
extern u8 D_L19_001D66F0;
__asm__(".extern D_L19_001DED1C, 4");
__asm__(".extern D_L19_001DED20, 4");
extern f32 D_L19_001DED1C;
extern f32 D_L19_001DED20;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern u8 *func_L01_00452460(void *, s32, s32);

/* When the moby takes a hit it plays its sound, throws debris and particles, leaves a class
   0x1EEE moby behind, sets off a small explosion and is removed. */
void func_L19_003D8BC0(u8 *moby) {
    vu0_v4 point;
    vu0_v4 gravity;
    f32 inverse_scale;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, &D_L19_001D66F0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_00452460(moby, 0x1EEE, 0);
        inverse_scale = 1.0f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(u128_t_3D8BC0 *)&point = 0;
        point.z = 0.53f;
        func_0038CE20(&point, &point, inverse_scale);
        *(u128_t_3D8BC0 *)&gravity = 0;
        gravity.z = 0.14000002f;
        func_L02_003E2E38(moby, &point, 0.1f, &gravity, 0x14, 0, 0.18f, D_L19_001DED20 * inverse_scale * *(f32 *)(moby + 0x2C), 20.0f, 1.0f, 0);
        func_0038CE20(&point, &point, *(f32 *)(moby + 0x2C));
        func_0038D000(&point, &point, moby + 0xC0);
        vec_add_ab(&point, &point, moby + 0x10);
        func_L01_003303B8(&point, 0, 0, 0, 0, 2, 5, 0, D_L19_001DED1C * inverse_scale * *(f32 *)(moby + 0x2C), 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L19_003D8BC0 */

/* localdecomp:start func_L19_003D8E30 */
typedef int u128_t_3D8E30 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3D8E30;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Sprays two bursts of particles from a point of the moby in random directions below its up
   axis, counts down pvars+4 and sets a new random delay of 90 to 180 ticks (at 60 a second) in
   pvars+0. */
void func_L19_003D8E30(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_3D8E30 point;
    V4_3D8E30 velocity;
    V4_3D8E30 random;
    f32 inverse_scale;
    f32 spread;
    s32 i;
    s32 count;

    inverse_scale = 1.0f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(u128_t_3D8E30 *)&point = 0;
    point.z = 0.28f;
    spread = inverse_scale * *(f32 *)(moby + 0x2C);
    func_0038CE20(&point, &point, inverse_scale);
    for (i = 0; i < 2; i++) {
        *(u128_t_3D8E30 *)&random = 0;
        random.x = func_003824E0(-1.0f, 1.0f);
        random.y = func_003824E0(-1.0f, 1.0f);
        random.z = func_003824E0(0.0f, 2.0f);
        velocity = random;
        func_0038CE20(&random, moby + 0xE0, -1.0f);
        vec_add_ab(&velocity, &random, &velocity);
        func_0038CF68(&velocity, &velocity, func_003824E0(1.5f, 3.0f) * 0.020000001f);
        count = func_00382498(3, 6);
        func_L02_003E2E38(moby, &point, 0.0f, &velocity, count, (i & 1) ? 3 : 0, 0.040000003f, spread, 15.0f, 1.0f, 0);
    }
    pvars[1] = pvars[1] - 1;
    *pvars = (func_00382498(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L19_003D8E30 */
