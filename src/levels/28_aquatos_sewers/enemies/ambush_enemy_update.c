#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L28_003930D0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003930D0;
typedef struct {
    s32 n;
    s32 pad[3];
    V4_003930D0 p[1];
} Path_003930D0;

extern u8 *D_L28_001DEC9C;
extern u8 D_L28_001D66B0[8];
extern Path_003930D0 *D_L28_0021C940[];
extern s32 D_001D545C;
extern s32 D_L28_001DDC98;
extern f32 D_L28_001DDC9C;
extern f32 D_L28_001DDCA0;
extern f32 D_L28_001DDCA4;
extern f32 D_L28_001DDCA8;
extern f32 D_L28_001DDCAC;
extern s32 D_L28_001DDCB0;
extern s32 D_L28_001DDCB4;
extern s32 D_L28_001DDCB8;
extern s32 D_L28_001DDCBC;
extern f32 D_L28_001DDCC0;
__asm__(".extern D_L28_001DDC98, 4");
__asm__(".extern D_L28_001DDC9C, 4");
__asm__(".extern D_L28_001DDCA0, 4");
__asm__(".extern D_L28_001DDCA4, 4");
__asm__(".extern D_L28_001DDCA8, 4");
__asm__(".extern D_L28_001DDCAC, 4");
__asm__(".extern D_L28_001DDCB0, 4");
__asm__(".extern D_L28_001DDCB4, 4");
__asm__(".extern D_L28_001DDCB8, 4");
__asm__(".extern D_L28_001DDCBC, 4");
__asm__(".extern D_L28_001DDCC0, 4");

