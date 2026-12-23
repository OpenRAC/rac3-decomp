#include "common.h"

/* localdecomp:start func_L39_005E16D8 */
#include "vu0.h"

__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241130, 16");
extern f32 D_L39_00241130[4] __attribute__((section(".sdata")));
extern f32 D_L39_0049A0E8[];
extern u8 D_L39_004997E0[];
__asm__(".extern D_L39_0024CE20, 32");
extern u8 *D_L39_0024CE20[1];
typedef struct { u8 v[1]; } B_005E16D8;
__asm__(".extern D_L39_002462A8, 16");
__asm__(".extern D_L39_002462A9, 16");
__asm__(".extern D_L39_002462AA, 16");
extern B_005E16D8 D_L39_002462A8;
extern B_005E16D8 D_L39_002462A9;
extern B_005E16D8 D_L39_002462AA;
__asm__(".extern D_001D8240_sda, 4");
__asm__(".extern D_001D8244_sda, 4");
__asm__(".extern D_L39_0024C4F8, 4");
__asm__(".extern D_001D8248_sda, 4");
__asm__(".extern D_001D8258_sda, 4");
extern f32 D_001D8240_sda;
extern f32 D_001D8244_sda;
extern s32 D_001D8248_sda[4] __attribute__((section(".sdata")));
extern u8 D_001D8258_sda[4] __attribute__((section(".sdata")));
extern f32 D_L39_0024C4F8;

