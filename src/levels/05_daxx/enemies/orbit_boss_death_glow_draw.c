#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/daxx_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L05_003B2668 */
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void orbit_boss_death_glow_square_draw(struct Moby *, f32, f32, f32, u8);

/* Draw callback for the boss's death: two fading glow squares around it that grow as the
   progress value at pvars +0x29C approaches 0.95. */
void orbit_boss_death_glow_draw(struct Moby *moby) {
    struct OrbitBossDeathVars *pvars = moby->pvar;
    f32 progress;
    f32 sin_progress;
    f32 fade;
    f32 size;
    f32 second_scale;
    u8 alpha;

    progress = pvars->progress;
    pvars->progress = progress + (progress > 0.8f ? 0.02f : 0.08f);
    if (pvars->progress > 0.95f) {
        pvars->progress = 0.95f;
    }
    sin_progress = fast_sin(pvars->progress * 3.1415927f * 0.5f);
    fade = fast_cos(pvars->progress * 3.1415927f * 0.5f);
    fade = 1.0f - fade;
    alpha = (s32)((1.0f - fade) * 128.0f);
    second_scale = sin_progress * 0.6f + -0.3f + 1.0f;
    size = sin_progress * 10.0f + 5.0f;
    orbit_boss_death_glow_square_draw(moby, size, 0.0f, -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME), alpha);
    orbit_boss_death_glow_square_draw(moby, size * second_scale, DEG_TO_RAD(35.0f), -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME), alpha);
}
/* localdecomp:end func_L05_003B2668 */

