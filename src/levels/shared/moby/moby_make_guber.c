#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0066C808 */
/* Always returns 0. */
s32 func_L39_0066C808(void) {
    return 0;
}
/* localdecomp:end func_L39_0066C808 */

/* localdecomp:start func_L39_0066C810 */
/* Does nothing. */
void func_L39_0066C810(void) {

}
/* localdecomp:end func_L39_0066C810 */

/* localdecomp:start func_L39_0066C818 */
/* Does nothing. */
void func_L39_0066C818(void) {

}
/* localdecomp:end func_L39_0066C818 */

/* localdecomp:start func_L39_0066C820 */
/* Always returns 0. */
s32 func_L39_0066C820(void) {
    return 0;
}
/* localdecomp:end func_L39_0066C820 */

/* localdecomp:start func_L39_0066C828 */
extern u32 mp_level_moby_end[];
extern void *guber_type7_create_0066C828(void *) __asm__("func_L39_0066C880");
extern void *moby_class_interface_0066C828(void *) __asm__("func_L39_005C1018");

/*
 * Returns a moby's guber, making a type-7 one first for a level moby (below the address in
 * `mp_level_moby_end`); otherwise asks the moby's class interface. Per-function alias prototypes:
 * the C names differ from the later declarations in this file, the assembly symbols are the same.
 */
s32 moby_make_guber(struct Moby *moby) {
    if ((u32)moby < mp_level_moby_end[0]) {
        return (s32)guber_type7_create_0066C828(moby);
    }
    return (*(s32 (**)(void *))((u8 *)moby_class_interface_0066C828(moby) + 4))(moby);
}
/* localdecomp:end func_L39_0066C828 */

/* localdecomp:start func_L39_0066C880 */


typedef struct {
    u8 pad0[24];
    struct Moby *moby;
    u16 mode_flags;
    u8 pad1E[2];
    s32 unk_20;
    u8 pad24[8];
    u8 elect;
} Obj669F78;

extern Obj669F78 *guber_alloc(s32, s32, s32);
extern MobyClassGuberInfo *moby_class_interface(struct Moby *);
extern void moby_set_guber(Obj669F78 *, struct Moby *);
extern s32 guber_host_index[];

/* Makes a type-7 guber for a level moby (one below the address in `mp_level_moby_end`), with the
   given index or the default one when id is -1. b sets whether it takes part in the ownership
   election. Returns it, or 0. */
Obj669F78 *guber_type7_create(struct Moby *moby, s32 id, s32 elect) {
    Obj669F78 *guber;

    if ((u32)moby >= mp_level_moby_end[0]) {
        return 0;
    }
    {
        s32 index = guber_host_index[0];
        if (~id != 0) {
            index = id;
        }
        guber = guber_alloc(7, index, -1);
    }
    if (guber != 0) {
        guber->moby = moby;
        guber->mode_flags = moby->mode_flags;
        guber->unk_20 = moby_class_interface(moby)->unk_08;
        moby_set_guber(guber, moby);
        guber->elect = elect;
    }
    return guber;
}
/* localdecomp:end func_L39_0066C880 */

/* localdecomp:start func_L39_0066C928 */
extern u8 *guber_type7_channel;
extern u32 *guber_event_new(s32, s32, s32, s32);
extern void guber_event_write(void *, void *, s32);
extern s32 guber_next_uid(s32, s32);

/* Announces a new spawned type-7 guber: reserves the next UID and queues event 0 carrying it,
   the moby class and a parent UID (-1 for none). Returns the UID and writes the event to *a1. */
s32 guber_type7_spawn_event(s32 class_id, s32 *out_event, u32 *parent_uid) {
    s32 buf[3];
    s32 uid;
    u32 parent;
    struct EventRecord *event;

    uid = guber_next_uid(7, -1);
    event = guber_event_new((*(s32 *)&guber_type7_channel), 0, 0, 250);
    parent = 0xFFFFFFFF;
    if (parent_uid != 0) {
        parent = *parent_uid;
    }
    buf[0] = uid;
    guber_event_write(event, &buf[0], 4);
    buf[1] = class_id;
    guber_event_write(event, &buf[1], 4);
    buf[2] = parent;
    guber_event_write(event, &buf[2], 4);
    if (out_event != 0) {
        *out_event = (s32)event;
    }
    return uid;
}
/* localdecomp:end func_L39_0066C928 */