extern s32 func_L28_003941D8(u8 *);
extern void func_L28_00394768(u8 *);
extern s32 func_L28_00394890(u8 *, s32);
extern s32 func_L28_00394988(u8 *, s32);
extern void func_L28_00394618(void *);
extern void func_003C2880(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_00382498(s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00454370(void *, void *);
extern void func_L01_00451FE0(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32,
                              s32);
extern void func_L01_004443E8(u8 *, s32, s32);
extern void func_L01_00315900(void *, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_00459590(void *, s32, f32);
extern void func_L08_003A1BE8(u8 *, u8 *);
extern void func_L02_003F4BE8(s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_0038D160(f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_0045A748(void *, void *);
extern s32 func_L01_0045BDE8(void *, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00446780(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern f32 func_L01_004395E0(void *);
extern void func_003C4C18(void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00447878(void *, void *, s32, f32, f32);
extern s32 func_L08_003AA088(void *, void *, void *, f32, f32);
extern void func_L01_004468C8(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);

#define FRAMES(x) (((x) * 5 + 2) / 6)
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)

#define KILL_003930D0(m)                                                                                          \
    func_L01_00451FE0(m, 0x4FFF, D_L28_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, \
                      0, 3);                                                                                    \
    func_L01_00451FE0(m, 0x4FFF, D_L28_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, \
                      0, 3);                                                                                    \
    func_L01_004443E8(m, 0, 3);                                                                                 \
    func_003C2880(m)

/* Update of a sewer enemy that may wait hidden behind a linked moby: when triggered it breaks
   that moby, comes out along a path, chases its target, lobs projectiles or strikes at close
   range, and goes back home when the target leaves its area. */
void func_L28_003930D0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 triggered;
    s32 chase_path, broken_prop, linked_prop, exit_path;
    s32 knockback;
    s32 path_done;
    s32 i;
    Path_003930D0 *path;
    f32 start_dist2, anim_frame;

    if (func_L28_003941D8(moby) != 0) {
        func_003C2880(moby);
        return;
    }

    /* Sub-state: what the enemy is waiting for (3 hidden behind a linked prop until triggered, 4
       the other kind of hidden ambush, 0 and 1 watching its shape groups, 2 out and able to be
       hit). */
    switch (moby[0x95]) {
    case 3:
        triggered = 0;
        if (func_L28_00394890(moby, 0) != 0) {
            triggered = 1;
            S32(pvars, 0x338) = 0;
        } else if (func_L28_00394890(moby, 1) != 0) {
            triggered = 1;
            S32(pvars, 0x338) = 1;
        }
        if (S32(pvars, 0x340) != 0 && func_L01_00456500(pvars + 0x220, S32(pvars, 0x2F8)) != 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        if (S32(pvars, 0x344) != 0 && func_L01_00456500(pvars + 0x220, S32(pvars, 0x310)) != 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        if (triggered) {
            u8 *class_data;
            *(s32 *)(pvars + (S32(pvars, 0x338) << 2) + 0x340) = 1;
            class_data = *(u8 **)(moby + 0x24);
            U16(moby, 0x34) &= ~0x41;
            U16(moby, 0x34) |= U16(class_data, 0x44) & 0x1000;
            S32(moby, 0x98) = S32(class_data, 0x10);
            func_L01_004450F0(moby, 4, 1);
            linked_prop = S32(pvars, 0x338) ? S32(pvars, 0x318) : S32(pvars, 0x300);
            if (linked_prop != -1) {
                func_L01_004450F0(moby, 2, 1);
            }
        }
        break;
    case 4:
        triggered = 0;
        if (func_L28_00394890(moby, 0) != 0) {
            triggered = 1;
            S32(pvars, 0x338) = 0;
        } else if (func_L28_00394890(moby, 1) != 0) {
            triggered = 1;
            S32(pvars, 0x338) = 1;
        }
        if (triggered) {
            u8 *class_data = *(u8 **)(moby + 0x24);
            U16(moby, 0x34) &= ~0x41;
            U16(moby, 0x34) |= U16(class_data, 0x44) & 0x1000;
            S32(moby, 0x98) = S32(class_data, 0x10);
            *(s32 *)(pvars + (S32(pvars, 0x338) << 2) + 0x340) = 1;
            func_L01_004450F0(moby, 10, 1);
            if (moby[0x43] != 8) {
                func_003C3A10(moby, 8, 0, 8);
            }
        }
        break;
    case 0:
        if (S16(pvars, 0x234) == 1) {
            if (func_L28_00394988(moby, 0) != 0) {
                S32(pvars, 0x338) = 0;
                if (S32(pvars, 0x340) == 0) {
                    goto no;
                }
                func_L01_004450F0(moby, 4, 1);
            } else if (func_L28_00394988(moby, 1) != 0) {
                S32(pvars, 0x338) = 1;
                if (S32(pvars, 0x344) != 0) {
                    func_L01_004450F0(moby, 4, 1);
                } else {
                no:
                    func_L01_004450F0(moby, 12, 3);
                }
            }
        }
        break;
    case 1:
        if (S16(pvars, 0x234) != 1 && func_L01_004561E0(moby) == 0 && moby[0x20] != 10) {
            func_L01_004450F0(moby, 6, 0);
            S32(pvars, 0x32C) = FRAMES(func_00382498(0x244, 0x258));
        }
        break;
    case 2:
        knockback = func_L01_00454370(moby, pvars + 0x160);
        if (func_L01_004561B8(moby) != 0 && moby[0x94] == 2) {
            broken_prop = S32(pvars, 0x338) ? S32(pvars, 0x318) : S32(pvars, 0x300);
            if (broken_prop != -1) {
                u8 *prop = D_L28_001DEC9C + (broken_prop << 8);
                KILL_003930D0(prop);
                if (S32(pvars, 0x338) == 0) {
                    S32(pvars, 0x300) = -1;
                } else {
                    S32(pvars, 0x318) = -1;
                }
            }
        }
        if (knockback & 1) {
            V4_003930D0 sphere;
            V4_003930D0 point;
            V4_003930D0 *sphere_ptr;
            func_L28_00394618(moby);
            func_L01_00315900(moby, 7, 0);
            for (i = 4; i < 8; i++) {
                func_003C2F58(moby, i, &point);
                sphere_ptr = &sphere;
                sphere = point;
                sphere.w = 5.0f;
                if (func_L01_00459590(sphere_ptr, 0, 255.0f) >= 0) {
                    func_L08_003A1BE8(moby, (u8 *)&point);
                }
            }
            if (S32(pvars, 0x300) != -1) {
                u8 *prop = D_L28_001DEC9C + (S32(pvars, 0x300) << 8);
                KILL_003930D0(prop);
            }
            if (S32(pvars, 0x318) != -1) {
                u8 *prop = D_L28_001DEC9C + (S32(pvars, 0x318) << 8);
                KILL_003930D0(prop);
            }
            return;
        }
        if (knockback & 2) {
            if (S16(pvars, 0x234) == 1) {
                func_L01_004450F0(moby, 4, 1);
            } else {
                func_L01_004450F0(moby, 1, 0);
                S32(pvars, 0x32C) = FRAMES(func_00382498(0x244, 0x258));
            }
        }
        break;
    }

    /* State: 12 hidden, 1 idle, 2 coming out, 4 chase, 6 go home, 7 and 8 wind up and shoot, 9
       strike, 10 drop to the floor. */
    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8(moby) != 0 && moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, 8);
        }
        break;
    case 2:
        exit_path = S32(pvars, 0x338) ? S32(pvars, 0x308) : S32(pvars, 0x2F0);
        path = D_L28_0021C940[exit_path];
        if (func_L01_004561B8(moby) != 0) {
            if (D_001D545C == 8) {
                func_L02_003F4BE8(0xB76, 0x3A98);
            }
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            start_dist2 = func_L01_0040E570(&path->p[0], pvars + 0x2E0);
            if (func_L01_0040E570(&path->p[path->n - 1], pvars + 0x2E0) < start_dist2) {
                F32(moby, 0x10) = path->p[path->n - 1].x;
                F32(moby, 0x14) = path->p[path->n - 1].y;
            } else {
                F32(moby, 0x10) = path->p[0].x;
                F32(moby, 0x14) = path->p[0].y;
            }
            F32(moby, 0xF8) = func_0038D160(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14));
        }
        if (func_L01_0044E1B8(moby, 20.0f) != 0 && moby[0x42] == 0) {
            u8 *prop = D_L28_001DEC9C + ((S32(pvars, 0x338) ? S32(pvars, 0x318) : S32(pvars, 0x300)) << 8);
            KILL_003930D0(prop);
            if (S32(pvars, 0x338) == 0) {
                S32(pvars, 0x300) = -1;
            } else {
                S32(pvars, 0x318) = -1;
            }
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 10: {
        f32 floor_height;
        floor_height = func_003C3D30(moby + 0x10, 0x10, 0, 0.5f);
        if (floor_height < 959.0f && F32(pvars, 0x34C) >= 959.0f) {
            floor_height = 959.0f;
        }
        if (floor_height < 959.0f && F32(pvars, 0x34C) >= 959.0f) {
            floor_height = 959.0f;
        }
        F32(moby, 0x18) -= 0.70000005f;
        if (F32(moby, 0x18) < floor_height) {
            F32(moby, 0x18) = floor_height;
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 4, -1);
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 7);
            }
        }
        break;
    }
    case 4:
        chase_path = S32(pvars, 0x338) ? S32(pvars, 0x308) : S32(pvars, 0x2F0);
        if (func_L01_004561B8(moby) != 0) {
            S32(pvars, 0xA8) &= ~4;
            S32(pvars, 0xA8) &= ~0x10;
            F32(pvars, 0x78) = 0.7f;
            F32(pvars, 0x7C) = 0.7f;
            U16(moby, 0x34) &= ~0x100;
            F32(pvars, 0x80) = 12.566371f;
            S32(pvars, 0xA8) |= 3;
            if (chase_path != -1) {
                path = D_L28_0021C940[chase_path];
                start_dist2 = func_L01_0040E570(&path->p[0], pvars + 0x2E0);
                if (func_L01_0040E570(&path->p[path->n - 1], pvars + 0x2E0) < start_dist2) {
                    func_L01_0045C150(moby, path, 0, 0);
                } else {
                    func_L01_0045C150(moby, path, path->n - 1, path->n - 1);
                }
            }
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 8);
            }
        }
        if (chase_path == -1) {
            func_L01_0045A748(moby, pvars + 0x220);
            if (func_0038CF38(moby + 0x10, pvars + 0x220) < D_L28_001DDCAC) {
                func_L01_004450F0(moby, 9, -1);
            }
        } else {
            path_done = func_L01_0045BDE8(moby, chase_path);
            if (func_0038CF38(moby + 0x10, pvars + 0x220) < D_L28_001DDCAC) {
                func_L01_004450F0(moby, 9, -1);
            } else if (path_done != 0 || U16(moby, 0x96) > 0x32) {
                func_L01_004450F0(moby, 7, -1);
            }
            if (func_0038CF38(moby + 0x10, pvars + 0x220) < 6.0f) {
                func_L01_004450F0(moby, 7, -1);
                if (moby[0x43] != 4) {
                    func_003C3A10(moby, 4, 0, 8);
                }
            }
        }
        if (func_L01_00456500(pvars + 0x220, S32(pvars, 0x338) ? S32(pvars, 0x310) : S32(pvars, 0x2F8)) == 0) {
            func_L01_004450F0(moby, 6, -1);
        }
        func_L01_00446780(moby, moby + 0x10, 0x10000, 0, 1, 0, D_L28_001DDCC0, 5.0f, 1.0f);
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0 && moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, 8);
        }
        func_L01_0045A748(moby, pvars + 0x2E0);
        if (func_0038CF38(moby + 0x10, pvars + 0x2E0) < F32(pvars, 0xA4)) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 7:
        func_L01_0045BD10(moby, func_0038D160(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14)));
        if (func_L01_004561B8(moby) != 0 && moby[0x43] != 4) {
            func_003C3A10(moby, 4, 0, 8);
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 8, -1);
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, 0, 2);
            }
        }
        break;
    case 8:
        func_L01_0045BD10(moby, func_0038D160(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14)));
        if (func_L01_004561B8(moby) != 0) {
            S32(pvars, 0x348) = 0;
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 4, -1);
        }
        if (func_L01_004395E0(moby) > D_L28_001DDCA0 && S32(pvars, 0x348) < D_L28_001DDC98) {
            V4_003930D0 target;
            V4_003930D0 muzzle;
            V4_003930D0 velocity;
            f32 distance, shot_speed;
            V4_003930D0 *target_ptr;
            distance = func_0038CF38(moby + 0x10, pvars + 0x220);
            target = *(V4_003930D0 *)(pvars + 0x220);
            target_ptr = &target;
            if (S32(pvars, 0x348) != 0) {
                func_003C4C18(target_ptr, D_L28_001DDC9C * distance);
            }
            shot_speed = D_L28_001DDCA4 * distance;
            func_003C2F58(moby, 2, &muzzle);
            vec_sub_ab(&velocity, &target, &muzzle);
            shot_speed = shot_speed * 0.020000001f;
            func_0038CF68(&velocity, &velocity, shot_speed);
            velocity.z = func_L01_00447878(&muzzle, target_ptr, 0, shot_speed, -(D_L28_001DDCA8 * 0.00040000002f));
            func_L08_003AA088(&muzzle, &velocity, moby, 5.0f, D_L28_001DDCA8);
            S32(pvars, 0x348)++;
        }
        break;
    case 9:
        if (func_L01_004561B8(moby) != 0 && moby[0x43] != 6) {
            func_003C3A10(moby, 6, 0, 8);
        }
        func_L01_0045BD10(moby, func_0038D160(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14)));
        anim_frame = func_L01_004395E0(moby);
        if (anim_frame < (f32)D_L28_001DDCBC && (f32)D_L28_001DDCB8 < anim_frame) {
            func_L01_004468C8(moby, 0, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (anim_frame < (f32)D_L28_001DDCB4 && (f32)D_L28_001DDCB0 < anim_frame) {
            func_L01_004468C8(moby, 1, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    }
    func_L28_00394768(moby);
}
/* localdecomp:end func_L28_003930D0 */

/* localdecomp:start func_L28_003941D8 */
extern s32 func_L28_00394320(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L02_0034FD58(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L28_00394618(void *);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Per-frame shared enemy handling: initializes on state 0, takes hits and infection, and looks
   for a target. Returns 1 when the moby should be removed (already dead, or death has just been
   handled). */
s32 func_L28_003941D8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (func_L28_00394320(moby) != 0) return 1;
    }
    if (pvars[0x3E] == 2) {
        func_L28_00394618(moby);
        return 1;
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) func_L02_0034FD58(moby);
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        func_L28_00394618(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0(moby, 5);
        func_L01_00456C98(moby, *(s32 *)(pvars + 0x324), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x328), 10.0f, 1.0f);
    } else {
        func_L01_00456BD0(moby, 3);
        func_L01_00456C98(moby, *(s32 *)(pvars + 0x324), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x328), 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L28_003941D8 */

/* localdecomp:start func_L28_00394320 */
/* func_L28_00394320 */
#include "common.h"
typedef int q_00394320 __attribute__((mode(TI)));
__asm__(".extern D_L28_001DEC9C, 4");
extern u8 *D_L28_001DEC9C;
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C;
typedef struct { u8 pad[0x464]; u8 arr[1]; } T_394320;
extern T_394320 D_L28_00234A80_00394320;
extern u8 D_001BBE90[];
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_004443E8(u8 *, s32, s32);
extern void func_003C2880(void *);
/* Sets up the enemy's pvars (reaction block, walker speeds, health) and starting state. If it
   has been killed before, removes its linked props and returns 1; otherwise remembers its home
   position and returns 0. */
s32 func_L28_00394320(void *arg) {
    u8 *moby = arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *prop;
    u16 uid;
    s32 kill_counts;
    pvars[0x170] = 0xB;
    pvars[0x1A8] = 2;
    pvars[0x171] = 8;
    pvars[0x176] = 8;
    *(f32 *)(pvars + 0x19C) = 0.15000001f;
    pvars[0x1DB] = 0xFF;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    pvars[0x1D7] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    *(f32 *)(pvars + 0x34C) = *(f32 *)(moby + 0x18);
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
    *(f32 *)(pvars + 0x70) = 2.6f;
    *(f32 *)(pvars + 0x74) = 0.5f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 0.7853982f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    func_L01_0045BD78(moby, 0.016f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 0x14;
        *(f32 *)(pvars + 0x30) = 20.0f;
    }
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    pvars[0x64] = 0;
    pvars[0x3F] = 0;
    *(f32 *)(pvars + 0x40) = 2.0f;
    func_L01_004450F0(moby, 1, 0);
    if (*(s32 *)(pvars + 0x300) != -1 || *(s32 *)(pvars + 0x318) != -1) {
        func_L01_004450F0(moby, 0xC, 3);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
    }
    if (*(s32 *)(pvars + 0x330) != 0) {
        func_L01_004450F0(moby, 0xC, 4);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
    }
    uid = *(u16 *)(moby + 0xB2);
    if (D_L28_00234A80_00394320.arr[(s16)uid] == 0) {
        kill_counts = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)];
        if ((((uid & 1) ? kill_counts >> 4 : kill_counts) & 7) == 0) goto zero;
    }
    if (*(s32 *)(pvars + 0x300) != -1) {
        prop = D_L28_001DEC9C;
        prop += *(s32 *)(pvars + 0x300) << 8;
        func_L01_004443E8(prop, 0, 3);
        func_003C2880(prop);
    }
    if (*(s32 *)(pvars + 0x318) != -1) {
        prop = D_L28_001DEC9C;
        prop += *(s32 *)(pvars + 0x318) << 8;
        func_L01_004443E8(prop, 0, 3);
        func_003C2880(prop);
    }
    return 1;
zero:
    *(q_00394320 *)(pvars + 0x2E0) = *(q_00394320 *)(moby + 0x10);
    *(s32 *)(pvars + 0x340) = 0;
    *(s32 *)(pvars + 0x344) = 0;
    return 0;
}
/* localdecomp:end func_L28_00394320 */

/* localdecomp:start func_L28_00394618 */
typedef struct { u8 pad[0x464]; u8 spent[1]; } S_00394618;
extern S_00394618 D_L28_00234A80;
extern u8 D_001BBE90[];
extern s32 D_001D545C;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_004443E8(u8 *, s32, s32);
/* Kills the enemy. The first time this moby UID dies it also spawns a crystal (class 0x8C4) at
   it and adds one to the UID's kill count, which stops at 7. */
void func_L28_00394618(void *self) {
    u8 *moby = self;
    u8 *crystal;
    s32 uid;
    s32 count_uid;
    s32 kill_count;
    uid = *(u16 *)(moby + 0xB2);
    if (D_L28_00234A80.spent[(s16)uid] == 0) {
        kill_count = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)];
        if (uid & 1)
            kill_count = (kill_count >> 4) & 7;
        else
            kill_count = kill_count & 7;
        if (kill_count == 0) {
            crystal = func_003C24B0(0x8C4, 0x80);
            func_L01_00456160(crystal, moby);
            *(f32 *)(crystal + 0x2C) = *(f32 *)(*(u8 **)(crystal + 0x24) + 0x24) * 0.5f;
            count_uid = *(u16 *)(moby + 0xB2);
            if (count_uid & 1) {
                if (((D_001BBE90[((s16)count_uid >> 1) + (D_001D545C << 10)] >> 4) & 7) != 7)
                    D_001BBE90[((s16)count_uid >> 1) + (D_001D545C << 10)] += 0x10;
            } else {
                if ((D_001BBE90[((s16)count_uid >> 1) + (D_001D545C << 10)] & 7) != 7)
                    D_001BBE90[((s16)count_uid >> 1) + (D_001D545C << 10)] += 1;
            }
        }
    }
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L28_00394618 */

/* localdecomp:start func_L28_00394768 */
extern void func_0038CAD0(void *);
extern void func_0038CB00(void *);
extern void func_L01_00451DF8(u8 *, void *, s32, s32, f32);

/* End-of-frame upkeep: counts down the timers at pvars +0x32C and +0x33C, advances the state
   frame counter at +0x96 up to 0xFFFF, and updates the joint layer at pvars +0x260. */
void func_L28_00394768(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 state_frames;

    func_0038CAD0(pvars + 0x32C);
    func_0038CB00(pvars + 0x33C);
    state_frames = *(u16 *)(moby + 0x96);
    if (state_frames <= 0xFFFEu) {
        *(u16 *)(moby + 0x96) = state_frames + 1;
    }
    func_L01_00451DF8(moby, pvars + 0x260, 3, 1, 2.5f);
}
/* localdecomp:end func_L28_00394768 */
