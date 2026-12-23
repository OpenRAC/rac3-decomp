#include "common.h"

/* declared by functions of L40_00424920.c, which this file was cut from */
extern s32 func_L40_00424B10(void *arg0);
extern u8 *D_L40_0024845C;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct { u8 pad[0x2A0]; s32 f2A0; } V_424328;
typedef struct { u8 pad[0x20]; u8 state; u8 p21[0x47]; V_424328 *vars; } S_424328;
extern void func_L01_004450F0(S_424328 *, s32, s32);

/* localdecomp:start func_L40_004255A0 */
typedef struct { u32 target; u8 p4[4]; s32 state; } S220_004255A0;
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    u8 p34[0x70 - 0x34];
    u8 f70[0x220 - 0x70];
    S220_004255A0 s220;
    u8 p22C[4];
    s32 f230;
    s32 f234;
    s32 f238;
    u8 p23C[0x27C - 0x23C];
    s32 f27C;
    u8 p280[0x2A0 - 0x280];
    s32 f2A0;
} V_004255A0;
typedef struct {
    u8 pad[0x1C];
    u8 (*f1C)(void *, s32);
} VT_004255A0;
typedef struct {
    u8 pad[3];
    u8 type;
    u8 p4[0x14 - 4];
    VT_004255A0 *vt;
    u8 p18[0x2544 - 0x18];
    s32 f2544;
} O_004255A0;

extern u8 *D_L40_0024845C;
__asm__(".extern D_L40_0024845C, 16");
extern s32 D_L40_0024112C[] __attribute__((section(".sdata")));
typedef struct { u8 pad[0x1F8]; f32 f1F8[1]; } T_004255A0;
extern T_004255A0 D_L40_00357260;
extern u8 D_L40_00242930[8];
__asm__(".extern D_001D5F30_sda, 4");
extern s8 *D_001D5F30_sda;

extern s32 func_L39_005B4398(s32);
extern s32 func_L40_00426F68(u8 *);
extern s32 func_L40_00426CC0(u8 *, s32);
extern s32 func_L01_00447490(void *, s32, s32);
extern f32 func_L01_004474E8(void *, s32);
extern O_004255A0 *func_L39_0061CEA0(void *);
extern void func_0038CB78(void *, s32, s32);
extern void func_003C4A40(void *, void *);
extern s32 func_L39_005BE900(void *, s32, f32);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452310(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void func_L40_00424E68(u8 *, void *, f32);
extern s32 func_L40_00424B10(void *arg0);
extern s32 func_L40_00425050(s32 a0);
extern void func_L40_00424F88(s32 a0, s32 a1);
extern f32 func_L40_00424E00(s32 a0, void *a1);
extern s32 func_L40_00425078(s32 a0);
extern void func_L40_00424FD0(s32 id, s32 value);

/* gatling_turret_think: the gatling turret's think (it does nothing when skip is set). In state 0, every few frames, it re-checks its target (gatling_recheck_target) or chooses one (gatling_choose_target) and sends gatling_event_send_set_target when it changed;
 * it then takes the damage queued on it (hit mask 0x10000), reduced by the team's node share (D_L40_00357260 +0x1F8), credits the attacking player, and when the health reaches 0 explodes and sends gatling_event_send_destroyed.
 * @param turret the turret moby
 * @return 0 */
s32 func_L40_004255A0(u8 *turret, s32 skip) {
    V_004255A0 *vars = *(V_004255A0 **)(turret + 0x68);
    S220_004255A0 *net_vars = &vars->s220;
    s32 hit;
    s32 target_uid;
    s32 frame;
    f32 damage;
    f32 queued_damage;
    f32 health_left;
    f32 new_health;
    O_004255A0 *attacker_guber;
    O_004255A0 *attacker_player;
    u8 damage_by_player[8];
    Vec4 blast_sphere;
    u8 ok;
    u8 *turret_pos;

    if (skip != 0) {
        return 0;
    }
    switch (net_vars->state) {
    case 0:
        frame = D_L40_0024112C[0];
        if (vars->f234 < frame && (frame & 7) == (((s32)turret >> 8) & 7)) {
            vars->f234 = D_L40_0024112C[0] + 30 + func_L39_005B4398(15);
            if (func_L40_00425050((s32)turret) == 0) {
                if (vars->s220.target != 0xFFFFFFFF) {
                    target_uid = func_L40_00426F68(turret);
                    if (target_uid != vars->s220.target) {
                        func_L40_00424F88((s32)turret, target_uid);
                    }
                } else {
                    target_uid = func_L40_00426CC0(turret, 0);
                    if (target_uid != vars->s220.target) {
                        func_L40_00424F88((s32)turret, target_uid);
                    }
                }
            }
        }
        hit = func_L01_00447490(turret, 0x10000, 0);
        damage = func_L01_004474E8(turret, hit);
        damage = damage - damage * (D_L40_00357260.f1F8[vars->f27C] * 0.5f);
        if (hit != 0 && *(void **)(hit + 0x20) != 0 && D_001D5F30_sda[0x18E] == 0) {
            attacker_player = 0;
            attacker_guber = func_L39_0061CEA0(*(void **)(hit + 0x20));
            ok = vars->f230 != 0 && vars->f2A0 == 0;
            if (ok) {
                if (attacker_guber != 0) {
                    ok = attacker_guber->vt->f1C(attacker_guber, vars->f27C) ^ 1;
                }
            }
            if (ok) {
                if (attacker_guber != 0 && (attacker_guber->type & 0xF) == 0) {
                    attacker_player = attacker_guber;
                }
                func_0038CB78(damage_by_player, 0, 8);
                queued_damage = func_L40_00424E00((s32)turret, damage_by_player);
                func_003C4A40(turret, vars->f70);
                if (attacker_player != 0) {
                    damage_by_player[attacker_player->f2544] += (s32)damage;
                }
                damage = damage + queued_damage;
                health_left = vars->f30 - damage;
                if (health_left > 0.0f) {
                    new_health = health_left;
                } else {
                    new_health = 0.0f;
                }
                if (new_health == 0.0f) {
                    func_L01_004450F0((S_424328 *)turret, 5, -1);
                    turret_pos = turret + 0x10;
                    vars->s220.state = 1;
                    blast_sphere.q = *(u128_t *)(turret + 0x10);
                    blast_sphere.f[3] = 3.5f;
                    if (func_L39_005BE900(&blast_sphere, 0, (f32)turret[0x30]) != -1) {
                        func_L39_005F33E0(1, 0, turret);
                        func_L01_003303B8(turret_pos, 1, 25, 20, 20, 20, 45, 2, 2.0f, 0.0f, 0.0f, 2.0f,
                                          1, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                        func_L01_00452310(turret, 0x1FF, D_L40_00242930, 1, 0x23, -1.0f, 3.0f, 7.0f, 6.0f, 12.0f,
                                          0xFF, -1.0f, -1.0f, 0xB4, 0);
                    }
                    if (func_L40_00425078((s32)turret) == 0) {
                        func_L40_00424FD0((s32)turret, (s32)damage_by_player);
                    }
                } else {
                    func_L40_00424E68(turret, damage_by_player, damage);
                }
            }
        }
        turret[0xA8] = 0xFF;
        break;
    case 1:
        func_L40_00424B10(D_L40_0024845C + (vars->f238 << 8));
        break;
    }
    return 0;
}
/* localdecomp:end func_L40_004255A0 */
