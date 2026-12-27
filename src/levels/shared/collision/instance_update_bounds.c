#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_system.h"

/* localdecomp:start func_L39_005F62A0 */
#include "vu0.h"

typedef struct {
    u8 unk_00;
    u8 pad1[3];
    u8 unk_04;
    u8 pad5[3];
    u8 unk_08;
    u8 pad9[3];
    f32 unk_0C;
    u8 pad10[0xD];
    u8 unk_1D;
    u8 unk_1E;
    u8 pad1F;
} TieBoundsSphere;


extern TieBoundsSphere *tie_bounds;
__asm__(".extern D_L39_0024C9E4, 16");
extern struct TieInstanceMatricesMp *tie_instance_matrices_mp;
__asm__(".extern D_L39_0024C9EC, 16");
extern u8 *tie_classes_mp[];
extern TieBoundsSphere *tie_bounds_views[];
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec4_scale(void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ f32 unk_5C;
} TieClassesData;


/* Recomputes an instance's world bounding sphere from its class sphere and matrix, stores the
   inverse axis lengths in the matrix, and copies the sphere to the other split-screen views. */
void instance_update_bounds(s32 index, s32 mark)
{
    TieBoundsSphere *instance = &tie_bounds[index];
    struct TieInstanceMatricesMp *matrix = &tie_instance_matrices_mp[index];
    s32 low_bits0 = 0;
    s32 low_bits4 = 0;
    s32 low_bits8 = 0;
    f32 max_scale;
    s32 view;

    if (instance->unk_1E & 2) {
        low_bits0 = instance->unk_00 & 0x3F;
        low_bits4 = instance->unk_04 & 0x3F;
        low_bits8 = instance->unk_08 & 0x3F;
    }
    vec_rotate_by_matrix(instance, tie_classes_mp[instance->unk_1D] + 0x50, matrix);
    max_scale = vec_length((&matrix->unk_00));
    max_scale = fmax_asm(max_scale, vec_length((&matrix->unk_10)));
    max_scale = fmax_asm(max_scale, vec_length((&matrix->unk_20)));
    instance->unk_0C = ((TieClassesData *)tie_classes_mp[instance->unk_1D])->unk_5C * max_scale;
    vec4_scale(instance, instance, matrix->scale);
    vec_add_ba(instance, instance, matrix->unk_30);
    matrix->unk_0C = 1.0f / vec_length((&matrix->unk_00));
    matrix->unk_1C = 1.0f / vec_length((&matrix->unk_10));
    matrix->unk_2C = 1.0f / vec_length((&matrix->unk_20));
    if (mark) {
        instance->unk_1E |= 1;
    }
    if (*local_player_count_ptr >= 2) {
        for (view = 1; view < *local_player_count_ptr; view++) {
            *(vu0_q *)&tie_bounds_views[view][index] = *(vu0_q *)instance;
            tie_bounds_views[view][index].unk_1E = instance->unk_1E;
        }
    }
    if (instance->unk_1E & 2) {
        instance->unk_00 = low_bits0 | (instance->unk_00 & 0xC0);
        instance->unk_04 = low_bits4 | (instance->unk_04 & 0xC0);
        instance->unk_08 = low_bits8 | (instance->unk_08 & 0xC0);
    }
}
/* localdecomp:end func_L39_005F62A0 */

/* localdecomp:start func_L39_005F64F8 */
typedef struct {
    u8 pad0[0x14];
    u16 unk_14;
    s16 unk_16;
    u8 pad18[7];
    u8 unk_1F;
} TieBoundsDrawState;

extern s32 memory_slots_mp[];
extern s32 D_L39_002BC740[];
extern TieBoundsDrawState *tie_instances_end_mp;
__asm__(".extern D_L39_0024C9E8, 16");
extern s32 D_L39_0024C9F4;
__asm__(".extern D_L39_0024C9F4, 16");
extern s32 *D_L39_0024CA1C;
__asm__(".extern D_L39_0024CA1C, 16");
extern s32 D_L39_0024CA10;
__asm__(".extern D_L39_0024CA10, 16");
extern s32 D_L39_0024CA14;
__asm__(".extern D_L39_0024CA14, 16");
extern s32 D_L39_0024CA18;
__asm__(".extern D_00241120, 16");
extern TieBoundsDrawState *tie_instances_end_by_view_mp[];
extern s32 D_L39_0024CA68[];
extern s32 D_L39_0024CA78[];
extern s32 D_L39_0024CA88[];

/* Resets the per-frame draw state: the draw list pointers and counters, and three fields of
   every instance record in every view. */
void instance_draw_state_reset(void)
{
    TieBoundsDrawState *instance;
    s32 view;

    D_L39_0024C9F4 = memory_slots_mp[5];
    D_L39_0024CA1C = D_L39_002BC740;
    D_L39_0024CA10 = 0;
    D_L39_0024CA14 = 0;
    D_L39_0024CA18 = 0;
    for (instance = (TieBoundsDrawState *)tie_bounds; instance != tie_instances_end_mp; instance++) {
        instance->unk_16 = 0;
        instance->unk_14 = 0xFFFF;
        instance->unk_1F = 0xFF;
    }
    if (*local_player_count_ptr >= 2) {
        for (view = 0; view < *local_player_count_ptr; view++) {
            TieBoundsDrawState *view_instance;

            D_L39_0024CA68[view] = 0;
            D_L39_0024CA78[view] = 0;
            D_L39_0024CA88[view] = 0;
            for (view_instance = (TieBoundsDrawState *)tie_bounds_views[view]; view_instance != tie_instances_end_by_view_mp[view]; view_instance++) {
                view_instance->unk_16 = 0;
                view_instance->unk_14 = 0xFFFF;
                view_instance->unk_1F = 0xFF;
            }
        }
    }
}
/* localdecomp:end func_L39_005F64F8 */
