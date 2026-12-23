#include "common.h"

/* localdecomp:start func_L03_0032DB58 */
typedef struct S_0032DB58 {
    char pad0[0x1A];
    short h;
    unsigned char b1C;
    unsigned char b1D;
} S_0032DB58;
void *func_L03_0032F6A8();
extern int D_001DCF28_sda[2];
__asm__(".extern D_001DCF28_sda, 8");

/* Returns nonzero if this challenge enemy may act: its type (record byte 0x1D) has no limit, its
   state is 2 or 3, or its place in line (0x1A) is below the limit in D_001DCF28. With no place
   in line it returns 0. Probably decides who may attack. */
int func_L03_0032DB58(void) {
    S_0032DB58 *record = func_L03_0032F6A8();
    int limit = D_001DCF28_sda[record->b1D];
    if (limit == -1) return 1;
    if ((unsigned)(record->b1C - 2) < 2) return 1;
    if (record->h != -1) return record->h < limit;
    return 0;
}
/* localdecomp:end func_L03_0032DB58 */

/* localdecomp:start func_L03_0032DBC0 */
/* Returns the constant 0x10001. */
s32 func_L03_0032DBC0(void) {
    return 0x10001;
}
/* localdecomp:end func_L03_0032DBC0 */

/* localdecomp:start func_L03_0032DBD0 */
void *func_L03_0032F6A8();

/* Returns arg1 while the moby's challenge record is in state 3 (the state an infected enemy
   gets), otherwise 10. */
s32 func_L03_0032DBD0(s32 arg0, s32 arg1) {
    return (((*(u8 *)((u8 *)(func_L03_0032F6A8()) + 0x1C)) ^ 3) == 0) ? arg1 : 0xA;
}
/* localdecomp:end func_L03_0032DBD0 */

/* localdecomp:start func_L03_0032DC08 */
#include "vu0.h"
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);

/* Adjusts a heading for self so that it goes round other: if the point 2 units from other
   towards goal is more than 20 units (flat) from self, turns heading a quarter turn to the side
   goal lies on. Otherwise returns heading unchanged. */
f32 func_L03_0032DC08(void *self, void *other, f32 heading, f32 *goal) {
    u8 *self_bytes = self;
    u8 *other_bytes = other;
    vu0_v4 offset;
    vu0_v4 beside_other;
    f32 k;
    f32 angle_to_other;
    f32 distance;
    vec_sub_ab(&offset, goal, other_bytes + 0x10);
    if (func_0038CE68(&offset, &offset) < 0.1f) return heading;
    func_0038CF68(&offset, &offset, 2.0f);
    vec_add_ba(&beside_other, other_bytes + 0x10, &offset);
    distance = func_0038CF38(self_bytes + 0x10, &beside_other);
    if (distance > 20.0f) {
        k = (20.0f - distance) * 0.5f;
        if (k > 0.0f) {
            k = 0.0f;
        } else if (k < 1.0f) {
            k = 1.0f;
        }
        angle_to_other = func_0038D160(*(f32 *)(other_bytes + 0x10) - *(f32 *)(self_bytes + 0x10), *(f32 *)(other_bytes + 0x14) - *(f32 *)(self_bytes + 0x14));
        if (func_0038DB00(func_0038D160(goal[0] - *(f32 *)(self_bytes + 0x10), goal[1] - *(f32 *)(self_bytes + 0x14)), angle_to_other) > 0.0f) {
            return func_0038DAB8(heading, k * 1.5707964f);
        }
        return func_0038DB00(heading, k * 1.5707964f);
    }
    return heading;
}
/* localdecomp:end func_L03_0032DC08 */

/* localdecomp:start func_L03_0032DDC8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0032DDC8;
extern f32 D_001DD128_sda;
__asm__(".extern D_001DD128_sda, 4");
extern u8 D_L03_001D66B0;
__asm__(".extern D_L03_001D66B0, 16");
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L03_0043FC00(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);

/* Spawns an explosion at the moby, raised by the height in pvars+0x40, then calls
   func_L03_0043FC00 on the moby. Probably a challenge enemy's death burst. */
