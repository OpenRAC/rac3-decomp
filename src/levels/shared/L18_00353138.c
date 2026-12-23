#include "common.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct Obj_3543C8 {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} Obj_3543C8;
typedef struct Vars_3543C8 {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} Vars_3543C8;

/* localdecomp:start func_L18_00353138 */
typedef int Q_00353138 __attribute__((mode(TI)));

typedef struct G_00353138 {
    u8 pad0[0x19E0];
    void *x19E0;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 x25C4;
} G_00353138;

extern G_00353138 D_001A4BE0_00353138;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0044EBA0(void *, void *, void *, f32, f32, f32);
extern void func_L18_004614F8(void *, void *, void *, f32, f32, f32);

/* Idle hover motion of the rideable vehicle: advances a bob phase and offsets the vehicle by up
   to 0.02. With pvar +0x3BC set it bobs along z and wobbles its angles (restoring them toward
   their old values while the hero is riding it); otherwise it bobs along the vector at pvar
   +0x3C0 from the anchor at +0x420 and wobbles its rotation rows. */
void func_L18_00353138(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 bob_offset[4];
    f32 phase;
    f32 bob;

    phase = func_0038DAB8(*(f32 *)(pvars + 0x358), 0.024434611f);
    *(f32 *)(pvars + 0x358) = phase;
    bob = func_0038D0B0(phase) * 0.02f;
    *(f32 *)(pvars + 0x35C) = bob;
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x368) + bob;
        *(Q_00353138 *)bob_offset = *(Q_00353138 *)(moby + 0xF0);
        func_L01_0044EBA0(moby, pvars + 0x360, pvars + 0x364, 0.02617994f, 0.009773845f, 0.04468043f);
        if (D_001A4BE0_00353138.x25C4 == 0x31 && D_001A4BE0_00353138.x19E0 == moby) {
            *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), bob_offset[0]);
            *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), bob_offset[1]);
        }
    } else {
        func_0038CE20(bob_offset, pvars + 0x3C0, bob);
        vec_add_ab(moby + 0x10, pvars + 0x420, bob_offset);
        func_L18_004614F8(moby, pvars + 0x360, pvars + 0x364, 0.02617994f, 0.009773845f, 0.04468043f);
    }
}
/* localdecomp:end func_L18_00353138 */

/* localdecomp:start func_L18_00353280 */
extern u8 D_L18_001E2E40[];
extern u8 D_L18_001EAAA0[];
extern u8 D_L18_001E2E60[];
extern s32 D_001D545C;
extern s32 D_001D545C_00353280;
__asm__(".extern D_001D545C_00353280, 4");
extern u8 D_0014275B[];
extern f32 D_L18_001DD3B0;
__asm__(".extern D_L18_001DD3B0, 4");
extern f32 D_L18_001DA8F0;
__asm__(".extern D_L18_001DA8F0, 4");
extern f32 D_L18_002F1D50[];
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038D5B0(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern s32 func_L01_0041A4F0(void);
extern s32 func_L18_00323278(u8 *, void *, void *, u32, s32, f32, f32, f32, f32);

/* Fires one vehicle shot. Picks an aim point along the camera's forward row (lifted by an amount
   that depends on range when something is hit), launches the shot from the current muzzle joint
   with the vehicle's own forward speed, and swaps muzzles. A third argument of -1 also starts a
   12-frame cooldown. */
void func_L18_00353280(u8 *moby, f32 *aim_point, u32 a2) {
    vu0_v4 muzzle_pos;
    vu0_v4 aim_dir;
    vu0_v4 velocity_lead;
    vu0_v4 near_point;
    vu0_v4 far_point;
    vu0_v4 scratch;
    vu0_v4 v60;
    vu0_v4 u70;
    vu0_v4 u80;
    vu0_v4 u90;
    u8 *pvars;
    f32 lift;
    f32 hit_dist_sq;
    f32 yaw;
    f32 pitch;
    f32 shot_power;
    u8 *forward_row;

    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)&aim_dir = 0;
    func_0038CE20(&scratch, D_L18_001E2E40, 60.0f);
    vec_add_ab(&near_point, &scratch, moby + 0x10);
    if (func_003D3CB0(moby + 0x10, &near_point, 0, moby, 0) != 0) {
        hit_dist_sq = func_L01_0040E570(moby + 0x10, D_L18_001EAAA0);
        lift = D_L18_001DD3B0;
        if (hit_dist_sq < 130.0f) {
            lift = lift + lift;
        } else if (hit_dist_sq < 350.0f) {
            lift = lift * 1.5f;
        } else if (hit_dist_sq < 2800.0f) {
            lift = lift * 1.25f;
        } else if (4096.0f < hit_dist_sq) {
            lift = 0.0f;
        }
        func_0038CE20(&scratch, D_L18_001E2E60, lift);
        vec_add_ba(aim_point, &scratch, aim_point);
    } else {
        func_0038CE20(&scratch, D_L18_001E2E40, 60.0f);
        vec_add_ab(&far_point, &scratch, &near_point);
        if (func_003D3CB0(&near_point, &far_point, 0, moby, 0) != 0) {
            if (func_L01_0040E570(&near_point, D_L18_001EAAA0) < 4096.0f) {
                func_0038CE20(&scratch, D_L18_001E2E40 + 0x20, D_L18_001DD3B0 * 0.4f);
                vec_add_ba(aim_point, &scratch, aim_point);
            }
        }
    }
    vec_sub_ba(&aim_dir, aim_point, moby + 0x10);
    forward_row = moby + 0xC0;
    /* The last argument of the shot (probably its damage): raised on levels 0x12, 0x1A and 0x14
       and scaled per level in challenge mode. */
    shot_power = 10.0f;
    func_0038D160(aim_dir.x, aim_dir.y);
    func_0038D160(func_0038CED8(&aim_dir), aim_dir.z);
    *(vu0_q *)&aim_dir = *(vu0_q *)forward_row;
    func_0038CE20(&velocity_lead, pvars + 0x290, 3.0f);
    vec_add_ab(&aim_dir, &aim_dir, &velocity_lead);
    yaw = func_0038D160(aim_dir.x, aim_dir.y);
    pitch = -func_0038D160(func_0038CED8(&aim_dir), aim_dir.z);
    func_003C2F58(moby, pvars[0x380], &muzzle_pos);
    func_0038D5B0(&v60, forward_row);
    func_0038D028(&scratch, pvars + 0x290, &v60);
    if (D_001D545C == 0x12 || D_001D545C == 0x1A) {
        shot_power = 50.0f;
    } else if (D_001D545C == 0x14) {
        shot_power = 150.0f;
    }
    if (func_L01_0041A4F0() != 0) {
        if (D_001D545C_00353280 != 0x14) {
            if (D_001D545C_00353280 == 7 && D_0014275B[0] != 0) {
                shot_power = shot_power * D_L18_001DA8F0;
            } else {
                shot_power = shot_power * D_L18_002F1D50[D_001D545C_00353280];
            }
        }
    }
    if (func_L18_00323278(moby, &muzzle_pos, aim_point, a2, 0, yaw, pitch, scratch.x, shot_power) != 0) {
        if (a2 == 0xFFFFFFFF) {
            *(s16 *)(pvars + 0x37E) = 0xC;
        }
        pvars[0x380] ^= 1;
    }
}
/* localdecomp:end func_L18_00353280 */

