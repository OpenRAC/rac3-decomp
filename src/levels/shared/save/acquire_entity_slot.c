#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef int u128_452E70 __attribute__((mode(TI)));
typedef struct FollowerMoby {
    u8 pad0[16];
    u128_452E70 q10;
    u8 pad20[16];
    u8 b30;
    u8 b31;
    u16 h32;
    u8 pad34[4];
    unsigned long d38;
    u8 pad40[120];
    struct FollowerMoby *pB8;
    u8 padBC[52];
    u128_452E70 qF0;
} FollowerMoby;
typedef struct { u8 pad[190]; u8 flags; } S452;
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    u8 pad18[0xAA - 0x18];
    s16 h170;
    u8 padAC[0xF8 - 0xAC];
    f32 f248;
} TargetMoby;
typedef struct {
    u8 pad0[0x2F];
    u8 b47;
} TargetDamageRecord;

typedef struct {
    u8 pad0[0x10];
    s16 n10;
    s16 n12;
    s16 n14;
    s16 n16;
    u8 pad18[4];
    s32 *list1C;
    s32 *list20;
    s32 *list24;
    s32 *list28;
} ShapeGroup;

/* localdecomp:start func_L01_004572B0 */
typedef struct { int reserved; int value; char remainder[0xA428]; } EntitySlot;
extern EntitySlot entity_slots[];
extern s32 entity_slot_next;
/* Claims one of the two shared entity slots for the moby's class, reusing one the class already
   holds (out is then 1). When both are taken, it calls the next slot's release callback and
   takes it. Returns the slot number. */
int AcquireEntitySlot(char *moby, void (*on_release)(EntitySlot *), int *already_held) {
    int tries, slot, id, last;
    EntitySlot *record;

    for (tries = 0; tries < 2; tries++) {
        slot = entity_slot_next;
        id = entity_slots[slot].value;
        if (id == -1 || id == *(short *)(moby + 0xAA)) {
            *already_held = id != -1;
            entity_slots[slot].value = *(short *)(moby + 0xAA);
            entity_slots[slot] .reserved = (int)on_release;
            entity_slot_next = (entity_slot_next + 1) % 2;
            return slot;
        }
        entity_slot_next = (slot + 1) % 2;
    }
    record = &entity_slots[entity_slot_next];
    if (record->reserved != 0)
        ((void (*)(EntitySlot *))record->reserved)(record);
    last = entity_slot_next;
    *already_held = 0;
    entity_slots[last].value = *(short *)(moby + 0xAA);
    entity_slots[last] .reserved = (int)on_release;
    entity_slot_next = (entity_slot_next + 1) % 2;
    return last;
}
/* localdecomp:end func_L01_004572B0 */

/* localdecomp:start func_L01_00457410 */
/* Rounds n up to the next multiple of 16. */
s32 align_l01_up_16(s32 n) {
    s32 a = 16;
    if (n % a != 0) {
        n = ((s32)((f32)n / (f32)a) + 1) * a;
    }
    return n;
}
/* localdecomp:end func_L01_00457410 */

/* localdecomp:start func_L01_00457458 */
extern EntitySlot entity_slots[];

/* from rac2-decomp's func_002B4038, renamed */
int entity_slot_is_held(int class_id, int slot) {
    return entity_slots[slot].value == class_id;
}
/* localdecomp:end func_L01_00457458 */

/* localdecomp:start func_L01_00457480 */
/* Returns the slot's data (+0x20) while it still belongs to that class, else 0. */
void *entity_slot_data(int class_id, int slot) {
    if (entity_slots[slot].value != class_id) {
        return 0;
    }
    return (u8 *)&entity_slots[slot] + 0x20;
}
/* localdecomp:end func_L01_00457480 */

/* localdecomp:start func_L01_004574B0 */
/* Returns the slot's record from +8 while it still belongs to that class, else 0. */
u8 *entity_slot_header(int class_id, int slot)
{
    if (entity_slots[slot].value != class_id)
        return 0;
    return (u8 *)entity_slots[slot].remainder;
}
/* localdecomp:end func_L01_004574B0 */

