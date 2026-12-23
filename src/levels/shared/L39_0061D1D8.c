#include "common.h"

/* The guber pools (multiplayer network objects). Each of the 8 types has its used and free lists,
   its pool's base, entry count and entry size; the tables are small data in the multiplayer
   levels (inside their $gp window), which this file's code reaches with lui/addiu. */
struct S_61AEB0;

typedef struct {
    u8 pad[8];
    void (*init)(struct S_61AEB0 *);
    void (*fn)(struct S_61AEB0 *);
} V_61AEB0;

typedef struct S_61AEB0 {
    u32 uid;
    s32 owner;
    s32 state;
    struct S_61AEB0 *next;
    struct S_61AEB0 *prev;
    V_61AEB0 *vt;
} S_61AEB0;

extern S_61AEB0 *D_L39_0024CE40[8] __attribute__((section(".sdata")));
extern S_61AEB0 *D_L39_0024CE60[8] __attribute__((section(".sdata")));
extern u8 *D_L39_0024CE80[8] __attribute__((section(".sdata")));
extern s32 D_L39_00245EE0[8] __attribute__((section(".sdata")));
extern s32 D_L39_00245F00[8] __attribute__((section(".sdata")));
extern s32 D_L39_0024D758[] __attribute__((section(".sdata")));
extern s32 D_L39_0024D75C[] __attribute__((section(".sdata")));

/* localdecomp:start func_L39_0061D1D8 */
extern void *func_L39_0061BFB0(u32 uid);
extern void *func_L39_006685D8(u32 uid);
extern void *func_L39_0066C1F0(u32 uid);

/* Returns the guber with the given UID, or 0. Types 0, 2 and 3 (players, units, vehicles) have
   their own lookups; for the others the pool entry at the UID's index is tried first, then the
   used list. Freed entries are not returned. */