/* localdecomp:start func_L18_00353658 */
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_003F6F20(s32, u8 *, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_003F1F20(s32, s32);
extern void func_L18_00353280(u8 *, f32 *, u32);
extern s32 func_0038CB00(u8 *);
extern u8 D_L18_001E2AC0[];
extern u8 *D_001D52FC;
extern s32 D_L18_001DD320;
__asm__(".extern D_L18_001DD320, 4");

/* Returns the address at the given byte offset into the camera block D_L18_001E2AC0. */
static __inline__ u8 *Ent_00353658(s32 off) {
    return D_L18_001E2AC0 + off;
}

/* Weapon control while the vehicle is ridden: places the reticle 250 units along the camera's
   forward row, and fires when a fire button is held, the cooldown is over and the charge count
   is positive. The count at pvar +0x3D4 climbs by one every 21 frames up to 8. Collision is
   switched off while this runs. */
void func_L18_00353658(u8 *moby) {
    f32 aim_point[4];
    u8 *pvars;
    u8 *pad;
    s32 rumble_id;
    s32 count;
    s32 timer;

    pad = D_001D52FC;
    *(s32 *)(moby + 0x98) = 0;
    pvars = *(u8 **)(moby + 0x68);
    func_0038CE20(aim_point, Ent_00353658(0x380), 250.0f);
    vec_add_ab(aim_point, aim_point, moby + 0x10);
    func_L01_003F6F20(0, moby, 0xFF0FFF0F, aim_point, 0x23, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    if (*(s32 *)(pvars + 0x3D4) > 0) {
        *(s32 *)(pvars + 0x3E4) = *(s32 *)(pvars + 0x3E4) + 1;
        if (*(s32 *)(pvars + 0x3E4) >= 0xB) {
            *(s32 *)(pvars + 0x3E4) = 0xA;
        }
    } else {
        *(s32 *)(pvars + 0x3E4) = 0;
    }
    if ((*(s32 *)(pad + 0x1A0) & 0x28) != 0 && *(s16 *)(pvars + 0x37E) == 0 && *(s32 *)(pvars + 0x3D4) > 0 && *(s32 *)(pvars + 0x3E4) >= 3) {
        rumble_id = D_L18_001DD320;
        *(s32 *)(pvars + 0x3D8) = 0x15;
        func_L01_003F1F20(rumble_id, 0);
        func_L18_00353280(moby, aim_point, 0xFFFFFFFF);
    }
    func_0038CB00(pvars + 0x37E);
    timer = *(s32 *)(pvars + 0x3D8) - 1;
    *(s32 *)(pvars + 0x3D8) = timer;
    if (timer <= 0) {
        count = *(s32 *)(pvars + 0x3D4);
        if (count < 8) {
            *(s32 *)(pvars + 0x3D8) = 0x15;
            *(s32 *)(pvars + 0x3D4) = count + 1;
        }
    }
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
}
/* localdecomp:end func_L18_00353658 */
