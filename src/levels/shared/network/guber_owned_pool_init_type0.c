#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/guber_owned_pool_init_type0.h"

/* localdecomp:start func_L39_0061E3B8 */
struct PooledOwnedGuber;

typedef struct {
    u8 pad[8];
    void (*init)(struct PooledOwnedGuber *);
    void (*fn)(struct PooledOwnedGuber *);
} PooledOwnedGuberVtable;

typedef struct PooledOwnedGuber {
    u32 uid;
    struct PooledOwnedGuber *next;
    struct PooledOwnedGuber *prev;
    PooledOwnedGuberVtable *vt;
} PooledOwnedGuber;

/* The used and free list heads of the 8 guber types, as one table. */
typedef struct {
    PooledOwnedGuber *used[8];
    PooledOwnedGuber *free[8];
} OwnedGuberListTable;

extern OwnedGuberListTable guber_owned_used_lists_0061E3B8 __attribute__((section(".sdata")));
extern u8 *guber_owned_pool_bases[8] __attribute__((section(".sdata")));
extern const s32 D_L39_00245FB0_0061E3B8[8] __attribute__((section(".sdata")));
extern s32 guber_owned_record_sizes[8] __attribute__((section(".sdata")));
extern PooledOwnedGuber guber_owned_pool_type0[];
extern PooledOwnedGuberVtable guber_owned_vtable_type0[] __attribute__((section(".sdata")));

/* Initializes the owned-record pool of a guber type (called with 0): sets the pool base, empties
   the used list and chains every record, with this type's vtable, into the free list. */
