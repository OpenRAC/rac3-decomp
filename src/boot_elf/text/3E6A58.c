#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
void func_00389D60(void (*callback)(s32), s32 argument);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
void func_00389F18(void (*callback)(s32), s32 argument);
extern s32 func_003E6D68();
extern void func_003E6DB0(void *);
extern void func_003E6E18();
extern void func_003E6E50();
extern void func_003E6EE0(void *);
extern void func_003E6F70();
extern s32 func_003E6AD8();
extern void *func_003E6A58();
extern void *func_003E6BB0();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E6A58 */
typedef struct { u32 key; void *val; } HE_400;
typedef struct { s32 f0; s32 n; HE_400 e[0x400]; } HT_400;
extern u8 D_001DAA08_003E6A58[];
/* Looks up id key in a 0x400-entry open-addressed hash table with double hashing. Returns the
   stored value, or 0 if absent; removed entries are skipped. */
void *func_003E6A58(HT_400 *table, u32 id) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        s32 slot = ((id & 0x3FF) + ((id % 0x3FF) * i + i)) & 0x3FF;
        void *value = table->e[slot].val;
        if (value == 0) return 0;
        if (table->e[slot].key == id && value != D_001DAA08_003E6A58) return value;
    }
    return 0;
}
/* localdecomp:end func_003E6A58 */

/* localdecomp:start func_003E6AD8 */
extern void *func_003E6A58();
typedef struct { u32 key; void *val; } HE_3E11D0;
typedef struct { s32 f0; s32 n; HE_3E11D0 e[0x400]; } HT_3E11D0;
extern u8 D_001DAA08_003E6AD8[];
/* Inserts val under id key into the hash table. Returns 0 if the table is full or the id is
   already there, else 1. */
