#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003E69B0();
extern void func_003E69F8(void *);
extern void func_003E6A60();
extern void func_003E6A98();
extern void func_003E6B28(void *);
extern void func_003E6BB8();
extern s32 func_003E6720();
extern void *func_003E66A0();
extern void *func_003E67F8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E66A0 */
typedef struct { u32 key; void *val; } HE_400;
typedef struct { s32 f0; s32 n; HE_400 e[0x400]; } HT_400;
extern u8 D_001DAA08_003E66A0[];
/* Looks up key in a 0x400-entry hash table with double hashing; returns its value or 0. The
   marker D_001DAA08 stands for a removed entry. */
void *func_003E66A0(HT_400 *table, u32 key) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        s32 slot = ((key & 0x3FF) + ((key % 0x3FF) * i + i)) & 0x3FF;
        void *value = table->e[slot].val;
        if (value == 0) return 0;
        if (table->e[slot].key == key && value != D_001DAA08_003E66A0) return value;
    }
    return 0;
}
/* localdecomp:end func_003E66A0 */

/* localdecomp:start func_003E6720 */
extern void *func_003E66A0();
typedef struct { u32 key; void *val; } HE_3E11D0;
typedef struct { s32 f0; s32 n; HE_3E11D0 e[0x400]; } HT_3E11D0;
extern u8 D_001DAA08_003E6720[];
/* Inserts val under key into the hash table, reusing removed entries. Returns 0 if the table is
   full or the key already exists. */
