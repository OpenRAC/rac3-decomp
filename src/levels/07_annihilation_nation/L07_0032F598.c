#include "common.h"

/* localdecomp:start func_L07_0032F598 */
extern u8 D_L07_002B0D40_0032F598[];
extern f32 D_L07_001DED50;
extern f32 D_001A4C60[];
extern u8 D_001A4BE0[];
extern s32 D_L07_001DF41C;
extern u16 D_001A7466[];
extern f32 D_001A7404[];
/* Update of the Annihilation Nation challenge controller. States: 2 and 3 fade the screen out
   and back in around the round setup, 4 sets up the round's obstacles, items and enemies, 5
   waits for them to arrive, 6 waits until the enemies are dead, 7 starts the next round or ends
   the challenge, and 8 waits to be triggered before cleaning up and returning to state 1. */
void func_L07_0032F598(u8 *moby) {
    extern void func_L07_0032F988(u8 *);
    extern void func_L07_0032FDC8(u8 *);
    extern void func_L01_0042B068(s32,s32);
    extern void func_L07_003309A0(u8 *);
    extern void func_L01_00479280(void);
    extern s32 func_L01_0047B420(void);
    extern void func_L01_0047B990(void);
    extern void func_L01_005003D0(s32,s32);
    extern void func_L07_00330828(u8 *);
    extern void func_L07_003323F8(u8 *);
    extern void func_L07_00332098(u8 *);
    extern void func_L07_00331BB0(u8 *);
    extern void func_L07_00331EE8(u8 *);
    extern void func_L01_004450F0(void *,s32,s32);
    extern void func_L07_00331288(s32);
    extern f32 func_L01_0040E548(void *,void *);
    extern f32 func_0038D160(f32,f32);
    extern f32 func_0038DAB8(f32,f32);
    extern f32 func_L03_0032FB70(f32);
    extern s32 func_L07_003B1578(void *);
    extern f32 func_0038DBA0(f32,f32);
    extern s32 func_L07_003326D8(u8 *);
    extern s32 func_L07_00331FA0(u8 *);
    extern s32 func_L07_00331600(u8 *);
    extern void func_L07_00330AA0(u8 *);
    extern void func_L07_00335230(u8 *);
    extern void func_L07_00330F30(u8 *);
    extern s32 func_L01_00456250(u8 *);
    extern void func_L07_00330F98(s32);
    u8 *pvars;
    f32 distance, angle;
    s32 sector, index;
    if (!moby[0x20]) func_L07_0032F988(moby);
    func_L07_0032FDC8(moby);
    pvars=*(u8 **)(moby+0x68);
    switch(moby[0x20]) {
    case 1: break;
    case 2:
        if (D_L07_001DED50<1.0f) D_L07_001DED50+=0.09600000083446503f;
        else {
            D_L07_001DED50=1.0f;
            func_L01_0042B068(1,0);
            func_L07_003309A0(moby);
        }
        break;
    case 3:
        D_L07_001DED50-=0.09600000083446503f;
        if (D_L07_001DED50<=0.0f) {
            D_L07_001DED50=0;
            func_L01_00479280();func_L01_0047B420();func_L01_0047B990();
            func_L01_005003D0(0,1);
            func_L07_00330828(moby);
        }
        break;
    case 4:
        func_L07_003323F8(moby);func_L07_00332098(moby);func_L07_00331BB0(moby);func_L07_00331EE8(moby);
        func_L01_004450F0(moby,5,-1);
        break;
    case 5:
        if (++*(u16 *)(moby+0x96)>=31) { func_L07_00331288((s32)moby);*(u16 *)(moby+0x96)=0; }
        distance=func_L01_0040E548(D_001A4C60,moby+0x10);
        if (distance>576.0f && distance<615.0399780273438f) {
            u8 *hero=(u8 *)D_001A4C60-0x80;
            angle=func_0038D160(*(f32 *)(hero+0x80)-*(f32 *)(moby+0x10),*(f32 *)(hero+0x84)-*(f32 *)(moby+0x14));
            /* Near the arena's edge the hero's bearing is split into eight sectors; two opposite
               ones have no spawner. */
            sector=((s32)(func_L03_0032FB70(func_0038DAB8(angle,0.39269909262657166f))/0.39269909262657166f))>>1;
            if ((sector&3)!=2) {
                if (sector<7) index=sector-(sector>=3);
                else index=sector-2;
                if (func_L07_003B1578((void *)(D_L07_001DF41C+(*(s32 *)((s32)pvars+(index<<2))<<8)))) {
                    if(func_0038DBA0(angle,(f32)sector*0.785398006439209f)<0.12217304855585098f) D_001A7466[0]=*(u16 *)(pvars+0x7C);
                }
            }
        }
        if(func_L07_003326D8(moby)) break;
        if(func_L07_00331FA0(moby)) break;
        func_L01_004450F0(moby,6,-1);
        break;
    case 6:
        if (++*(u16 *)(moby+0x96)>=31) { func_L07_00331288((s32)moby);*(u16 *)(moby+0x96)=0; }
        if(func_L07_00331600(moby)) break;
        func_L01_004450F0(moby,7,-1);
        break;
    case 7:
        if(pvars[0x9F]<*(s16 *)(D_L07_002B0D40_0032F598+pvars[0x9E]*16)-1) {
            func_L07_00330AA0(moby);
            func_L01_004450F0(moby,4,-1);
        } else {
            if(!pvars[0xAA]) func_L07_00335230(moby);
            pvars[0xA8]=0;
            func_L07_00330F30(moby);
        }
        break;
    case 8:
        D_001A7404[0]=200.0f;
        if(func_L01_00456250(moby)) {
            func_L07_00330F98((s32)moby);
            func_L01_004450F0(moby,1,-1);
        }
        break;
    }
}
/* localdecomp:end func_L07_0032F598 */