extern s32 func_L01_00517688(void);
extern void func_L39_005E0FC8(void);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005169C8(s32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L39_00610490(s32);
extern s32 func_L39_005E1ED0(s32);
extern u8 *func_L39_0061BF38(s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D5F0(void *, void *, void *);
extern void func_L01_0040EE50(void *, void *);
extern f32 func_L01_0040E4C0(void *);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_005170B8(s32, s32);
extern f32 func_L39_005E0ED8(void *);
extern f32 func_0038DB00(f32, f32);
extern s32 func_L01_005168F0(s32, f32);

typedef union __attribute__((aligned(16))) {
    u8 b[8];
    u32 w[2];
} Buf_005E16D8;

/* Update callback of the multiplayer radar: runs its visibility timer and places a blip for each
   nearby hero (within 35 units), colored by team, faded with distance and turned to the hero's
   heading. */
void func_L39_005E16D8(void) {
    vu0_v4 up;
    vu0_v4 ang;
    vu0_v4 rotation[3];
    vu0_v4 fwd;
    vu0_v4 cam;
    vu0_v4 pos;
    s32 context;
    s32 i;
    s32 blip_id;
    u8 *hero;
    u8 *other;
    f32 camera_yaw;
    f32 range_fraction;
    f32 distance;
    f32 dot;
    f32 heading;
    f32 screen_y;
    s32 alpha;

    context = func_L01_00517688();
    func_L39_005E0FC8();
    D_001D8240_sda = D_L39_00241130[*D_L39_00241120 - 1];
    D_001D8244_sda = D_L39_0049A0E8[*D_L39_00241120 - 1];
    func_L01_00516470(0x3000F, 0.925f, 0.095f);
    func_L01_00516470(0x3000D, 0.5f, 0.5f);
    func_L01_00516470(0x3000E, 0.5f, 0.5f);
    func_L01_00516470(0x30011, 0.875f, 0.095f);
    func_L01_00516470(0x30010, 0.875f, 0.06999999f);
    func_L01_00517538(0x3000D, 1.0f, 1.0f);
    func_L01_00517538(0x3000E, 1.0f, 1.0f);
    func_L01_00517538(0x3000F, 0.06f, 0.06f);
    func_L01_005169C8(0x3000D, 1.0f);
    func_L01_005169C8(0x3000E, 1.0f);
    if (D_001D8248_sda[context] != 0) {
        D_001D8248_sda[context]--;
    } else {
        func_L01_00516AA0(0x30000, 1, 0);
        D_001D8258_sda[context] = 1;
    }
    if (D_001D8258_sda[context] != 0) {
        return;
    }
    if (func_L39_00610490(func_L39_005E1ED0(0)) != 1) {
        return;
    }
    D_L39_0024C4F8 = 0.865f;
    screen_y = 0.83f;
    if (*D_L39_00241120 >= 3) {
        screen_y = 0.93f;
    }
    func_L01_00516470(0x30001, D_L39_0024C4F8, screen_y * D_001D8244_sda);
    func_L01_00516470(0x30002, D_L39_0024C4F8, screen_y * D_001D8244_sda);
    func_L01_00516470(0x30003, D_L39_0024C4F8, screen_y * D_001D8244_sda);
    func_L01_00517538(0x30001, 1.75f, 1.75f);
    func_L01_00517538(0x30002, 1.75f, 1.75f);
    func_L01_00517538(0x30003, 1.75f, 1.75f);
    for (i = 0x30004; i <= 0x3000B; i++) {
        func_L01_00517538(i, 0.03f, D_001D8240_sda * 0.03f);
        func_L01_00516AA0(i, 1, 0);
    }
    hero = func_L39_0061BF38(context);
    camera_yaw = func_0038DAB8(*(f32 *)(*(u8 **)(hero + 0x2530) + 0x18), -1.5707964f);
    qzero(&ang);
    ang.z = -1.5707964f;
    func_0038D308(rotation, &ang);
    up = *(vu0_v4 *)(*(u8 **)(hero + 0x2524) + 0xE0);
    pos = up;
    cam = *(vu0_v4 *)(*(u8 **)(hero + 0x2530) + 0x390);
    func_0038CE90(&fwd, &cam, &pos);
    func_0038CF68(&fwd, &fwd, 1.0f);
    func_0038D5F0(&fwd, &fwd, rotation);
    func_L01_0040EE50(&fwd, &fwd);
    blip_id = 0x30004;
    for (i = 0; i < 8; i++) {
        other = D_L39_0024CE20[i];
        if (other == 0) {
            continue;
        }
        if (*(s32 *)(other + 0x2548) != *(s32 *)(hero + 0x2548)) {
            Buf_005E16D8 buf;
            u32 r;
            u8 *q = other + 0x19E6;
            if (*q == 0) {
                r = 0;
            } else {
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 mm = n + 1;
                s32 j;
                u8 *dd = buf.b;
                u32 a;
                for (j = 0; j < 40; j += 5) {
                    *dd++ = D_L39_004997E0[mm + ((k + j) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                buf.w[0] = a;
                buf.w[1] ^= a;
                r = buf.w[1];
            }
            /* Heroes of other teams whose encoded value is 3 get no blip. */
            if ((r ^ 3) == 0) {
                continue;
            }
        }
        {
        vu0_v4 dir;
        vu0_v4 proj;
        vu0_v4 blip_offset;
        vec_sub_ab(&dir, other + 0xA0, hero + 0xA0);
        distance = func_L01_0040E4C0(&dir);
        if (1225.0f < distance) {
            continue;
        }
        distance = sqrt_asm(distance);
        range_fraction = distance * 0.028571429f;
        alpha = (u8)((s32)((1.0f - range_fraction) * 96.0f) + 32);
        dot = func_0038CE68(&dir, &up);
        func_0038CE20(&proj, &up, dot);
        vec_sub_ab(&dir, &dir, &proj);
        distance = func_0038CEA8(&dir);
        if (35.0f < distance) {
            distance = 35.0f;
        } else if (distance < 4.5f) {
            distance = 4.5f;
        }
        range_fraction = distance * 0.028571429f;
        func_0038D000(&dir, &dir, &fwd);
        func_0038CF68(&blip_offset, &dir, range_fraction * 0.085f);
        blip_offset.y *= D_001D8240_sda;
        {
            u8 *q = other + 0x19E6;
            s32 t;
            s32 s;
            Buf_005E16D8 buf2;
            u32 r;
            if (*q == 0) {
                r = 0;
            } else {
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 mm = n + 1;
                s32 j;
                u8 *dd = buf2.b;
                u32 a;
                for (j = 0; j < 40; j += 5) {
                    *dd++ = D_L39_004997E0[mm + ((k + j) & 7) * 255];
                }
                a = buf2.w[0] ^ (u32)q;
                buf2.w[0] = a;
                buf2.w[1] ^= a;
                r = buf2.w[1];
            }
            s = (r == 0x14);
            t = *(s32 *)(other + 0x2548) * 3;
            func_L01_005170B8(blip_id, (alpha << 24) | ((D_L39_002462AA.v[t] >> s) << 16) |
                                         ((D_L39_002462A9.v[t] >> s) << 8) | (D_L39_002462A8.v[t] >> s));
        }
        if (*(u8 **)(other + 0x2528) == 0) {
            heading = func_L39_005E0ED8(*(void **)(other + 0x2524));
        } else {
            heading = func_L39_005E0ED8(*(void **)(*(u8 **)(other + 0x2528) + 0x2D0));
        }
        heading = func_0038DB00(heading, camera_yaw);
        screen_y = 0.83f;
        if (*D_L39_00241120 >= 3) {
            screen_y = 0.93f;
        }
        func_L01_00516AA0(blip_id, 1, 1);
        func_L01_00516470(blip_id, D_L39_0024C4F8 + blip_offset.x, screen_y * D_001D8244_sda + blip_offset.y);
        func_L01_005168F0(blip_id, heading);
        blip_id++;
        }
    }
}
/* localdecomp:end func_L39_005E16D8 */
