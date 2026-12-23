#include "common.h"

typedef struct {
    u8 pad0[4848];
    u8 *pack;
    u8 *clank;
    u8 pad1[4884 - 4856];
    s32 mode;
    u8 pad2[9676 - 4888];
    s32 state_type;
    s32 state;
} S_0050F4C0;

/* localdecomp:start func_L01_0050F368 */
extern u8 D_001A4BE0[];
extern s32 func_L01_0050F620(s32, s32 *, s32 *);
extern void func_003C3A10(void *, s32, s32, s32);

/* Gives the back pack and Clank an idle fidget: when the pack is on sequence 1, picks a random
   row for sequence 0 and blends both to it over 6 ticks. Does nothing without both mobys. */
void func_L01_0050F368(void)
{
    u8 *hero = D_001A4BE0;
    u8 *pack;
    u8 *clank;
    s32 sequences[2];

    pack = *(u8 **)(hero + 4848);
    clank = *(u8 **)(hero + 4852);

    if (pack == 0)
        return;
    if (clank == 0)
        return;
    if (pack[67] != 1)
        return;
    if (func_L01_0050F620(0, sequences, sequences + 1) == 0)
        return;
    func_003C3A10(pack, sequences[0], 0, 6);
    func_003C3A10(clank, sequences[1], 0, 6);
}
/* localdecomp:end func_L01_0050F368 */

/* localdecomp:start func_L01_0050F3F0 */
typedef struct {
    s16 h;
    u8 b;
    u8 pad;
} E_0050B448;
extern E_0050B448 D_L01_001DBDD8;
extern E_0050B448 D_L01_001DBDC0;
extern E_0050B448 D_L01_001DBDF0;
extern s32 func_L01_004E9238(s32);
/* Finds, in the table for the equipped back item, the hero sequence of the first row whose pack
   sequence is the given one. Returns 1 and writes it, else writes 0 and returns 0. */
s32 func_L01_0050F3F0(s32 pack_sequence, s32 *hero_sequence_out) {
    E_0050B448 *table;
    table = 0;
    if (func_L01_004E9238(3) == 2) {
        table = &D_L01_001DBDD8;
    } else if (func_L01_004E9238(3) == 3) {
        table = &D_L01_001DBDC0;
    } else if (func_L01_004E9238(3) == 4) {
        table = &D_L01_001DBDF0;
    }
    if (table != 0) {
        s32 i = 0;
        while (table[i].h != -1) {
            if (pack_sequence == table[i].b) {
                *hero_sequence_out = table[i].h;
                return 1;
            }
            i++;
        }
    }
    *hero_sequence_out = 0;
    return 0;
}
/* localdecomp:end func_L01_0050F3F0 */