/* localdecomp:start func_L07_0032F988 */
typedef struct {
    s32 spawners[7]; s32 groups[7]; s32 lone_enemies[3]; s32 obstacle_groups[3]; s32 item_machines[8];
    void *data; u8 gap74[0x4B]; u8 ammo_saved;
} V_0032F988;
extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458;
extern u8 D_L07_001DD104;
__asm__(".extern D_L07_001DD104, 1");
extern u8 D_001426E0[];
extern s32 D_00142848[];
extern s32 *func_L07_00333918(void *);
extern s32 *func_L07_00333B20(void *);
extern s32 *func_L07_00333B68(void *);
extern void func_L07_003328D0(s32);
extern void func_L07_00332BE0(u8 *);
extern void func_L01_004450F0(void *, s32, s32);
/* Initializes the challenge controller: links the enemies, obstacles and spawners in its groups
   to itself and raises their update and draw distances to 150, restores ammo left over from a
   weapon roulette round, puts back item 22's stashed ammo and enters state 1. */
void func_L07_0032F988(u8 *controller) {
    V_0032F988 *pvars = *(V_0032F988 **)(controller + 0x68);
    s32 i, k, j, m, d;
    for (i = 0; i < 7; i++) {
        if (i != 3 && i != 4) {
            u16 *member;
            for (member = D_L07_0021C020[pvars->groups[i]];
                 (pvars->groups[i] & 0xFF) != 0xFF && pvars->groups[i] <= D_L07_001DF458 && member &&
                 ((s16)member[-1] >= 0 || member == D_L07_0021C020[pvars->groups[i]]); member++) {
                u8 *moby = (u8 *)D_L07_001DF41C + ((*member & 0x7FFF) << 8);
                if (!moby) break;
                *(s16 *)(moby + 0x32) = 150;
                moby[0x30] = 150;
                *(u8 **)func_L07_00333918(moby) = controller;
                if (i == 2 || i == 5 || i == 6) moby[0x62] = 0;
            }
        }
    }
    for (k = 0; k < 3; k++) {
        u8 *moby = (u8 *)D_L07_001DF41C + (pvars->lone_enemies[k] << 8);
        *(s16 *)(moby + 0x32) = 150;
        moby[0x30] = 150;
        *(u8 **)func_L07_00333918(moby) = controller;
    }
    for (j = 0; j < 3; j++) {
        u16 *member;
        for (member = D_L07_0021C020[pvars->obstacle_groups[j]];
             (pvars->obstacle_groups[j] & 0xFF) != 0xFF && pvars->obstacle_groups[j] <= D_L07_001DF458 && member &&
             ((s16)member[-1] >= 0 || member == D_L07_0021C020[pvars->obstacle_groups[j]]); member++) {
            u8 *moby = (u8 *)D_L07_001DF41C + ((*member & 0x7FFF) << 8);
            if (!moby) break;
            *(s16 *)(moby + 0x32) = 150;
            moby[0x30] = 150;
            *(u8 **)func_L07_00333B20(moby) = controller;
        }
    }
    for (m = 0; m < 6; m++) {
        u8 *moby = (u8 *)D_L07_001DF41C + (pvars->spawners[m] << 8);
        *(s16 *)(moby + 0x32) = 150;
        moby[0x30] = 150;
        *(u8 **)func_L07_00333B68(moby) = controller;
    }
    {
        u8 *moby = (u8 *)D_L07_001DF41C + (pvars->spawners[6] << 8);
        *(s16 *)(moby + 0x32) = 150;
        moby[0x30] = 150;
        *(u8 **)func_L07_00333B68(moby) = controller;
    }
    for (d = 0; d < 8; d++) {
        u8 *moby = (u8 *)D_L07_001DF41C + (pvars->item_machines[d] << 8);
        *(s16 *)(moby + 0x32) = 150;
        moby[0x30] = 150;
    }
    if (D_L07_001DD104) {
        pvars->ammo_saved = 1;
        func_L07_003328D0((s32)controller);
        D_L07_001DD104 = 0;
    }
    if (D_001426E0[0xE3]) {
        s32 stashed = D_001426E0[0xE3];
        D_001426E0[0xE3] = 0;
        D_00142848[0] = stashed - 1;
    }
    pvars->data = 0;
    func_L07_00332BE0(controller);
    *(u16 *)(controller + 0x34) |= 1;
    func_L01_004450F0(controller, 1, -1);
}
/* localdecomp:end func_L07_0032F988 */

