#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/tfrag_occlusion_remap.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"
#include "structs/shared_moby_records.h"

typedef struct {
    u8 pad0[0x79A4 + DISC_TOC_SHIFT];
    s32 base;
    u8 pad79A8[0x28];
    struct DiscTocEntries entries[1];
} LevelChunkDiscToc;

/* localdecomp:start func_L01_0042AE30 */
typedef struct {
    u8 pad0[0x3A];
    s16 unk_3A;
    u8 pad3C[4];
} TfragOcclusionView;
typedef struct {
    s32 cur;
    u8 pad4[8];
    s32 count;
    u8 pad10[4];
    u16 *unk_14;
    u8 pad18[4];
    s32 unk_1C;
    u8 entries[1][16];
} LevelChunkState;
extern LevelChunkState level_chunk_current;
extern u8 *tfrags_veldin;
extern s32 tfrag_total_veldin;

/*
 * Sets each terrain fragment's occlusion index: translates it through the occlusion state's table,
 * or, when the state's flag is clear, sets every fragment to 0x7F80 (probably always visible).
 */
void tfrag_occlusion_remap(void) {
    s32 count;
    s32 i;
    TfragOcclusionView *tfrag;
    s16 *index;

    if (level_chunk_current.unk_1C == 0) {
        count = tfrag_total_veldin;
        if (count > 0) {
            index = (s16 *)(tfrags_veldin + 0x3A);
            do {
                *index = 0x7F80;
                index += 0x20;
            } while (--count);
        }
    } else {
        count = tfrag_total_veldin;
        tfrag = (TfragOcclusionView *)tfrags_veldin;
        for (i = 0; i < count; i++) {
            tfrag->unk_3A = level_chunk_current.unk_14[tfrag->unk_3A];
            tfrag++;
        }
    }
}
/* localdecomp:end func_L01_0042AE30 */

/* localdecomp:start func_L01_0042AEC0 */
extern s32 point_in_front_of_plane(s32, void *, void *);

/* Returns which level chunk a position is in: the number of the last chunk plane it passes,
   counting from 1, or 0 when it passes none. */
s32 chunk_at_position(s32 position)
{
    s32 i;

    for (i = level_chunk_current.count - 1; i >= 0; i--) {
        if (point_in_front_of_plane(position, level_chunk_current.entries[i], level_chunk_current.entries[i + 2])) {
            return i + 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0042AEC0 */

/* localdecomp:start func_L01_0042AF50 */
extern struct TieRecord *tie_bounds;
extern unsigned char *tie_bounds_end;
extern struct ShrubRecord *shrub_bounds;
extern unsigned char *shrub_bounds_end;
extern struct Moby *moby_array;
extern unsigned char *moby_array_end;

/* from rac2-decomp's func_L00_00303418, renamed */
/* Hides the ties, shrubs and mobys that are outside the given chunk and unhides those inside it,
   by setting or clearing a flag on each. */
void chunk_visibility_apply(int chunk)
{
    struct TieRecord *tie;
    struct ShrubRecord *shrub;
    struct Moby *entry;
    for (tie = tie_bounds; (u8 *)tie != tie_bounds_end; tie++) {
        if (chunk_at_position((s32)tie) != chunk)
            tie->flags |= 4;
        else
            tie->flags &= 0xFB;
    }
    for (shrub = shrub_bounds; (u8 *)shrub != shrub_bounds_end; shrub++) {
        if (chunk_at_position((s32)shrub) != chunk)
            shrub->flags |= 1;
        else
            shrub->flags &= 0xFE;
    }
    for (entry = moby_array; (u8 *)entry != moby_array_end; entry++) {
        if (entry->oclass != 0) {
            if (chunk_at_position((s32)&entry->position) != chunk)
                entry->mode_flags |= 0x80;
            else
                entry->mode_flags &= 0xFF7F;
        }
    }
}
/* localdecomp:end func_L01_0042AF50 */

/* localdecomp:start func_L01_0042B068 */
extern LevelChunkDiscToc disc_toc;
extern f32 screen_fade_level;
extern s32 dma_packet_buffers_veldin[];
extern s32 dma_packet_cursor;
extern s32 dma_packet_buffer_index_veldin;

extern void sound_reverb_request_level(s32, s32, s32, s32, s32);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern void fade_to_black(s32);
extern void packet_wait_flags(s32);
extern void light_third_lists_release(void);
extern void disc_read(s32 *, s32, s32);
extern void flush_cache_syscall(s32);
extern void wad_decompress(s32 *, s32);
extern void screen_tex_table_load(s32, s32);
extern void collision_load(s32);
extern void tfrag_lights_apply(void *);
extern void tie_draw_state_reset(void);
extern void tfrag_occlusion_remap(void);
extern void reload_sound_bank(s32);
extern void chunk_visibility_apply(s32);
extern void music_restart_track(s32, s32, s32);
extern s32 screen_is_pending(s32);
extern void music_Pause(s32);

/* Switches to another level chunk unless it is already current: fades out, reads the chunk from
   disc, unpacks its terrain and collision, rebuilds the terrain and occlusion state and updates
   which objects are hidden. */
void level_chunk_load(s32 chunk, s32 argument)
{
    Tutorial *chunk_state;
    s32 *chunk_data, *terrain_data, *collision_data;
    s32 i;

    if (level_chunk_current.cur == chunk) {
        return;
    }
    sound_reverb_request_level(0, 0, 0, 0, 0);
    sound_reset();
    stream_stop_all();
    if (screen_fade_level >= 0.75f) {
        fade_to_black(2);
    } else {
        packet_wait_flags(1);
    }
    level_chunk_current.cur = chunk;
    chunk_state = (Tutorial *)&level_chunk_current;
    chunk_data = (s32 *)dma_packet_buffers_veldin[0];
    dma_packet_cursor = dma_packet_buffers_veldin[dma_packet_buffer_index_veldin];
    light_third_lists_release();
    disc_read(chunk_data, disc_toc.entries[chunk].sector + disc_toc.base, disc_toc.entries[chunk].size);
    terrain_data = (s32 *)((u8 *)chunk_data + chunk_data[0]);
    collision_data = (s32 *)((u8 *)chunk_data + chunk_data[1]);
    flush_cache_syscall(0);
    wad_decompress(terrain_data, chunk_state->header2);
    wad_decompress(collision_data, chunk_state->header);
    flush_cache_syscall(0);
    screen_tex_table_load(chunk_state->header2, *(s32 *)&chunk_state->unk_10);
    collision_load(chunk_state->header);
    {
        s32 count = tfrag_total_veldin;
        if (count > 0) {
            u16 *p = (u16 *)(tfrags_veldin + 0x36);
            do {
                *p = 0xffff;
                p += 32;
            } while (--count);
        }
    }
    i = 0;
    while (i < tfrag_total_veldin) {
        u16 *p = (u16 *)0x70003000;
        s32 n = 0;
        while (n < 1023 && i < tfrag_total_veldin) {
            *p++ = i;
            n++;
            i++;
        }
        *p = 0xffff;
        tfrag_lights_apply((void *)0x70003000);
    }
    tie_draw_state_reset();
    tfrag_occlusion_remap();
    reload_sound_bank(chunk);
    chunk_visibility_apply(chunk);
    music_restart_track(argument, 1, 1024);
    if (screen_is_pending(2)) {
        music_Pause(0);
    }
}
/* localdecomp:end func_L01_0042B068 */