s32 func_003E6720(HT_3E11D0 *table, u32 key, void *value) {
    s32 i;
    s32 slot;
    if (table->n >= 0x400) return 0;
    if (((void *(*)(void))func_003E66A0)()) return 0;
    for (i = 0; i < 0x400; i++) {
        slot = ((key & 0x3FF) + ((key % 0x3FF) * i + i)) & 0x3FF;
        if (table->e[slot].val == 0 || table->e[slot].val == D_001DAA08_003E6720) {
            table->e[slot].val = value;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E6720 */

/* localdecomp:start func_003E67F8 */
extern u8 D_001DAA08;
/* Removes key from the hash table, leaving the removed-entry marker, and returns the value it
   had (0 if absent). */
void *func_003E67F8(HT_400 *table, u32 key) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        s32 slot = ((key & 0x3FF) + ((key % 0x3FF) * i + i)) & 0x3FF;
        void *value = table->e[slot].val;
        if (value == 0) return 0;
        if (value != &D_001DAA08 && table->e[slot].key == key) {
            table->e[slot].val = &D_001DAA08;
            table->n--;
            return value;
        }
    }
    return 0;
}
/* localdecomp:end func_003E67F8 */

LINKER_REMNANT("asm/remnants", func_003E6888);

/* localdecomp:start func_003E68C0 */
typedef struct O { struct VT *vt; u8 pad[0x18]; } O;
struct VT { u8 pad[0x10]; void (*fn)(O *, s32); };
extern u8 D_001DA8F8;
extern u8 D_001DA930[];
/* Exit handler: destroys the two GUI memory pool objects, last first. */
void func_003E68C0(void) {
    O *pools = (O *)&D_001DA8F8;
    O *pool;
    if (pools != 0) {
        pool = (O *)D_001DA930;
        if (pool != pools) {
            do {
                pool--;
                pool->vt->fn(pool, 0);
            } while (pool != pools);
        }
    }
}
/* localdecomp:end func_003E68C0 */

/* localdecomp:start func_003E6920 */
extern s32 D_001DA8F8_003E6920;
extern s32 D_001DA930_003E6920;
typedef struct { u8 p[0x1C]; } E_3E13D0;
extern void **func_003F2208(void **);
extern void func_116FD0();
/* Returns GUI memory pool object idx (0 or 1), constructing both and registering their exit
   handler on first use. */
s32 func_003E6920(s32 index) {
    s32 i;
    E_3E13D0 *pool;
    if (D_001DA930_003E6920 == 0) {
        pool = (E_3E13D0 *)&D_001DA8F8_003E6920;
        i = 1;
        do {
            func_003F2208((void **)pool);
            i--;
            pool++;
        } while (i != -1);
        D_001DA930_003E6920 = 1;
        func_116FD0(func_003E68C0);
    }
    return (s32)&((E_3E13D0 *)&D_001DA8F8_003E6920)[index];
}
/* localdecomp:end func_003E6920 */

/* localdecomp:start func_003E69B0 */
typedef struct { u8 pad0[0x20]; s32 *slots[12]; } S_003E1460_inner;
typedef struct { u8 pad0[4]; S_003E1460_inner *f4; } S_003E1460_outer;

/* Puts object arg2 into slot arg1 (below 12) of the GUI manager's object table at +0x20 if the
   slot is empty or the object there does not start with 4. Returns 1 when stored. */
s32 func_003E69B0(S_003E1460_outer *manager, u32 index, s32 *object) {
    s32 **slot;

    if (index < 12) {
        { s32 **b = manager->f4->slots; slot = &b[index]; }
        if (*slot == 0 || (**slot ^ 4) != 0) {
            *slot = object;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E69B0 */

typedef struct CallbackVtable_003E14A8 {
    unsigned char padding[0x10];
    void (*callback)(void *);
} CallbackVtable_003E14A8;
typedef struct Entry_003E14A8 {
    unsigned char padding[4];
    CallbackVtable_003E14A8 *vtable;
} Entry_003E14A8;
typedef struct Container_003E14A8 {
    unsigned char padding[0x20];
    Entry_003E14A8 *slots[12];
} Container_003E14A8;
typedef struct Root_003E14A8 {
    unsigned char padding[4];
    Container_003E14A8 *container;
} Root_003E14A8;
/* localdecomp:start func_003E69F8 */
/* Calls the method at vtable offset 0x10 of every object in the GUI manager's 12-slot table. */
void func_003E69F8(void *manager) {
    int index;
    Root_003E14A8 *gui = manager;
    Entry_003E14A8 *entry;
    register CallbackVtable_003E14A8 *vtable __asm__("$3");
    register void (*callback)(void *) __asm__("$2");

    for (index = 0; index < 12; index++) {
        entry = gui->container->slots[index];
        if (entry != 0) {
            vtable = entry->vtable;
            callback = vtable->callback;
            callback(entry);
        }
    }
}
/* localdecomp:end func_003E69F8 */

/* localdecomp:start func_003E6A60 */
extern void func_003E5F28(void *);
 
typedef struct { void *arr[5]; s32 idx; } S_3E1510;
 
/* Updates the GUI manager's current page, if there is one. */
void func_003E6A60(void *manager) {
    S_3E1510 *pages = *(S_3E1510 **)((u8 *)manager + 0x4);
    void *page = pages->arr[pages->idx];
    if (page != 0) {
        func_003E5F28(page);
    }
}
/* localdecomp:end func_003E6A60 */

/* localdecomp:start func_003E6A98 */
typedef struct { u8 pad[0x64]; void (*fn[4])(void); s32 count; } Q_3E1548;
typedef struct { s32 pad; Q_3E1548 *q; } S_3E1548;
/* Runs and clears the callbacks queued at +0x64 of the GUI manager's data (up to 4) and resets
   their count. */
void func_003E6A98(S_3E1548 *manager) {
    s32 i;
    for (i = 0; i < manager->q->count; i++) {
        if (manager->q->fn[i]) {
            manager->q->fn[i]();
            manager->q->fn[i] = 0;
        }
    }
    manager->q->count = 0;
}
/* localdecomp:end func_003E6A98 */

/* localdecomp:start func_003E6B28 */
typedef struct { u8 pad[0x50]; void (*fn[4])(void); s32 count; } Q_3E15D8;
typedef struct { s32 pad; Q_3E15D8 *q; } S_3E15D8;
/* Runs and clears the callbacks queued at +0x50 of the GUI manager's data (up to 4) and resets
   their count. */
void func_003E6B28(void *manager) {
    S_3E15D8 *gui = (S_3E15D8 *)manager;
    s32 i;
    for (i = 0; i < gui->q->count; i++) {
        if (gui->q->fn[i]) {
            gui->q->fn[i]();
            gui->q->fn[i] = 0;
        }
    }
    gui->q->count = 0;
}
/* localdecomp:end func_003E6B28 */

/* localdecomp:start func_003E6BB8 */
extern void func_003E7188();
extern void func_003E60C8(s32);
extern void func_003E71E0(void);
typedef struct { s32 a[5]; s32 idx; } Q_3E1668;
typedef struct { s32 pad; Q_3E1668 *q; } S_3E1668;
/* Draws the GUI manager's current page, between its setup and teardown calls. */
void func_003E6BB8(S_3E1668 *manager) {
    s32 page; func_003E7188(manager); page = manager->q->a[manager->q->idx]; if (page) func_003E60C8(page); func_003E71E0();
}
/* localdecomp:end func_003E6BB8 */
