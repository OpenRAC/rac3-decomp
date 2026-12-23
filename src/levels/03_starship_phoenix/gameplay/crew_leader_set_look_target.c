#include "common.h"

typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } S_001CCFD0_003AFF18;

/* localdecomp:start func_L03_003AFC08 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: if pvars+0x140 is set, changes straight to state 6; otherwise queues it at
   pvars+0x13C and goes to the transition state 3. */
void func_L03_003AFC08(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if ((*(s32 *)((u8 *)pvars + 0x140)) != 0) {
        func_L01_00445130((s32) moby, 6, -1);
        return;
    }
    *(s32 *)((u8 *)pvars + 0x13C) = 6;
    func_L01_00445130((s32) moby, 3, -1);
}
/* localdecomp:end func_L03_003AFC08 */

/* localdecomp:start func_L03_003AFC50 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: if pvars+0x140 is set, changes straight to state 4; otherwise queues it at
   pvars+0x13C and goes to the transition state 3. */
void func_L03_003AFC50(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if ((*(s32 *)((u8 *)pvars + 0x140)) != 0) {
        func_L01_00445130((s32) moby, 4, -1);
        return;
    }
    *(s32 *)((u8 *)pvars + 0x13C) = 4;
    func_L01_00445130((s32) moby, 3, -1);
}
/* localdecomp:end func_L03_003AFC50 */

/* localdecomp:start func_L03_003AFC98 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 8. */
void func_L03_003AFC98(s32 moby) {
    func_L01_00445130(moby, 8, -1);
}
/* localdecomp:end func_L03_003AFC98 */

/* localdecomp:start func_L03_003AFCB8 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void func_L03_003AFCB8(s32 moby) {
    func_L01_00445130(moby, 5, -1);
}
/* localdecomp:end func_L03_003AFCB8 */

/* localdecomp:start func_L03_003AFCD8 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: if pvars+0x140 is set, changes straight to state 7; otherwise queues it at
   pvars+0x13C and goes to the transition state 3. */
void func_L03_003AFCD8(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if ((*(s32 *)((u8 *)pvars + 0x140)) != 0) {
        func_L01_00445130((s32) moby, 7, -1);
        return;
    }
    *(s32 *)((u8 *)pvars + 0x13C) = 7;
    func_L01_00445130((s32) moby, 3, -1);
}
/* localdecomp:end func_L03_003AFCD8 */

/* localdecomp:start func_L03_003AFD20 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { char pad100[0x100]; u128_t v100; char pad[0x34]; int f144; } S_003AFD20;
typedef struct { void *pad[0x1A]; S_003AFD20 *p68; } T_003AFD20;
/* Sets the moby's forced look target to the position of 'b', or clears it when 'b' is 0. */
void func_L03_003AFD20(T_003AFD20 *moby, u128_t *target) {
    S_003AFD20 *pvars = moby->p68;
    if (target == 0) { pvars->f144 = 0; return; }
    pvars->f144 = 1;
    pvars->v100 = target[1];
}
/* localdecomp:end func_L03_003AFD20 */

/* localdecomp:start func_L03_003AFD48 */
typedef struct { u8 pad[0x31]; u8 f31; u8 pad32[2]; u16 f34; u8 pad36[0x98 - 0x36]; int f98; } S_003AFD48;
extern u8 D_001426E0[];
extern int D_001DE858_sda;
__asm__(".extern D_001DE858_sda, 4");
extern s32 D_00142C40[];
__asm__(".extern D_00142C40, 16");
extern u8 D_00142CC2[];
extern char *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
void func_L03_003B0ED8(int, int);
/* On setup, uses progress flags to drop absent characters from the chatter mask and to hide
   their mobys. */
void func_L03_003AFD48(void *moby) {
    S_003AFD48 *self = (S_003AFD48 *)moby;
    u8 *flags = D_001426E0;
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    S_003AFD48 *member;
    unsigned long word;
    D_001DE858_sda = 0x3F;
    if (flags[0x20] != 0) {
        func_L03_003B0ED8(0, 0);
        self->f31 = 0;
        self->f34 |= 1;
        self->f98 = 0;
    }
    if (flags[0x3D] != 0 && flags[0x85] == 0) {
        func_L03_003B0ED8(4, 0);
    }
    word = D_00142C40[0];
    if (((word >> 1) & 1) == 1) {
        member = (S_003AFD48 *)(D_L03_001DF99C + *(int *)(pvars + 0x16C) * 256);
        func_L03_003B0ED8(3, 0);
        member->f98 = 0;
        member->f34 |= 3;
        member->f31 = 0;
    }
    if (D_00142CC2[0] != 0) {
        member = (S_003AFD48 *)(D_L03_001DF99C + *(int *)(pvars + 0x168) * 256);
        func_L03_003B0ED8(2, 0);
        member->f31 = 0;
        member->f34 |= 1;
        member->f98 = 0;
    }
}
/* localdecomp:end func_L03_003AFD48 */