/* localdecomp:start func_L07_0032FDC8 */
typedef struct { u8 damage_allowed, f1, health_drain, weapon_roulette; s32 time_limit; s32 weapon; } Row_0032FDC8;
typedef struct {
    u8 pad[0x9E]; u8 challenge, round; u8 gapA0[4]; s16 time; u8 gapA6[2];
    u8 result, gapA9, boss_round, health_drained; f32 drain_progress; u8 roulette_current, gapB1; s16 saved_ammo, shots_left, timer;
    f32 blink_phase; s16 blink_frames; u8 new_rule_mask; u8 gapBF[0x1D]; u8 refund_left, refund_timer, highest_health, previous;
    s32 said_lines;
} V_0032FDC8;
typedef struct { s32 weapon; u8 count; u8 gap[3]; } Weapon_0032FDC8;
typedef struct {
    u8 pad[0x1200]; s32 active; u8 gap1204[0x24]; s32 weapon;
    u8 gap122C[0x1398]; s32 state; u8 gap25C8[0x25]; u8 no_firing;
    u8 gap25EE[0x262]; s32 health; u8 gap2854[0x75]; u8 locked, request;
} Hero_0032FDC8;
extern Weapon_0032FDC8 D_L07_002B0EB0[];
extern Hero_0032FDC8 D_001A4BE0_0032FDC8;
extern s32 D_00142668[];
extern s32 D_001427F0[];
extern u8 D_L07_001DD104;
__asm__(".extern D_L07_001DD104, 1");
extern s32 D_001D4C38;
extern s32 D_L07_001D7B20;
extern s32 D_L07_001DF518;
extern void func_L07_003303B0_0032FDC8(u8 *);
extern s32 func_L07_00333460(s32, s32);
extern void func_L07_00330F30(u8 *);
extern void func_003A52A0(s32, s32, u8 *);
extern void func_L07_003354A0(u8 *);
extern s32 func_0038CB00(void *);
extern s32 func_L07_003A2380_0032FDC8(s32, u8 *, s32, s32);
extern s32 func_00382468(s32);
extern void func_003E4D10_0032FDC8(s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern s32 func_0038DBD8(u32, u32, f32);
extern s32 func_L01_005170B8(s32, u32);
extern s32 func_L01_0040E020(u8 *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L07_00335558(u8 *);
extern s32 func_L07_00332958(u8 *);
extern void func_L07_003352B8(u8 *, s32);
extern void func_L01_0044CD60(s32);
extern s32 func_L07_003334A8(u8 *, s32);
extern void func_L07_003304C0(u8 *);
/* Applies the current objective's rules each frame while a round runs (states 4 to 7): the time
   limit, draining health, blinking the new rule icons, the gradual health refund, weapon
   roulette or a forced weapon, and the no-damage rule. A broken rule records why in pvars and
   ends the challenge. */
void func_L07_0032FDC8(u8 *controller) {
    V_0032FDC8 *pvars = *(V_0032FDC8 **)(controller + 0x68);
    Row_0032FDC8 *objective;
    func_L07_003303B0_0032FDC8(controller);
    if ((u32)(controller[0x20] - 4) >= 4) return;
    objective = (Row_0032FDC8 *)func_L07_00333460(pvars->challenge, pvars->round);
    /* Hero state 57 is death. */
    if (D_001A4BE0_0032FDC8.state == 57) {
        if (objective->weapon_roulette) D_L07_001DD104 = 1;
        func_L07_00330F30(controller);
    }
    if (D_001A4BE0_0032FDC8.state != 116) {
        if (pvars->time != -1) {
            if (pvars->time % 50 == 0) {
                if (pvars->time <= 500) func_003A52A0(3, 0, controller);
                func_L07_003354A0(controller);
            }
            if (func_0038CB00(&pvars->time)) {
                func_L07_003A2380_0032FDC8(44, controller, 0, 100);
                pvars->result = 1;
                func_L07_00330F30(controller);
            }
        }
        if (objective->health_drain) {
            pvars->drain_progress += 0.0060000005f;
            if (pvars->drain_progress >= 1.0f && D_001A4BE0_0032FDC8.health > 0) {
                s32 announced = 0;
                if (D_001A4BE0_0032FDC8.health <= (D_00142668[0] >> 2) && !(pvars->said_lines & 0x800)) {
                    func_L07_003A2380_0032FDC8(57, controller, 0, 100);
                    pvars->said_lines |= 0x800;
                    announced = 1;
                }
                if (!announced && !(pvars->said_lines & 0x400) && !func_00382468(8)) {
                    func_L07_003A2380_0032FDC8(56, controller, 0, 100);
                    pvars->said_lines |= 0x400;
                }
                D_001A4BE0_0032FDC8.health--;
                pvars->drain_progress -= 1.0f;
                pvars->health_drained++;
            }
            func_003E4D10_0032FDC8(3);
        }
        if (pvars->new_rule_mask) {
            s32 color, i;
            pvars->blink_phase = func_0038DAB8(pvars->blink_phase, 0.2513274252f);
            color = func_0038DBD8(0x8066CCFF, 0x80FFFFFF, (1.0f - func_0038D098(pvars->blink_phase)) * 0.5f);
            for (i = 0; i < 8; i++) {
                if ((pvars->new_rule_mask >> i) & 1) func_L01_005170B8(i + 0x150008, color);
            }
            if (func_0038CB00(&pvars->blink_frames)) pvars->new_rule_mask = 0;
        }
        if (pvars->refund_left && func_L01_0040E020(&pvars->refund_timer)) {
            if (D_001A4BE0_0032FDC8.health < D_00142668[0]) D_001A4BE0_0032FDC8.health++;
            pvars->refund_timer = 3;
            pvars->refund_left--;
            func_003E4D10_0032FDC8(30);
        }
    }
    if (objective->weapon_roulette) {
        s32 weapon, low_ammo_count, shots_left;
        s32 *item_ammo;
        Weapon_0032FDC8 *roulette_row;
        func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
        func_L07_00335558(controller);
        roulette_row = &D_L07_002B0EB0[pvars->roulette_current];
        weapon = roulette_row->weapon;
        item_ammo = &D_001427F0[weapon];
        if (pvars->saved_ammo < *item_ammo) {
            pvars->saved_ammo = *item_ammo;
        } else {
            pvars->shots_left -= pvars->saved_ammo - *item_ammo;
            /* Roulette ammo is free: the item's count is put back and the shots are taken from
               the round's quota. */
            *item_ammo = pvars->saved_ammo;
            low_ammo_count = roulette_row->count >> 3;
            shots_left = pvars->shots_left;
            if ((low_ammo_count && shots_left == low_ammo_count) || (!low_ammo_count && shots_left == 1)) {
                if (!(pvars->said_lines & 0x8000) && !func_00382468(4)) {
                    func_L07_003A2380_0032FDC8(49, controller, 0, 100);
                    pvars->said_lines |= 0x10000;
                }
                pvars->said_lines |= 0x8000;
            }
            if (pvars->shots_left <= 0) {
                pvars->timer++;
                D_001A4BE0_0032FDC8.no_firing = 1;
                if (pvars->timer > 25) {
                    weapon = func_L07_00332958(controller);
                    D_001A4BE0_0032FDC8.no_firing = 0;
                    func_L07_003352B8(controller, weapon);
                }
            } else {
                pvars->timer = 0;
            }
        }
        if (!D_001A4BE0_0032FDC8.active || D_001A4BE0_0032FDC8.weapon != weapon) {
            D_001A4BE0_0032FDC8.locked = 0;
            D_001A4BE0_0032FDC8.request = 1;
            func_L01_0044CD60(weapon);
        } else {
            D_001A4BE0_0032FDC8.locked = 1;
        }
    } else if (objective->weapon != -1) {
        func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
        if (!D_001A4BE0_0032FDC8.active || D_001A4BE0_0032FDC8.weapon != objective->weapon) {
            D_001A4BE0_0032FDC8.locked = 0;
            func_L01_0044CD60(objective->weapon);
        } else {
            D_001A4BE0_0032FDC8.locked = 1;
        }
        if (func_L07_003334A8(controller, objective->weapon)) {
            pvars->result = 2;
            func_L07_00330F30(controller);
        }
    } else {
        D_001A4BE0_0032FDC8.locked = 0;
    }
    if (!objective->damage_allowed) {
        if (pvars->highest_health < D_001A4BE0_0032FDC8.health) pvars->highest_health = D_001A4BE0_0032FDC8.health;
        if (D_001A4BE0_0032FDC8.health < pvars->highest_health) {
            pvars->result = 3;
            func_L07_00330F30(controller);
        }
    }
    func_L07_003304C0(controller);
    D_L07_001D7B20 = pvars->challenge + 10;
    D_L07_001DF518 = D_001D4C38;
}
/* localdecomp:end func_L07_0032FDC8 */

/* localdecomp:start func_L07_003303B0 */
typedef struct {
    u8 pad0[4];
    u8 *f4;
    u8 pad1[8];
} T_003303B0;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 fA;
    u8 pad1[1];
} E_003303B0;

typedef struct {
    float x;
    float y;
    float z;
} F_003303B0;

typedef struct {
    u8 pad0[0x70];
    F_003303B0 *camera_volume;
    u8 pad1[0x2A];
    u8 challenge;
    u8 round;
} V_003303B0;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x47];
    V_003303B0 *f68;
} O_003303B0;