void *func_L39_0061D1D8(u32 uid) {
    s32 type;
    s32 index;
    S_61AEB0 *guber;

    if (uid == -1) {
        return 0;
    }
    type = (uid >> 24) & 0xF;
    index = uid & 0xFFF;
    if (type == 0) {
        return func_L39_0061BFB0(uid);
    }
    if (type == 3) {
        return func_L39_006685D8(uid);
    }
    if (type == 2) {
        return func_L39_0066C1F0(uid);
    }
    guber = (S_61AEB0 *)(D_L39_0024CE80[type] + index * D_L39_00245F00[type]);
    if (guber->uid == uid && guber->state != 2) {
        return guber;
    }
    for (guber = D_L39_0024CE40[type]; guber != 0; guber = guber->next) {
        if (guber->uid == uid && guber->state != 2) {
            return guber;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0061D1D8 */

/* localdecomp:start func_L39_0061D2D8 */
extern u32 func_L39_0061D800(s32 type, s32 creator, s32 index);
extern void func_L39_0061E1B8(S_61AEB0 *p, s32 a1);

/* Takes a guber of the given type off its free list, puts it on the used list, gives it a new
   UID and runs its init. A creator of -1 means this console; when this console is the owner it
   is also added to the owned records. Returns 0 when the pool is full. */
S_61AEB0 *func_L39_0061D2D8(s32 type, s32 creator, s32 owner) {
    S_61AEB0 **free_head;
    S_61AEB0 **used_head;
    S_61AEB0 *guber;
    S_61AEB0 *next;

    if (creator == -1) {
        creator = D_L39_0024D75C[0];
    }
    free_head = &D_L39_0024CE60[type];
    used_head = &D_L39_0024CE40[type];
    guber = *free_head;
    if (guber != 0) {
        next = guber->next;
        *free_head = next;
        next->prev = 0;
        guber->prev = 0;
        guber->next = *used_head;
        if (*used_head != 0) {
            (*used_head)->prev = guber;
        }
        *used_head = guber;
        guber->uid = func_L39_0061D800(type, creator, ((u8 *)guber - D_L39_0024CE80[type]) / D_L39_00245F00[type]);
        guber->state = 1;
        guber->owner = owner;
        guber->vt->init(guber);
        if (D_L39_0024D75C[0] != -1 && owner == D_L39_0024D75C[0]) {
            func_L39_0061E1B8(guber, 1);
        }
        return guber;
    }
    return 0;
}
/* localdecomp:end func_L39_0061D2D8 */

/* localdecomp:start func_L39_0061D3F0 */
/* The UID the next guber of `type` would get (-1 when its pool is full). */
u32 func_L39_0061D3F0(s32 type, s32 creator) {
    S_61AEB0 *guber;
    u32 uid;

    guber = D_L39_0024CE60[type];
    if (creator == -1) {
        creator = D_L39_0024D75C[0];
    }
    if (guber == 0) {
        uid = -1;
    } else {
        uid = func_L39_0061D800(type, creator, ((u8 *)guber - D_L39_0024CE80[type]) / D_L39_00245F00[type]);
    }
    return uid;
}
/* localdecomp:end func_L39_0061D3F0 */

/* localdecomp:start func_L39_0061D470 */
/* Like guber_alloc, but for a UID made elsewhere (by another console): takes a free guber of the
   type in the UID, gives it that UID and runs its init. Returns 0 when the pool is full. */
S_61AEB0 *func_L39_0061D470(u32 uid, s32 owner) {
    s32 type = (uid >> 24) & 0xF;
    S_61AEB0 **free_head = &D_L39_0024CE60[type];
    S_61AEB0 **used_head = &D_L39_0024CE40[type];
    S_61AEB0 *guber = *free_head;
    S_61AEB0 *next;

    if (guber != 0) {
        next = guber->next;
        *free_head = next;
        next->prev = 0;
        guber->prev = 0;
        guber->next = *used_head;
        if (*used_head != 0) {
            (*used_head)->prev = guber;
        }
        *used_head = guber;
        guber->state = 1;
        guber->uid = uid;
        guber->owner = owner;
        guber->vt->init(guber);
        if (D_L39_0024D75C[0] != -1 && owner == D_L39_0024D75C[0]) {
            func_L39_0061E1B8(guber, 1);
        }
        return guber;
    }
    return 0;
}
/* localdecomp:end func_L39_0061D470 */

/* localdecomp:start func_L39_0061D540 */
typedef struct {
    u32 index : 12;
    u32 gen : 12;
    u32 type : 4;
    u32 id : 4;
} Uid_61D540;

extern void func_L39_0061E278(S_61AEB0 *p);

/* Frees a guber: marks it freed, drops it from the owned records when this console owns it, and
   moves it from the used list to the free list. Returns the guber that followed it on the used
   list. */
S_61AEB0 *func_L39_0061D540(S_61AEB0 *guber) {
    S_61AEB0 **free_head = &D_L39_0024CE60[((Uid_61D540 *)&guber->uid)->type];
    S_61AEB0 **used_head = &D_L39_0024CE40[((Uid_61D540 *)&guber->uid)->type];
    S_61AEB0 *next = guber->next;
    s32 my_index = D_L39_0024D75C[0];

    guber->state = 2;
    if (my_index != -1 && guber->owner == my_index) {
        func_L39_0061E278(guber);
    }
    if (guber->prev != 0) {
        guber->prev->next = guber->next;
    }
    if (guber->next != 0) {
        guber->next->prev = guber->prev;
    }
    if (*used_head == guber) {
        *used_head = guber->next;
    }
    guber->prev = 0;
    guber->next = *free_head;
    if (*free_head != 0) {
        (*free_head)->prev = guber;
    }
    *free_head = guber;
    return next;
}
/* localdecomp:end func_L39_0061D540 */

/* localdecomp:start func_L39_0061D628 */
/* Calls the per-frame function of every guber in use, of all 8 types; the next guber is read
   first, so one may free itself. */
void func_L39_0061D628(void) {
    s32 i;
    S_61AEB0 *guber;
    S_61AEB0 *current;

    for (i = 0; i < 8; i++) {
        guber = D_L39_0024CE40[i];
        while (guber != 0) {
            current = guber;
            guber = guber->next;
            current->vt->fn(current);
        }
    }
}
/* localdecomp:end func_L39_0061D628 */

/* localdecomp:start func_L39_0061D6A8 */
typedef struct {
    S_61AEB0 base;
    u8 pad18[0x14];
    u8 f2C;
} S_61D6A8;

/* When this console is the host, adds every guber that has no owner to the owned records, except
   type 7 gubers with their flag at +0x2C set. */
void func_L39_0061D6A8(void) {
    s32 i;
    S_61AEB0 *guber;
    s32 unowned;

    if (D_L39_0024D758[0] == D_L39_0024D75C[0]) {
        for (i = 0; i < 8; i++) {
            guber = D_L39_0024CE40[i];
            while (guber != 0) {
                unowned = guber->owner == -1;
                if (unowned) {
                    if (((guber->uid & 0xF000000) >> 24) == 7 && ((S_61D6A8 *)guber)->f2C) {
                        unowned = 0;
                    }
                    if (unowned) {
                        func_L39_0061E1B8(guber, 1);
                    }
                }
                guber = guber->next;
            }
        }
    }
}
/* localdecomp:end func_L39_0061D6A8 */

/* localdecomp:start func_L39_0061D780 */
extern s32 func_L39_0061D7B0(void *a0);
/* Returns the UID of the moby's guber, or 0xFFFFFFFF when it has none. */
u32 func_L39_0061D780(void) {
    s32 *uid_ptr = ((s32 * (*)(void))func_L39_0061D7B0)();
    if (uid_ptr) return *uid_ptr;
    return 0xFFFFFFFF;
}
/* localdecomp:end func_L39_0061D780 */

/* localdecomp:start func_L39_0061D7B0 */
typedef s32 (*Fn_0061B038)(void *);
extern Fn_0061B038 *func_L39_005C1018(void);
/* Returns the guber of a moby, asked from its class interface; 0 when there is no moby. */
s32 func_L39_0061D7B0(void *moby) {
    s32 guber;
    if (moby) {
        guber = func_L39_005C1018()[1](moby);
    } else {
        guber = 0;
    }
    return guber;
}
/* localdecomp:end func_L39_0061D7B0 */

/* localdecomp:start func_L39_0061D7F8 */
/* Stores a guber in the moby's +0x90. */
void func_L39_0061D7F8(s32 guber, void *moby) {
    *(s32 *)((u8 *)moby + 0x90) = guber;
}
/* localdecomp:end func_L39_0061D7F8 */

/* localdecomp:start func_L39_0061D800 */
/* A guber UID: creator << 28 | type << 24 | generation << 12 | index. A free entry (state 0 or
   2) gets its next generation. */
u32 func_L39_0061D800(s32 type, s32 creator, s32 index) {
    S_61AEB0 *entry;
    s32 generation;

    entry = (S_61AEB0 *)(D_L39_0024CE80[type] + index * D_L39_00245F00[type]);
    generation = 0;
    if (entry != 0 && (entry->state == 2 || entry->state == 0)) {
        generation = ((entry->uid & 0xFFF000) >> 12) + 1;
        entry->uid = (entry->uid & 0xFF000FFF) | ((generation << 12) & 0xFFF000);
    }
    return (type << 24) | (creator << 28) | (index & 0xFFF) | ((generation << 12) & 0xFFF000);
}
/* localdecomp:end func_L39_0061D800 */

/* localdecomp:start func_L39_0061D8B8 */
/* Returns the guber stored in the moby's +0x90. */
s32 func_L39_0061D8B8(void *moby) {
    return (*(s32 *)((u8 *)moby + 0x90));
}
/* localdecomp:end func_L39_0061D8B8 */

/* localdecomp:start func_L39_0061D8C0 */
extern u8 D_L39_00343300[];
extern V_61AEB0 D_L39_00246258 __attribute__((section(".sdata")));
typedef struct {
    S_61AEB0 *used[8];
    S_61AEB0 *free[8];
} P_0061D8C0;
extern P_0061D8C0 D_L39_0024CE40_0061D8C0 __attribute__((section(".sdata")));

extern const s32 D_L39_00245EE0_0061D8C0[8] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 1): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void func_L39_0061D8C0(s32 type) {
    s32 i;
    S_61AEB0 *guber;

    D_L39_0024CE80[type] = D_L39_00343300;
    D_L39_0024CE40_0061D8C0.used[type] = 0;
    D_L39_0024CE40_0061D8C0.free[type] = (S_61AEB0 *)D_L39_00343300;
    for (i = 0; i < D_L39_00245EE0_0061D8C0[type]; i++) {
        guber = (S_61AEB0 *)(D_L39_0024CE80[type] + i * D_L39_00245F00[type]);
        guber->vt = &D_L39_00246258;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (S_61AEB0 *)(D_L39_0024CE80[type] + (i - 1) * D_L39_00245F00[type]);
        }
        if (i == D_L39_00245EE0_0061D8C0[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (S_61AEB0 *)(D_L39_0024CE80[type] + (i + 1) * D_L39_00245F00[type]);
        }
    }
}
/* localdecomp:end func_L39_0061D8C0 */

/* localdecomp:start func_L39_0061D9D8 */
extern u8 D_L39_0033B8E8[];
extern V_61AEB0 D_L39_00245E90 __attribute__((section(".sdata")));
typedef struct {
    S_61AEB0 *used[8];
    S_61AEB0 *free[8];
} P_0061D9D8;
extern P_0061D9D8 D_L39_0024CE40_0061D9D8 __attribute__((section(".sdata")));

extern const s32 D_L39_00245EE0_0061D9D8[8] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 2): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void func_L39_0061D9D8(s32 type) {
    s32 i;
    S_61AEB0 *guber;

    D_L39_0024CE80[type] = D_L39_0033B8E8;
    D_L39_0024CE40_0061D9D8.used[type] = 0;
    D_L39_0024CE40_0061D9D8.free[type] = (S_61AEB0 *)D_L39_0033B8E8;
    for (i = 0; i < D_L39_00245EE0_0061D9D8[type]; i++) {
        guber = (S_61AEB0 *)(D_L39_0024CE80[type] + i * D_L39_00245F00[type]);
        guber->vt = &D_L39_00245E90;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (S_61AEB0 *)(D_L39_0024CE80[type] + (i - 1) * D_L39_00245F00[type]);
        }
        if (i == D_L39_00245EE0_0061D9D8[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (S_61AEB0 *)(D_L39_0024CE80[type] + (i + 1) * D_L39_00245F00[type]);
        }
    }
}
/* localdecomp:end func_L39_0061D9D8 */

/* localdecomp:start func_L39_0061DAF0 */
extern S_61AEB0 *D_L39_0033AB00[];
extern V_61AEB0 D_L39_00245EB8[] __attribute__((section(".sdata")));
typedef struct { S_61AEB0 *used[8]; S_61AEB0 *free[8]; } T_0061DAF0;
extern T_0061DAF0 D_L39_0024CE40_0061DAF0 __attribute__((section(".sdata")));
extern const s32 D_L39_00245EE0_0061DAF0[8] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 3): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void func_L39_0061DAF0(s32 type) {
    s32 i;
    S_61AEB0 *guber;
    D_L39_0024CE40_0061DAF0.used[type] = 0;
    D_L39_0024CE80[type] = (u8 *)D_L39_0033AB00;
    D_L39_0024CE40_0061DAF0.free[type] = (S_61AEB0 *)D_L39_0024CE80[type];
    for (i = 0; i < D_L39_00245EE0_0061DAF0[type]; i++) {
        guber = (S_61AEB0 *)(D_L39_0024CE80[type] + i * D_L39_00245F00[type]);
        guber->vt = D_L39_00245EB8;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (S_61AEB0 *)(D_L39_0024CE80[type] + (i - 1) * D_L39_00245F00[type]);
        }
        if (i == D_L39_00245EE0_0061DAF0[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (S_61AEB0 *)(D_L39_0024CE80[type] + (i + 1) * D_L39_00245F00[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DAF0 */

/* localdecomp:start func_L39_0061DC08 */
extern S_61AEB0 *D_L39_00343310[];
extern V_61AEB0 D_L39_00246280[] __attribute__((section(".sdata")));
typedef struct { S_61AEB0 *used[8]; S_61AEB0 *free[8]; } T_0061DC08;
extern T_0061DC08 D_L39_0024CE40_0061DC08 __attribute__((section(".sdata")));
extern const s32 D_L39_00245EE0_0061DC08[8] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 4): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void func_L39_0061DC08(s32 type) {
    s32 i;
    S_61AEB0 *guber;
    D_L39_0024CE40_0061DC08.used[type] = 0;
    D_L39_0024CE80[type] = (u8 *)D_L39_00343310;
    D_L39_0024CE40_0061DC08.free[type] = (S_61AEB0 *)D_L39_0024CE80[type];
    for (i = 0; i < D_L39_00245EE0_0061DC08[type]; i++) {
        guber = (S_61AEB0 *)(D_L39_0024CE80[type] + i * D_L39_00245F00[type]);
        guber->vt = D_L39_00246280;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (S_61AEB0 *)(D_L39_0024CE80[type] + (i - 1) * D_L39_00245F00[type]);
        }
        if (i == D_L39_00245EE0_0061DC08[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (S_61AEB0 *)(D_L39_0024CE80[type] + (i + 1) * D_L39_00245F00[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DC08 */

/* localdecomp:start func_L39_0061DD20 */
extern const s32 D_L39_00245EE0_0061DD20[8] __attribute__((section(".sdata")));
extern S_61AEB0 *D_L39_0024CE40_0061DD20[2][8] __attribute__((section(".sdata")));
extern S_61AEB0 *D_L39_00343318[];
extern V_61AEB0 D_L39_002462C0[] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 5): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void func_L39_0061DD20(s32 type) {
    s32 i;
    S_61AEB0 *guber;
    D_L39_0024CE40_0061DD20[0][type] = 0;
    D_L39_0024CE80[type] = (u8 *)D_L39_00343318;
    D_L39_0024CE40_0061DD20[1][type] = (S_61AEB0 *)D_L39_00343318;
    for (i = 0; i < D_L39_00245EE0_0061DD20[type]; i++) {
        guber = (S_61AEB0 *)(D_L39_0024CE80[type] + i * D_L39_00245F00[type]);
        guber->vt = D_L39_002462C0;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (S_61AEB0 *)(D_L39_0024CE80[type] + (i - 1) * D_L39_00245F00[type]);
        }
        if (i == D_L39_00245EE0_0061DD20[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (S_61AEB0 *)(D_L39_0024CE80[type] + (i + 1) * D_L39_00245F00[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DD20 */

/* localdecomp:start func_L39_0061DE38 */
extern const s32 D_L39_00245EE0_0061DE38[8] __attribute__((section(".sdata")));
extern S_61AEB0 *D_L39_0024CE40_0061DE38[2][8] __attribute__((section(".sdata")));
extern S_61AEB0 *D_L39_00343320[];
extern V_61AEB0 D_L39_00246308[] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 6): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void func_L39_0061DE38(s32 type) {
    s32 i;
    S_61AEB0 *guber;
    D_L39_0024CE40_0061DE38[0][type] = 0;
    D_L39_0024CE80[type] = (u8 *)D_L39_00343320;
    D_L39_0024CE40_0061DE38[1][type] = (S_61AEB0 *)D_L39_00343320;
    for (i = 0; i < D_L39_00245EE0_0061DE38[type]; i++) {
        guber = (S_61AEB0 *)(D_L39_0024CE80[type] + i * D_L39_00245F00[type]);
        guber->vt = D_L39_00246308;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (S_61AEB0 *)(D_L39_0024CE80[type] + (i - 1) * D_L39_00245F00[type]);
        }
        if (i == D_L39_00245EE0_0061DE38[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (S_61AEB0 *)(D_L39_0024CE80[type] + (i + 1) * D_L39_00245F00[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DE38 */

/* localdecomp:start func_L39_0061DF50 */
/* The used and free list heads of the 8 guber types, as one table. */
typedef struct {
    S_61AEB0 *used[8];
    S_61AEB0 *free[8];
} Lists_0061DF50;

extern Lists_0061DF50 D_L39_0024CE40_0061DF50 __attribute__((section(".sdata")));
extern const s32 D_L39_00245EE0_0061DF50[8] __attribute__((section(".sdata")));
extern S_61AEB0 D_L39_00343328[];
extern V_61AEB0 D_L39_00246348[] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 7): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void func_L39_0061DF50(s32 type) {
    s32 i;
    S_61AEB0 *guber;

    D_L39_0024CE40_0061DF50.used[type] = 0;
    D_L39_0024CE80[type] = (u8 *)D_L39_00343328;
    D_L39_0024CE40_0061DF50.free[type] = D_L39_00343328;
    for (i = 0; i < D_L39_00245EE0_0061DF50[type]; i++) {
        guber = (S_61AEB0 *)(D_L39_0024CE80[type] + i * D_L39_00245F00[type]);
        guber->vt = D_L39_00246348;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (S_61AEB0 *)(D_L39_0024CE80[type] + (i - 1) * D_L39_00245F00[type]);
        }
        if (i == D_L39_00245EE0_0061DF50[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (S_61AEB0 *)(D_L39_0024CE80[type] + (i + 1) * D_L39_00245F00[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DF50 */
