#include "common.h"

typedef struct S_L07_00331EE8 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_L07_00331EE8;

/* localdecomp:start func_L07_003315B0 */
extern int *func_L07_00333918(void *);
extern void func_L01_004443E8(void *, int, int);
extern s32 func_L07_00333D40(void *, void *);
/* Kills an arena enemy with moby_killed (no hit flags, up to 3 bolt coins), then runs the
   removal callback in its group block. */
void func_L07_003315B0(void *moby) {
    int *block = func_L07_00333918(moby);
    func_L01_004443E8(moby, 0, 3);
    func_L07_00333D40((void *)block[2], moby);
}
/* localdecomp:end func_L07_003315B0 */

/* localdecomp:start func_L07_00331600 */
#include "vu0.h"
typedef struct { u8 pad[0x1C]; s32 groups[7]; s32 single[3]; } Vars_00331600;
extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458;
extern u8 *D_L07_001DF41C;
/* Returns 1 while any arena enemy is still alive. A live enemy more than 40 above or below the
   controller, or about 56.5 units away across the ground, is killed as a stray. */
s32 func_L07_00331600(u8 *controller) {
    extern void func_L07_003315B0(void *a);
    extern f32 func_L01_0040E570(void *, void *);
    Vars_00331600 *pvars = *(Vars_00331600 **)(controller + 0x68);
    s32 any_alive = 0;
    s32 i;

    for (i = 0; i < 7;) {
        s32 next = i + 1;
        if ((u32)(i - 3) >= 2) {
            u16 *p = D_L07_0021C020[pvars->groups[i]];
            while ((pvars->groups[i] & 0xFF) != 0xFF && pvars->groups[i] <= D_L07_001DF458 && p) {
                u8 *moby;
                if ((s16)p[-1] < 0 && p != D_L07_0021C020[pvars->groups[i]]) break;
                moby = D_L07_001DF41C + ((*p & 0x7FFF) << 8);
                if (moby == 0) break;
                if (moby[0x20] != 1) {
                    any_alive = 1;
                    if (fabs_asm(*(f32 *)(controller + 0x18) - *(f32 *)(moby + 0x18)) > 40.0f ||
                        func_L01_0040E570(controller + 0x10, moby + 0x10) > 3192.25f) {
                        func_L07_003315B0(moby);
                    }
                }
                p++;
            }
        }
        i = next;
    }
    { s32 one = 1;
    s32 *lone_enemy = pvars->single;
    s32 count;
    count = 2;
    do {
        u8 *moby = D_L07_001DF41C + (*lone_enemy << 8);
        if (moby[0x20] != one) {
            any_alive = 1;
            if (fabs_asm(*(f32 *)(controller + 0x18) - *(f32 *)(moby + 0x18)) > 40.0f ||
                func_L01_0040E570(controller + 0x10, moby + 0x10) > 3192.25f) {
                func_L07_003315B0(moby);
            }
        }
        lone_enemy++;
    } while (--count >= 0);
    }
    return any_alive;
}
/* localdecomp:end func_L07_00331600 */

/* localdecomp:start func_L07_00331890 */
void func_L03_0032ED88(s32);
void func_L07_003318D8(s32);
void func_L07_00331908();
void func_L07_00331B10(s32);
void func_L07_00332298(s32);

/* Resets the arena: removes its enemies, resets the spawners and obstacles and clears the two
   tracked-moby slots. */
void func_L07_00331890(s32 controller) {
    func_L07_00331908();
    func_L07_00331B10(controller);
    func_L03_0032ED88(controller);
    func_L07_00332298(controller);
    func_L07_003318D8(controller);
}
/* localdecomp:end func_L07_00331890 */

/* localdecomp:start func_L07_003318D8 */
extern s32 D_L07_001DF600;

/* Clears the two tracked-moby slots at D_L07_001DF600 and their count in pvars. */
void func_L07_003318D8(s32 controller) {
    u8 *pvars = *(u8 **)((u8 *)controller + 0x68);
    s32 *slot = &D_L07_001DF600;
    s32 i;

    for (i = 1; i >= 0; i--) {
        if (*slot) {
            *slot = 0;
        }
        slot++;
    }
    pvars[0xA9] = 0;
}
/* localdecomp:end func_L07_003318D8 */

/* localdecomp:start func_L07_00331908 */
extern void func_L07_003319C8(void *, s32);
extern int *func_L07_00333918(void *);
extern s32 func_L07_00333D40(void *, void *);
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");