void func_L03_0032DDC8(u8 *moby, s32 b, s32 c) {
    V4_0032DDC8 position;
    u8 *pvars = *(u8 **)(moby + 0x68);
    position = *(V4_0032DDC8 *)(moby + 0x10);
    position.z += *(f32 *)(pvars + 0x40);
    func_L01_003303B8((u8 *)&position, 0, 15, 0, 15, 12, 0, 0, D_001DD128_sda, 0.0f, 0.0f, 0.0f,
        0, 1, 0, 0, 0, 0, 0, 0, 0x804020, 0x804020, 0x804020, 0x804020, 0x804020, 0x804020, 0x804020, 0x806020, 0x807020, 0);
    func_L03_0043FC00((s32)moby, b, &D_L03_001D66B0, 3, c, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0.4f);
}
/* localdecomp:end func_L03_0032DDC8 */

/* localdecomp:start func_L03_0032DF10 */
void *func_L03_0032F6A8();
void func_L01_004443E8(void *, s32, s32);
void func_L03_0032F6F8(s32, void *);

/* Kills a challenge enemy: reports it killed and calls the callback stored at offset 8 of its
   challenge record. Does nothing for a moby without a record. */
void func_L03_0032DF10(void *moby) {
    void *record;

    record = func_L03_0032F6A8(moby);
    if (record != 0) {
        func_L01_004443E8(moby, 0, 3);
        func_L03_0032F6F8(*(s32 *)((u8 *)record + 0x8), moby);
    }
}
/* localdecomp:end func_L03_0032DF10 */

/* localdecomp:start func_L03_0032DF60 */
/* near miss (level 3, Starship Phoenix): 11 differences: the shape and every other register match (the for loop over three entries with the func_L03_0032EB30 style walk); retail reads the loop-entry copy of the D_001DF9D8 limit with lui/lw and the back-edge copy through $gp (0x3128), the C uses $gp in both, shifting four instructions around the entry test; splitting the entry guard gives 71-92 diffs */

extern u16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 D_L03_001DF9D8;
extern int func_L01_0044C078(void *, int);
void func_L03_0032DF10(void *arg0);

typedef struct S_0032DF60 {
    char pad0[0xA8];
    int idx[3];
    char padB4[0x10];
    int arg;
} S_0032DF60;

/* Kills every live enemy of the console's three enemy groups (pvars+0xA8) that is outside the
   sphere given by pvars+0xC4. */
void func_L03_0032DF60(void *console) {
    int i;
    S_0032DF60 *pvars = *(S_0032DF60 **)((char *)console + 0x68);
    for (i = 0; i < 3; i++) {
        short *entry = (short *)D_L03_0021C620[pvars->idx[i]];
        while ((pvars->idx[i] & 0xFF) != 0xFF && D_L03_001DF9D8 >= pvars->idx[i] && entry != 0 &&
               (entry[-1] >= 0 || entry == (short *)D_L03_0021C620[pvars->idx[i]])) {
            u8 *enemy = D_L03_001DF99C + ((*(unsigned short *)entry & 0x7FFF) << 8);
            if (enemy == 0) break;
            entry += 1;
            if (*(u8 *)(enemy + 0x20) != 1) {
                if (func_L01_0044C078(enemy + 0x10, pvars->arg) == 0)
                    func_L03_0032DF10(enemy);
            }
        }
    }
}
/* localdecomp:end func_L03_0032DF60 */

/* localdecomp:start func_L03_0032E0D8 */
typedef struct R_0032E0D8 {
    char pad0[1];
    unsigned char b1;
    char pad2[0x84 - 2];
    unsigned short h84;
    char pad86[0xF0 - 0x86];
} R_0032E0D8;
typedef struct T_0032E0D8 {
    int a, b, c;
} T_0032E0D8;
typedef struct P_0032E0D8 {
    char pad0[0xA8];
    int arr[3];
    char pad1[0x10C - 0xB4];
    short cnt;
} P_0032E0D8;
typedef struct E_0032E0D8 {
    char pad0[0x20];
    unsigned char f20;
    char pad1[0x2F - 0x21];
    unsigned char f2F;
} E_0032E0D8;
extern unsigned char D_001425C0[];
extern R_0032E0D8 D_L03_002C49C0[];
extern int D_001427F0[];
extern T_0032E0D8 D_L03_001DD130;
extern u16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 D_L03_001DF9D8_0032E0D8;
__asm__(".extern D_L03_001DF9D8_0032E0D8, 16");
extern void *func_00382348(void *);
s32 func_L03_0032E640(s32 *list);

/* Returns 1 once a challenge limited to one weapon can no longer be won: the weapon has no ammo
   and, for some weapons, none of its deployed objects are left, for more than a per-weapon
   number of calls. Returns 0 while there is ammo, and for weapons with no ammo capacity. */