/* localdecomp:start func_L01_004574E0 */
extern s32 entity_slot_next;

/* Marks both shared entity slots free and restarts the choice at slot 0. */
void entity_slots_reset(void) {
    u8 *current = (u8 *)entity_slots;
    u8 *end = current + 0x14860;

    entity_slot_next = 0;
    do {
        *(s32 *)(current + 4) = -1;
        *(s32 *)current = 0;
        current += 0xA430;
    } while ((s32)current < (s32)end);
}
/* localdecomp:end func_L01_004574E0 */

/* localdecomp:start func_L01_00457528 */
extern s32 D_L01_001DFC70;
extern s32 D_L01_001D6788;
__asm__(".extern D_L01_001D6788, 4");
/* Clears the five words ending at D_L01_001DFC70 and the word D_L01_001D6788. */
void func_L01_00457528(void) {
 s32 i=4;
 s32 *p=&D_L01_001DFC70;
 for(;i>=0;i--)*p--=0;
 D_L01_001D6788=0;
}
/* localdecomp:end func_L01_00457528 */

/* localdecomp:start func_L01_00457558 */
__asm__(".extern D_L01_001D678C, 4");
extern s32 D_L01_001D678C;
extern s32 D_L01_001DFC88;
/* Clears the five words ending at D_L01_001DFC88 and the word D_L01_001D678C. */
void func_L01_00457558(void) {
    s32 i = 4;
    s32 *p = &D_L01_001DFC88;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    D_L01_001D678C = 0;
}
/* localdecomp:end func_L01_00457558 */

/* localdecomp:start func_L01_00457588 */
#include "vu0.h"
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);

/* Gives in out a vector of length speed from a point towards the target, aimed above its
   position by the height in its damage record when it has one. */
void aim_at_target(u8 *target, void *from, vu0_v4 *out, f32 speed) {
    vu0_v4 aim_point;
    vu0_v4 t;
    TargetDamageRecord *record = moby_damage_record((TargetMoby *)target);

    if (record != 0) {
        vec_scale(&t, target + 0xE0, *(f32 *)((u8 *)record + 0x10));
        vec_add_ab(&aim_point, target + 0x10, &t);
    } else {
        *(vu0_q *)&aim_point = *(vu0_q *)(target + 0x10);
    }
    vec_sub_ba(out, &aim_point, from);
    vec_set_length(out, out, speed);
}
/* localdecomp:end func_L01_00457588 */

LINKER_REMNANT("asm/levels", func_L01_00457628);

/* localdecomp:start func_L01_00457638 */
#include "vu0.h"
/* Turns the moby by the given angles about a point in its own frame, moving it so that the point
   stays where it is. */
void moby_rotate_about_point(u8 *moby, vu0_v4 *local_pivot, f32 rot_x, f32 rot_y, f32 rot_z) {
    extern void matrix_from_angles(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void mat4_multiply(void *, void *, void *);
    extern void matrix_to_angles(void *, void *);
    vu0_v4 p;
    vu0_v4 before;
    vu0_v4 after;
    vu0_v4 delta;
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 rotation[4];
    *(vu0_q *)&p = *(vu0_q *)local_pivot;
    matrix_from_angles(matrix, moby + 0xF0);
    vec4_transform(&before, &p, matrix);
    angles.x = rot_x;
    angles.y = rot_y;
    angles.z = rot_z;
    matrix_from_angles(rotation, &angles);
    mat4_multiply(matrix, matrix, rotation);
    vec4_transform(&after, &p, matrix);
    vec_sub_ba(&delta, &before, &after);
    vec_add_ab(moby + 0x10, moby + 0x10, &delta);
    matrix_to_angles(matrix, moby + 0xF0);
}
/* localdecomp:end func_L01_00457638 */

LINKER_REMNANT("asm/levels", func_L01_00457730);