/* localdecomp:start func_L03_003AFE60 */
typedef struct { char p0[0x24]; int f24; char p28[0x44]; int f6C; char p70[0x24]; int f94; } S_003AFE60;
extern S_003AFE60 D_001CCFD0_003AFE60;
extern int D_L03_001DF99C_003AFE60;
__asm__(".extern D_L03_001DF99C_003AFE60, 16");
int func_L01_004BA800(void *);
void func_003A2B68(int, int);
/* Plays speech line 'b' (+2000) if no cutscene or other speech is running, from the character
   moby listed at pvars+0x160+4*c (no source when c is -1). Returns 1 if it started. */
int func_L03_003AFE60(void *moby, int line, int speaker) {
    struct { char pad[0x160]; int arr[1]; } *pvars = *(void **)((char *)moby + 0x68);
    S_003AFE60 *speech;
    if (func_L01_004BA800(moby) == 0) {
        speech = &D_001CCFD0_003AFE60;
        if (speech->f6C == 0 && speech->f24 == -1 && speech->f94 == 0) {
            if (speaker == -1) {
                func_003A2B68((line & 0x3FFF) + 0x7D0, 0);
            } else {
                func_003A2B68(line + 0x7D0, D_L03_001DF99C_003AFE60 + (pvars->arr[speaker] << 8));
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L03_003AFE60 */

/* localdecomp:start func_L03_003AFF18 */
extern S_001CCFD0_003AFF18 D_001CCFD0;
void func_003A1798(void);

/* Calls func_003A1798 when the speech record is in status 3 with less than 7000 left at +0x98
   and nothing at +0x76. */
void func_L03_003AFF18(void) {
    if (D_001CCFD0.f76 == 0 && D_001CCFD0.f9E == 3 && D_001CCFD0.f98 < 0x1B58) {
        func_003A1798();
    }
}
/* localdecomp:end func_L03_003AFF18 */

/* localdecomp:start func_L03_003AFF68 */
typedef struct { char pad[4]; int f4; } S_003AFF68_b;
typedef struct { char pad[0x68]; S_003AFF68_b *f68; } S_003AFF68_c;
typedef struct { char pad[0x15C]; int f15C; } S_003AFF68_d;
typedef struct { char pad[0x20]; unsigned char f20; char pad2[0x47]; S_003AFF68_d *f68; } S_003AFF68_a;
extern char *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");

/* Returns whether character 'x' is ready to speak. Always 1 except for character 0, which needs
   the word at +4 of the moby at pvars+0x15C set and this moby in states 4 to 7. */
int func_L03_003AFF68(S_003AFF68_a *moby, int speaker) {
    S_003AFF68_a *self = moby;
    S_003AFF68_c *seat;
    S_003AFF68_d *pvars = self->f68;
    if (speaker != 0) return 1;
    seat = (S_003AFF68_c *)(D_L03_001DF99C + pvars->f15C * 256);
    if (seat->f68->f4 == 0) return 0;
    return (unsigned)(self->f20 - 4) < 4;
}
/* localdecomp:end func_L03_003AFF68 */

/* localdecomp:start func_L03_003AFFB8 */
typedef struct { char pad[0x160]; int f160[8]; } U_003AFFB8;
typedef struct { void *pad[0x1A]; U_003AFFB8 *p68; } T_003AFFB8;
extern int D_001DE858_sda;
__asm__(".extern D_001DE858_sda, 4");
extern char *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern void (*D_L03_002BA5F8[])(char *, int);
void func_L03_003AFCB8_003AFFB8();
void func_L03_003AFC08_003AFFB8();
/* Runs gesture command 'j' for character 'i', if that character is present, through a table of
   five entries per character; for character 0, commands 4 and 5 call its own two gestures. */
void func_L03_003AFFB8(T_003AFFB8 *moby, unsigned int character, unsigned int command) {
    U_003AFFB8 *pvars = moby->p68;
    int k;
    void (*handler)(char *, int);
    if (character >= 7) return;

    if (((D_001DE858_sda >> character) ^ 1) & 1) return;
    if (command >= 6) return;
    if ((int)command >= 4) {
        if (character == 0) {
            if (command == 4) { func_L03_003AFCB8_003AFFB8(moby, 0); return; }
            if (command == 5) { func_L03_003AFC08_003AFFB8(moby, 0); return; }
            return;
        }
        command -= 2;
    }
    k = 20;
    handler = *(void (**)(char *, int))((char *)D_L03_002BA5F8 + command * 4 + character * k);
    if (handler) handler(D_L03_001DF99C + (pvars->f160[character] << 8), 0);
}
/* localdecomp:end func_L03_003AFFB8 */

/* localdecomp:start func_L03_003B0088 */
typedef struct { char pad[0x160]; int f160[8]; } U_003B0088;
typedef struct { void *pad[0x1A]; U_003B0088 *p68; } T_003B0088;
extern int D_001DE858_sda;
__asm__(".extern D_001DE858_sda, 4");
extern char *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern void (*D_L03_002BA5F8[])(char *, int);

/* Tells character 'i' to look at character 'j' (at nobody when j is negative or absent) through
   entry 4 of its command table. */
void func_L03_003B0088(T_003B0088 *moby, unsigned int character, int other) {
    U_003B0088 *pvars = moby->p68;
    int k, c;
    char *tbl;
    char *member;
    void (*handler)(char *, int);
    if (character >= 7) return;
    if (((D_001DE858_sda >> character) ^ 1) & 1) return;
    if (other >= 6) return;
    k = 20;
    c = 4;
    member = D_L03_001DF99C + (pvars->f160[character] << 8);
    tbl = (char *)D_L03_002BA5F8;
    handler = *(void (**)(char *, int))(tbl + c * 4 + character * k);
    if (other < 0 || (((D_001DE858_sda >> other) ^ 1) & 1)) {
        handler(member, 0);
    } else {
        handler(member, (int)(D_L03_001DF99C + (pvars->f160[other] << 8)));
    }
}
/* localdecomp:end func_L03_003B0088 */

/* localdecomp:start func_L03_003B0140 */
typedef struct { char pad[0x160]; int a160[6]; int a178[7]; } S_003B0140;
extern char *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern int D_001DE858_sda;
__asm__(".extern D_001DE858_sda, 4");
void func_L03_003B2E38(void *a);
void func_L03_003B2DA8(void *a, void *b);
void func_L03_003B11A8(void *a);
void func_L03_003B1198(void *a, void *b);

/* Points the companion object of character 'i' (listed at pvars+0x178) at character 'j', or
   clears its target when j is negative or absent. */
void func_L03_003B0140(char *moby, int character, int other) {
    S_003B0140 *pvars = *(S_003B0140 **)(moby + 0x68);
    char *mobys = D_L03_001DF99C;
    char *companion = mobys + (pvars->a178[character] << 8);
    char *other_moby;
    if ((unsigned)character < 7) {
        int present_mask = D_001DE858_sda;
        if (((present_mask >> character) ^ 1) & 1) return;
        if (other >= 6) return;
        if (character == 0) {
            if (other < 0 || ((present_mask >> other) ^ 1) & 1) {
                func_L03_003B2E38(companion);
            } else {
                other_moby = mobys + (pvars->a160[other] << 8);
                func_L03_003B2DA8(companion, other_moby + 0x10);
            }
        } else {
            if (other < 0 || ((present_mask >> other) ^ 1) & 1) {
                func_L03_003B11A8(companion);
            } else {
                other_moby = mobys + (pvars->a160[other] << 8);
                func_L03_003B1198(companion, other_moby + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L03_003B0140 */

/* localdecomp:start func_L03_003B0238 */
extern int D_001DE858_sda;
__asm__(".extern D_001DE858_sda, 4");

/* Returns whether chatter is possible: character 0 or 1 is present along with at least two of
   characters 2 to 5. */
int func_L03_003B0238(void) {
    int i;
    int total;
    int a, b, main_count;
    total = 0;
    for (i = 0; i < 6; i++) {
        total += (D_001DE858_sda >> i) & 1;
    }
    b = D_001DE858_sda & 2;
    a = D_001DE858_sda & 1;
    main_count = a + (b != 0);
    a = total - main_count;
    if (main_count == 0) {
        return 0;
    }
    return a >= 2;
}
/* localdecomp:end func_L03_003B0238 */

/* localdecomp:start func_L03_003B0290 */
typedef struct { u8 pad0[0x128]; int speaker; int listener; int step; int wait_frames; int cuboid; u8 pad13C[0x190-0x13C]; int line0; int line1; int line2; int line3; } S_003B0290;
typedef struct { u8 pad0[0x24]; int f24; u8 pad28[0x6C-0x28]; int f6C; u8 pad70[0x94-0x70]; int f94; } D_003B0290;
typedef struct { u8 pad[0x68]; S_003B0290 *p; } A_003B0290;
extern char D_001A4C60_003B0290[];
extern D_003B0290 D_001CCFD0_003B0290;
int func_00382380();
int func_00382498();
void func_0038CAD0();
int func_L03_003B0238_003B0290();
void func_L03_003B0760_003B0290();
int func_L03_003B0810_003B0290();
void func_L03_003B0140_003B0290();
void func_L03_003AFFB8_003B0290();
void func_L03_003B0088_003B0290();
int func_L03_003AFF68_003B0290();
int func_L03_003AFE60_003B0290();
void func_L03_003AFF18_003B0290();

/* Runs the idle chatter while the hero is in the trigger cuboid: picks a four-line exchange
   between a speaker and a listener, plays the lines in turn with gestures and glances, then
   waits 300-700 ticks before the next. */
void func_L03_003B0290(A_003B0290 *moby) {
    S_003B0290 *pvars = moby->p;
    if (func_00382380(D_001A4C60_003B0290, pvars->cuboid, 0) == 0) {
        if (pvars->step != 0) {
            pvars->step = 7;
        }
        return;
    }
    if (pvars->step != 0) {
        if (func_L03_003B0238_003B0290() == 0) {
            return;
        }
    }
    switch (pvars->step) {
    case 0:
        pvars->wait_frames = 0xFA;
        func_L03_003B0760_003B0290(moby);
        pvars->step = 1;
    case 1:
        if (func_L03_003B0810_003B0290(moby) != 0) {
            pvars->step = 2;
        }
        break;
    case 2:
        if (pvars->wait_frames == 0) {
            func_L03_003B0140_003B0290(moby, pvars->speaker, pvars->listener);
            func_L03_003AFFB8_003B0290(moby, pvars->speaker, 0);
            func_L03_003B0088_003B0290(moby, pvars->speaker, pvars->listener);
            if (pvars->listener == 0) {
                func_L03_003B0140_003B0290(moby, 0, pvars->speaker);
            }
            pvars->step = 3;
        }
        break;
    case 3:
        if (func_L03_003AFF68_003B0290(moby, pvars->speaker) != 0) {
            if (func_L03_003AFE60_003B0290(moby, pvars->line0, pvars->speaker) != 0) {
                pvars->step = 4;
            }
        }
        break;
    case 4:
        if (pvars->wait_frames == 0) {
            if (func_L03_003AFE60_003B0290(moby, pvars->line1, pvars->listener) != 0) {
                func_L03_003B0140_003B0290(moby, pvars->listener, pvars->speaker);
                func_L03_003AFFB8_003B0290(moby, pvars->speaker, 5);
                func_L03_003AFFB8_003B0290(moby, pvars->listener, 0);
                func_L03_003B0088_003B0290(moby, pvars->listener, pvars->speaker);
                pvars->step = 5;
            }
        }
        break;
    case 5:
        if (pvars->wait_frames == 0) {
            if (func_L03_003AFE60_003B0290(moby, pvars->line2, pvars->speaker) != 0) {
                func_L03_003AFFB8_003B0290(moby, pvars->speaker, 4);
                func_L03_003AFFB8_003B0290(moby, pvars->listener, 1);
                pvars->step = 6;
            }
        }
        break;
    case 6:
        if (pvars->wait_frames == 0) {
            if (func_L03_003AFE60_003B0290(moby, pvars->line3, pvars->listener) != 0) {
                func_L03_003AFFB8_003B0290(moby, pvars->speaker, 1);
                func_L03_003AFFB8_003B0290(moby, pvars->listener, 2);
                pvars->step = 7;
            }
        }
        break;
    case 7:
        if (pvars->wait_frames == 0) {
            if (D_001CCFD0_003B0290.f6C == 0 && D_001CCFD0_003B0290.f24 == -1 && D_001CCFD0_003B0290.f94 == 0) {
                int pause = func_00382498(300, 700);
                pvars->step = 1;
                pvars->wait_frames = (pause * 5 + 2) / 6;
                func_L03_003AFFB8_003B0290(moby, pvars->speaker, 3);
                func_L03_003AFFB8_003B0290(moby, pvars->listener, 3);
                func_L03_003B0088_003B0290(moby, pvars->speaker, -1);
                func_L03_003B0088_003B0290(moby, pvars->listener, -1);
                func_L03_003B0140_003B0290(moby, pvars->speaker, -1);
                func_L03_003B0140_003B0290(moby, pvars->listener, -1);
            }
        }
        break;
    }
    func_0038CAD0(&pvars->wait_frames);
    func_L03_003AFF18_003B0290();
}
/* localdecomp:end func_L03_003B0290 */

/* localdecomp:start func_L03_003B05B0 */
/* Moves element 'n' of the array to the front, shifting the ones before it up, and returns it. */
s32 func_L03_003B05B0(s32 *items, s32 index) {
    s32 value = items[index];
    s32 i;
    for (i = index; i > 0; i--) {
        items[i] = items[i - 1];
    }
    items[0] = value;
    return value;
}
/* localdecomp:end func_L03_003B05B0 */

/* localdecomp:start func_L03_003B05F0 */
s32 func_00382468(s32);

/* Shuffles an array of 'arg1' words by making that many random swaps. */
void func_L03_003B05F0(s32 items, s32 count) {
    s32 *first_ptr;
    s32 *second_ptr;
    s32 value;
    s32 first;
    s32 swaps_left;

    if (count > 0) {
        swaps_left = count;
        do {
            swaps_left -= 1;
            first = func_00382468(count);
            second_ptr = (func_00382468(count) * 4) + items;
            first_ptr = (first * 4) + items;
            value = *first_ptr;
            *first_ptr = *second_ptr;
            *second_ptr = value;
        } while (swaps_left != 0);
    }
}
/* localdecomp:end func_L03_003B05F0 */

/* localdecomp:start func_L03_003B0670 */
s32 func_L03_003B05B0(s32 *a, s32 n);
/* Searches 'a' from the back for a value that is also in 'b', skipping the first 'k' matches;
   moves it to the front and returns it, or -1. */
s32 func_L03_003B0670(s32 *queue, s32 count, s32 *allowed, s32 allowed_count, s32 skip) {
    s32 i, j, value;
    for (i = count - 1; i >= 0; i--) {
        value = queue[i];
        for (j = 0; j < allowed_count; j++) {
            if (value == allowed[j]) {
                if (skip-- <= 0) {
                    return func_L03_003B05B0(queue, i);
                }
            }
        }
    }
    return -1;
}
/* localdecomp:end func_L03_003B0670 */

/* localdecomp:start func_L03_003B06F0 */
s32 func_L03_003B05B0(s32 *a, s32 n);
/* Searches 'a' from the back for a value between 'lo' and 'hi', skipping the first 'skip'
   matches; moves it to the front and returns it, or -1. */
s32 func_L03_003B06F0(s32 *queue, s32 count, s32 lo, s32 hi, s32 skip) {
    s32 i;
    for (i = count - 1; i >= 0; i--) {
        if (queue[i] >= lo && queue[i] <= hi) {
            if (skip-- <= 0) {
                return func_L03_003B05B0(queue, i);
            }
        }
    }
    return -1;
}
/* localdecomp:end func_L03_003B06F0 */

/* localdecomp:start func_L03_003B0760 */
extern s32 D_L03_002A2430[];
extern s32 D_L03_001DE830;
extern s32 D_L03_001DE840;
void func_L03_003B05F0(s32, s32);

/* Fills six queues of 30 entries with 0-29 and shuffles them, then shuffles the speaker and
   listener queues. */
void func_L03_003B0760(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 offset;
    s32 *slot;
    s32 *queues;
    s32 stride_bytes = 0x78;
    s32 stride = 0x78;

    queues = D_L03_002A2430;
    i = 0;
    do {
        offset = i * stride;
        j = i + 1;
        slot = (s32 *)(offset + (s32)queues);
        slot += 29;
        for (k = 0x1d; k >= 0; k--) {
            *slot = k;
            slot--;
        }
        func_L03_003B05F0((s32)((u8 *)queues + i * stride_bytes), 30);
        i = j;
    } while (i < 6);
    func_L03_003B05F0((s32)&D_L03_001DE830, 4);
    func_L03_003B05F0((s32)&D_L03_001DE840, 6);
}
/* localdecomp:end func_L03_003B0760 */
