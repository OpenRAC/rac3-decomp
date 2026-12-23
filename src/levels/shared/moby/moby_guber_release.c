#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_guber_release.h"

/* localdecomp:start func_L40_0053F508 */
typedef struct {
    s32 uid;
    u8 pad4[24];
    s32 moby;
    u8 pad32[17];
    u8 active;
    u8 pad50[18];
} E_0053CC58;
extern E_0053CC58 unit_table[];
extern void net_msg_send_destroy(s32);
/* moby_guber_release: switches off the active unit-table entry (of 50) that belongs to the moby
   at this address and sends its destroy message. Returns the unit's UID, or -1 when there is
   none. */
s32 moby_guber_release(s32 moby) {
    E_0053CC58 *entry;
    s32 i;
    for (i = 0; i < 50; i++) {
        entry = &unit_table[i];
        if (entry->active == 1 && entry->moby == moby) {
            entry->active = 0;
            net_msg_send_destroy(entry->uid);
            return entry->uid;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_0053F508 */

/* localdecomp:start func_L40_0053F570 */
extern s32 moby_guber_release(s32 a0);
typedef struct {
    s32 value;
    u8 pad04[0x10];
    u8 *callback;
    s32 unk18;
    u8 *moby;
    s32 time;
    s32 unk24;
    s32 a;
    s32 b;
    u8 kind;
    u8 state;
    u8 pad32[6];
    s32 zero;
    s32 value2;
    s32 time2;
} GuberUnit;

typedef struct {
    s32 id;
    s32 x4;
    s32 x8;
    s32 xC;
} NetClassEntry;

extern s32 guber_unit_find_free_slot(void);
extern s32 net_class_find(s32);
extern u8 *moby_spawn(s32, s32);
extern void func_L39_0067FAA8_0053F570(void);
/* the moby array base, read through $gp (an alias with the size hint) and with lui/lw */
extern u8 *moby_array_0053F570;
__asm__(".extern D_L40_0024845C_0053F570, 4");
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern u8 guber_unit_default_callbacks[] __attribute__((section(".sdata")));
/* the file's `unit_table` (declared E_0053CC58[] above) seen as an array of whole entries:
   gcc builds the address of a field of a real array element as (base + field) + index, which
   combine and the post-reload cse turn into retail's three base sums and register copies; a
   cast pointer gives one shared base instead */
extern GuberUnit unit_table_0053F570[];
extern NetClassEntry net_class_table[];
extern s32 net_time[];

/* Sets a new unit-table entry's callback table to the default, `guber_unit_default_callbacks`. */
static __inline__ void init_0053F570(GuberUnit *entry) {
    entry->callback = guber_unit_default_callbacks;
}

/* moby_guber_attach: the network create step of a class. Reserves a unit-table entry, takes the
   moby slot at index moby (or spawns the class when it is -1), releases any older entry for that
   slot and fills in the new one (callbacks, kind, time, values). value is the UID and value2 the
   sender of the create message. Returns the moby, or 0. */
u8 *moby_guber_attach(s32 class_id, s32 value, s32 value2, s32 kind, u8 *moby) {
    s32 entry_index;
    s32 param_index;

    entry_index = guber_unit_find_free_slot();
    if (entry_index < 0) {
        return 0;
    }
    param_index = net_class_find(class_id);
    if (param_index < 0) {
        return 0;
    }
    if ((s32)moby == -1) {
        moby = moby_spawn(class_id, 0x400);
        if (moby == 0) {
            return 0;
        }
    } else {
        moby = (u8 *)((s32)moby << 8);
        moby_guber_release((s32)(moby_array_0053F570 + (s32)moby));
        moby = moby + (s32)moby_array;
        moby[0x20] = 0;
    }
    init_0053F570(&unit_table_0053F570[entry_index]);
    unit_table_0053F570[entry_index].kind = kind;
    unit_table_0053F570[entry_index].moby = moby;
    unit_table_0053F570[entry_index].state = 1;
    unit_table_0053F570[entry_index].time = net_time[0];
    unit_table_0053F570[entry_index].value = value;
    unit_table_0053F570[entry_index].a = net_class_table[param_index].x4;
    unit_table_0053F570[entry_index].b = net_class_table[param_index].x8;
    unit_table_0053F570[entry_index].value2 = value2;
    unit_table_0053F570[entry_index].time2 = net_time[0];
    unit_table_0053F570[entry_index].zero = 0;
    *(GuberUnit **)(moby + 0x90) = &unit_table_0053F570[entry_index];
    func_L39_0067FAA8_0053F570();
    return moby;
}
/* localdecomp:end func_L40_0053F570 */

/* localdecomp:start func_L40_0053F6E0 */
extern u32 moby_guber_kind(u8 *p);
extern void *net_msg_alloc(void);
extern s32 net_msg_header(s32, s32, s32, s32, void *);
extern void *net_msg_recv_free(void *, void **);
extern s32 target_registry_remove(s32 id);
/* the empty stub at caller+0x250 (level 40 0x53F490): the catalogue names it differently per level
   (func_L39_0067FAA8, 0067FAB0, 0067FA98, 0067FA90, 0067F9E8), so an alias (docs/build/levels.md) */
extern void func_L39_0067FAA8_0053F6E0(void);
extern s32 net_time[];

/* moby_guber_destroy: ends the network unit of a moby. When this console owns it, queues a
   destroy message (type 2); then frees the entry's queued messages, clears its active byte
   (+0x31) and removes its UID from the target registry. */
void moby_guber_destroy(u8 *moby) {
    u8 *entry = *(u8 **)(moby + 0x90);
    s32 uid = *(s32 *)entry;
    void *message;
    void *queued;

    if (moby_guber_kind(moby) != 0) {
        message = net_msg_alloc();
        if (message == 0) {
            return;
        }
        *(s32 *)message = net_msg_header(2, uid, net_time[0], uid, message);
    }
    if (entry != 0) {
        queued = *(void **)(entry + 0x38);
        while (queued != 0) {
            queued = net_msg_recv_free(queued, (void **)(entry + 0x38));
        }
        entry[0x31] = 0;
    }
    target_registry_remove(uid);
    func_L39_0067FAA8_0053F6E0();
}
/* localdecomp:end func_L40_0053F6E0 */