s32 func_L03_0032E0D8(void *console, s32 item) {
    T_0032E0D8 deployed_classes;
    P_0032E0D8 *pvars;
    int grace_frames;
    int check_mode;
    int i;
    int level;
    R_0032E0D8 *weapon_row;
    pvars = *(P_0032E0D8 **)((char *)console + 0x68);
    if (item == -1) return 0;
    weapon_row = &D_L03_002C49C0[D_001425C0[item]];
    if (weapon_row->h84 == 0) return 0;
    if (D_001427F0[item] > 0) {
        pvars->cnt = 0;
    } else {
        grace_frames = 8;
        deployed_classes = D_L03_001DD130;
        check_mode = 0;
        /* Item ids. check_mode 0 fails at once, 1 only waits out the grace count, 2 also waits
           for the deployed classes to be gone. */
        switch (item) {
        case 0x87:
        case 0x8F:
            return 0;
        case 0x27:
            check_mode = 1;
            grace_frames = 0x10;
            break;
        case 0x77:
            deployed_classes.a = 0x185A;
            check_mode = 2;
            if (D_L03_002C49C0[D_001425C0[0x77]].b1 >= 4) {
                deployed_classes.b = 0x1888;
                deployed_classes.c = 0x1855;
            } else {
                deployed_classes.b = 0x1858;
            }
            break;
        case 0x2F:
            check_mode = 2;
            if (D_L03_002C49C0[D_001425C0[0x2F]].b1 >= 4) {
                deployed_classes.a = 0x1881;
            } else {
                deployed_classes.a = 0x1851;
            }
            break;
        case 0x7F:
            grace_frames = 0x3A;
            level = D_L03_002C49C0[D_001425C0[0x7F]].b1;
            check_mode = 1;
            if (level >= 3) {
                deployed_classes.a = 0x307;
                check_mode = 2;
                if (level >= 4) deployed_classes.b = 0x1CB8;
            }
            break;
        case 0x37:
            for (i = 0; i < 3; i++) {
                short *entry = (short *)D_L03_0021C620[pvars->arr[i]];
                for (; (pvars->arr[i] & 0xFF) != 0xFF && D_L03_001DF9D8_0032E0D8 >= pvars->arr[i] && entry != 0 &&
                       (entry[-1] >= 0 || entry == (short *)D_L03_0021C620[pvars->arr[i]]); entry++) {
                    E_0032E0D8 *e = (E_0032E0D8 *)(D_L03_001DF99C + ((*(unsigned short *)entry & 0x7FFF) << 8));
                    if (e == 0) break;
                    if (e->f20 != 1) {
                        if (((E_0032E0D8 *)func_00382348(e))->f2F != 0) return 0;
                    }
                }
            }
            deployed_classes.a = 0x1E05;
            check_mode = 2;
            if (D_L03_002C49C0[D_001425C0[0x37]].b1 >= 4) deployed_classes.b = 0x188A;
            break;
        case 0x47:
            check_mode = 1;
            grace_frames = 0x2D;
            break;
        case 0x57: {
                int level;
                deployed_classes.a = 0x1ADA;
                check_mode = 2;
                level = D_L03_002C49C0[D_001425C0[0x57]].b1;
                if (level >= 4) {
                    deployed_classes.b = 0xA82;
                    deployed_classes.c = 0x188F;
                } else if (level > 0) {
                    deployed_classes.b = 0x1851;
                }
                break;
            }
        case 0x6F:
            check_mode = 1;
            grace_frames = 0x21;
            break;
        case 0x3F: {
                int level;
                deployed_classes.a = 0x1894;
                check_mode = 2;
                level = D_L03_002C49C0[D_001425C0[0x57]].b1;
                if (level >= 4) {
                    deployed_classes.b = 0xA82;
                } else if (level > 0) {
                    deployed_classes.b = 0x1897;
                }
                break;
            }
        case 0x4F:
            check_mode = 2;
            deployed_classes.a = 0x1867;
            break;
        case 0x5F:
            check_mode = 2;
            deployed_classes.a = 0x186B;
            break;
        case 0x97:
            check_mode = 1;
            grace_frames = 0xAF;
            break;
        case 0x15:
            check_mode = 2;
            if (D_L03_002C49C0[D_001425C0[0x15]].b1 >= 4) {
                deployed_classes.a = 0x1B37;
                deployed_classes.b = 0xA82;
            } else {
                deployed_classes.a = 0x1B36;
            }
            break;
        case 0x11:
            check_mode = 1;
            grace_frames = 0x4B;
            break;
        case 0x13:
            deployed_classes.a = 0xE64;
            deployed_classes.b = 0xECE;
            check_mode = 2;
            break;
        case 0x10:
            check_mode = 2;
            if (D_L03_002C49C0[D_001425C0[0x10]].b1 >= 4) {
                deployed_classes.a = 0x9A9;
            } else {
                deployed_classes.a = 0xA9B;
            }
            break;
        }
        switch (check_mode) {
        case 0:
            return 1;
        case 1:
            break;
        case 2:
            if (func_L03_0032E640((s32 *)&deployed_classes) != 0) return 0;
            break;
        default:
            return 0;
        }
        pvars->cnt++;
        if (grace_frames < pvars->cnt) return 1;
    }
    return 0;
}
/* localdecomp:end func_L03_0032E0D8 */

