#include "common.h"

/* localdecomp:start func_L39_0061E1B8 */
typedef struct S_0061E1B8 S_0061E1B8;
typedef struct V_0061E1B8 {
    u8 pad0[8];
    void (*f8)(S_0061E1B8 *);
    void (*fC)(S_0061E1B8 *);
} V_0061E1B8;
struct S_0061E1B8 {
    u32 uid;
    S_0061E1B8 *next;
    S_0061E1B8 *prev;
    V_0061E1B8 *vt;
};

extern S_0061E1B8 *D_L39_0024CEA0_0061E1B8[8] __attribute__((section(".sdata")));
extern S_0061E1B8 *D_L39_0024CEC0_0061E1B8[8] __attribute__((section(".sdata")));

/* Adds a guber to the owned records: takes a free record of its type, links it into the used
   list, copies the UID and runs its init; with `flag` set also runs the vtable entry at +8.
   Returns 0 when there is no free record. */
S_0061E1B8 *func_L39_0061E1B8(S_0061E1B8 *guber, s32 flag) {
    s32 type = (guber->uid >> 24) & 0xF;
    S_0061E1B8 **free_head = &D_L39_0024CEC0_0061E1B8[type];
    S_0061E1B8 **used_head = &D_L39_0024CEA0_0061E1B8[type];
    S_0061E1B8 *record = *free_head;
    S_0061E1B8 *next;

    if (record != 0) {
        next = record->next;
        *free_head = next;
        next->prev = 0;
        record->prev = 0;
        record->next = *used_head;
        if (*used_head != 0) {
            (*used_head)->prev = record;
        }
        *used_head = record;
        record->uid = guber->uid;
        record->vt->fC(record);
        if (flag != 0) {
            record->vt->f8(record);
        }
        return record;
    }
    return 0;
}
/* localdecomp:end func_L39_0061E1B8 */

/* localdecomp:start func_L39_0061E278 */
typedef struct S_0061E278 S_0061E278;
struct S_0061E278 {
    u32 uid;
    S_0061E278 *next;
    S_0061E278 *prev;
};

extern S_0061E278 *D_L39_0024CEA0_0061E278[8] __attribute__((section(".sdata")));
extern S_0061E278 *D_L39_0024CEC0_0061E278[8] __attribute__((section(".sdata")));
extern S_0061E278 *func_L39_0061E118(u32);

/* Removes the owned record of the guber whose UID is at `uid_ptr`: moves it from the used list
   to the free list and marks its UID as none. Returns the record that followed it, or 0 when the
   guber had none. */
S_0061E278 *func_L39_0061E278(u32 *uid_ptr) {
    u32 uid = *uid_ptr;
    s32 type = (uid >> 24) & 0xF;
    S_0061E278 *record = func_L39_0061E118(uid);
    S_0061E278 **free_head;
    S_0061E278 **used_head;
    S_0061E278 *next;

    if (record == 0) {
        return 0;
    }
    free_head = &D_L39_0024CEC0_0061E278[type];
    used_head = &D_L39_0024CEA0_0061E278[type];
    next = record->next;
    if (record->prev != 0) {
        record->prev->next = next;
    }
    if (record->next != 0) {
        record->next->prev = record->prev;
    }
    if (*used_head == record) {
        *used_head = record->next;
    }
    record->prev = 0;
    record->next = *free_head;
    record->uid = -1;
    if (*free_head != 0) {
        (*free_head)->prev = record;
    }
    *free_head = record;
    return next;
}
/* localdecomp:end func_L39_0061E278 */
