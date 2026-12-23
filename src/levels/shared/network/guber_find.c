#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/guber_find.h"

/* The guber pools (multiplayer network objects). Each of the 8 types has its used and free lists,
   its pool's base, entry count and entry size; the tables are small data in the multiplayer
   levels (inside their $gp window), which this file's code reaches with lui/addiu. */
struct Guber;

typedef struct {
    u8 pad[8];
    void (*init)(struct Guber *);
    void (*fn)(struct Guber *);
} GuberVtbl;

typedef struct Guber {
    u32 uid;
    s32 owner;
    s32 state;
    struct Guber *next;
    struct Guber *prev;
    GuberVtbl *vt;
} Guber;

extern Guber *guber_used_lists[8] __attribute__((section(".sdata")));
extern Guber *guber_free_lists[8] __attribute__((section(".sdata")));
extern u8 *guber_pool_bases[8] __attribute__((section(".sdata")));
extern s32 guber_pool_counts[8] __attribute__((section(".sdata")));
extern s32 guber_pool_entry_sizes[8] __attribute__((section(".sdata")));
extern s32 guber_host_index[] __attribute__((section(".sdata")));
extern s32 guber_client_index[] __attribute__((section(".sdata")));

/* localdecomp:start func_L39_0061D1D8 */
extern void *guber_find_player(u32 uid);
extern void *vehicle_find(u32 uid);
extern void *guber_find_unit(u32 uid);

/* Returns the guber with the given UID, or 0. Types 0, 2 and 3 (players, units, vehicles) have
   their own lookups; for the others the pool entry at the UID's index is tried first, then the
   used list. Freed entries are not returned. */