/* Removes every arena enemy: each enemy group, then the three lone enemies in moby state 2 or
   higher. */
void func_L07_00331908(u8 *controller) {
    s32 i;
    s32 k;
    s32 *lone_enemy;
    u8 *moby;
    u8 *pvars;

    pvars = *(u8 **)(controller + 0x68);
    for (i = 0; i < 7; i++) {
        if ((u32)(i - 3) >= 2) {
            func_L07_003319C8(controller, i);
        }
    }
    lone_enemy = (s32 *)(pvars + 0x38);
    for (k = 2; k >= 0; k--) {
        moby = D_L07_001DF41C + (*lone_enemy++ << 8);
        if (moby[0x20] >= 2) {
            func_L07_00333D40((void *)func_L07_00333918(moby)[2], moby);
        }
    }
}
/* localdecomp:end func_L07_00331908 */

/* localdecomp:start func_L07_003319C8 */
typedef struct {
    u8 pad0[0x1C];
    s32 ids[7];
} Grp_003319C8;

/* localdecomp:start func_L07_003319C8 */
extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458;
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern int *func_L07_00333918(void *);
extern s32 func_L07_00333D40(void *, void *);

/* Runs the removal callback of every member, in moby state 2 or higher, of the controller's
   enemy group i. */
void func_L07_003319C8(void *controller, s32 group) {
    Grp_003319C8 *pvars = *(Grp_003319C8 **)((u8 *)controller + 0x68);
    u16 *member;
    u8 *moby;

    member = D_L07_0021C020[pvars->ids[group]];
    while ((pvars->ids[group] & 0xFF) != 0xFF && pvars->ids[group] <= D_L07_001DF458 && member != 0) {
        if ((s16)member[-1] < 0 && member != D_L07_0021C020[pvars->ids[group]]) {
            break;
        }
        moby = D_L07_001DF41C + ((*member & 0x7FFF) << 8);
        if (moby == 0) {
            break;
        }
        if (moby[0x20] >= 2) {
            func_L07_00333D40((void *)func_L07_00333918(moby)[2], moby);
        }
        member++;
    }
}
/* localdecomp:end func_L07_003319C8 */
/* localdecomp:end func_L07_003319C8 */

/* localdecomp:start func_L07_00331B10 */
extern s32 func_L07_00333B68(void *);
extern s32 func_L07_00333D40(void *, void *);
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");

/* Runs the reset callback of all seven enemy spawners. */
void func_L07_00331B10(s32 controller) {
    s32 *pvars = *(s32 **)(controller + 0x68);
    s32 *spawner = pvars;
    u8 *moby;
    s32 k;

    for (k = 5; k >= 0; k--) {
        moby = D_L07_001DF41C;
        moby += *spawner++ << 8;
        func_L07_00333D40(*(void **)(func_L07_00333B68(moby) + 4), moby);
    }
    moby = D_L07_001DF41C;
    moby += pvars[6] << 8;
    func_L07_00333D40(*(void **)(func_L07_00333B68(moby) + 4), moby);
}
/* localdecomp:end func_L07_00331B10 */

/* localdecomp:start func_L07_00331BB0 */
extern S_L07_00331EE8 D_L07_002B0D40[];
extern u8 *D_L07_001DF41C;
extern void *func_0011A264(void *, s32, s32);
extern s32 func_L07_003343E8(s32);
extern void func_L07_00334318(void *, s32 *, s32 *);
extern s32 func_L07_00333B68(void *);
extern s32 func_00382468(s32);
extern s32 func_L07_00333D70(u8 *, s32, s32, s32);
extern s32 func_L07_00333D40(void *, void *);

typedef struct { s32 f0; s32 f4; void *f8; u8 got[7]; } V_00331BB0;

/* Splits the round's enemy counts (seven types) over idle spawners, using a quarter of the
   larger total (rounded up) per spawner. Starts at the spawner nearest the camera's view and
   alternates to either side, picking types at random in proportion to what is left, then starts
   each spawner. */