s32 func_003E6AD8(HT_3E11D0 *table, u32 id, void *element) {
    s32 i;
    s32 slot;
    if (table->n >= 0x400) return 0;
    if (((void *(*)(void))func_003E6A58)()) return 0;
    for (i = 0; i < 0x400; i++) {
        slot = ((id & 0x3FF) + ((id % 0x3FF) * i + i)) & 0x3FF;
        if (table->e[slot].val == 0 || table->e[slot].val == D_001DAA08_003E6AD8) {
            table->e[slot].val = element;
            table->e[slot].key = id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E6AD8 */

/* localdecomp:start func_003E6BB0 */
extern u8 D_001DAA08;
/* Removes id key from the hash table, leaving a removed-entry marker. Returns the value that was
   stored, or 0. */
void *func_003E6BB0(HT_400 *table, u32 id) {
    s32 i;
    for (i = 0; i < 0x400; i++) {
        s32 slot = ((id & 0x3FF) + ((id % 0x3FF) * i + i)) & 0x3FF;
        void *value = table->e[slot].val;
        if (value == 0) return 0;
        if (value != &D_001DAA08 && table->e[slot].key == id) {
            table->e[slot].val = &D_001DAA08;
            table->n--;
            return value;
        }
    }
    return 0;
}
/* localdecomp:end func_003E6BB0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E6C40);

/* localdecomp:start func_003E6C78 */
typedef struct O { struct VT *vt; u8 pad[0x18]; } O;
struct VT { u8 pad[0x10]; void (*fn)(O *, s32); };
extern u8 D_001DA8F8;
extern u8 D_001DA930[];
/* Exit handler: destroys the two static GUI heap objects, last first. */
void func_003E6C78(void) {
    O *heaps = (O *)&D_001DA8F8;
    O *heap;
    if (heaps != 0) {
        heap = (O *)D_001DA930;
        if (heap != heaps) {
            do {
                heap--;
                heap->vt->fn(heap, 0);
            } while (heap != heaps);
        }
    }
}
/* localdecomp:end func_003E6C78 */

/* localdecomp:start func_003E6CD8 */
extern s32 D_001DA8F8_003E6CD8;
extern s32 D_001DA930_003E6CD8;
typedef struct { u8 p[0x1C]; } E_3E13D0;
extern void **func_003F25C0(void **);
extern void func_116FD0();
/* Returns static GUI heap object idx (of two, 0x1C bytes each), constructing both and
   registering the exit handler on first use. */
s32 func_003E6CD8(s32 index) {
    s32 i;
    E_3E13D0 *heap;
    if (D_001DA930_003E6CD8 == 0) {
        heap = (E_3E13D0 *)&D_001DA8F8_003E6CD8;
        i = 1;
        do {
            func_003F25C0((void **)heap);
            i--;
            heap++;
        } while (i != -1);
        D_001DA930_003E6CD8 = 1;
        func_116FD0(func_003E6C78);
    }
    return (s32)&((E_3E13D0 *)&D_001DA8F8_003E6CD8)[index];
}
/* localdecomp:end func_003E6CD8 */

/* localdecomp:start func_003E6D68 */
typedef struct { u8 pad0[0x20]; s32 *slots[12]; } S_003E1460_inner;
typedef struct { u8 pad0[4]; S_003E1460_inner *f4; } S_003E1460_outer;

/* Stores the object in entry number index (under 12) of the object table at +0x20 of the
   manager's data, unless the slot holds an object whose first word is 4. Returns 1 if stored. */
s32 func_003E6D68(S_003E1460_outer *manager, u32 index, s32 *object) {
    s32 **entry;

    if (index < 12) {
        { s32 **slots = manager->f4->slots; entry = &slots[index]; }
        if (*entry == 0 || (**entry ^ 4) != 0) {
            *entry = object;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E6D68 */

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
/* localdecomp:start func_003E6DB0 */
/* Calls the virtual method at vtable +0x10 on each of the 12 objects registered in the manager's
   table. */
void func_003E6DB0(void *manager) {
    int i;
    Root_003E14A8 *gui = manager;
    Entry_003E14A8 *entry;
    register CallbackVtable_003E14A8 *vtable __asm__("$3");
    register void (*callback)(void *) __asm__("$2");

    for (i = 0; i < 12; i++) {
        entry = gui->container->slots[i];
        if (entry != 0) {
            vtable = entry->vtable;
            callback = vtable->callback;
            callback(entry);
        }
    }
}
/* localdecomp:end func_003E6DB0 */

/* localdecomp:start func_003E6E18 */
extern void func_003E62E0(void *);
 
typedef struct { void *arr[5]; s32 idx; } S_3E1510;
 
/* Updates the manager's current context, if there is one. */
void func_003E6E18(void *manager) {
    S_3E1510 *data = *(S_3E1510 **)((u8 *)manager + 0x4);
    void *context = data->arr[data->idx];
    if (context != 0) {
        func_003E62E0(context);
    }
}
/* localdecomp:end func_003E6E18 */

/* localdecomp:start func_003E6E50 */
typedef struct { u8 pad[0x64]; void (*fn[4])(void); s32 count; } Q_3E1548;
typedef struct { s32 pad; Q_3E1548 *q; } S_3E1548;
/* Runs and clears the callbacks queued in the list at +0x64 of the manager's data. */
void func_003E6E50(S_3E1548 *manager) {
    s32 i;
    for (i = 0; i < manager->q->count; i++) {
        if (manager->q->fn[i]) {
            manager->q->fn[i]();
            manager->q->fn[i] = 0;
        }
    }
    manager->q->count = 0;
}
/* localdecomp:end func_003E6E50 */

/* localdecomp:start func_003E6EE0 */
typedef struct { u8 pad[0x50]; void (*fn[4])(void); s32 count; } Q_3E15D8;
typedef struct { s32 pad; Q_3E15D8 *q; } S_3E15D8;
/* Runs and clears the callbacks queued in the list at +0x50 of the manager's data. */
void func_003E6EE0(void *manager) {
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
/* localdecomp:end func_003E6EE0 */

/* localdecomp:start func_003E6F70 */
extern void func_003E7540();
extern void func_003E6480(s32);
extern void func_003E7598(void);
typedef struct { s32 a[5]; s32 idx; } Q_3E1668;
typedef struct { s32 pad; Q_3E1668 *q; } S_3E1668;
/* Draws the manager's current context between the GUI draw begin and end routines. */
void func_003E6F70(S_3E1668 *manager) {
    s32 context; func_003E7540(manager); context = manager->q->a[manager->q->idx]; if (context) func_003E6480(context); func_003E7598();
}
/* localdecomp:end func_003E6F70 */