void *guber_find(u32 uid) {
    s32 type;
    s32 index;
    Guber *guber;

    if (uid == -1) {
        return 0;
    }
    type = (uid >> 24) & 0xF;
    index = uid & 0xFFF;
    if (type == 0) {
        return guber_find_player(uid);
    }
    if (type == 3) {
        return vehicle_find(uid);
    }
    if (type == 2) {
        return guber_find_unit(uid);
    }
    guber = (Guber *)(guber_pool_bases[type] + index * guber_pool_entry_sizes[type]);
    if (guber->uid == uid && guber->state != 2) {
        return guber;
    }
    for (guber = guber_used_lists[type]; guber != 0; guber = guber->next) {
        if (guber->uid == uid && guber->state != 2) {
            return guber;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0061D1D8 */

/* localdecomp:start func_L39_0061D2D8 */
extern u32 guber_make_uid(s32 type, s32 creator, s32 index);
extern void guber_owned_add(Guber *p, s32 a1);

/* Takes a guber of the given type off its free list, puts it on the used list, gives it a new
   UID and runs its init. A creator of -1 means this console; when this console is the owner it
   is also added to the owned records. Returns 0 when the pool is full. */
Guber *guber_alloc(s32 type, s32 creator, s32 owner) {
    Guber **free_head;
    Guber **used_head;
    Guber *guber;
    Guber *next;

    if (creator == -1) {
        creator = guber_client_index[0];
    }
    free_head = &guber_free_lists[type];
    used_head = &guber_used_lists[type];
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
        guber->uid = guber_make_uid(type, creator, ((u8 *)guber - guber_pool_bases[type]) / guber_pool_entry_sizes[type]);
        guber->state = 1;
        guber->owner = owner;
        guber->vt->init(guber);
        if (guber_client_index[0] != -1 && owner == guber_client_index[0]) {
            guber_owned_add(guber, 1);
        }
        return guber;
    }
    return 0;
}
/* localdecomp:end func_L39_0061D2D8 */

/* localdecomp:start func_L39_0061D3F0 */
/* The UID the next guber of `type` would get (-1 when its pool is full). */
u32 guber_next_uid(s32 type, s32 creator) {
    Guber *guber;
    u32 uid;

    guber = guber_free_lists[type];
    if (creator == -1) {
        creator = guber_client_index[0];
    }
    if (guber == 0) {
        uid = -1;
    } else {
        uid = guber_make_uid(type, creator, ((u8 *)guber - guber_pool_bases[type]) / guber_pool_entry_sizes[type]);
    }
    return uid;
}
/* localdecomp:end func_L39_0061D3F0 */

/* localdecomp:start func_L39_0061D470 */
/* Like guber_alloc, but for a UID made elsewhere (by another console): takes a free guber of the
   type in the UID, gives it that UID and runs its init. Returns 0 when the pool is full. */
Guber *guber_alloc_uid(u32 uid, s32 owner) {
    s32 type = (uid >> 24) & 0xF;
    Guber **free_head = &guber_free_lists[type];
    Guber **used_head = &guber_used_lists[type];
    Guber *guber = *free_head;
    Guber *next;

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
        if (guber_client_index[0] != -1 && owner == guber_client_index[0]) {
            guber_owned_add(guber, 1);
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
} GuberUidBits;

extern void guber_owned_remove(Guber *p);

/* Frees a guber: marks it freed, drops it from the owned records when this console owns it, and
   moves it from the used list to the free list. Returns the guber that followed it on the used
   list. */
Guber *guber_free(Guber *guber) {
    Guber **free_head = &guber_free_lists[((GuberUidBits *)&guber->uid)->type];
    Guber **used_head = &guber_used_lists[((GuberUidBits *)&guber->uid)->type];
    Guber *next = guber->next;
    s32 my_index = guber_client_index[0];

    guber->state = 2;
    if (my_index != -1 && guber->owner == my_index) {
        guber_owned_remove(guber);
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
void guber_update_all(void) {
    s32 i;
    Guber *guber;
    Guber *current;

    for (i = 0; i < 8; i++) {
        guber = guber_used_lists[i];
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
    Guber base;
    u8 pad18[0x14];
    u8 f2C;
} GuberType7;

/* When this console is the host, adds every guber that has no owner to the owned records, except
   type 7 gubers with their flag at +0x2C set. */
void guber_claim_unowned(void) {
    s32 i;
    Guber *guber;
    s32 unowned;

    if (guber_host_index[0] == guber_client_index[0]) {
        for (i = 0; i < 8; i++) {
            guber = guber_used_lists[i];
            while (guber != 0) {
                unowned = guber->owner == -1;
                if (unowned) {
                    if (((guber->uid & 0xF000000) >> 24) == 7 && ((GuberType7 *)guber)->f2C) {
                        unowned = 0;
                    }
                    if (unowned) {
                        guber_owned_add(guber, 1);
                    }
                }
                guber = guber->next;
            }
        }
    }
}
/* localdecomp:end func_L39_0061D6A8 */

/* localdecomp:start func_L39_0061D780 */
extern s32 moby_get_guber(void *a0);
/* Returns the UID of the moby's guber, or 0xFFFFFFFF when it has none. */
u32 moby_guber_uid(void) {
    s32 *uid_ptr = ((s32 * (*)(void))moby_get_guber)();
    if (uid_ptr) return *uid_ptr;
    return 0xFFFFFFFF;
}
/* localdecomp:end func_L39_0061D780 */

/* localdecomp:start func_L39_0061D7B0 */
typedef s32 (*Fn_0061B038)(void *);
extern Fn_0061B038 *moby_class_interface(void);
/* Returns the guber of a moby, asked from its class interface; 0 when there is no moby. */
s32 moby_get_guber(void *moby) {
    s32 guber;
    if (moby) {
        guber = moby_class_interface()[1](moby);
    } else {
        guber = 0;
    }
    return guber;
}
/* localdecomp:end func_L39_0061D7B0 */

/* localdecomp:start func_L39_0061D7F8 */
/* Stores a guber in the moby's +0x90. */
void moby_set_guber(s32 guber, void *moby) {
    *(s32 *)((u8 *)moby + 0x90) = guber;
}
/* localdecomp:end func_L39_0061D7F8 */

/* localdecomp:start func_L39_0061D800 */
/* A guber UID: creator << 28 | type << 24 | generation << 12 | index. A free entry (state 0 or
   2) gets its next generation. */
u32 guber_make_uid(s32 type, s32 creator, s32 index) {
    Guber *entry;
    s32 generation;

    entry = (Guber *)(guber_pool_bases[type] + index * guber_pool_entry_sizes[type]);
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
s32 moby_guber_pointer(void *moby) {
    return (*(s32 *)((u8 *)moby + 0x90));
}
/* localdecomp:end func_L39_0061D8B8 */

/* localdecomp:start func_L39_0061D8C0 */
extern u8 guber_pool_type1[];
extern GuberVtbl guber_vtable_type1 __attribute__((section(".sdata")));
typedef struct {
    Guber *used[8];
    Guber *free[8];
} P_0061D8C0;
extern P_0061D8C0 guber_used_lists_0061D8C0 __attribute__((section(".sdata")));

extern const s32 guber_pool_counts_0061D8C0[8] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 1): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void guber_pool_init_type1(s32 type) {
    s32 i;
    Guber *guber;

    guber_pool_bases[type] = guber_pool_type1;
    guber_used_lists_0061D8C0.used[type] = 0;
    guber_used_lists_0061D8C0.free[type] = (Guber *)guber_pool_type1;
    for (i = 0; i < guber_pool_counts_0061D8C0[type]; i++) {
        guber = (Guber *)(guber_pool_bases[type] + i * guber_pool_entry_sizes[type]);
        guber->vt = &guber_vtable_type1;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (Guber *)(guber_pool_bases[type] + (i - 1) * guber_pool_entry_sizes[type]);
        }
        if (i == guber_pool_counts_0061D8C0[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (Guber *)(guber_pool_bases[type] + (i + 1) * guber_pool_entry_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061D8C0 */

/* localdecomp:start func_L39_0061D9D8 */
extern u8 guber_pool_type2[];
extern GuberVtbl guber_vtable_type2 __attribute__((section(".sdata")));
typedef struct {
    Guber *used[8];
    Guber *free[8];
} P_0061D9D8;
extern P_0061D9D8 guber_used_lists_0061D9D8 __attribute__((section(".sdata")));

extern const s32 guber_pool_counts_0061D9D8[8] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 2): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void guber_pool_init_type2(s32 type) {
    s32 i;
    Guber *guber;

    guber_pool_bases[type] = guber_pool_type2;
    guber_used_lists_0061D9D8.used[type] = 0;
    guber_used_lists_0061D9D8.free[type] = (Guber *)guber_pool_type2;
    for (i = 0; i < guber_pool_counts_0061D9D8[type]; i++) {
        guber = (Guber *)(guber_pool_bases[type] + i * guber_pool_entry_sizes[type]);
        guber->vt = &guber_vtable_type2;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (Guber *)(guber_pool_bases[type] + (i - 1) * guber_pool_entry_sizes[type]);
        }
        if (i == guber_pool_counts_0061D9D8[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (Guber *)(guber_pool_bases[type] + (i + 1) * guber_pool_entry_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061D9D8 */

/* localdecomp:start func_L39_0061DAF0 */
extern Guber *guber_pool_type3[];
extern GuberVtbl guber_vtable_type3[] __attribute__((section(".sdata")));
typedef struct { Guber *used[8]; Guber *free[8]; } T_0061DAF0;
extern T_0061DAF0 guber_used_lists_0061DAF0 __attribute__((section(".sdata")));
extern const s32 guber_pool_counts_0061DAF0[8] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 3): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void guber_pool_init_type3(s32 type) {
    s32 i;
    Guber *guber;
    guber_used_lists_0061DAF0.used[type] = 0;
    guber_pool_bases[type] = (u8 *)guber_pool_type3;
    guber_used_lists_0061DAF0.free[type] = (Guber *)guber_pool_bases[type];
    for (i = 0; i < guber_pool_counts_0061DAF0[type]; i++) {
        guber = (Guber *)(guber_pool_bases[type] + i * guber_pool_entry_sizes[type]);
        guber->vt = guber_vtable_type3;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (Guber *)(guber_pool_bases[type] + (i - 1) * guber_pool_entry_sizes[type]);
        }
        if (i == guber_pool_counts_0061DAF0[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (Guber *)(guber_pool_bases[type] + (i + 1) * guber_pool_entry_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DAF0 */

/* localdecomp:start func_L39_0061DC08 */
extern Guber *guber_pool_type4[];
extern GuberVtbl guber_vtable_type4[] __attribute__((section(".sdata")));
typedef struct { Guber *used[8]; Guber *free[8]; } T_0061DC08;
extern T_0061DC08 guber_used_lists_0061DC08 __attribute__((section(".sdata")));
extern const s32 guber_pool_counts_0061DC08[8] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 4): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void guber_pool_init_type4(s32 type) {
    s32 i;
    Guber *guber;
    guber_used_lists_0061DC08.used[type] = 0;
    guber_pool_bases[type] = (u8 *)guber_pool_type4;
    guber_used_lists_0061DC08.free[type] = (Guber *)guber_pool_bases[type];
    for (i = 0; i < guber_pool_counts_0061DC08[type]; i++) {
        guber = (Guber *)(guber_pool_bases[type] + i * guber_pool_entry_sizes[type]);
        guber->vt = guber_vtable_type4;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (Guber *)(guber_pool_bases[type] + (i - 1) * guber_pool_entry_sizes[type]);
        }
        if (i == guber_pool_counts_0061DC08[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (Guber *)(guber_pool_bases[type] + (i + 1) * guber_pool_entry_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DC08 */

/* localdecomp:start func_L39_0061DD20 */
extern const s32 guber_pool_counts_0061DD20[8] __attribute__((section(".sdata")));
extern Guber *guber_used_lists_0061DD20[2][8] __attribute__((section(".sdata")));
extern Guber *guber_pool_type5[];
extern GuberVtbl guber_vtable_type5[] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 5): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void guber_pool_init_type5(s32 type) {
    s32 i;
    Guber *guber;
    guber_used_lists_0061DD20[0][type] = 0;
    guber_pool_bases[type] = (u8 *)guber_pool_type5;
    guber_used_lists_0061DD20[1][type] = (Guber *)guber_pool_type5;
    for (i = 0; i < guber_pool_counts_0061DD20[type]; i++) {
        guber = (Guber *)(guber_pool_bases[type] + i * guber_pool_entry_sizes[type]);
        guber->vt = guber_vtable_type5;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (Guber *)(guber_pool_bases[type] + (i - 1) * guber_pool_entry_sizes[type]);
        }
        if (i == guber_pool_counts_0061DD20[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (Guber *)(guber_pool_bases[type] + (i + 1) * guber_pool_entry_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DD20 */

/* localdecomp:start func_L39_0061DE38 */
extern const s32 guber_pool_counts_0061DE38[8] __attribute__((section(".sdata")));
extern Guber *guber_used_lists_0061DE38[2][8] __attribute__((section(".sdata")));
extern Guber *guber_pool_type6[];
extern GuberVtbl guber_vtable_type6[] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 6): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void guber_pool_init_type6(s32 type) {
    s32 i;
    Guber *guber;
    guber_used_lists_0061DE38[0][type] = 0;
    guber_pool_bases[type] = (u8 *)guber_pool_type6;
    guber_used_lists_0061DE38[1][type] = (Guber *)guber_pool_type6;
    for (i = 0; i < guber_pool_counts_0061DE38[type]; i++) {
        guber = (Guber *)(guber_pool_bases[type] + i * guber_pool_entry_sizes[type]);
        guber->vt = guber_vtable_type6;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (Guber *)(guber_pool_bases[type] + (i - 1) * guber_pool_entry_sizes[type]);
        }
        if (i == guber_pool_counts_0061DE38[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (Guber *)(guber_pool_bases[type] + (i + 1) * guber_pool_entry_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DE38 */

/* localdecomp:start func_L39_0061DF50 */
/* The used and free list heads of the 8 guber types, as one table. */
typedef struct {
    Guber *used[8];
    Guber *free[8];
} GuberTypeLists;

extern GuberTypeLists guber_used_lists_0061DF50 __attribute__((section(".sdata")));
extern const s32 guber_pool_counts_0061DF50[8] __attribute__((section(".sdata")));
extern Guber guber_pool_type7[];
extern GuberVtbl guber_vtable_type7[] __attribute__((section(".sdata")));

/* Initializes the guber pool of a type (called with 7): sets the pool base, empties the used
   list and chains every entry, with this type's vtable, into the free list. */
void guber_pool_init_type7(s32 type) {
    s32 i;
    Guber *guber;

    guber_used_lists_0061DF50.used[type] = 0;
    guber_pool_bases[type] = (u8 *)guber_pool_type7;
    guber_used_lists_0061DF50.free[type] = guber_pool_type7;
    for (i = 0; i < guber_pool_counts_0061DF50[type]; i++) {
        guber = (Guber *)(guber_pool_bases[type] + i * guber_pool_entry_sizes[type]);
        guber->vt = guber_vtable_type7;
        if (i == 0) {
            guber->prev = 0;
        } else {
            guber->prev = (Guber *)(guber_pool_bases[type] + (i - 1) * guber_pool_entry_sizes[type]);
        }
        if (i == guber_pool_counts_0061DF50[type] - 1) {
            guber->next = 0;
        } else {
            guber->next = (Guber *)(guber_pool_bases[type] + (i + 1) * guber_pool_entry_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061DF50 */