/* localdecomp:start func_L01_0050F4C0 */
extern S_0050F4C0 D_1A4BE0;
extern s32 func_L01_0050F620(s32, s32 *, s32 *);
extern s32 func_L01_0050F3F0(s32, s32 *);
extern s32 func_L01_004E9238(s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* Blends the back pack and Clank along with the hero's new animation: to the row matching the
   sequence, at the same keyframe and blend time, or back to sequence 1 when there is no row or
   the sequence is 0 (an idle fidget for sequence 0 is left playing). */
void func_L01_0050F4C0(s32 sequence, s32 keyframe, f32 blend)
{
    u8 *pack;
    u8 *clank;
    s32 pack_sequence;
    s32 clank_sequence;
    s32 may_reset;
    s32 ticks;
    f32 f20 = blend;

    if (D_1A4BE0.mode != 2)
        return;
    pack = D_1A4BE0.pack;
    clank = D_1A4BE0.clank;
    if (pack == 0)
        return;
    if (clank == 0)
        return;

    if (func_L01_0050F620(sequence, &pack_sequence, &clank_sequence) != 0 && sequence != 0) {
        if (pack[0x43] != pack_sequence) {
            ticks = (s32)f20;
            func_003C3A10(pack, pack_sequence, keyframe, ticks);
            func_003C3A10(clank, clank_sequence, keyframe, ticks);
        }
        return;
    }

    may_reset = 1;
    if (D_1A4BE0.state_type == 0) {
        if (func_L01_0050F3F0(pack[0x43], &sequence) != 0 && sequence == 0)
            may_reset = 0;
    }
    if (may_reset == 0)
        return;

    ticks = 6;
    if (D_1A4BE0.state == 8) {
        if (func_L01_004E9238(3) == 2)
            ticks = 0x10;
    }
    if (pack[0x43] != 1)
        func_003C3A10(pack, 1, 0, ticks);
    if (clank[0x43] != 1)
        func_003C3A10(clank, 1, 0, ticks);
}
/* localdecomp:end func_L01_0050F4C0 */

/* localdecomp:start func_L01_0050F620 */
typedef struct {
    short key;
    unsigned char a;
    unsigned char b;
} Elem;
extern int func_L01_004DFE80(int);
extern int func_L01_004E9238(int);
extern int func_00382498(int, int);

/* from rac2-decomp's func_L00_002D1DA0, renamed */
int func_L01_0050F620(int sequence, int *pack_out, int *clank_out)
{
    int rows[20];
    Elem *table;
    int row_count = 0;
    int idx;
    int mapped_sequence;
    mapped_sequence = func_L01_004DFE80(sequence);
    if (func_L01_004E9238(3) == 2) {
        table = &D_L01_001DBDD8;
    } else if (func_L01_004E9238(3) == 3) {
        table = &D_L01_001DBDC0;
    } else if ((func_L01_004E9238(3) ^ 4) != 0) {
        table = 0;
    } else {
        table = &D_L01_001DBDF0;
    }
    if (table != 0) {
        for (idx = 0; table[idx].key != -1; idx++) {
            if (mapped_sequence == table[idx].key) {
                rows[row_count] = idx;
                row_count++;
            }
        }
    }
    idx = row_count - 1;
    if (row_count != 0) {
        int n = func_00382498(0, idx);
        *pack_out = table[rows[n]].a;
        *clank_out = table[rows[n]].b;
        return 1;
    }
    *pack_out = 1;
    return 0;
}
/* localdecomp:end func_L01_0050F620 */

/* localdecomp:start func_L01_0050F758 */
extern u8 D_001A4BE0[];
extern s32 func_L01_0050F620(s32, s32 *, s32 *);

/* While the hero's current sequence has rows for the back item, copies the hero's animation
   speed to the pack and Clank mobys. */
void func_L01_0050F758(void)
{
    u8 *hero = D_001A4BE0;
    s32 sequences[2];
    u8 *moby;

    if (hero[9700] == 0 && *(s32 *)(hero + 4884) == 2) {
        if (func_L01_0050F620((*(u8 **)(hero + 9664))[67], &sequences[0], &sequences[1])) {
            moby = *(u8 **)(hero + 4848);
            if (moby != 0) {
                *(f32 *)(moby + 72) = *(f32 *)(hero + 3072);
            }
            moby = *(u8 **)(hero + 4852);
            if (moby != 0) {
                *(f32 *)(moby + 72) = *(f32 *)(hero + 3072);
            }
        }
    }
}
/* localdecomp:end func_L01_0050F758 */

/* localdecomp:start func_L01_0050F7E0 */
extern u8 D_001A4BE0[];
typedef struct { u8 pad[10240]; s32 a; s32 b; } S_0050B838;
/* Clears the hero's follower moby (+0x2800) and its sequence table (+0x2804). */
void func_L01_0050F7E0(void) {
    (*(S_0050B838 *)&D_001A4BE0).a = 0;
    (*(S_0050B838 *)&D_001A4BE0).b = 0;
}
/* localdecomp:end func_L01_0050F7E0 */

/* localdecomp:start func_L01_0050F7F8 */
typedef struct {
    s16 key;
    s16 val;
} S_50B850;

extern S_50B850 *D_001A73E4[];

/* Looks a hero sequence up in the follower's table (+0x2804), a list of key and value pairs
   ending in key -1. Returns 1 and writes the follower's sequence, else 0. */
s32 func_L01_0050F7F8(s32 hero_sequence, s32 *follower_sequence) {
    S_50B850 *table = D_001A73E4[0];
    s32 i;
    if (table == 0) {
        return 0;
    }
    for (i = 0; table[i].key != -1; i++) {
        if (hero_sequence == table[i].key) {
            *follower_sequence = table[i].val;
            return 1;
        }
    }
    *follower_sequence = 0;
    return 0;
}
/* localdecomp:end func_L01_0050F7F8 */

/* localdecomp:start func_L01_0050F858 */
extern u8 D_001A4BE0[];
extern s32 func_L01_0050F7F8(s32 key, s32 *out);
extern void func_003C3A10(void *, s32, s32, s32);

/* Blends the follower moby to the sequence that matches the hero's new one, at the same keyframe
   and blend time. With no match it cuts back to sequence 0. */
void func_L01_0050F858(s32 sequence, s32 keyframe, f32 blend)
{
    u8 *hero = D_001A4BE0;
    s32 follower_sequence;

    if (*(s32 *)(hero + 0x2800) == 0)
        return;
    if (*(s32 *)(hero + 0x2804) == 0)
        return;
    if (func_L01_0050F7F8(sequence, &follower_sequence) != 0) {
        func_003C3A10(*(u8 **)(hero + 0x2800), follower_sequence, keyframe, (s32)blend);
    } else if (*(*(u8 **)(hero + 0x2800) + 0x43) != 0) {
        func_003C3A10(*(u8 **)(hero + 0x2800), 0, 0, 6);
    }
}
/* localdecomp:end func_L01_0050F858 */

/* localdecomp:start func_L01_0050F8F0 */
extern s32 func_L01_0050F7F8(s32 key, s32 *out);
extern u8 D_001A4BE0[];
typedef struct {
    u8 pad0[3072];
    f32 anim_rate;
    u8 pad1[9664 - 3076];
    u8 *p9664;
    u8 pad2[10240 - 9668];
    u8 *follower;
    s32 f10244;
} S_1A4BE0;


/* While the hero's current sequence has a match for the follower moby, copies the hero's
   animation speed to it. */
void func_L01_0050F8F0(void) {
    u8 follower_sequence[16];
    S_1A4BE0 *hero = &(*(S_1A4BE0 *)&D_001A4BE0);
    if (hero->follower != 0 && hero->f10244 != 0) {
        if (((s32 (*)(s32, void *))func_L01_0050F7F8)(hero->p9664[67], follower_sequence) != 0) {
            *(f32 *)(hero->follower + 72) = hero->anim_rate;
        }
    }
}
/* localdecomp:end func_L01_0050F8F0 */

/* localdecomp:start func_L01_0050F950 */
extern u8 D_001A4BE0[];
typedef struct {
    u8 pad[0x1C];
    s32 v[1];
} E_0050F950;

/* Copies the hero moby's animation position (keyframe time, keyframe numbers and speed) to the
   follower moby and points the follower's keyframes at its own two sequences. */
void func_L01_0050F950(void) {
    u8 *hero = D_001A4BE0;
    u8 *follower = *(u8 **)(hero + 0x2800);

    if (follower != 0) {
        E_0050F950 **class_anims = (E_0050F950 **)(*(u8 **)(follower + 0x24) + 0x48);
        E_0050F950 **previous_anim;
        E_0050F950 **current_anim;

        *(f32 *)(follower + 0x4C) = *(f32 *)(hero + 0xC04);
        previous_anim = &class_anims[follower[0x42]];
        current_anim = &class_anims[follower[0x43]];
        *(f32 *)(follower + 0x44) = *(f32 *)(*(u8 **)(hero + 0x25C0) + 0x44);
        follower[0x40] = (*(u8 **)(hero + 0x25C0))[0x41];
        follower[0x41] = (*(u8 **)(hero + 0x25C0))[0x41];
        *(s32 *)(follower + 0x58) = (*previous_anim)->v[follower[0x40]];
        *(s32 *)(follower + 0x5C) = (*current_anim)->v[follower[0x41]];
    }
}
/* localdecomp:end func_L01_0050F950 */
