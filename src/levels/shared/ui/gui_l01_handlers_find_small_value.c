#include "common.h"

typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
typedef struct { u32 key; void *val; } HE_003E4890;
typedef struct { s32 f0; s32 n; HE_003E4890 e[3]; } HT_003E4890;

/* localdecomp:start func_L01_005195E0 */
extern void func_L01_00516438_005195E0();

/* Calls func_L01_00516438 and nothing else. */
void func_L01_005195E0(void) {
    func_L01_00516438_005195E0();
}
/* localdecomp:end func_L01_005195E0 */

/* localdecomp:start func_L01_00519600 */
extern u8 D_L01_001E2449;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519600(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2449) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519600 */

/* localdecomp:start func_L01_00519680 */
extern u8 D_L01_001E244A;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519680(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E244A) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519680 */

/* localdecomp:start func_L01_00519700 */
extern u8 D_L01_001E244B;
/* Looks a key up in a 3-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519700(HT_003E4890 *table, u32 key) {
    s32 step_offset;
    s32 capacity;
    void *removed_marker;
    s32 probe;
    s32 slot;
    void * handler;
    s32 next_offset;
    probe = 0;
    capacity = 3;
    removed_marker = &D_L01_001E244B;
    step_offset = 0;
    for (; probe < 3; probe++) {
        slot = ((key % capacity) + step_offset) % capacity;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != removed_marker) return handler;
        next_offset = step_offset + 1;
        step_offset = (key & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_L01_00519700 */

/* localdecomp:start func_L01_00519788 */
extern u8 D_L01_001E244C;
/* Looks a key up in a 3-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519788(HT_003E4890 *table, u32 key) {
    s32 step_offset;
    s32 capacity;
    void *removed_marker;
    s32 probe;
    s32 slot;
    void * handler;
    s32 next_offset;
    probe = 0;
    capacity = 3;
    removed_marker = &D_L01_001E244C;
    step_offset = 0;
    for (; probe < 3; probe++) {
        slot = ((key % capacity) + step_offset) % capacity;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != removed_marker) return handler;
        next_offset = step_offset + 1;
        step_offset = (key & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_L01_00519788 */

/* localdecomp:start func_L01_00519810 */
extern u8 D_L01_001E244D;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519810(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E244D) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519810 */

/* localdecomp:start func_L01_00519890 */
extern u8 D_L01_001E244E;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519890(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E244E) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519890 */

/* localdecomp:start func_L01_00519910 */
extern u8 D_L01_001E244F;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519910(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E244F) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519910 */

/* localdecomp:start func_L01_00519990 */
extern u8 D_L01_001E2450;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519990(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2450) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519990 */

/* localdecomp:start func_L01_00519A10 */
extern u8 D_L01_001E2451;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519A10(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2451) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519A10 */

/* localdecomp:start func_L01_00519A90 */
extern u8 D_L01_001E2452;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519A90(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2452) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519A90 */

/* localdecomp:start func_L01_00519B10 */
extern u8 D_L01_001E2453;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519B10(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2453) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519B10 */

/* localdecomp:start func_L01_00519B90 */
extern u8 D_L01_001E2454;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519B90(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2454) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519B90 */

/* localdecomp:start func_L01_00519C10 */
extern u8 D_L01_001E2455;
/* Looks a key up in a 3-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519C10(HT_003E4890 *table, u32 key) {
    s32 step_offset;
    s32 capacity;
    void *removed_marker;
    s32 probe;
    s32 slot;
    void * handler;
    s32 next_offset;
    probe = 0;
    capacity = 3;
    removed_marker = &D_L01_001E2455;
    step_offset = 0;
    for (; probe < 3; probe++) {
        slot = ((key % capacity) + step_offset) % capacity;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != removed_marker) return handler;
        next_offset = step_offset + 1;
        step_offset = (key & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_L01_00519C10 */

/* localdecomp:start func_L01_00519C98 */
extern u8 D_L01_001E2456;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519C98(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2456) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519C98 */

/* localdecomp:start func_L01_00519D18 */
extern u8 D_L01_001E2457;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519D18(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2457) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519D18 */

/* localdecomp:start func_L01_00519D98 */
extern u8 D_L01_001E2458;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519D98(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2458) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519D98 */

/* localdecomp:start func_L01_00519E18 */
extern u8 D_L01_001E2459;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519E18(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E2459) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519E18 */

/* localdecomp:start func_L01_00519E98 */
extern u8 D_L01_001E245A;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *func_L01_00519E98(HT_8 *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == key && handler != &D_L01_001E245A) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519E98 */