void guber_owned_pool_init_type0(s32 type) {
    s32 i;
    PooledOwnedGuber *record;

    guber_owned_used_lists_0061E3B8.used[type] = 0;
    guber_owned_pool_bases[type] = (u8 *)guber_owned_pool_type0;
    guber_owned_used_lists_0061E3B8.free[type] = guber_owned_pool_type0;
    for (i = 0; i < D_L39_00245FB0_0061E3B8[type]; i++) {
        record = (PooledOwnedGuber *)(guber_owned_pool_bases[type] + i * guber_owned_record_sizes[type]);
        record->vt = guber_owned_vtable_type0;
        if (i == 0) {
            record->prev = 0;
        } else {
            record->prev = (PooledOwnedGuber *)(guber_owned_pool_bases[type] + (i - 1) * guber_owned_record_sizes[type]);
        }
        if (i == D_L39_00245FB0_0061E3B8[type] - 1) {
            record->next = 0;
        } else {
            record->next = (PooledOwnedGuber *)(guber_owned_pool_bases[type] + (i + 1) * guber_owned_record_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061E3B8 */

/* localdecomp:start func_L39_0061E4D0 */
struct S_0061E4D0;

typedef struct {
    u8 pad[8];
    void (*init)(struct S_0061E4D0 *);
    void (*fn)(struct S_0061E4D0 *);
} V_0061E4D0;

typedef struct S_0061E4D0 {
    u32 uid;
    struct S_0061E4D0 *next;
    struct S_0061E4D0 *prev;
    V_0061E4D0 *vt;
} S_0061E4D0;

/* The used and free list heads of the 8 guber types, as one table. */
typedef struct {
    S_0061E4D0 *used[8];
    S_0061E4D0 *free[8];
} Lists_0061E4D0;

extern Lists_0061E4D0 guber_owned_used_lists_0061E4D0 __attribute__((section(".sdata")));
extern u8 *guber_owned_pool_bases_0061E4D0[8] __attribute__((section(".sdata")));
extern const s32 D_L39_00245FB0_0061E4D0[8] __attribute__((section(".sdata")));
extern s32 guber_owned_record_sizes_0061E4D0[8] __attribute__((section(".sdata")));
extern S_0061E4D0 D_L39_0034DB40_0061E4D0[];
extern V_0061E4D0 D_L39_00245F50_0061E4D0[] __attribute__((section(".sdata")));

/* Initializes the owned-record pool of a guber type (called with 1): sets the pool base, empties
   the used list and chains every record, with this type's vtable, into the free list. */
void guber_owned_pool_init_type1(s32 type) {
    s32 i;
    S_0061E4D0 *record;

    guber_owned_used_lists_0061E4D0.used[type] = 0;
    guber_owned_pool_bases_0061E4D0[type] = (u8 *)D_L39_0034DB40_0061E4D0;
    guber_owned_used_lists_0061E4D0.free[type] = D_L39_0034DB40_0061E4D0;
    for (i = 0; i < D_L39_00245FB0_0061E4D0[type]; i++) {
        record = (S_0061E4D0 *)(guber_owned_pool_bases_0061E4D0[type] + i * guber_owned_record_sizes_0061E4D0[type]);
        record->vt = D_L39_00245F50_0061E4D0;
        if (i == 0) {
            record->prev = 0;
        } else {
            record->prev = (S_0061E4D0 *)(guber_owned_pool_bases_0061E4D0[type] + (i - 1) * guber_owned_record_sizes_0061E4D0[type]);
        }
        if (i == D_L39_00245FB0_0061E4D0[type] - 1) {
            record->next = 0;
        } else {
            record->next = (S_0061E4D0 *)(guber_owned_pool_bases_0061E4D0[type] + (i + 1) * guber_owned_record_sizes_0061E4D0[type]);
        }
    }
}
/* localdecomp:end func_L39_0061E4D0 */

/* localdecomp:start func_L39_0061E5E8 */
struct S_0061E5E8;
typedef struct {
    u8 pad[8];
    void (*init)(struct S_0061E5E8 *);
    void (*fn)(struct S_0061E5E8 *);
} V_0061E5E8;
typedef struct S_0061E5E8 {
    u32 uid;
    struct S_0061E5E8 *next;
    struct S_0061E5E8 *prev;
    V_0061E5E8 *vt;
} S_0061E5E8;
typedef struct {
    S_0061E5E8 *used[8];
    S_0061E5E8 *free[8];
} Lists_0061E5E8;

extern Lists_0061E5E8 guber_owned_used_lists_0061E5E8 __attribute__((section(".sdata")));
extern u8 *guber_owned_pool_bases_0061E5E8[8] __attribute__((section(".sdata")));
extern const s32 D_L39_00245FB0_0061E5E8[8] __attribute__((section(".sdata")));
extern s32 guber_owned_record_sizes_0061E5E8[8] __attribute__((section(".sdata")));
extern S_0061E5E8 D_L39_0034DB38_0061E5E8[];
extern V_0061E5E8 D_L39_00245F68_0061E5E8[] __attribute__((section(".sdata")));

/* Initializes the owned-record pool of a guber type (called with 2): sets the pool base, empties
   the used list and chains every record, with this type's vtable, into the free list. */
void guber_owned_pool_init_type2(s32 type) {
    s32 i;
    S_0061E5E8 *record;

    guber_owned_used_lists_0061E5E8.used[type] = 0;
    guber_owned_pool_bases_0061E5E8[type] = (u8 *)D_L39_0034DB38_0061E5E8;
    guber_owned_used_lists_0061E5E8.free[type] = D_L39_0034DB38_0061E5E8;
    for (i = 0; i < D_L39_00245FB0_0061E5E8[type]; i++) {
        record = (S_0061E5E8 *)(guber_owned_pool_bases_0061E5E8[type] + i * guber_owned_record_sizes_0061E5E8[type]);
        record->vt = D_L39_00245F68_0061E5E8;
        if (i == 0) {
            record->prev = 0;
        } else {
            record->prev = (S_0061E5E8 *)(guber_owned_pool_bases_0061E5E8[type] + (i - 1) * guber_owned_record_sizes_0061E5E8[type]);
        }
        if (i == D_L39_00245FB0_0061E5E8[type] - 1) {
            record->next = 0;
        } else {
            record->next = (S_0061E5E8 *)(guber_owned_pool_bases_0061E5E8[type] + (i + 1) * guber_owned_record_sizes_0061E5E8[type]);
        }
    }
}
/* localdecomp:end func_L39_0061E5E8 */

/* localdecomp:start func_L39_0061E700 */
extern s32 guber_owned_record_sizes_0061E700[8] __attribute__((section(".sdata")));
struct S_0061E3B8_0061E700;

typedef struct {
    u8 pad[8];
    void (*init)(struct S_0061E3B8_0061E700 *);
    void (*fn)(struct S_0061E3B8_0061E700 *);
} V_0061E3B8_0061E700;

typedef struct S_0061E3B8_0061E700 {
    u32 uid;
    struct S_0061E3B8_0061E700 *next;
    struct S_0061E3B8_0061E700 *prev;
    V_0061E3B8_0061E700 *vt;
} S_0061E3B8_0061E700;

/* The used and free list heads of the 8 guber types, as one table. */
typedef struct {
    S_0061E3B8_0061E700 *used[8];
    S_0061E3B8_0061E700 *free[8];
} Lists_0061E3B8_0061E700;

extern Lists_0061E3B8_0061E700 guber_owned_used_lists_0061E700 __attribute__((section(".sdata")));
extern u8 *guber_owned_pool_bases_0061E700[8] __attribute__((section(".sdata")));
extern const s32 D_L39_00245FB0_0061E3B8[8] __attribute__((section(".sdata")));
extern S_0061E3B8_0061E700 D_L39_0034DB30_0061E700[];
extern V_0061E3B8_0061E700 D_L39_00245F80_0061E700[] __attribute__((section(".sdata")));

/* Initializes the owned-record pool of a guber type (called with 3): sets the pool base, empties
   the used list and chains every record, with this type's vtable, into the free list. */
void guber_owned_pool_init_type3(s32 type) {
    s32 i;
    S_0061E3B8_0061E700 *record;

    guber_owned_used_lists_0061E700.used[type] = 0;
    guber_owned_pool_bases_0061E700[type] = (u8 *)D_L39_0034DB30_0061E700;
    guber_owned_used_lists_0061E700.free[type] = D_L39_0034DB30_0061E700;
    for (i = 0; i < D_L39_00245FB0_0061E3B8[type]; i++) {
        record = (S_0061E3B8_0061E700 *)(guber_owned_pool_bases_0061E700[type] + i * guber_owned_record_sizes_0061E700[type]);
        record->vt = D_L39_00245F80_0061E700;
        if (i == 0) {
            record->prev = 0;
        } else {
            record->prev = (S_0061E3B8_0061E700 *)(guber_owned_pool_bases_0061E700[type] + (i - 1) * guber_owned_record_sizes_0061E700[type]);
        }
        if (i == D_L39_00245FB0_0061E3B8[type] - 1) {
            record->next = 0;
        } else {
            record->next = (S_0061E3B8_0061E700 *)(guber_owned_pool_bases_0061E700[type] + (i + 1) * guber_owned_record_sizes_0061E700[type]);
        }
    }
}
/* localdecomp:end func_L39_0061E700 */

/* localdecomp:start func_L39_0061E818 */
struct S_0061E818;

typedef struct {
    u8 pad[8];
    void (*init)(struct S_0061E818 *);
    void (*fn)(struct S_0061E818 *);
} V_0061E818;

typedef struct S_0061E818 {
    u32 uid;
    struct S_0061E818 *next;
    struct S_0061E818 *prev;
    V_0061E818 *vt;
} S_0061E818;

/* The used and free list heads of the 8 guber types, as one table. */
typedef struct {
    S_0061E818 *used[8];
    S_0061E818 *free[8];
} Lists_0061E818;

extern Lists_0061E818 guber_owned_used_lists_0061E818 __attribute__((section(".sdata")));
extern u8 *guber_owned_pool_bases[8] __attribute__((section(".sdata")));
extern const s32 D_L39_00245FB0_0061E818[8] __attribute__((section(".sdata")));
extern s32 guber_owned_record_sizes[8] __attribute__((section(".sdata")));
extern S_0061E818 guber_owned_pool_type4[];
extern V_0061E818 guber_owned_vtable_type4[] __attribute__((section(".sdata")));

/* Initializes the owned-record pool of a guber type (called with 4): sets the pool base, empties
   the used list and chains every record, with this type's vtable, into the free list. */
void guber_owned_pool_init_type4(s32 type) {
    s32 i;
    S_0061E818 *record;

    guber_owned_used_lists_0061E818.used[type] = 0;
    guber_owned_pool_bases[type] = (u8 *)guber_owned_pool_type4;
    guber_owned_used_lists_0061E818.free[type] = guber_owned_pool_type4;
    for (i = 0; i < D_L39_00245FB0_0061E818[type]; i++) {
        record = (S_0061E818 *)(guber_owned_pool_bases[type] + i * guber_owned_record_sizes[type]);
        record->vt = guber_owned_vtable_type4;
        if (i == 0) {
            record->prev = 0;
        } else {
            record->prev = (S_0061E818 *)(guber_owned_pool_bases[type] + (i - 1) * guber_owned_record_sizes[type]);
        }
        if (i == D_L39_00245FB0_0061E818[type] - 1) {
            record->next = 0;
        } else {
            record->next = (S_0061E818 *)(guber_owned_pool_bases[type] + (i + 1) * guber_owned_record_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061E818 */

/* localdecomp:start func_L39_0061E930 */
struct S_0061E930;

typedef struct {
    u8 pad[8];
    void (*init)(struct S_0061E930 *);
    void (*fn)(struct S_0061E930 *);
} V_0061E930;

typedef struct S_0061E930 {
    u32 uid;
    struct S_0061E930 *next;
    struct S_0061E930 *prev;
    V_0061E930 *vt;
} S_0061E930;

/* The used and free list heads of the 8 guber types, as one table. */
typedef struct {
    S_0061E930 *used[8];
    S_0061E930 *free[8];
} Lists_0061E930;

extern Lists_0061E930 guber_owned_used_lists_0061E930 __attribute__((section(".sdata")));
extern u8 *guber_owned_pool_bases[8] __attribute__((section(".sdata")));
extern const s32 D_L39_00245FB0_0061E930[8] __attribute__((section(".sdata")));
extern s32 guber_owned_record_sizes[8] __attribute__((section(".sdata")));
extern S_0061E930 guber_owned_pool_type5[];
extern V_0061E930 guber_owned_vtable_type5[] __attribute__((section(".sdata")));

/* Initializes the owned-record pool of a guber type (called with 5): sets the pool base, empties
   the used list and chains every record, with this type's vtable, into the free list. */
void guber_owned_pool_init_type5(s32 type) {
    s32 i;
    S_0061E930 *record;

    guber_owned_used_lists_0061E930.used[type] = 0;
    guber_owned_pool_bases[type] = (u8 *)guber_owned_pool_type5;
    guber_owned_used_lists_0061E930.free[type] = guber_owned_pool_type5;
    for (i = 0; i < D_L39_00245FB0_0061E930[type]; i++) {
        record = (S_0061E930 *)(guber_owned_pool_bases[type] + i * guber_owned_record_sizes[type]);
        record->vt = guber_owned_vtable_type5;
        if (i == 0) {
            record->prev = 0;
        } else {
            record->prev = (S_0061E930 *)(guber_owned_pool_bases[type] + (i - 1) * guber_owned_record_sizes[type]);
        }
        if (i == D_L39_00245FB0_0061E930[type] - 1) {
            record->next = 0;
        } else {
            record->next = (S_0061E930 *)(guber_owned_pool_bases[type] + (i + 1) * guber_owned_record_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061E930 */

/* localdecomp:start func_L39_0061EA48 */
struct S_0061EA48;

typedef struct {
    u8 pad[8];
    void (*init)(struct S_0061EA48 *);
    void (*fn)(struct S_0061EA48 *);
} V_0061EA48;

typedef struct S_0061EA48 {
    u32 uid;
    struct S_0061EA48 *next;
    struct S_0061EA48 *prev;
    V_0061EA48 *vt;
} S_0061EA48;

/* The used and free list heads of the 8 guber types, as one table. */
typedef struct {
    S_0061EA48 *used[8];
    S_0061EA48 *free[8];
} Lists_0061EA48;

extern Lists_0061EA48 guber_owned_used_lists_0061EA48 __attribute__((section(".sdata")));
extern u8 *guber_owned_pool_bases[8] __attribute__((section(".sdata")));
extern const s32 D_L39_00245FB0_0061EA48[8] __attribute__((section(".sdata")));
extern s32 guber_owned_record_sizes[8] __attribute__((section(".sdata")));
extern S_0061EA48 guber_owned_pool_type6[];
extern V_0061EA48 guber_owned_vtable_type6[] __attribute__((section(".sdata")));

/* Initializes the owned-record pool of a guber type (called with 6): sets the pool base, empties
   the used list and chains every record, with this type's vtable, into the free list. */
void guber_owned_pool_init_type6(s32 type) {
    s32 i;
    S_0061EA48 *record;

    guber_owned_used_lists_0061EA48.used[type] = 0;
    guber_owned_pool_bases[type] = (u8 *)guber_owned_pool_type6;
    guber_owned_used_lists_0061EA48.free[type] = guber_owned_pool_type6;
    for (i = 0; i < D_L39_00245FB0_0061EA48[type]; i++) {
        record = (S_0061EA48 *)(guber_owned_pool_bases[type] + i * guber_owned_record_sizes[type]);
        record->vt = guber_owned_vtable_type6;
        if (i == 0) {
            record->prev = 0;
        } else {
            record->prev = (S_0061EA48 *)(guber_owned_pool_bases[type] + (i - 1) * guber_owned_record_sizes[type]);
        }
        if (i == D_L39_00245FB0_0061EA48[type] - 1) {
            record->next = 0;
        } else {
            record->next = (S_0061EA48 *)(guber_owned_pool_bases[type] + (i + 1) * guber_owned_record_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061EA48 */

/* localdecomp:start func_L39_0061EB60 */
struct S_0061EB60;

typedef struct {
    u8 pad[8];
    void (*init)(struct S_0061EB60 *);
    void (*fn)(struct S_0061EB60 *);
} V_0061EB60;

typedef struct S_0061EB60 {
    u32 uid;
    struct S_0061EB60 *next;
    struct S_0061EB60 *prev;
    V_0061EB60 *vt;
} S_0061EB60;

/* The used and free list heads of the 8 guber types, as one table. */
typedef struct {
    S_0061EB60 *used[8];
    S_0061EB60 *free[8];
} Lists_0061EB60;

extern Lists_0061EB60 guber_owned_used_lists_0061EB60 __attribute__((section(".sdata")));
extern u8 *guber_owned_pool_bases[8] __attribute__((section(".sdata")));
extern const s32 D_L39_00245FB0_0061EB60[8] __attribute__((section(".sdata")));
extern s32 guber_owned_record_sizes[8] __attribute__((section(".sdata")));
extern S_0061EB60 guber_owned_pool_type7[];
extern V_0061EB60 guber_owned_vtable_type7[] __attribute__((section(".sdata")));

/* Initializes the owned-record pool of a guber type (called with 7): sets the pool base, empties
   the used list and chains every record, with this type's vtable, into the free list. */
void guber_owned_pool_init_type7(s32 type) {
    s32 i;
    S_0061EB60 *record;

    guber_owned_used_lists_0061EB60.used[type] = 0;
    guber_owned_pool_bases[type] = (u8 *)guber_owned_pool_type7;
    guber_owned_used_lists_0061EB60.free[type] = guber_owned_pool_type7;
    for (i = 0; i < D_L39_00245FB0_0061EB60[type]; i++) {
        record = (S_0061EB60 *)(guber_owned_pool_bases[type] + i * guber_owned_record_sizes[type]);
        record->vt = guber_owned_vtable_type7;
        if (i == 0) {
            record->prev = 0;
        } else {
            record->prev = (S_0061EB60 *)(guber_owned_pool_bases[type] + (i - 1) * guber_owned_record_sizes[type]);
        }
        if (i == D_L39_00245FB0_0061EB60[type] - 1) {
            record->next = 0;
        } else {
            record->next = (S_0061EB60 *)(guber_owned_pool_bases[type] + (i + 1) * guber_owned_record_sizes[type]);
        }
    }
}
/* localdecomp:end func_L39_0061EB60 */

ASM_FUNC("asm/levels", func_L39_0061EC78);