extern T_003303B0 D_L07_002B0D40[];
extern void *func_L01_003F2A50(s32, s32);
extern void func_L01_003F2AF8(s32, void *);

/* Keeps a camera volume while the controller is in state 2 or higher, with settings that depend
   on whether the round's record has either of two bosses, and frees it in earlier states. */
void func_L07_003303B0(O_003303B0 *controller) {
    V_003303B0 *pvars;
    E_003303B0 *wave;

    pvars = controller->f68;
    if (controller->f20 >= 2) {
        if (pvars->camera_volume == 0) {
            pvars->camera_volume = func_L01_003F2A50(0, 5);
        } else {
            wave = (E_003303B0 *)(D_L07_002B0D40[pvars->challenge].f4 + pvars->round * 12);
            if (wave->f9 != 0) {
                pvars->camera_volume->x = 8.0f;
                pvars->camera_volume->y = 4.0f;
                pvars->camera_volume->z = 3.0f;
            } else if (wave->fA != 0) {
                pvars->camera_volume->x = 8.0f;
                pvars->camera_volume->y = 6.0f;
                pvars->camera_volume->z = 3.0f;
            } else {
                pvars->camera_volume->x = 8.0f;
                pvars->camera_volume->y = 4.0f;
                pvars->camera_volume->z = 1.0f;
            }
        }
    } else {
        if (pvars->camera_volume != 0) {
            func_L01_003F2AF8(0, pvars->camera_volume);
            pvars->camera_volume = 0;
        }
    }
}
/* localdecomp:end func_L07_003303B0 */

/* localdecomp:start func_L07_003304C0 */
extern u8 D_001A4BE0[];
extern s32 D_001D545C_sda;
extern u8 D_0014275B[];
extern f32 D_001DA970_sda;
extern f32 D_L07_002F3450[];
typedef struct {
    u8 pad[0xC0];
    f32 damage_since_line, recent_damage;
    s32 kills_since_line;
    f32 recent_kills;
    s16 big_total_cooldown,damage_cooldown,streak_cooldown,hurt_cooldown,idle_cooldown;
    u8 pda[5];
    u8 previous_health;
} State_003304C0;
typedef struct { u8 pad[0x25C4]; s32 state; u8 p[0x2850-0x25C8]; s32 health; } Hero_003304C0;
/* Drives the announcer during a round: comments on kill streaks, heavy damage and many kills
   since the last comment, reacts when the hero loses health and fills long silences. Each kind
   of line has its own cooldown of 2000 to 3000 frames, and the recent kill and damage totals
   decay each frame. */
