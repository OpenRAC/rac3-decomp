#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/guber_owned_add.h"
#include "structs/shared_network_records.h"

/* localdecomp:start func_L39_0061E1B8 */
typedef struct OwnedGuber OwnedGuber;
typedef struct OwnedGuberMethods {
    u8 pad0[8];
    void (*unk_08)(OwnedGuber *);
    void (*unk_0C)(OwnedGuber *);
} OwnedGuberMethods;
struct OwnedGuber {
    u32 uid;
    OwnedGuber *next;
    OwnedGuber *prev;
    OwnedGuberMethods *vt;
};

extern OwnedGuber *guber_owned_used_lists_0061E1B8[8] __attribute__((section(".sdata")));
extern OwnedGuber *D_L39_0024CEC0_0061E1B8[8] __attribute__((section(".sdata")));

/* Adds a guber to the owned records: takes a free record of its type, links it into the used
   list, copies the UID and runs its init; with `flag` set also runs the vtable entry at +8.
   Returns 0 when there is no free record. */
OwnedGuber *guber_owned_add(OwnedGuber *guber, s32 flag) {
    s32 type = (guber->uid >> 24) & 0xF;
    OwnedGuber **free_head = &D_L39_0024CEC0_0061E1B8[type];
    OwnedGuber **used_head = &guber_owned_used_lists_0061E1B8[type];
    OwnedGuber *record = *free_head;
    OwnedGuber *next;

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
        record->vt->unk_0C(record);
        if (flag != 0) {
            record->vt->unk_08(record);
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

extern S_0061E278 *guber_owned_used_lists_0061E278[8] __attribute__((section(".sdata")));
extern S_0061E278 *D_L39_0024CEC0_0061E278[8] __attribute__((section(".sdata")));
extern S_0061E278 *guber_owned_find(u32);

/* Removes the owned record of the guber whose UID is at `uid_ptr`: moves it from the used list
   to the free list and marks its UID as none. Returns the record that followed it, or 0 when the
   guber had none. */
S_0061E278 *guber_owned_remove(struct GuberType7Record *uid_ptr) {
    u32 uid = uid_ptr->uid_ptr;
    s32 type = (uid >> 24) & 0xF;
    S_0061E278 *record = guber_owned_find(uid);
    S_0061E278 **free_head;
    S_0061E278 **used_head;
    S_0061E278 *next;

    if (record == 0) {
        return 0;
    }
    free_head = &D_L39_0024CEC0_0061E278[type];
    used_head = &guber_owned_used_lists_0061E278[type];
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