/* localdecomp:start func_L05_003B27F8 */
typedef struct {
    vu0_v4 m[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 unk_50, unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
} OrbitBossGlowQuad;
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern long fx_tex0(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws one textured square of half-size scale, turned by rx and ry relative to the moby's
   orientation and set back 1.8 units along its third axis. */
void orbit_boss_death_glow_square_draw(struct Moby *moby, f32 scale, f32 rx, f32 ry, u8 alpha) {
    vu0_v4 angles;
    vu0_v4 rotation[3];
    vu0_v4 axes[3];
    vu0_v4 offset;
    vu0_v4 pos;
    OrbitBossGlowQuad quad;
    s32 i;
    s32 color;

    *(vu0_q *)&angles = 0;
    angles.x = rx;
    angles.y = ry;
    mat3_from_euler_vu0(rotation, &angles);
    matrix_multiply(axes, moby->matrix, rotation);
    vec_set_length(&offset, &axes[2], -1.8f);
    vec_add_ab(&pos, &moby->position, &offset);
    quad.tex0 = fx_tex0(0x3D);
    quad.unk_88 = ((long)alpha << 32) | 0x48;
    color = (alpha << 24) | 0x204080;
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 0;
    quad.unk_4C = color;
    quad.unk_48 = color;
    quad.unk_44 = color;
    quad.unk_40 = color;
    for (i = 0; i < 4; i++) {
        quad.m[i].x = (i & 1) == 0 ? -1.0f : 1.0f;
        quad.m[i].y = (i < 2) ? -1.0f : 1.0f;
        quad.m[i].z = 0.0f;
        quad.m[i].w = 1.0f;
        vec_rotate_by_matrix(&quad.m[i], &quad.m[i], axes);
        vec_scale(&quad.m[i], &quad.m[i], scale);
        vec_add_ba(&quad.m[i], &pos, &quad.m[i]);
    }
    quad.unk_50 = 0.0f;
    quad.unk_54 = 0.0f;
    quad.unk_58 = 1.0f;
    quad.unk_5C = 0.0f;
    quad.unk_60 = 0.0f;
    quad.unk_64 = 1.0f;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L05_003B27F8 */

/* localdecomp:start func_L05_003B29D0 */
typedef struct {
    vu0_v4 m[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
} OrbitBossFlashQuad;
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void packet_set_gs_register(s32, long);

/* Draw callback for the final flash of the boss: a quickly growing, fading square with a
   rotating texture, followed by a second additive-looking layer. Does nothing once the progress
   value passes 1. */
void orbit_boss_death_flash_draw(struct Moby *moby) {
    vu0_v4 pos;
    vu0_v4 offset;
    OrbitBossFlashQuad quad;
    struct OrbitBossDeathVars *pvars;
    f32 progress;
#ifdef VERSION_KR
    f32 shrink;
#endif
    f32 size;
    f32 angle;
    f32 r;
    s32 i;
    s32 j;
    s32 alpha;
    s32 color;

    pvars = moby->pvar;
    pvars->progress += 0.04f;
    if (pvars->progress > 1.0f) {
        pvars->progress = 1.0f;
        return;
    }
    vec_set_length(&offset, &moby->matrix[2], 1.0f);
    vec_add_ba(&pos, &moby->position, &offset);
    pvars->angle = angle_add(pvars->angle, DEG_TO_RAD(3.0f));
    progress = pvars->progress;
    if (progress < 0.5f) {
        size = (progress + progress) * 45.0f + 5.0f;
    } else {
        size = 50.0f;
    }
    alpha = (u8)(s32)((1.0f - progress) * 128.0f);
    quad.tex0 = fx_tex0(pvars->unk_2C3 + 0x64);
    quad.unk_88 = ((long)alpha << 32) | 0x4A;
    color = (alpha << 24) | 0x808080;
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 0;
    quad.unk_4C = color;
    quad.unk_48 = color;
    quad.unk_44 = color;
    quad.unk_40 = color;
    for (i = 0; i < 4; i++) {
        quad.m[i].x = 0.0f;
        quad.m[i].y = (i & 1) == 0 ? -1.0f : 1.0f;
        quad.m[i].z = (i < 2) ? -1.0f : 1.0f;
        quad.m[i].w = 1.0f;
        vec_rotate_by_matrix(&quad.m[i], &quad.m[i], moby->matrix);
        vec_scale(&quad.m[i], &quad.m[i], size);
        vec_add_ba(&quad.m[i], &pos, &quad.m[i]);
    }
    angle = angle_sub(6.2831855f, pvars->angle);
    for (j = 0; j < 4; j++) {
        if (j < 2) {
            quad.uv[j][0] = fast_cos(angle) * 0.70710677f + 0.5f;
            quad.uv[j][1] = fast_sin(angle) * 0.70710677f + 0.5f;
        } else {
            quad.uv[j ^ 1][0] = fast_cos(angle) * 0.70710677f + 0.5f;
            quad.uv[j ^ 1][1] = fast_sin(angle) * 0.70710677f + 0.5f;
        }
        angle = angle_add(angle, 1.5707964f);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&quad, 0, 0);
#ifdef VERSION_KR
    shrink = 1.0f - progress * 0.25f;
#else
    progress = 1.0f - progress * 0.25f;
#endif
    angle = pvars->angle;
    for (j = 0; j < 4; j++) {
        if (j < 2) {
#ifdef VERSION_KR
            r = fast_cos(angle) * 0.70710677f;
            quad.uv[j][0] = shrink * r + 0.5f;
            r = fast_sin(angle) * 0.70710677f;
            quad.uv[j][1] = shrink * r + 0.5f;
#else
            r = progress * 0.70710677f;
            quad.uv[j][0] = r * fast_cos(angle) + 0.5f;
            r *= fast_sin(angle);
            r += 0.5f;
            quad.uv[j][1] = r;
#endif
        } else {
#ifdef VERSION_KR
            r = fast_cos(angle) * 0.70710677f;
            quad.uv[j ^ 1][0] = shrink * r + 0.5f;
            r = fast_sin(angle) * 0.70710677f;
            quad.uv[j ^ 1][1] = shrink * r + 0.5f;
#else
            r = progress * 0.70710677f;
            quad.uv[j ^ 1][0] = r * fast_cos(angle) + 0.5f;
            r *= fast_sin(angle);
            r += 0.5f;
            quad.uv[j ^ 1][1] = r;
#endif
        }
        angle = angle_add(angle, 1.5707964f);
    }
    quad.tex0 = fx_tex0(0x68);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 5;
    quad.unk_88 = 0x8000000054L;
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L05_003B29D0 */

/* localdecomp:start func_L05_003B2E40 */
extern s32 rand_int(s32, s32);
extern void moby_set_state(s32, s32, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2B8];
    /* 0x2B8 */ u8 unk_2B8;
} OrbitBossPickAttackVars;


/* Picks the boss's next attack at random and switches to its state (9, 12 or 15). Phase 1 only
   allows 15, phase 2 also 12, and from phase 3 all three. */
void orbit_boss_pick_attack(struct Moby *moby) {
    s32 choice;
    s32 lowest;

    lowest = 0;
    if (((OrbitBossPickAttackVars *)moby->pvar)->unk_2B8 < 3) {
        lowest = 3 - ((OrbitBossPickAttackVars *)moby->pvar)->unk_2B8;
    }
    choice = rand_int(lowest, 2);
    switch (choice) {
    case 0:
        moby_set_state((s32) moby, 9, -1);
        return;
    case 1:
        moby_set_state((s32) moby, 0xC, -1);
        return;
    case 2:
        moby_set_state((s32) moby, 0xF, -1);
        return;
    }
}
/* localdecomp:end func_L05_003B2E40 */

/* localdecomp:start func_L05_003B2EF0 */
__asm__(".extern D_001D545C, 4");
extern u8 progress_flags[];
__asm__(".extern D_001D5570, 16");
extern u8 level_visited[8];
extern struct Hero hero;
extern struct CollResult coll_result;
extern s32 level_current;
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern u8 *moby_get_walker(u8 *);
/* Returns 1 once this moby counts as pressed: its saved progress flag or save byte is set, the
   hero is standing on it, or a walker of one of five classes rests on it. Probably a floor
   button. */
s32 floor_button_is_pressed(struct Moby *moby) {
    struct FloorButtonIsPressedVars *pvars = moby->pvar;
    struct Hero *ratchet; struct Hero *hero_on; struct CollResult *hit; struct CollResult *hit_again;
    struct WalkerRecord *walker;
    s32 class_id;
    if (pvars->unk_20 != 0) {
        if (progress_flags[moby->mission + (level_current << 4)] & 0x80) return 1;
    }
    if (pvars->level_visited_index != 0) {
        if (level_visited[pvars->level_visited_index] != 0) return 1;
    }
    ratchet = &hero;
    if (ratchet->ground_moby == moby) {
        if (ratchet->ground_frames >= 2) return 1;
    }
    if (coll_sphere_push(&moby->position, 1, moby, moby->scale * 1.1f / moby->pclass->scale) != 0) {
        hit = &coll_result;
        if (hit->moby != 0) {
            hero_on = &hero;
            if (hit->moby == hero_on->body_moby && hero_on->ground_moby == moby) {
                if (pvars->unk_20 != 0) {
                    progress_flag_set(moby->mission);
                    checkpoint_save(&hero_on->pos, &hero_on->rot);
                }
                return 1;
            }
            hit_again = &coll_result;
            if (((struct FloorButtonIsPressedRecord *)hit_again->moby)->unk_34 & 0x20) {
                walker = moby_get_walker(hit_again->moby);
                if (walker != 0 && (walker->ground_moby == moby || walker->contact_moby == moby)) {
                    class_id = ((struct FloorButtonIsPressedRecord *)hit_again->moby)->class_id;
                    if (class_id == 0x1A4E || class_id == 0x1AA0 || class_id == 0x1BD3 || class_id == 0x16BE || class_id == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L05_003B2EF0 */