void func_L07_003304C0(u8 *controller) {
    extern s32 func_L07_003C1AF8(void);
    extern f32 func_L07_003C1B40(s32);
    extern s32 func_L01_0041A4F0(void);
    extern void func_L07_00334B68(void *);
    extern void func_L07_00334BA8(void *);
    extern void func_L07_00334BE8(void *);
    extern void func_L07_00334C28(void *);
    extern s32 func_L07_00334EC0(void *);
    extern s32 func_L07_003A24C8(void);
    extern s32 func_00382468(s32);
    extern s32 func_0038CB00(void *);
    State_003304C0 *pvars = *(State_003304C0 **)(controller + 0x68);
    f32 difficulty_scale;
    if ((u32)(controller[0x20]-4) >= 4) return;
    if ((*(Hero_003304C0 *)D_001A4BE0).state == 116) return;
    difficulty_scale=func_L07_003C1B40(func_L07_003C1AF8());
    if (func_L01_0041A4F0()) {
        f32 level_scale;
        if (D_001D545C_sda == 7 && D_0014275B[0]) level_scale=D_001DA970_sda;
        else level_scale=D_L07_002F3450[D_001D545C_sda];
        difficulty_scale*=level_scale;
    }
    if (!pvars->streak_cooldown && pvars->recent_kills > 3.0f) {
        func_L07_00334B68(controller);
        pvars->streak_cooldown=func_00382468(1000)+2000;
        pvars->recent_kills=0.0f;
    }
    if (!pvars->damage_cooldown && pvars->recent_damage > difficulty_scale*20.0f) {
        func_L07_00334BA8(controller);
        pvars->damage_cooldown=func_00382468(1000)+2000;
        pvars->recent_damage=0.0f;
    }
    if (!pvars->big_total_cooldown && ((f32)pvars->kills_since_line > 10.0f || pvars->damage_since_line > difficulty_scale*40.0f)) {
        func_L07_00334BE8(controller);
        pvars->big_total_cooldown=func_00382468(1000)+2000;
        pvars->kills_since_line=0;
        pvars->damage_since_line=0.0f;
    }
    {
        s32 hurt = (*(Hero_003304C0 *)D_001A4BE0).health < pvars->previous_health;
        pvars->previous_health=(u8)(*(Hero_003304C0 *)D_001A4BE0).health;
        if (!pvars->hurt_cooldown && hurt) {
            func_L07_00334C28(controller);
            pvars->hurt_cooldown=func_00382468(1000)+2000;
        }
    }
    if (!pvars->idle_cooldown && func_L07_003A24C8() >= 750 && func_L07_00334EC0(controller)) {
        pvars->idle_cooldown=func_00382468(1000)+2000;
    }
    pvars->recent_kills *= 0.88f;
    pvars->recent_damage *= 0.88f;
    func_0038CB00(&pvars->streak_cooldown);
    func_0038CB00(&pvars->damage_cooldown);
    func_0038CB00(&pvars->big_total_cooldown);
    func_0038CB00(&pvars->hurt_cooldown);
    func_0038CB00(&pvars->idle_cooldown);
}
/* localdecomp:end func_L07_003304C0 */

