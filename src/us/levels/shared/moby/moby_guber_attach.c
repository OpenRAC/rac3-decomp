#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_0053F570 (src/levels/shared/L40_0053F508.c): the same code, its globals at their NTSC-U addresses (the frame counter `net_time_us`) */
/* localdecomp:start func_L40_0053CCC0 */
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
extern u8 *func_003BCFB0(s32, s32);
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
extern GuberUnit D_L40_0033F460_0053CCC0[];
extern NetClassEntry net_class_table_us[];
extern s32 net_time_us[];

static __inline__ void init_0053CCC0(GuberUnit *e) {
    e->callback = guber_unit_default_callbacks_us;
}

u8 *moby_guber_attach_us(s32 type, s32 value, s32 value2, s32 kind, u8 *obj) {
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
        obj = func_003BCFB0(type, 0x400);
        if (obj == 0) {
            return 0;
        }
    } else {
        obj = (u8 *)((s32)obj << 8);
        moby_guber_release((s32)(D_L40_002485DC_0053CCC0 + (s32)obj));
        obj = obj + (s32)moby_array_base_us;
        obj[0x20] = 0;
    }
    init_0053CCC0(&D_L40_0033F460_0053CCC0[i]);
    D_L40_0033F460_0053CCC0[i].kind = kind;
    D_L40_0033F460_0053CCC0[i].moby = obj;
    D_L40_0033F460_0053CCC0[i].state = 1;
    D_L40_0033F460_0053CCC0[i].time = net_time_us[0];
    D_L40_0033F460_0053CCC0[i].value = value;
    D_L40_0033F460_0053CCC0[i].a = net_class_table_us[j].x4;
    D_L40_0033F460_0053CCC0[i].b = net_class_table_us[j].x8;
    D_L40_0033F460_0053CCC0[i].value2 = value2;
    D_L40_0033F460_0053CCC0[i].time2 = net_time_us[0];
    D_L40_0033F460_0053CCC0[i].zero = 0;
    *(GuberUnit **)(obj + 0x90) = &D_L40_0033F460_0053CCC0[i];
    func_L39_0067CF88_0053CCC0();
    return obj;
}
/* localdecomp:end func_L40_0053CCC0 */
