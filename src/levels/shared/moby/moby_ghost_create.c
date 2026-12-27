#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_003AA3C0 */
extern struct Moby *moby_spawn(s32, s32);
extern s32 moby_set_class(void *, s32);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern void mat3_from_euler_vu0(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void moby_anim_keys(struct Moby *);
extern void moby_anim_advance(struct Moby *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 unk_44;
} MobyGhostCreateVarsView;


/* Creates a ghost copy of a moby for the dissolve effect: same class, relative scale and
   animation pose, attached to the original and with no collision. Returns the copy, or 0 if none
   could be spawned. */
struct Moby *moby_ghost_create(struct Moby *moby) {
    struct Moby *ghost;
    u16 mode_bits;
    ghost = moby_spawn(0x1A94, 0x80);
    if (ghost == 0) {
        return 0;
    }
    moby_set_class(ghost, moby->oclass);
    moby_follow_parent(ghost, moby);
    mat3_from_euler_vu0(ghost->matrix, &ghost->rotation);
    ghost->scale = ghost->pclass->scale * (moby->scale / moby->pclass->scale);
    refresh_moby_spatial_bounds_from_basis(ghost);
    mode_bits = ghost->mode_flags;
    ghost->collision = 0;
    mode_bits |= 0x100;
    mode_bits &= 0xFFDE;
    ghost->mode_flags = mode_bits;
    ghost->prev_seq = ghost->cur_seq = moby->cur_seq;
    ghost->prev_key = moby->prev_key;
    ghost->cur_key = moby->cur_key;
    moby_anim_keys(ghost);
    *(s32 *)&ghost->anim_speed = 0;
    *(s32 *)&ghost->anim_time = 0;
    moby_anim_advance(ghost);
    ((MobyGhostCreateVarsView *)ghost->pvar)->unk_44 = 0;
    return ghost;
}
/* localdecomp:end func_L24_003AA3C0 */
