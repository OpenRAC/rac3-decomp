#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L20_003F1A78 */
#include "vu0.h"

typedef struct P_003F1A78 {
    vu0_v4 v0;
    vu0_v4 v10;
    s32 i20;
    s32 i24;
    s32 snd;
    u8 *target;
    vu0_v4 hist[4];
} P_003F1A78;

typedef struct G_003F1A78 {
    u8 pad0[0xD0];
    vu0_v4 vD0;
    u8 padE0[0x19E0 - 0xE0];
    u8 *p19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    u8 *p25C0;
} G_003F1A78;

extern u8 D_001A30B0[];
extern G_003F1A78 D_001A4BE0;
extern vu0_v4 D_L20_001D66B0 __attribute__((section(".sdata")));
extern u8 *D_L20_002202B4 __attribute__((section(".data")));
extern u8 *D_L20_001E9BD8[];
extern vu0_v4 D_L20_001E9BE0;
extern void func_L13_003C5E20(void *);

extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_004CB320(void);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_L01_004CB358(void);
extern void func_L01_00446780(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void func_003C2880(void *);
extern void func_L01_00404A10(void (*)(void *), void *);

/* Line collision test for the missile, ignoring the moby at +0xB8, with the damage record
   attached. If something is hit and the moby in D_L20_001E9BD8[0] has class 0x186D and is not in
   state 2 or 5, that moby is put into state 4. Returns non-zero on a hit. */
static __inline__ s32 collide_003F1A78(u8 *missile, void *previous_pos, void *info) {
    void *skip_moby;
    s32 hit;

    skip_moby = *(void **)(missile + 0xB8);
    func_L01_004CB320();
    hit = func_003D3CB0(previous_pos, missile + 0x10, 0, (s32)skip_moby, (s32)info);
    if (hit != 0) {
        u8 *hit_moby = D_L20_001E9BD8[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    func_L01_004CB358();
    return hit;
}

/* Update for a homing missile. It plays a loop sound and leaves an ember and a short trail;
   after 60 frames it steers toward its target, and it explodes with area damage when it hits
   something or is 351 frames old. */
void func_L20_003F1A78(u8 *moby) {
    f32 joint_pos[4] __attribute__((aligned(16)));
    vu0_v4 dir;
    vu0_v4 v;
    vu0_v4 off;
    u8 damage_info[0x30];
    P_003F1A78 *pvars;
    u8 *sound_slot;
    u8 *target;
    u8 *held_gadget;
    u8 *ember;
    s32 n;
    s32 i;
    s32 hit;
    vu0_v4 *hist_entry;

    pvars = *(P_003F1A78 **)(moby + 0x68);
    if (pvars->snd == -1 || (sound_slot = D_001A30B0 + (pvars->snd << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
        pvars->snd = func_003A52A0(1, 4, moby);
    }
    if (*(u16 *)(moby + 0x96) >= 0x15F) {
        if (pvars->snd != -1) {
            sound_slot = D_001A30B0 + (pvars->snd << 7);
            if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                func_003A4F28(pvars->snd);
            }
        }
        pvars->snd = -1;
        func_003A52A0(0, 0, moby);
        func_L01_003303B8(moby + 0x10, 1.0f, 0, 6, 6, 6, 6, 10, 0, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003C2880(moby);
        return;
    }
    func_003C2F58(moby, 0, joint_pos);
    n = func_00382468(0x28);
    ember = func_L01_0046A610(joint_pos, &D_L20_001D66B0, 0x11, 0x60, 0x101010, n,
                           252000.02f, func_003824E0(500.0f, 1500.0f), 1.0f, 0.0f, 0.0f);
    if (ember != 0) {
        ember[2] = *D_L20_002202B4;
        ember[3] = 0x44;
    }
    if (*(u16 *)(moby + 0x96) >= 0x3D) {
        target = pvars->target;
        if (target == D_001A4BE0.p25C0) {
            vec_sub_ab(&dir, &D_001A4BE0.vD0, moby + 0x10);
        } else {
            vec_sub_ab(&dir, target + 0x10, moby + 0x10);
        }
        held_gadget = D_001A4BE0.p19E0;
        if (held_gadget != 0 && *(s16 *)(held_gadget + 0xAA) == 0x1A17 && pvars->target == D_001A4BE0.p25C0
            && 0.20000002f < *(f32 *)(*(u8 **)(*(u8 **)(held_gadget + 0x68) + 0x6D0) + 0x138)) {
            func_0038CF68(&off, held_gadget + 0xC0, (f32)func_00382498(0xF, 0x1E));
            vec_add_ba(&v, &off, &D_001A4BE0.vD0);
            vec_sub_ab(&dir, &v, moby + 0x10);
        }
        v = pvars->v10;
        func_003C4098(&pvars->v10, &v, &dir, 0.01f);
    }
    /* i20 is the speed mode: speed is limited to 2 a frame, and held at 1.2 when it is 1. */
    if (*(u16 *)(moby + 0x96) >= 0x3D && pvars->i20 != 0) {
        dir = pvars->v0;
        v = pvars->v10;
        func_003C4098(pvars, &dir, &v, 0.005f);
        if (func_0038CEA8(pvars) > 2.0000002f) {
            func_0038CF68(pvars, pvars, 2.0000002f);
        }
        if (pvars->i20 == 1) {
            func_0038CF68(pvars, pvars, 1.2f);
        }
    }
    dir = *(vu0_v4 *)(moby + 0x10);
    func_0038D890(pvars, pvars, &pvars->v10, 0.13962635f);
    *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(pvars), pvars->v0.z);
    *(f32 *)(moby + 0xF8) = func_0038D160(pvars->v0.x, pvars->v0.y);
    *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 0.13962635f);
    vec_add_ba(moby + 0x10, moby + 0x10, pvars);
    func_0038CF68(&v, pvars, 1.0f);
    func_L01_00446760(damage_info, moby, 1, 45.0f, &v);
    damage_info[0x18] = 1;
    damage_info[0x19] = 1;
    *(u16 *)(damage_info + 0x1A) = *(u16 *)(moby + 0xAA);
    hit = collide_003F1A78(moby, &dir, damage_info);
    if (hit != 0) {
        u8 *b = D_L20_001E9BD8[0];
        if (b == 0 || (u16)(*(u16 *)(b + 0xAA) - 0x199A) >= 3) {
            if (pvars->snd != -1) {
                sound_slot = D_001A30B0 + (pvars->snd << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    func_003A4F28(pvars->snd);
                }
            }
            pvars->snd = -1;
            func_003A52A0(0, 0, moby);
            func_L01_003303B8(&D_L20_001E9BE0, 1.0f, 0, 6, 6, 6, 6, 10, 0, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_00446780(moby, &D_L20_001E9BE0, 1, 0, 1, 0, 2.0f, 45.0f, 1.0f);
            func_003C2880(moby);
            return;
        }
    }
    off = *(vu0_v4 *)joint_pos;
    for (i = 3, hist_entry = &pvars->hist[2]; i > 0; i--, hist_entry--) {
        hist_entry[1] = hist_entry[0];
    }
    pvars->hist[0] = off;
    pvars->i24++;
    if (pvars->i24 >= 4) {
        func_L01_00404A10(func_L13_003C5E20, moby);
    }
    *(u16 *)(moby + 0x96) += 1;
}
/* localdecomp:end func_L20_003F1A78 */

/* localdecomp:start func_L20_003F21A8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003F21A8;

extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_0044A7D0(u8 *);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern s32 func_00382468(s32);

/* Spawns a homing missile (class 0x1D85) at pos with starting velocity dir, its z shifted by a
   random 0.035 to 0.44 either way, aimed at target; one in 30 gets speed mode 1, the rest -1.
   Returns the moby, or 0 if none was free. */
u8 *func_L20_003F21A8(u8 *parent, V_003F21A8 pos, V_003F21A8 dir, u8 *target) {
    V_003F21A8 tmp;
    u8 *pvars;
    s32 speed_mode;
    u8 *missile;
    V_003F21A8 *dir_ptr = &dir;

    missile = func_003C24B0(0x1D85, 0x70);
    if (missile != 0) {
        func_L01_00456160(missile, parent);
        *(V_003F21A8 *)(missile + 0x10) = pos;
        func_L01_0044A7D0(missile);
        pvars = *(u8 **)(missile + 0x68);
        *(V_003F21A8 *)pvars = dir;
        *(V_003F21A8 *)(pvars + 0x10) = dir;
        *(f32 *)(pvars + 8) = func_0038DAB8(*(f32 *)(pvars + 8), func_L01_00443A18(2.0f, 25.0f) * 0.017453292f);
        *(f32 *)(missile + 0xF4) = -func_0038D160(func_0038CED8(dir_ptr), dir_ptr->z);
        *(f32 *)(missile + 0xF8) = func_0038D160(dir_ptr->x, dir_ptr->y);
        *(u8 **)(pvars + 0x2C) = target;
        if (func_00382468(30) == 0) {
            speed_mode = 1;
            *(s32 *)(pvars + 0x20) = speed_mode;
        } else {
            func_00382468(2);
            speed_mode = -1;
            *(s32 *)(pvars + 0x20) = speed_mode;
        }
    }
    return missile;
}
/* localdecomp:end func_L20_003F21A8 */

/* localdecomp:start func_L20_003F22C0 */
typedef struct {
    vu0_v4 vel;
    f32 gravity, radius;
    s32 id;
    u8 pad1C[4];
    f32 angle0, angle1;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    s16 h34, h36, h38, h3A;
    s32 i3C;
    s16 timer, hits;
    u8 pad44[8];
    f32 scale;
    u8 pad50[0xC70-0x50];
    vu0_v4 vectors[12];
    f32 rates[12];
    u8 padD60[0x10];
    vu0_v4 base;
} S_003F22C0;
typedef struct {
    u8 pad0[0x10]; vu0_v4 pos;
    u8 state; u8 pad21[0x47];
    S_003F22C0 *s;
    u8 pad6C[0x29]; u8 phase;
    u8 pad96[0x22]; s32 collision;
    u8 padBC[0x3C]; f32 angle;
} M_003F22C0;
typedef struct { u8 pad0[0xD0]; u8 active; u8 padD1[0xB]; void *owner; } E_003F22C0;
extern vu0_v4 D_L20_001D66B0 __attribute__((section(".sdata")));
extern u8 *D_L20_002202B4 __attribute__((section(".data")));
__asm__(".extern D_L20_002202B4, 16");
extern u8 D_001A30B0[];
extern vu0_v4 D_L20_001E9BE0;
extern vu0_v4 D_001A4CB0;
extern vu0_v4 D_L20_001E2E00;
extern s32 D_L20_001DF404;
__asm__(".extern D_L20_001DF404, 4");
/* Update for a flying energy orb with two crackling ribbons, probably lightning. In state 0 it
   flies under gravity until it hits something; in state 1 it explodes, damages everything within
   its radius and removes itself. It also runs the timing of the ribbon strikes and registers its
   draw callbacks. */
void func_L20_003F22C0(M_003F22C0 *moby) {
    extern s32 func_00382468(s32);
    extern f32 func_003824E0(f32, f32);
    extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_003A4F28(s32);
    extern s32 func_L04_00325460(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
    extern void func_L01_00446780(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void func_003C2880(void *);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern f32 func_00382538(void);
    extern void func_0038D890(void *, void *, void *, f32);
    extern void func_L20_003F2918(void *);
    extern s32 func_0038CB00(s16 *);
    extern void func_L01_00404A10(void (*)(void *), void *);
    extern void func_L20_003F3F28(void *);
    extern void func_L20_003F3FF8(void *);
    extern void func_L20_003F3528(void *);
    extern void func_L20_003F32D0(void *);
    S_003F22C0 *pvars = moby->s;
    vu0_v4 old, delta;
    vu0_v4 *position = &moby->pos;
    u8 *ember;
    s32 random;
    f32 ember_size;
    s32 i;
    E_003F22C0 *sound_slot;
    random = func_00382468(40);
    ember_size = func_003824E0(500.0f, 1500.0f);
    ember = func_L01_0046A610(position, &D_L20_001D66B0, 33, 127, 0x101010, random,
        672000.0f, ember_size, 1.0f, 0.0f, 0.0f);
    if (ember) {
        u8 color = D_L20_002202B4[0];
        ember[3] = 0x44;
        ember[2] = color;
    }
    if (pvars->id == -1 || (sound_slot = (E_003F22C0 *)(D_001A30B0 + (pvars->id << 7)))->owner != moby || !sound_slot->active) {
        pvars->id = func_003A52A0(0, 4, moby);
    }
    switch (moby->state) {
    case 0:
        old = moby->pos;
        vec_add_ab(&moby->pos, &moby->pos, &pvars->vel);
        pvars->vel.z -= pvars->gravity;
        if (func_003D3CB0(&old, &moby->pos, 0, moby->collision, 0)) {
            moby->pos = D_L20_001E9BE0;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (pvars->id != -1) {
            sound_slot = (E_003F22C0 *)(D_001A30B0 + (pvars->id << 7));
            if (sound_slot->owner == moby && sound_slot->active) func_003A4F28(pvars->id);
        }
        pvars->id = -1;
        func_003A52A0(1, 0, moby);
        func_L04_00325460(&moby->pos, 1.0f, 0, 25, 20, 20, 20, 45, 1, 1, 0, 0, 0, 20.0f);
        func_L01_00446780(moby, &moby->pos, 1, 0, 1, 0, 2.0f, pvars->radius, 1.0f);
        func_003C2880(moby);
        return;
    }
    pvars->angle0 = func_0038DAB8(pvars->angle0, 0.034906588f);
    pvars->angle1 = func_0038DAB8(pvars->angle1, 0.10471976f);
    /* The sub-state times the ribbons: 0 sets up 12 ray directions, 2 waits for the next strike,
       1 is the strike itself. */
    switch (moby->phase) {
    case 0:
        pvars->base = D_001A4CB0;
        for (i = 0; i < 12; i++) {
            pvars->rates[i] = func_003824E0(0.017453294f, 0.05235988f);
            pvars->scale = 2.0f;
            old.x = func_0038D098(moby->angle);
            old.y = func_0038D0B0(moby->angle);
            old.z = 0.0f;
            vec_sub_ba(&delta, &D_L20_001E2E00, &moby->pos);
            func_0038CF68(&delta, &delta, 1.0f);
            func_0038CE90(&pvars->vectors[i], &old, &delta);
            func_0038CF68(&pvars->vectors[i], &pvars->vectors[i], pvars->scale);
            func_0038D890(&pvars->vectors[i], &pvars->vectors[i], &delta, func_00382538());
        }
        func_L20_003F2918(moby);
        pvars->timer = (pvars->i3C * 5 + 2) / 6;
        moby->phase = 2;
        pvars->f2C = 2.5f;
        pvars->h38 = 1;
        pvars->h3A = 1;
        break;
    case 2:
        if (func_0038CB00(&pvars->timer)) {
            moby->phase = 1;
            pvars->timer = (pvars->h34 * 5 + 2) / 6;
            func_L20_003F2918(moby);
        }
        break;
    case 1:
        if (func_0038CB00(&pvars->timer)) {
            if (pvars->h36) {
                moby->phase = 2;
                pvars->timer = 4;
            } else pvars->timer = 4;
        } else if (pvars->hits == 0) {
            func_L20_003F2918(moby);
        }
        break;
    }
    func_L01_00404A10(func_L20_003F3F28, moby);
    func_L01_00404A10(func_L20_003F3FF8, moby);
    if (pvars->hits) {
        func_L20_003F32D0(moby);
        if (pvars->hits > D_L20_001DF404) func_L01_00404A10(func_L20_003F3528, moby);
    }
}
/* localdecomp:end func_L20_003F22C0 */

/* localdecomp:start func_L20_003F27E8 */
typedef int q_003F27E8 __attribute__((mode(TI)));

typedef struct P_003F27E8 {
    q_003F27E8 q0;
    f32 f10;
    f32 f14;
} P_003F27E8;

typedef struct M_003F27E8 {
    u8 pad0[0x10];
    q_003F27E8 q10;
    u8 pad20[4];
    u8 *p24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0x32];
    P_003F27E8 *p68;
    u8 pad6C[0x2C];
    s32 i98;
    u8 pad9C[0x24];
    u8 vC0[0x30];
    u8 vF0[0x10];
} M_003F27E8;

extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_0038D308(void *, void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_0044E820(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Spawns an energy orb (class 0x1D8D) at position a1 with velocity a2, gravity x and damage
   radius y, following parent a0. Returns the moby, or 0 if none was free. */
M_003F27E8 *func_L20_003F27E8(u8 *parent, q_003F27E8 *position, q_003F27E8 *velocity, f32 gravity, f32 radius) {
    M_003F27E8 *orb = (M_003F27E8 *)func_003C24B0(0x1D8D, 0xD90);
    P_003F27E8 *pvars;
    if (orb != 0) {
        func_L01_00456160((u8 *)orb, parent);
        orb->q10 = *position;
        func_L01_00443B88(orb->vF0, -3.1415927f, 3.1415927f);
        func_0038D308(orb->vC0, orb->vF0);
        orb->i98 = 0;
        orb->h34 = (orb->h34 | 0x41) & ~0x1000;
        func_L01_004AA7E8(orb, 1);
        orb->h34 |= 0x100;
        pvars = orb->p68;
        pvars->q0 = *velocity;
        pvars->f10 = gravity;
        pvars->f14 = radius;
        orb->f2C = *(f32 *)(orb->p24 + 0x24) * 0.6f;
        func_L01_0044E820(orb, 0x800000C0);
        func_L01_004450F0(orb, 0, -1);
    }
    return orb;
}
/* localdecomp:end func_L20_003F27E8 */

/* localdecomp:start func_L20_003F2918 */
/* from func_L20_003CE4F8 (same level) */
typedef struct {
    vu0_v4 p[32];
    vu0_v4 q[32];
    vu0_v4 grid[4][4];
    vu0_v4 gvel[4][4];
    f32 ang[3];
} Rope_003F2918;

typedef struct {
    u8 pad0[0x28];
    s32 total;
    u8 pad2C[0x42 - 0x2C];
    s16 timer;
    u8 pad44[4];
    u8 idx[4];
    u8 pad4C[4];
    Rope_003F2918 r[2];
} V_003F2918;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    void *pvar;
    u8 pad6C[0xF0 - 0x6C];
    f32 rot[3];
} M_003F2918;

extern s32 D_L20_001DF3F8;
extern s32 D_L20_001DF3FC;
extern f32 D_L20_001DF3D0;
extern f32 D_L20_001DF3D4;
extern s32 D_L20_001DF3DC;
extern s32 D_L20_001DF3E0;
extern f32 D_L20_001DF3E8;
extern s32 D_L20_001DF3F0;
extern s32 D_L20_001DF3F4;
__asm__(".extern D_L20_001DF3F8, 4");
__asm__(".extern D_L20_001DF3FC, 4");
__asm__(".extern D_L20_001DF3D0, 4");
__asm__(".extern D_L20_001DF3D4, 4");
__asm__(".extern D_L20_001DF3DC, 4");
__asm__(".extern D_L20_001DF3E0, 4");
__asm__(".extern D_L20_001DF3E8, 4");
__asm__(".extern D_L20_001DF3F0, 4");
__asm__(".extern D_L20_001DF3F4, 4");
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_00382538(void);
extern void func_0038D328(void *, void *);
extern s32 func_00382468(s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one vector (d = s). */
static __inline__ void copy_003F2918(vu0_v4 *dst, vu0_v4 *src) {
    *dst = *src;
}

/* Rebuilds the orb's two ribbons for a new strike: picks how long it lasts, lays 32 jittered and
   smoothed points and velocities along a random line, and starts four side branches from each.
   If the orb is at least 4 units from the point D_L20_001E2E00 (probably the camera), it also
   throws particles from points on each ribbon. */
void func_L20_003F2918(void *moby_arg) {
    u8 *moby = moby_arg;
    vu0_v4 points[32];
    vu0_v4 velocities[32];
    V_003F2918 *pvars;
    s32 duration;
    f32 length;

    ((M_003F2918 *)moby)->pos.w = 1.0f;
    pvars = ((M_003F2918 *)moby)->pvar;
    duration = func_00382498((D_L20_001DF3F8 * 5 + 2) / 6, (D_L20_001DF3FC * 5 + 2) / 6);
    pvars->timer = duration;
    pvars->total = pvars->timer;
    length = func_003824E0(4.0f, 5.0f);
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            f32 f = (f32)i / 31.0f;

            f = (0.5f - f) * length;
            if (i < 3 || i > 28) {
                qzero(&points[i]);
                qzero(&velocities[i]);
            } else {
                func_L01_00443B88(&points[i], 0.0f, D_L20_001DF3D0);
                func_L01_00443B88(&velocities[i], 0.0f, D_L20_001DF3D4 * 0.020000001f);
            }
            points[i].w = 1.0f;
            points[i].y += f;
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003F2918(&pvars->r[0].p[i], &points[i]);
                copy_003F2918(&pvars->r[0].q[i], &velocities[i]);
            } else {
                vu0_v4 t;
                vec_add_ab(&t, &points[i - 1], &points[i]);
                vec_add_ab(&t, &t, &points[i + 1]);
                func_0038CE20(&pvars->r[0].p[i], &t, 0.333f);
                vec_add_ab(&t, &velocities[i - 1], &velocities[i]);
                vec_add_ab(&t, &t, &velocities[i + 1]);
                func_0038CE20(&pvars->r[0].q[i], &t, 0.333f);
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003F2918(&pvars->r[1].p[i], &points[i]);
                copy_003F2918(&pvars->r[1].q[i], &velocities[i]);
            } else {
                vu0_v4 t;
                vec_add_ab(&t, &points[i - 1], &points[i]);
                vec_add_ab(&t, &t, &points[i + 1]);
                func_0038CE20(&pvars->r[1].p[i], &t, 0.333f);
                vec_add_ab(&t, &velocities[i - 1], &velocities[i]);
                vec_add_ab(&t, &t, &velocities[i + 1]);
                func_0038CE20(&pvars->r[1].q[i], &t, 0.333f);
            }
        }
    }
    {
        s32 k = 0;

        while (k < 4) {
            vu0_v4 t0;
            s32 n;
            s32 j;

            func_L01_00443B88(&t0, D_L20_001DF3D0, D_L20_001DF3D0);
            n = (s32)func_003824E0((f32)k * 6.0f, (f32)(k + 1) * 6.0f) + 4;
            pvars->idx[k] = n;
            copy_003F2918(&pvars->r[0].grid[0][k], &pvars->r[0].p[n]);
            copy_003F2918(&pvars->r[0].gvel[0][k], &pvars->r[0].q[n]);
            for (j = 1; j < 4; j++) {
                vu0_v4 t1;
                func_L01_00443B88(&t1, 0.1f, 0.1f);
                func_L01_00443B88(&pvars->r[0].gvel[j][k], 0.0f, D_L20_001DF3D4 * 0.020000001f);
                vec_add_ab(&pvars->r[0].grid[j][k], &pvars->r[0].grid[j - 1][k], &t0);
                vec_add_ab(&pvars->r[0].grid[j][k], &pvars->r[0].grid[j][k], &t1);
            }
            k++;
        }
    }
    {
        s32 k = 0;

        while (k < 4) {
            vu0_v4 t0;
            s32 n;
            s32 j;

            func_L01_00443B88(&t0, D_L20_001DF3D0, D_L20_001DF3D0);
            n = (s32)func_003824E0((f32)k * 6.0f, (f32)(k + 1) * 6.0f) + 4;
            pvars->idx[k] = n;
            copy_003F2918(&pvars->r[1].grid[0][k], &pvars->r[1].p[n]);
            copy_003F2918(&pvars->r[1].gvel[0][k], &pvars->r[1].q[n]);
            for (j = 1; j < 4; j++) {
                vu0_v4 t1;
                func_L01_00443B88(&t1, 0.1f, 0.1f);
                func_L01_00443B88(&pvars->r[1].gvel[j][k], 0.0f, D_L20_001DF3D4 * 0.020000001f);
                vec_add_ab(&pvars->r[1].grid[j][k], &pvars->r[1].grid[j - 1][k], &t0);
                vec_add_ab(&pvars->r[1].grid[j][k], &pvars->r[1].grid[j][k], &t1);
            }
            k++;
        }
    }
    {
        f32 d = func_0038CF38(moby + 0x10, &D_L20_001E2E00);

        if (d >= 4.0f) {
            vu0_v4 m[4];
            vu0_v4 out;
            vu0_v4 vel;

            pvars->r[0].ang[2] = ((M_003F2918 *)moby)->rot[2];
            pvars->r[0].ang[1] = ((M_003F2918 *)moby)->rot[1];
            pvars->r[0].ang[1] += func_L01_00443A18(0.0f, 30.0f) * 0.017453292f;
            pvars->r[0].ang[0] = func_00382538();
            func_0038D328(m, pvars->r[0].ang);
            copy_003F2918(&m[3], &((M_003F2918 *)moby)->pos);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 c;

                    func_0038D028(&out, &pvars->r[0].p[i], m);
                    copy_003F2918(&vel, &pvars->r[0].q[i]);
                    vel.w = D_L20_001DF3E8;
                    c = func_00382468(2) ? D_L20_001DF3F0 : D_L20_001DF3F4;
                    func_L01_00463378(&out, &vel, &vel, D_L20_001DF3DC, D_L20_001DF3E0, i >> 1, 0xF,
                        ((func_00382468(10) + 20) * 5 + 2) / 6, c);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 c;

                    func_0038D028(&out, &pvars->r[0].grid[3][i], m);
                    copy_003F2918(&vel, &pvars->r[0].gvel[3][i]);
                    vel.w = D_L20_001DF3E8;
                    c = func_00382468(2) ? D_L20_001DF3F0 : D_L20_001DF3F4;
                    func_L01_00463378(&out, &vel, &vel, D_L20_001DF3DC, D_L20_001DF3E0, pvars->idx[i] >> 1, 0xF,
                        ((func_00382468(10) + 20) * 5 + 2) / 6, D_L20_001DF3F4);
                }
            }
        }
    }
    {
        f32 d = func_0038CF38(moby + 0x10, &D_L20_001E2E00);

        if (d >= 4.0f) {
            vu0_v4 m[4];
            vu0_v4 out;
            vu0_v4 vel;

            pvars->r[1].ang[2] = ((M_003F2918 *)moby)->rot[2];
            pvars->r[1].ang[1] = ((M_003F2918 *)moby)->rot[1];
            pvars->r[1].ang[1] += func_L01_00443A18(0.0f, 30.0f) * 0.017453292f;
            pvars->r[1].ang[0] = func_00382538();
            func_0038D328(m, pvars->r[1].ang);
            copy_003F2918(&m[3], &((M_003F2918 *)moby)->pos);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 c;

                    func_0038D028(&out, &pvars->r[1].p[i], m);
                    copy_003F2918(&vel, &pvars->r[1].q[i]);
                    vel.w = D_L20_001DF3E8;
                    c = func_00382468(2) ? D_L20_001DF3F0 : D_L20_001DF3F4;
                    func_L01_00463378(&out, &vel, &vel, D_L20_001DF3DC, D_L20_001DF3E0, i >> 1, 0xF,
                        ((func_00382468(10) + 20) * 5 + 2) / 6, c);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 c;

                    func_0038D028(&out, &pvars->r[1].grid[3][i], m);
                    copy_003F2918(&vel, &pvars->r[1].gvel[3][i]);
                    vel.w = D_L20_001DF3E8;
                    c = func_00382468(2) ? D_L20_001DF3F0 : D_L20_001DF3F4;
                    func_L01_00463378(&out, &vel, &vel, D_L20_001DF3DC, D_L20_001DF3E0, pvars->idx[i] >> 1, 0xF,
                        ((func_00382468(10) + 20) * 5 + 2) / 6, D_L20_001DF3F4);
                }
            }
        }
    }
}
/* localdecomp:end func_L20_003F2918 */