void func_L07_00331BB0(void *controller) {
    s32 left[2];
    u8 type_counts[7];
    s32 quotient[2];
    s32 remainder[2];
    s32 spawner, direction;
    u8 *pvars = *(u8 **)((u8 *)controller + 0x68);
    s32 pass;
    u8 *wave;
    s32 empty = 1;
    s32 i, j, k, share, type, spawner_count;
    u8 *moby;
    V_00331BB0 *spawner_block;
    wave = (u8 *)D_L07_002B0D40[pvars[0x9E]].f4 + pvars[0x9F] * 12;
    func_0011A264(left, 0, 8);
    wave += 2;
    for (i = 0; i < 7; i++) {
        type_counts[i] = wave[i];
        left[func_L07_003343E8(i)] += wave[i];
        if (type_counts[i]) empty = 0;
    }
    if (empty) return;
    spawner_count = ((left[0] > left[1] ? left[0] : left[1]) + 3) / 4;
    if (spawner_count <= 0) return;
    for (k = 0; k < 2; k++) {
        quotient[k] = left[k] / spawner_count;
        remainder[k] = left[k] % spawner_count;
    }
    func_L07_00334318(controller, &spawner, &direction);
    for (pass = 1; (left[0] > 0 || left[1] > 0) && pass < 6; pass++) {
        moby = D_L07_001DF41C + (*(s32 *)(pvars + (spawner << 2)) << 8);
        if (moby[0x20] == 1) {
            spawner_block = (V_00331BB0 *)func_L07_00333B68(moby);
            for (i = 0; i < 2; i++) {
                share = quotient[i];
                if (remainder[i] > 0) { share++; remainder[i]--; }
                for (j = 0; j < share; j++) {
                    s32 roll = func_00382468(left[i]);
                    if (i == 1) {
                        type = func_L07_00333D70(type_counts, roll, 1, 6);
                    } else {
                        type = func_L07_00333D70(type_counts, roll, 6, 0);
                    }
                    if (type != -1) {
                        spawner_block->got[type]++;
                        type_counts[type]--;
                        left[i]--;
                    }
                }
            }
            func_L07_00333D40(spawner_block->f8, moby);
        }
        spawner += pass * direction;
        if (spawner < 0) spawner += 6;
        if (spawner >= 6) spawner -= 6;
        direction = -direction;
    }
}
/* localdecomp:end func_L07_00331BB0 */

/* localdecomp:start func_L07_00331EE8 */
extern S_L07_00331EE8 D_L07_002B0D40[];
extern s32 D_001DF41C;
extern s32 func_L07_00333B68(void *);
extern s32 func_L07_00333D40(void *, void *);

/* If the round's record has a boss, flags the first of the three kinds in the seventh spawner
   and starts it. */
s32 func_L07_00331EE8(void *controller) {
    s32 i;
    u8 *bosses;
    s32 challenge;
    void *pvars;
    void *spawner;
    s32 block;

    pvars = *(void **)((u8 *)controller + 0x68);
    challenge = *(u8 *)((u8 *)pvars + 0x9E);
    bosses = (u8 *)(D_L07_002B0D40[challenge].f4) + (*(u8 *)((u8 *)pvars + 0x9F) * 12) + 9;
    for (i = 0; i < 3; i++) {
        if (bosses[i] != 0) {
            spawner = (u8 *)D_001DF41C + (*(s32 *)((u8 *)pvars + 0x18) << 8);
            block = func_L07_00333B68(spawner);
            *((u8 *)block + i + 0x13) = 1;
            return func_L07_00333D40((void *)*(s32 *)((u8 *)block + 8), spawner);
        }
    }
    return (s32)(bosses + i);
}
/* localdecomp:end func_L07_00331EE8 */

/* localdecomp:start func_L07_00331FA0 */
extern s32 D_L07_001DF41C_00331FA0;
__asm__(".extern D_L07_001DF41C_00331FA0, 16");
extern s32 func_L07_00331FF0(u8 *);

/* Returns 1 while any of the seven spawners is busy (not in moby state 1). */
s32 func_L07_00331FA0(void *controller) {
    u8 *pvars = *(u8 **)((u8 *)controller + 0x68);

    if (func_L07_00331FF0(controller) != 0) {
        return 1;
    }
    return *(u8 *)((u8 *)D_L07_001DF41C_00331FA0 + (*(s32 *)(pvars + 0x18) << 8) + 0x20) != 1;
}
/* localdecomp:end func_L07_00331FA0 */

/* localdecomp:start func_L07_00331FF0 */
extern u8 *D_L07_001DF41C_00331FF0;
__asm__(".extern D_L07_001DF41C_00331FF0, 16");
/* Returns 1 if any of the first six spawners is not in moby state 1. */
s32 func_L07_00331FF0(u8 *controller) {
    s32 *spawner = *(s32 **)(controller + 0x68);
    s32 i;
    for (i = 0; i < 6; i++) {
        if ((D_L07_001DF41C_00331FF0 + (spawner[i] << 8))[0x20] != 1) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_00331FF0 */
