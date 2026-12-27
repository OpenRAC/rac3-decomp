#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/guber.h"
#include "structs/moby_types.h"

/*
 * NTSC-U version of `moby_guber_attach` in src/levels/shared/moby/moby_guber_release.c: the same
 * code, its globals at their NTSC-U addresses (the frame counter `net_time_us`).
 */
/* localdecomp:start func_L40_0053CCC0 */
extern s32 moby_guber_release(s32 a0);


extern s32 guber_unit_find_free_slot(void);
extern s32 net_class_find(s32);
extern u8 *moby_spawn_us(s32, s32);
extern void func_L39_0067CF88_0053CCC0(void);
/* the moby array base, read through $gp (an alias with the size hint) and with lui/lw */
extern u8 *D_L40_002485DC_0053CCC0;
__asm__(".extern D_L40_002485DC_0053CCC0, 4");
extern u8 *moby_array_base_us;
__asm__(".extern D_L40_002485DC, 16");
extern u8 guber_unit_default_callbacks_us[] __attribute__((section(".sdata")));
/* the file's D_L40_0033F460 (declared E_0053CC58[] in the PAL file) seen as an array of whole entries:
   gcc builds the address of a field of a real array element as (base + field) + index, which
   combine and the post-reload cse turn into retail's three base sums and register copies; a
   cast pointer gives one shared base instead */
extern struct GuberUnit D_L40_0033F460_0053CCC0[];
extern struct NetClassRow net_class_table_us[];
extern s32 net_time_us[];

static __inline__ void init_0053CCC0(struct GuberUnit *e) {
    e->vtable = guber_unit_default_callbacks_us;
}

/* The network create step of a class. Reserves a unit-table entry, takes the moby slot at index
   moby (or spawns the class when it is -1), releases any older entry for that slot and fills in
   the new one (callbacks, kind, time, values). value is the UID and value2 the sender of the
   create message. Returns the moby, or 0. */
u8 *moby_guber_attach_us(s32 type, s32 value, s32 value2, s32 kind, struct Moby *obj) {
    s32 i;
    s32 j;

    i = guber_unit_find_free_slot();
    if (i < 0) {
        return 0;
    }
    j = net_class_find(type);
    if (j < 0) {
        return 0;
    }
    if ((s32)obj == -1) {
        obj = moby_spawn_us(type, 0x400);
        if (obj == 0) {
            return 0;
        }
    } else {
        obj = ((s32)obj << 8);
        moby_guber_release((s32)(D_L40_002485DC_0053CCC0 + (s32)obj));
        obj = (u8 *)obj + (s32)moby_array_base_us;
        obj->state = 0;
    }
    init_0053CCC0(&D_L40_0033F460_0053CCC0[i]);
    D_L40_0033F460_0053CCC0[i].kind = kind;
    D_L40_0033F460_0053CCC0[i].moby = obj;
    D_L40_0033F460_0053CCC0[i].active = 1;
    D_L40_0033F460_0053CCC0[i].time = net_time_us[0];
    *(s32 *)&D_L40_0033F460_0053CCC0[i].uid = value;
    *(s32 *)&D_L40_0033F460_0053CCC0[i].update = (s32)net_class_table_us[j].update;
    *(s32 *)&D_L40_0033F460_0053CCC0[i].think = (s32)net_class_table_us[j].think;
    D_L40_0033F460_0053CCC0[i].sender = value2;
    D_L40_0033F460_0053CCC0[i].time2 = net_time_us[0];
    D_L40_0033F460_0053CCC0[i].zero = 0;
    obj->guber = &D_L40_0033F460_0053CCC0[i];
    func_L39_0067CF88_0053CCC0();
    return obj;
}
/* localdecomp:end func_L40_0053CCC0 */