/* localdecomp:start func_L07_00330748 */
extern u8 D_001A4BE0[];
extern s32 D_00142668[];
extern void func_L07_00331890(void *);
extern s32 func_L07_003338C0(s32, s32);
extern s32 func_00382468(s32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Starts a challenge: sets round 0, resets the arena, refills the hero's health, clears the kill
   and damage counters, keeps only the record of which opening idle lines have been said and puts
   the controller in state 2. */
void func_L07_00330748(u8 *controller, s32 challenge) {
    u8 *pvars;
    u8 *hero;

    pvars = *(u8 **)(controller + 0x68);
    pvars[0x9F] = 0;
    pvars[0x9E] = challenge;
    func_L07_00331890(controller);
    pvars[0xA8] = 4;
    pvars[0xAA] = func_L07_003338C0(pvars[0x9E], pvars[0x9F]);
    hero = D_001A4BE0;
    *(s32 *)(hero + 0x2850) = D_00142668[0];
    pvars[0xDE] = hero[0x2850];
    pvars[0xDF] = hero[0x2850];
    *(s32 *)(pvars + 0xC0) = 0;
    *(s32 *)(pvars + 0xC4) = 0;
    *(s32 *)(pvars + 0xC8) = 0;
    *(s32 *)(pvars + 0xCC) = 0;
    *(s16 *)(pvars + 0xD4) = 0;
    *(s16 *)(pvars + 0xD2) = 0;
    *(s16 *)(pvars + 0xD0) = 0;
    *(s16 *)(pvars + 0xD6) = 0;
    *(s16 *)(pvars + 0xD8) = func_00382468(0x3E8) + 0x7D0;
    if (*(s32 *)(pvars + 0xE0) & 1) {
        *(s32 *)(pvars + 0xE0) = 3;
    } else {
        *(s32 *)(pvars + 0xE0) = 0;
    }
    func_L01_00456230(controller, 0);
    func_L01_004450F0(controller, 2, -1);
}
/* localdecomp:end func_L07_00330748 */

/* localdecomp:start func_L07_00330828 */
typedef struct {
    u8 pad0[0x84];
    u16 f84;
    u8 pad1[0x8A - 0x86];
    u16 f8A;
    u8 pad2[0xF0 - 0x8C];
} G_00330828;

extern void func_L07_00335448(u8 *);
extern s32 func_L07_00333460(s32, s32);
extern void func_L07_00330AA0(u8 *);
extern void func_L07_00332928(u8 *);
extern s32 func_L07_00332958(u8 *);
extern void func_L07_00334968(u8 *, s32);
extern void func_L01_0044CD60(s32);
extern void func_003A52A0(s32, s32, u8 *);
extern void func_L01_004450F0(void *, s32, s32);

extern G_00330828 D_L07_002C72C0[];
extern u8 D_001425C0[];
extern s32 D_001427F0[];

/* Begins play after the introduction: creates the challenge HUD, sets up round 0, requests and
   refills a forced weapon (or shuffles the weapon order for roulette and per-round rules), plays
   the opening sounds and enters state 4. */
void func_L07_00330828(u8 *controller) {
    s32 use_roulette = 0;
    u8 *pvars = *(u8 **)(controller + 0x68);
    u8 *objective;
    G_00330828 *weapon_row;

    func_L07_00335448(controller);
    objective = (u8 *)func_L07_00333460(pvars[0x9E], -1);
    if (objective == 0) {
        use_roulette = 1;
        objective = (u8 *)func_L07_00333460(pvars[0x9E], pvars[0x9F]);
        pvars[0x9F] = 0xFF;
        func_L07_00330AA0(controller);
    } else {
        pvars[0x9F] = 0xFF;
        func_L07_00330AA0(controller);
    }
    if (objective[3] != 0) {
        use_roulette = 1;
    } else {
        if (*(s32 *)(objective + 8) != -1) {
            func_L01_0044CD60(*(s32 *)(objective + 8));
            weapon_row = &D_L07_002C72C0[D_001425C0[*(s32 *)(objective + 8)]];
            if (weapon_row->f84 != 0)
                D_001427F0[*(s32 *)(objective + 8)] = weapon_row->f8A;
        }
    }
    if (use_roulette) {
        func_L07_00332928(controller);
        func_L07_00334968(pvars + 0x80, 0x10);
        pvars[0xB1] = 0xFF;
        func_L07_00332958(controller);
        func_L07_00332958(controller);
    }
    func_003A52A0(0, 4, controller);
    func_003A52A0(1, 4, controller);
    func_003A52A0(2, 4, controller);
    func_L01_004450F0(controller, 4, -1);
}
/* localdecomp:end func_L07_00330828 */

/* localdecomp:start func_L07_003309A0 */
extern u8 *D_L07_001DF500;
extern s32 D_001A5E08[];
extern s32 func_L07_00333460(s32, s32);
extern s32 func_L07_003349E8(s32);
extern void func_L07_00334A20(s32);
extern void func_L07_00334FB0(u8 *);
extern void func_L07_003350F0(u8 *);
extern void func_L07_00330828(u8 *);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00479280(void);
extern s32 func_L01_0047B420(void);
extern void func_L01_0047B990(void);
extern void func_L02_003C5DC0(s32);
extern void func_L01_003EC9E0(s32);

/* Set up while the screen is faded: teleports the hero to the challenge's starting cuboid and
   announces the rules. On a boss challenge or one already seen it enters state 3; otherwise it
   marks it seen, begins play and starts the path camera flythrough. */
void func_L07_003309A0(u8 *controller) {
    u8 *pvars = *(u8 **)(controller + 0x68);
    u8 *cuboid;
    s32 *objective;

    cuboid = D_L07_001DF500 + (*(s32 *)(pvars + 0xA0) << 7);
    func_L01_004F50C8(cuboid + 0x30, cuboid + 0x70, 0x74, 1);
    objective = (s32 *)func_L07_00333460(pvars[0x9E], pvars[0x9F]);
    if (objective[2] != -1 && D_001A5E08[0] != objective[2]) {
        func_L01_0044CD60(9);
    }
    if (pvars[0xAA] != 0 || func_L07_003349E8(pvars[0x9E]) != 0) {
        func_L07_00334FB0(controller);
        func_L01_004450F0(controller, 3, -1);
    } else {
        func_L07_003350F0(controller);
        func_L01_00479280();
        func_L01_0047B420();
        func_L01_0047B990();
        func_L07_00334A20(pvars[0x9E]);
        func_L07_00330828(controller);
        func_L02_003C5DC0(*(s32 *)(pvars + 0x74));
        func_L01_003EC9E0(*(s32 *)(pvars + 0x74));
    }
}
/* localdecomp:end func_L07_003309A0 */

/* localdecomp:start func_L07_00330AA0 */
extern u8 D_001427C3[];
extern u8 D_00142CB6[];
__asm__(".extern D_L07_001DCE78, 4");
extern s32 D_L07_001DCE78;
/* Advances to the next round. When the challenge has per-round rules, or at the first round, it
   builds the new rule icons (time limit, no damage, forced weapon, health drain, roulette),
   marks the changed ones to blink and announces them. It also starts or ends health draining and
   roulette, sets the enemy group token limits and picks the music. */
void func_L07_00330AA0(u8 *controller) {
    extern s32 func_L01_005170B8(s32, u32);
    extern s32 func_L07_00333460(s32, s32);
    extern void func_L01_00451F60(s32, s32, s32);
    extern s32 func_L01_00517190(s32, s32);
    extern void func_L01_004C94B0(void);
    extern void func_003E4D10(s32, s32);
    extern void func_L07_00332848(u8 *);
    extern void func_L07_003328D0(s32);
    extern void func_L07_003A2380(s32, u8 *, s32, s32);
    extern s32 func_00382468(s32);
    extern void func_L03_003AF098(s32);
    extern void func_L07_003318D8(u8 *);
    extern s32 func_L07_003338C0(s32, s32);
    extern void func_L07_00332230(u8 *, s32);
    extern void func_L01_0045F1E8(s32, s32);
    extern void func_L07_003354A0(u8 *);
    u8 *pvars = *(u8 **)(controller + 0x68);
    u8 *previous;
    u8 *objective;
    s32 rule_count;
    s32 i;
    s16 *token_limits;
    u16 *src;
    if (D_L07_002B0D40[pvars[0x9E]].pad1[4] || pvars[0x9F] == 255) {
        pvars[0xBE] = 0;
        i = 0;
        token_limits = (s16 *)(pvars + 0x90);
        for (; i < 8; i++) func_L01_005170B8(0x150008 + i, 0x8066CCFF);
        rule_count = 0;
        *(s32 *)(pvars + 0xB8) = 0;
        previous = 0;
        if (pvars[0x9F] != 255) previous = (u8 *)func_L07_00333460(pvars[0x9E], pvars[0x9F]);
        pvars[0x9F]++;
        objective = (u8 *)func_L07_00333460(pvars[0x9E], pvars[0x9F]);
        *(s16 *)(pvars + 0xA4) = -1;
        if (*(s32 *)(objective + 4) != -1) *(s16 *)(pvars + 0xA4) = (*(s32 *)(objective + 4) * 5 + 2) / 6;
        if (*(s16 *)(pvars + 0xA4) != -1) {
            func_L01_00451F60(0x125E, -1, 0);
            rule_count = 1;
            func_L01_00517190(0x150008, 0xEC5A);
            pvars[0xBE] |= 1;
        }
        if (objective[0] == 0) {
            if (D_001427F0[22]) {
                D_001427C3[0] = ((u8 *)D_001427F0)[0x58] + 1;
                D_001427F0[22] = 0;
            }
            func_L01_004C94B0();
            func_L01_00517190(0x150008 + rule_count, 0xEC56);
            if (previous == 0 || previous[0] != 0) pvars[0xBE] |= 1 << rule_count;
            rule_count++;
        }
        if (*(s32 *)(objective + 8) != -1) {
            if (D_00142CB6[0]) {
                if (D_001427F0[22]) {
                    D_001427C3[0] = ((u8 *)D_001427F0)[0x58] + 1;
                    D_001427F0[22] = 0;
                }
                func_L01_004C94B0();
            }
            func_L01_00517190(0x150008 + rule_count, 0xEC58);
            if (previous == 0 || *(s32 *)(previous + 8) != *(s32 *)(objective + 8)) pvars[0xBE] |= 1 << rule_count;
            rule_count++;
        }
        if (objective[2]) {
            func_L01_00517190(0x150008 + rule_count, 0xEC57);
            if (previous == 0 || previous[2] == 0) {
                pvars[0xAB] = 0;
                *(s32 *)(pvars + 0xAC) = 0;
                func_L01_00451F60(0x125F, -1, 0);
                pvars[0xBE] |= 1 << rule_count;
            }
            rule_count++;
        }
        if (previous != 0 && previous[2] != 0 && objective[2] == 0) {
            s32 refund = pvars[0xDC];
            s32 drained = pvars[0xAB];
            pvars[0xDD] = 3;
            pvars[0xDC] = refund + drained;
            func_003E4D10(30, drained);
        }
        if (objective[3]) {
            if (previous == 0 || previous[3] == 0) {
                {
                    u8 *hero = D_001A4BE0;
                    if (*(s32 *)(hero + 0x234) >= 3) *(s32 *)(hero + 0x234) = 2;
                }
                func_L07_00332848(controller);
                func_L01_00451F60(0x1260, -1, 0);
            }
        } else func_L07_003328D0((s32)controller);
        if (pvars[0xBE]) *(s16 *)(pvars + 0xBC) = 200;
        if (pvars[0x9F]) {
            if (pvars[0xBE]) func_L07_003A2380(59, controller, 0, 100);
            else if (func_00382468(15) == 0) func_L07_003A2380(42, controller, 0, 100);
        }
        func_L03_003AF098(rule_count);
    } else {
        pvars[0x9F]++;
        if (func_00382468(15) == 0) func_L07_003A2380(42, controller, 0, 100);
    }
    token_limits = (s16 *)(pvars + 0x90);
    func_L07_003318D8(controller);
    pvars[0xAA] = func_L07_003338C0(pvars[0x9E], pvars[0x9F]);
    if (pvars[0xAA]) {
        {
                    u8 *hero = D_001A4BE0;
                    if (*(s32 *)(hero + 0x234) >= 3) *(s32 *)(hero + 0x234) = 2;
                }
        func_L07_00332230(controller, 1);
        func_L01_0045F1E8(*(s32 *)(pvars + 0xE8), -1);
    } else func_L01_0045F1E8(*(s32 *)(pvars + 0xE4), -1);
    {
        s32 j;
        for (j = 0; j < 7; j++) token_limits[j] = ((u16 *)&D_L07_001DCE78)[j * 2];
    }
    func_L07_003354A0(controller);
}
/* localdecomp:end func_L07_00330AA0 */

/* localdecomp:start func_L07_00330F30 */
extern u8 D_001426E0[];
extern u8 D_001A74A9[];
extern s32 D_00142848[];
extern void func_L01_004126C8(void);
extern void func_L01_004450F0(void *, s32, s32);
/* Ends the challenge: unlocks the weapon, restores item 22's stashed ammo, sets D_L01_001D64FA
   and puts the controller in state 8. */
void func_L07_00330F30(u8 *controller) {
    D_001A74A9[0] = 0;
    if (D_001426E0[0xE3] != 0) {
        D_00142848[0] = D_001426E0[0xE3] - 1;
        D_001426E0[0xE3] = 0;
    }
    func_L01_004126C8();
    func_L01_004450F0(controller, 8, -1);
}
/* localdecomp:end func_L07_00330F30 */

/* localdecomp:start func_L07_00330F98 */
extern void func_L07_003328D0(s32);
extern void func_L01_004AA760(s32, s32);
extern void func_L01_004596E8(s32, void (*)(void));
extern void func_L07_003332B8(void);
extern s32 D_L07_001D7B20;

/* Cleans up after a challenge: restores roulette ammo, stops the arena's class sounds, removes
   weapon devices and leftover attack mobys and resets the arena. */
void func_L07_00330F98(s32 controller) {
    void (*fallback)(void);

    func_L07_003328D0(controller);
    func_L01_004AA760(0, controller);
    func_L01_004AA760(1, controller);
    func_L01_004AA760(2, controller);
    fallback = func_L07_003332B8;
    D_L07_001D7B20 = -1;
    func_L01_004596E8(0, fallback);
    func_L07_00331890(controller);
}
/* localdecomp:end func_L07_00330F98 */

/* localdecomp:start func_L07_00331008 */
typedef struct {
    u8 p00[0x1C];
    u8 f1C;
    u8 f1D;
} S_00331008;

typedef struct {
    s16 arr[1];
} T_00331008;

extern s32 *func_L07_00333918(void *);
extern void func_L07_003310E8(u8 *, void *);
extern s32 D_001A71A4[];

/* Tries to give a member an attack token from its group's count (-1 is unlimited). Returns 1 if
   it holds one or is in token state 3, 0 if none is left. While the hero is in state 0x74 it
   takes the token back instead and returns 0. */
s32 func_L07_00331008(u8 *controller, void *member) {
    S_00331008 *block;
    T_00331008 *limits;
    s32 pvars;
    s16 tokens;

    pvars = *(s32 *)(controller + 0x68);
    block = (S_00331008 *)func_L07_00333918(member);
    if (block->f1C == 3) {
        return 1;
    }
    if (D_001A71A4[0] == 0x74) {
        if (block->f1C == 1) {
            func_L07_003310E8(controller, member);
        }
        return 0;
    }
    if (block->f1C == 1) {
        return 1;
    }
    limits = (T_00331008 *)(pvars + 0x90);
    tokens = limits->arr[block->f1D];
    if (tokens == -1) {
        block->f1C = 1;
        return 1;
    }
    if (tokens > 0) {
        block->f1C = 1;
        limits->arr[block->f1D] -= 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_00331008 */

/* localdecomp:start func_L07_003310E8 */
extern s32 *func_L07_00333918(void *);

/* Takes back a member's attack token, returning it to the group's count if it held one, and
   clears its token state. */
void func_L07_003310E8(u8 *controller, void *member) {
    s32 *block = func_L07_00333918(member);

    if (*(u8 *)((u8 *)block + 0x1C) == 1) {
        s16 *limits = (s16 *)(*(s32 *)(controller + 0x68) + 0x90);
        s16 *tokens = limits + *(u8 *)((u8 *)block + 0x1D);

        if (*tokens != -1) {
            *tokens += 1;
        }
    }
    *(u8 *)((u8 *)block + 0x1C) = 0;
}
/* localdecomp:end func_L07_003310E8 */

/* localdecomp:start func_L07_00331158 */
extern s32 *func_L07_00333918(void *);
extern void func_L07_003310E8(u8 *, void *);
extern u8 *func_L01_00449020(u8 *);
extern u8 *func_00382348(u8 *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L07_00333310(void *, u8 *, u8 *, s32, u8);

/* Per-frame targeting of an arena enemy: updates infection and, from moby state 5 on, puts it on
   the enemy roster and retargets it, with token state 3 and another team while infected. Below
   state 5 it gives up its token and target. */
void func_L07_00331158(u8 *moby) {
    u8 *target_info;
    u8 *damage;
    u8 *block;

    target_info = func_L01_00449020(moby);
    damage = func_00382348(moby);
    block = (u8 *)func_L07_00333918(moby);
    func_L01_00452860(moby, damage, 0);
    if (moby[0x20] < 5) {
        if (block[0x1C] == 1) {
            func_L07_003310E8(*(u8 **)block, moby);
        }
        block[0x1C] = 0;
        *(s16 *)(target_info + 0x14) = 0;
    } else {
        if (damage[0x2F] != 0) {
            u8 had_token = 0;

            if (block[0x1C] == 1) {
                had_token = 1;
                func_L07_003310E8(*(u8 **)block, moby);
            }
            block[0x1C] = 3;
            func_L01_00456BD0(moby, 5);
            func_L07_00333310(moby, target_info, block, 3, had_token);
        } else {
            if (block[0x1C] != 1) {
                block[0x1C] = 2;
            }
            func_L01_00456BD0(moby, 3);
            func_L07_00333310(moby, target_info, block, 1, 0);
        }
    }
}
/* localdecomp:end func_L07_00331158 */

/* localdecomp:start func_L07_00331288 */
extern void func_L07_003312E8(s32, s32);

/* Shares out attack tokens for enemy groups 0, 1, 2 and 5. */
void func_L07_00331288(s32 controller)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (i < 3 || i > 4) {
            func_L07_003312E8(controller, i);
        }
    }
}
/* localdecomp:end func_L07_00331288 */

/* localdecomp:start func_L07_003312E8 */
typedef struct { u8 pad[0x1C]; s32 groups[7]; u8 gap[0x58]; s16 limits[7]; } V_3312E8;
extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458;
extern u8 *D_L07_001DF41C_003312E8;
extern u8 D_001A4C60_003312E8[];
extern s32 *func_L07_00333918(void *);
extern void func_L07_003310E8(u8 *, void *);
extern s32 func_L07_00331008(u8 *, void *);
extern f32 func_0038CF38(void *, void *);
/* Hands attack tokens of one enemy group to the member nearest the hero that is in moby state 6
   or higher, taking the token from the farthest holder when none is free. */
void func_L07_003312E8(s32 controller, s32 group) {
    V_3312E8 *pvars = *(V_3312E8 **)((u8 *)controller + 0x68);
    s32 limited = 0;
    s32 none_free = 1;
    u8 *farthest_holder = 0, *nearest = 0;
    f32 farthest_distance = -1.0f, nearest_distance = 10000000.0f;
    u16 *p;
    if (pvars->limits[group] != -1) limited = none_free;
    if (pvars->limits[group] > 0) none_free = 0;
    for (p = D_L07_0021C020[pvars->groups[group]];
         (pvars->groups[group] & 255) != 255 && pvars->groups[group] <= D_L07_001DF458 && p;
         p++) {
        u8 *moby;
        u8 *block;
        f32 distance;
        if (((s16 *)p)[-1] < 0 && p != D_L07_0021C020[pvars->groups[group]]) break;
        moby = D_L07_001DF41C_003312E8 + ((*p & 0x7FFF) << 8);
        if (!moby) break;
        block = (u8 *)func_L07_00333918(moby);
        if (moby[0x20] >= 6 && block[0x1D] == group && limited) {
            s32 state = block[0x1C];
            if (state == 3) continue;
            distance = func_0038CF38(moby + 0x10, D_001A4C60_003312E8);
            if (distance < nearest_distance) { nearest = moby; nearest_distance = distance; }
            if (none_free && block[0x1C] == 1 && distance > farthest_distance) {
                farthest_holder = moby; farthest_distance = distance;
            }
        }
    }
    if (nearest && ((u8 *)func_L07_00333918(nearest))[0x1C] != 1) {
        if (farthest_holder) func_L07_003310E8((u8 *)controller, farthest_holder);
        func_L07_00331008((u8 *)controller, nearest);
    }
}
/* localdecomp:end func_L07_003312E8 */
