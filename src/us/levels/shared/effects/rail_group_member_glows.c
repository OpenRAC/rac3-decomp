#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `rail_group_member_glows` in
 * src/levels/shared/effects/explosion_l01_burst_spawn.c. Constants changed from PAL to NTSC-U: 29
 * -> 35; 0.18 -> 0.15.
 */
#include "vu0.h"
extern f32 hero_position_z_us[];
extern s32 timer_tick_short_us(void *);
extern void rail_group_member_glows_us(struct Moby *);

/* localdecomp:start func_L01_003B8B10 */
extern u8 D_L01_001E2A40_003B8B10[];
extern s32 D_001D545C_003B8B10;
__asm__(".extern D_001D545C_003B8B10, 16");
extern f32 vec_distance_us(void *, void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);

/* Spawns a rail group member's engine glow sprites at its class's offsets while the camera is
   within the member's glow distances. Class 0xD2C also blinks a tint. */
void rail_group_member_glows_us(struct Moby *moby)
{
    struct Moby *m = moby;
    struct RailGroupMemberGlowsVars *w = m->pvar;

    if (m->oclass == 0xD2C) {
        if (timer_tick_short_us(&w->timer) != 0) {
            w->timer = 0x23;
            w->unk_9C = w->unk_9C == 0;
        }
        m->glow_color = colour_lerp_us(m->glow_color, 0x50000046, 0.150000006f);
    }
    if (D_001D545C_003B8B10 == 13 && 89.0f < hero_position_z_us[0]) {
        return;
    }
    switch (m->oclass) {
    case 0x9B0:
        {
        f32 dist = vec_distance_us(D_L01_001E2A40_003B8B10, &m->position);
        if (dist < (f32)w->camera_pull_A0) {
            particle_spawn_on_moby(&w->offset_30, m, 0x40804040, -1, 0, w->unk_88 * 756000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x40804040, -1, 0, w->unk_88 * 756000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_50, m, 0x40804040, -1, 0, w->unk_88 * 756000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
        }
        if (dist < (f32)w->camera_pull_A4) {
            particle_spawn_on_moby(&w->offset_30, m, 0x20804040, -1, 1, w->unk_88 * 777000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x20804040, -1, 1, w->unk_88 * 777000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_50, m, 0x20804040, -1, 1, w->unk_88 * 777000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C87:
        {
        f32 dist = vec_distance_us(D_L01_001E2A40_003B8B10, &m->position);
        if (dist < (f32)w->camera_pull_A0) {
            particle_spawn_on_moby(&w->offset_30, m, 0x405696FF, -1, 0, w->unk_88 * 756000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x405696FF, -1, 0, w->unk_88 * 756000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
        }
        if (dist < (f32)w->camera_pull_A4) {
            particle_spawn_on_moby(&w->offset_30, m, 0x205696FF, -1, 1, w->unk_88 * 777000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x205696FF, -1, 1, w->unk_88 * 777000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1A78:
        {
        f32 dist = vec_distance_us(D_L01_001E2A40_003B8B10, &m->position);
        if (dist < (f32)w->camera_pull_A0) {
            particle_spawn_on_moby(&w->offset_30, m, 0x4096FF56, -1, 0, w->unk_88 * 756000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x4096FF56, -1, 0, w->unk_88 * 756000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
        }
        if (dist < (f32)w->camera_pull_A4) {
            particle_spawn_on_moby(&w->offset_30, m, 0x2096FF56, -1, 1, w->unk_88 * 777000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x2096FF56, -1, 1, w->unk_88 * 777000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C46:
        {
        f32 dist = vec_distance_us(D_L01_001E2A40_003B8B10, &m->position);
        if (dist < (f32)w->camera_pull_A0) {
            particle_spawn_on_moby(&w->offset_30, m, 0x40804040, -1, 0, w->unk_88 * 756000.0f * 0.45f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x40804040, -1, 0, w->unk_88 * 756000.0f * 0.45f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
        }
        if (dist < (f32)w->camera_pull_A4) {
            particle_spawn_on_moby(&w->offset_30, m, 0x20804040, -1, 1, w->unk_88 * 777000.0f * 0.25f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x20804040, -1, 1, w->unk_88 * 777000.0f * 0.25f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0xB13:
        {
        f32 dist = vec_distance_us(D_L01_001E2A40_003B8B10, &m->position);
        if (dist < (f32)w->camera_pull_A0) {
            particle_spawn_on_moby(&w->offset_30, m, 0x40804040, -1, 0, w->unk_88 * 756000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x40804040, -1, 0, w->unk_88 * 756000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
        }
        if (dist < (f32)w->camera_pull_A4) {
            particle_spawn_on_moby(&w->offset_30, m, 0x20804040, -1, 1, w->unk_88 * 777000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x20804040, -1, 1, w->unk_88 * 777000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1D94:
        {
        f32 dist = vec_distance_us(D_L01_001E2A40_003B8B10, &m->position);
        if (dist < (f32)w->camera_pull_A0) {
            particle_spawn_on_moby(&w->offset_30, m, 0x40202080, -1, 0, w->unk_88 * 1133999.875f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x40202080, -1, 0, w->unk_88 * 1133999.875f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_50, m, 0x40202080, -1, 0, w->unk_88 * 1133999.875f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_60, m, 0x40202080, -1, 0, w->unk_88 * 1133999.875f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
        }
        if (dist < (f32)w->camera_pull_A4) {
            particle_spawn_on_moby(&w->offset_30, m, 0x205696FF, -1, 1, w->unk_88 * 1165500.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x205696FF, -1, 1, w->unk_88 * 1165500.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_50, m, 0x205696FF, -1, 1, w->unk_88 * 1165500.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_60, m, 0x205696FF, -1, 1, w->unk_88 * 1165500.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x127D:
        {
        f32 dist = vec_distance_us(D_L01_001E2A40_003B8B10, &m->position);
        if (dist < (f32)w->camera_pull_A0) {
            particle_spawn_on_moby(&w->offset_30, m, 0x40202080, -1, 0, w->unk_88 * 210000.0f * 1.4f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x40202080, -1, 0, w->unk_88 * 210000.0f * 1.4f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
        }
        if (dist < (f32)w->camera_pull_A4) {
            particle_spawn_on_moby(&w->offset_30, m, 0x205696FF, -1, 1, w->unk_88 * 210000.0f * 1.1f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x205696FF, -1, 1, w->unk_88 * 210000.0f * 1.1f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1290:
        {
        f32 dist = vec_distance_us(D_L01_001E2A40_003B8B10, &m->position);
        if (dist < (f32)w->camera_pull_A0) {
            particle_spawn_on_moby(&w->offset_30, m, 0x40804020, -1, 0, w->unk_88 * 210000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x40804020, -1, 0, w->unk_88 * 210000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_50, m, 0x40804020, -1, 0, w->unk_88 * 210000.0f, 0.5f, 2, 0, w->camera_pull_A0, 1.0f, 0, 0);
        }
        if (dist < (f32)w->camera_pull_A4) {
            particle_spawn_on_moby(&w->offset_30, m, 0x20905010, -1, 1, w->unk_88 * 210000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_40, m, 0x20905010, -1, 1, w->unk_88 * 210000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&w->offset_50, m, 0x20905010, -1, 1, w->unk_88 * 210000.0f, 0.6f, 2, 0, w->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    }
}
/* localdecomp:end func_L01_003B8B10 */