/* localdecomp:start func_L03_0032E640 */
typedef struct N_0032E640 {
    u8 pad00[0x10];
    f32 f10;
    u8 pad14[0xC];
    u8 b20;
    u8 pad21[7];
    struct N_0032E640 *f28;
    u8 pad2C[0x7E];
    s16 hAA;
} N_0032E640;
extern N_0032E640 *D_L03_001DF9A8;
/* Returns 1 if a live moby with x above 450 has one of the (up to three) classes in the list,
   which ends at -1. */
s32 func_L03_0032E640(s32 *classes) {
    N_0032E640 *moby;
    for (moby = D_L03_001DF9A8; moby != 0; moby = moby->f28) {
        if (moby->f10 > 450.0f && moby != 0 && moby->b20 != 0xFE && moby->b20 != 0xFD) {
            s32 mclass = moby->hAA;
            s32 i = 0;
            if (classes[0] != -1) {
                do {
                    if (classes[i] == mclass) return 1;
                    i++;
                } while (i < 3 && classes[i] != -1);
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L03_0032E640 */

/* localdecomp:start func_L03_0032E6F0 */
extern u8 D_L03_002AE4D0[];
extern s32 D_00142660[];
extern s32 func_L03_0032E7A0(void *a0, s32 a1);
extern s32 func_L03_0032F948(s32 a0);
extern void func_L03_0032FA18(s32 a0);
extern void func_0039EC28(s32 a0, s32 a1);

/* Ends a won challenge: works out the bolt prize, adds it to the player's bolts, counts the win
   and records what the result message should show in pvars+0x108. Returns nonzero when
   func_L03_0032E7A0 handled the reward instead. */
s32 func_L03_0032E6F0(void *console, s32 challenge) {
    s32 handled;
    s32 prize;
    u8 *pvars;

    pvars = *(u8 **)((u8 *)console + 0x68);
    handled = func_L03_0032E7A0(console, D_L03_002AE4D0[challenge * 0x28 + 0x10]);
    if (handled != 0) {
        *(s32 *)(pvars + 0x108) = -1;
    } else {
        prize = func_L03_0032F948(challenge);
        if (prize != 0) {
            *(s32 *)(pvars + 0x108) = prize;
        } else {
            *(s32 *)(pvars + 0x108) = -2;
        }
        D_00142660[0] += prize;
    }
    func_L03_0032FA18(challenge);
    func_0039EC28(1, -1);
    return handled;
}
/* localdecomp:end func_L03_0032E6F0 */

/* localdecomp:start func_L03_0032E7A0 */
typedef struct { u8 pad[0xDC]; s32 fDC; } S_0032E7A0;
typedef struct { u8 pad[0x34]; u16 h34; } E_0032E7A0;
extern u8 D_001BBB30[];
extern u8 *D_L03_001DF99C;
/* When flag is 0 and D_001BBB30 is clear, clears the two low mode bits of the moby whose index
   is at pvars+0xDC and returns 1; otherwise returns 0. Probably reveals a prize object. */
s32 func_L03_0032E7A0(void *console, s32 flag) {
    S_0032E7A0 *pvars = *(S_0032E7A0 **)((u8 *)console + 0x68);
    s32 handled = 0;
    if (flag == 0 && D_001BBB30[0] == 0) {
        E_0032E7A0 *moby;
        handled = 1;
        moby = (E_0032E7A0 *)(D_L03_001DF99C + (pvars->fDC << 8));
        moby->h34 &= 0xFFFC;
    }
    return handled;
}
/* localdecomp:end func_L03_0032E7A0 */

/* localdecomp:start func_L03_0032E7E8 */
extern int func_0011A264(void *, int, int);
extern int func_00382498(int, int);
extern int func_L03_0032F790(void *, int, int);
extern void func_L03_00399C68(void *, int, int, int);
/* Gives one spawner its share of the round: draws up to n enemies (one more while the remainder
   lasts) at random from what is left of the three types, then loads the spawner with them. */
void func_L03_0032E7E8(void *spawner, int share, int *remainder, int *enemies_left, unsigned char *pool) {
    int picked[3];
    int type;
    func_0011A264(picked, 0, 12);
    if (*remainder > 0) {
        share++;
        *remainder = *remainder - 1;
    }
    if (share > 0) {
        do {
            if (*enemies_left > 0) {
                type = func_L03_0032F790(pool, func_00382498(0, *enemies_left - 1), 3);
                pool[type]--;
                picked[type]++;
                *enemies_left = *enemies_left - 1;
            }
        } while (--share != 0);
    }
    func_L03_00399C68(spawner, picked[0], picked[1], picked[2]);
}
/* localdecomp:end func_L03_0032E7E8 */

/* localdecomp:start func_L03_0032E8D8 */
/* Sets which arena sections are to be open (pvars+0xF6) and records in pvars+0xF7 the ones that
   have just been opened. */
void func_L03_0032E8D8(void *console, s32 mask) {
    u8 new_mask;
    u8 old_mask;
    void *pvars;

    pvars = *(void **)((u8 *)console + 0x68);
    new_mask = mask & 0xFF;
    old_mask = *(u8 *)((u8 *)pvars + 0xF6);
    *(u8 *)((u8 *)pvars + 0xF6) = new_mask;
    *(s8 *)((u8 *)pvars + 0xF7) = (s8) (new_mask & ~old_mask & 0x1F);
}
/* localdecomp:end func_L03_0032E8D8 */

/* localdecomp:start func_L03_0032E900 */
typedef struct { int p0; u8 *q; char rest[0x20]; } T_0032E900;
extern T_0032E900 D_L03_002AE4D0_0032E900[];
typedef struct { signed char a, b, c; } C3_0032E900;
typedef struct { u8 pad0[0x60]; int slots[8]; u8 pad80[0x70]; u8 fF0, fF1; } S_0032E900;
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern u8 D_001A4C60[];
__asm__(".extern D_001A4C60, 16");
extern int func_00382498(int, int);
extern int func_L03_0032F718(unsigned char *, int, int);
extern f32 func_L01_0040E570(void *, void *);
extern int func_L03_0032F7D0(void *, void *);
extern void func_L03_0032E7E8(void *, int, int *, int *, unsigned char *);

/* Spawns the current round: shares its enemies of three types among the eight spawners, taken in
   random order. Spawners within 12 units of the hero are skipped, on-screen ones are loaded
   first and off-screen ones take what is left. */
void func_L03_0032E900(u8 *console) {
    S_0032E900 *pvars = *(S_0032E900 **)(console + 0x68);
    u8 *round_data;
    C3_0032E900 counts;
    C3_0032E900 t;
    unsigned char vec[16];
    unsigned char off_screen[8];
    int enemies_left, remainder, share, i, off_screen_count, k, idx, r;
    u8 *spawner;
    off_screen_count = 0;
    i = 0;
    round_data = D_L03_002AE4D0_0032E900[pvars->fF1].q + pvars->fF0 * 4;
    t.a = round_data[1]; t.b = round_data[2]; t.c = round_data[3];
    counts = t;
    enemies_left = (u8)counts.a + (u8)counts.b + (u8)counts.c;
    share = enemies_left / ((enemies_left + 4) / 5);
    remainder = enemies_left % ((enemies_left + 4) / 5);
    while (i < 8 && enemies_left > 0) {
        r = func_00382498(0, 7 - i);
        idx = func_L03_0032F718(vec, r, i);
        spawner = D_L03_001DF99C + (pvars->slots[idx] << 8);
        if (144.0f < func_L01_0040E570(spawner + 0x10, D_001A4C60)) {
            if (func_L03_0032F7D0(console, spawner)) {
                func_L03_0032E7E8(spawner, share, &remainder, &enemies_left, (u8 *)&counts);
            } else {
                off_screen[off_screen_count] = idx;
                off_screen_count++;
            }
        }
        i++;
    }
    for (k = 0; k < off_screen_count && enemies_left > 0; k++) {
        func_L03_0032E7E8(D_L03_001DF99C + (pvars->slots[off_screen[k]] << 8), share, &remainder, &enemies_left, (u8 *)&counts);
    }
}
/* localdecomp:end func_L03_0032E900 */

/* localdecomp:start func_L03_0032EB30 */
extern u16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 D_L03_001DF9D8;
extern void func_L02_003A02D8(u8 *a0, s32 a1);

/* Calls func_L02_003A02D8 with 0 on every moby of the group whose index is at pvars+0xC0. */
void func_L03_0032EB30(u8 *console) {
    u8 *pvars = *(u8 **)(console + 0x68);
    u16 *entry;
    u8 *moby;
    entry = D_L03_0021C620[*(s32 *)(pvars + 0xC0)];
    while ((*(s32 *)(pvars + 0xC0) & 0xFF) != 0xFF && *(s32 *)(pvars + 0xC0) <= D_L03_001DF9D8 && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == D_L03_0021C620[*(s32 *)(pvars + 0xC0)])) {
        moby = D_L03_001DF99C + ((*entry & 0x7FFF) << 8);
        if (moby == 0) break;
        func_L02_003A02D8(moby, 0);
        entry++;
    }
}
/* localdecomp:end func_L03_0032EB30 */

/* localdecomp:start func_L03_0032EBF0 */
__asm__(".extern D_001D7C20, 4");
extern int D_001D7C20;
extern void func_L03_0032EC38(int);
extern void func_L03_0032ED88(int);
extern void func_L03_0032EDE0(int);
extern void func_L03_0032EF78(int);

/* Resets the challenge arena: sections shut, spawners at rest, enemies and the pvars+0xC0 group
   reset. */
void func_L03_0032EBF0(int console) {
    D_001D7C20 = -1;
    func_L03_0032EC38(console);
    func_L03_0032ED88(console);
    func_L03_0032EDE0(console);
    func_L03_0032EF78(console);
}
/* localdecomp:end func_L03_0032EBF0 */

/* localdecomp:start func_L03_0032EC38 */
#include "vu0.h"
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
typedef int u128_0032EC38 __attribute__((mode(TI)));
typedef struct {
    s32 pair[4][2];
    s32 ids[4];
    u8 pad30[0x80 - 0x30];
    s32 a80[5];
    s32 a94[5];
    u8 padA8[0xF6 - 0xA8];
    u8 bF6;
} S_0032EC38;

/* Puts the arena sections back to shut: clears their openness and speed, moves each of the four
   door pairs back to its closed spot and the four ring pieces to the center. */
void func_L03_0032EC38(int console_addr) {
    u8 *console = (u8 *)console_addr;
    S_0032EC38 *pvars = *(S_0032EC38 **)(console + 0x68);
    int i;
    pvars->bF6 = 0;
    for (i = 0; i < 5; i++) {
        pvars->a80[i] = 0;
        pvars->a94[i] = 0;
        if (i == 4) {
            int j;
            for (j = 0; j < 4; j++) {
                u8 *e = D_L03_001DF99C + (pvars->ids[j] << 8);
                *(u128_0032EC38 *)(e + 0x10) = *(u128_0032EC38 *)(console + 0x10);
            }
        } else {
            vu0_v4 offset;
            vu0_v4 position;
            f32 *pf;
            u8 *e0 = D_L03_001DF99C + (pvars->pair[i][0] << 8);
            u8 *e1 = D_L03_001DF99C + (pvars->pair[i][1] << 8);
            *(u128_0032EC38 *)&offset = 0;
            pf = &(&offset.x)[i % 2];
            {
                f32 f = *pf;
                if (i < 2) {
                    f += 16.65f;
                } else {
                    f += -16.65f;
                }
                *pf = f;
            }
            vec_add_ab(&position, console + 0x10, &offset);
            position.z += -0.3f;
            *(u128_0032EC38 *)(e0 + 0x10) = *(u128_0032EC38 *)&position;
            *(u128_0032EC38 *)(e1 + 0x10) = *(u128_0032EC38 *)&position;
        }
    }
}
/* localdecomp:end func_L03_0032EC38 */