/* localdecomp:start func_L39_0066C9F8 */
typedef struct {
    char pad0[0x34];
    unsigned short unk_34;
} Unk66A0F0Obj;

typedef struct {
    char pad0[0x18];
    Unk66A0F0Obj *obj;
    unsigned short unk_1C;
    int unk_20;
    char pad24[0x8];
    unsigned char unk_2C;
} SpawnedType7Guber;

extern SpawnedType7Guber *guber_alloc_uid(int, int);
extern Unk66A0F0Obj *moby_spawn(int, int);
extern void moby_follow_parent(Unk66A0F0Obj *, int);

/* Creates a spawned type-7 guber with the given UID: spawns a moby of the class, copies the
   parent's position and angles to it and links the two. Returns the guber, or 0. */
SpawnedType7Guber *guber_type7_spawn(int class_id, int uid, int parent, int elect) {
    SpawnedType7Guber *guber = guber_alloc_uid(uid, -1);
    if (guber != 0) {
        guber->obj = moby_spawn(class_id, 128);
        moby_follow_parent(guber->obj, parent);
        guber->unk_1C = guber->obj->unk_34;
        guber->unk_20 = ((int * (*)(Unk66A0F0Obj *))moby_class_interface)(guber->obj)[2];
        ((void (*)(SpawnedType7Guber *, Unk66A0F0Obj *))moby_set_guber)(guber, guber->obj);
        guber->unk_2C = elect;
    }
    return guber;
}
/* localdecomp:end func_L39_0066C9F8 */

/* localdecomp:start func_L39_0066CA98 */
typedef struct {
    u8 unk_00[0x18];
    s32 unk_18;
    u8 p1c[0x10];
    u8 unk_2C;
    u8 p2d[3];
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    u8 unk_50;
    u8 unk_51;
} S_0066CA98;

typedef struct {
    u8 pad0[4];
    S_0066CA98 *(*create)(void *);
} MobyGuberClassInterface;

extern s32 guber_free(S_0066CA98 *);
extern void moby_remove(void *);

/* Destroys a moby's guber (frees it and resets its fields) and removes the moby. */
void guber_type7_destroy(struct Moby *moby)
{
    S_0066CA98 *guber = ((MobyGuberClassInterface * (*)(void *))moby_class_interface)(moby)->create(moby);

    if (guber != 0) {
        guber->unk_18 = 0;
        guber_free(guber);
        guber->unk_51 = 1;
        guber->unk_2C = 0;
        guber->unk_30 = 0;
        guber->unk_34 = -1;
        guber->unk_48 = -1;
        guber->unk_38 = -1;
        guber->unk_44 = -1;
        guber->unk_3C = -1;
        guber->unk_40 = -1;
        guber->unk_50 = 0;
        guber->unk_4C = -1;
    }
    moby_remove(moby);
}
/* localdecomp:end func_L39_0066CA98 */

/* localdecomp:start func_L39_0066CB28 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ u8 p1e[2];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 p2d[3];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51;
} Type7Guber;
/* Resets a type-7 guber to its unused values: no moby, no controller and sequence 1. */
void guber_type7_init(Type7Guber *guber) {
    guber->unk_51 = 1;
    guber->unk_18 = 0;
    guber->unk_20 = 0;
    guber->unk_1C = 0;
    guber->unk_24 = -1;
    guber->unk_28 = -1;
    guber->unk_2C = 0;
    guber->unk_30 = 0;
    guber->unk_34 = -1;
    guber->unk_48 = -1;
    guber->unk_38 = -1;
    guber->unk_44 = -1;
    guber->unk_3C = -1;
    guber->unk_40 = -1;
    guber->unk_50 = 0;
    guber->unk_4C = -1;
}
/* localdecomp:end func_L39_0066CB28 */
