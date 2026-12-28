#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/map_explored_save_exists.h"
#include "structs/hero.h"
#include "structs/shared_ui_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/render_types.h"


/* localdecomp:start func_L01_0042DB28 */
extern u8 story_flags[];

/* Returns bit `bit` of the bit array at 0x142720 (`story_flags`+0x40). The map setup calls it with
   the level number to decide whether that level has saved exploration data. */
s32 map_explored_save_exists(s32 bit) {
    s32 byte_index = bit / 8;
    s32 bit_index = bit % 8;
    s32 result;
    if ((u32)bit_index < 8) { result = (story_flags[0x40 + byte_index] >> bit_index) & 1; } else { result = 0; }
    return result;
}
/* localdecomp:end func_L01_0042DB28 */

/* localdecomp:start func_L01_0042DB70 */
extern void map_fog_init(s32 *out, s32 a1, s32 a2);
extern void map_set_level(s32 a);

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 fog_mask;
    s32 w16;
    s32 span_table;
    u8 pad18[40 - 24];
    s32 loaded;
    u8 pad2c[48 - 44];
    struct MapStateUnk30 e[8];
    u8 padB0[180 - 176];
    f32 f180[61];
    s32 a424[61];
    s32 a668[61];
    u8 pad390[1040 - 912];
    s32 idx;
    u8 pad414[1048 - 1044];
    s32 w1048;
    s32 w1052;
    s32 w1056;
} MapState;

typedef struct {
    s32 off;
    s32 size;
} MapDiscEntry;

typedef struct {
    u8 pad0[18772 + DISC_TOC_SHIFT];
    s32 base;
    u8 pad4958[24008 - 18776];
    MapDiscEntry a[60];
    MapDiscEntry b[60];
} MapDiscToc;

extern MapState map_state;
extern MapDiscEntry map_level_default_scroll[];
extern s32 level_current;
extern MapDiscToc disc_toc;
extern u8 item_owned[];
extern s32 *D_L01_001EA950[];
extern char D_L01_001D7120[];
extern char map_alloc_source_name[];
extern u8 map_record_buffers[];
extern u8 map_reveal_mask[];

extern s32 disc_read(s32 *, s32, s32);
extern s32 queue_buffer_upload(s32 *, s32, s32, char *);
extern s32 wad_decompress(s32 *, struct MapUnpacked *);
extern s32 hud_heap_alloc(s32, s32, char *, s32);
extern void copy_qwords(s32, void *, s32);
extern s32 map_explored_save_exists(s32);
extern void map_fog_restore(s32, u8 *, s32);

/* Sets up the in-game map for the current level: default zoom and scroll for every level, loads
   the level's map data from disc, unpacks it into new buffers, resets the tile cache, builds the
   fog mask (from the saved one if there is one) and the circular reveal mask. With no data for
   the level it clears the map pointers. */
void map_init(void) {
    s32 i;
    s32 slot;
    s32 px;
    s32 py;
    s32 map_bytes;
    struct MapUnpacked *unpacked;
    s32 *load_buffer;
    s32 size;
    char *source_file;
    s32 size2;
    f32 dy;
    f32 dx;
    f32 radius_sq;
    f32 center;

    map_state.w16 = 1;
    for (i = 0; i < 61; i++) {
        map_state.a424[i] = map_level_default_scroll[i].off;
        map_state.f180[i] = 0.65f;
        map_state.a668[i] = map_level_default_scroll[i].size;
    }
    map_state.w1048 = -1;
    ((s32 (*)(s32))map_set_level)(level_current);
    if ((disc_toc.a[map_state.idx].size != 0 && item_owned[5] == 0) || (disc_toc.b[map_state.idx].size != 0 && item_owned[5] != 0)) {
        map_state.loaded = 1;
        map_bytes = (item_owned[5] != 0 ? disc_toc.b[map_state.idx].size : disc_toc.a[map_state.idx].size) << 7;
        unpacked = D_L01_001EA950[0];
        load_buffer = (s32 *)(unpacked->unk_9A800);
        if (item_owned[5] != 0) {
            disc_read(load_buffer, disc_toc.b[map_state.idx].off + disc_toc.base, disc_toc.b[map_state.idx].size);
            map_state.w1052 = 1;
        } else {
            disc_read(load_buffer, disc_toc.a[map_state.idx].off + disc_toc.base, disc_toc.a[map_state.idx].size);
            map_state.w1052 = 0;
        }
        map_state.w1048 = queue_buffer_upload(load_buffer, map_bytes, 16640, D_L01_001D7120);
        source_file = map_alloc_source_name;
        map_state.w1056 = map_bytes;
        wad_decompress(load_buffer, unpacked);
        size = unpacked->unk_04 - unpacked->unk_00;
        map_state.unk_00 = hud_heap_alloc(size, 0, source_file, 876);
        copy_qwords(map_state.unk_00, (u8 *)unpacked + unpacked->unk_00, size);
        map_state.unk_00 += 8;
        map_state.unk_04 = map_state.unk_00;
        size2 = unpacked->unk_08 - unpacked->unk_04;
        map_state.span_table = hud_heap_alloc(size2, 0, source_file, 893);
        copy_qwords(map_state.span_table, (u8 *)unpacked + unpacked->unk_04, size2);
        map_state.unk_08 = hud_heap_alloc(4096, 0, source_file, 900);
        for (slot = 0; slot < 8; slot++) {
            map_state.e[slot].unk_00 = -1;
            map_state.e[slot].unk_04 = -1;
            map_state.e[slot].unk_08 = map_state.unk_08 + (slot << 9);
        }
        map_state.fog_mask = hud_heap_alloc(0x8000, 0, map_alloc_source_name, 909);
        if (map_explored_save_exists(map_state.idx)) {
            map_fog_restore(map_state.fog_mask, map_record_buffers + (map_state.idx << 11), map_state.span_table);
        } else {
            ((void (*)(s32, s32, s32))map_fog_init)(map_state.fog_mask, map_state.unk_00, map_state.unk_04);
        }
        /* One bit per pixel of a 32x32 square, set outside a radius of 16: the part that
           exploring does not reveal. */
        radius_sq = 256.0f;
        center = 15.5f;
        for (py = 0; py < 32; py++) {
            dy = center - py;
            for (px = 0; px < 32; px++) {
                dx = center - px;
                if (radius_sq < dx * dx + dy * dy) {
                    map_reveal_mask[px / 8 + py * 4] |= 1 << (px % 8);
                }
            }
        }
    } else {
        map_state.unk_00 = 0;
        map_state.unk_08 = 0;
        map_state.fog_mask = 0;
        map_state.unk_04 = 0;
        map_state.loaded = 0;
    }
}
/* localdecomp:end func_L01_0042DB70 */

/* localdecomp:start func_L01_0042DF90 */
typedef struct {
    u8 pad0[0x24];
    s32 unk_24;
    u8 pad28[0x410 - 0x28];
    s32 idx;
    s32 unk_414;
    s32 unk_418;
    s32 unk_41C;
    s32 unk_420;
    u8 pad424[0x428 - 0x424];
    s32 unk_428;
    u8 pad42C[0x468 - 0x42C];
    s32 unk_468;
    s32 unk_46C;
    s32 unk_470;
    s32 unk_474;
    s32 unk_478;
    s32 unk_47C;
    s32 unk_480;
    s32 unk_484;
    s32 unk_488;
    s32 unk_48C;
    s32 unk_490;
    u8 pad494[0x498 - 0x494];
    s32 unk_498;
} G_42DF90;
extern void map_empty_hook_0042DF90(void);
extern void map_icons_setup(s32, s32);
extern void disc_read_update(s32);
extern void send_dma_to_stash_slot(s32, s32, s32, s32);
extern void stash_read(s32, s32, s32, s32, s32);
extern void level_sound_play(s32, s32, s32);

/* Carves the map's work buffers out of two allocation cursors, builds the level's map icons, and
   starts fetching the challenge-style map data if it is wanted and not loaded yet (reading it
   from disc, or copying it back from where it was stashed). */
void map_screen_buffers_setup(s32 *cursor_a, s32 *cursor_b) {
    s32 map_bytes;
    s32 frame_target;

    map_empty_hook_0042DF90();
    map_icons_setup((*(G_42DF90 *)&map_state).idx, 1);
    (*(G_42DF90 *)&map_state).unk_428 = *cursor_a;
    *cursor_a += 0x9A800;
    (*(G_42DF90 *)&map_state).unk_468 = 0;
    (*(G_42DF90 *)&map_state).unk_46C = *cursor_a;
    *cursor_a += 0x48000;
    (*(G_42DF90 *)&map_state).unk_470 = *cursor_b;
    *cursor_b += 0x48000;
    (*(G_42DF90 *)&map_state).unk_474 = 0;
    (*(G_42DF90 *)&map_state).unk_478 = 0;
    (*(G_42DF90 *)&map_state).unk_47C = -1;
    (*(G_42DF90 *)&map_state).unk_480 = -1;
    (*(G_42DF90 *)&map_state).unk_484 = -1;
    (*(G_42DF90 *)&map_state).unk_488 = -1;
    (*(G_42DF90 *)&map_state).unk_48C = -1;
    (*(G_42DF90 *)&map_state).unk_490 = -1;
    if ((*(G_42DF90 *)&map_state).unk_418 != -1 && (*(G_42DF90 *)&map_state).unk_41C == 0 && item_owned[5] != 0) {
        map_bytes = disc_toc.b[(*(G_42DF90 *)&map_state).idx].size << 7;
        disc_read((s32 *)(*(G_42DF90 *)&map_state).unk_46C, disc_toc.b[(*(G_42DF90 *)&map_state).idx].off + disc_toc.base, disc_toc.b[(*(G_42DF90 *)&map_state).idx].size);
        disc_read_update(1);
        (*(G_42DF90 *)&map_state).unk_41C = 1;
        (*(G_42DF90 *)&map_state).unk_420 = map_bytes;
        (*(G_42DF90 *)&map_state).unk_498 = map_bytes;
        send_dma_to_stash_slot((*(G_42DF90 *)&map_state).unk_46C, (*(G_42DF90 *)&map_state).unk_418, 0, map_bytes);
        (*(G_42DF90 *)&map_state).unk_414 = -2;
        (*(G_42DF90 *)&map_state).unk_24 = 1;
        (*(G_42DF90 *)&map_state).unk_480 = level_current + 0x100;
    } else if ((*(G_42DF90 *)&map_state).unk_418 != -1) {
        (*(G_42DF90 *)&map_state).unk_498 = (*(G_42DF90 *)&map_state).unk_420;
        stash_read((*(G_42DF90 *)&map_state).unk_46C, (*(G_42DF90 *)&map_state).unk_418, 0, (*(G_42DF90 *)&map_state).unk_420, 0);
        frame_target = level_current;
        if (item_owned[5] != 0) {
            frame_target += 0x100;
        }
        (*(G_42DF90 *)&map_state).unk_480 = frame_target;
        (*(G_42DF90 *)&map_state).unk_24 = 1;
        (*(G_42DF90 *)&map_state).unk_414 = -2;
    } else {
        (*(G_42DF90 *)&map_state).unk_24 = 0;
    }
    level_sound_play(0x11, 0, 0);
}
/* localdecomp:end func_L01_0042DF90 */

/* localdecomp:start func_L01_0042E170 */
typedef struct {
    s32 a[5];
    s32 b[5];
} MapCacheSlots;

extern MapCacheSlots map_cache_slots;

/* Returns the index of a map cache slot that has a buffer but no map in it, searching from the
   last slot when `from_end` is set, or -1. */
s32 find_free_map_slot(s32 from_end)
{
    s32 *buffers = map_cache_slots.a;
    s32 *map_ids = map_cache_slots.b;
    s32 n;
    s32 slot;

    for (n = 0; n < 5; n++) {
        slot = from_end ? 4 - n : n;
        if (buffers[slot] != 0 && map_ids[slot] == -1) {
            return slot;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_0042E170 */

/* localdecomp:start func_L01_0042E1D8 */
typedef struct {
    u8 pad[1128];
    s32 b[5];
    s32 a[5];
} S42B3C8;

extern s32 find_free_map_slot(s32);
extern void map_cache_slot_move(s32, s32);

/* Picks the map cache slot to load into. If a free slot other than 0 exists (or none at all)
   that result is returned; otherwise the contents of the first other slot not holding a
   0x1000-flagged id are moved into slot 0 and the vacated slot is returned. */
s32 map_cache_slot_take(void) {
    s32 slot = find_free_map_slot(1);

    if (slot != 0) {
        return slot;
    }
    for (slot = 1; slot < 5; slot++) {
        if (!((*(S42B3C8 *)&map_state).a[slot] & 0x1000) && (*(S42B3C8 *)&map_state).b[slot] != 0) {
            break;
        }
    }
    map_cache_slot_move(0, slot);
    return slot;
}
/* localdecomp:end func_L01_0042E1D8 */

/* localdecomp:start func_L01_0042E278 */
typedef struct {
    u8 pad[1128];
    s32 a[5];
    s32 b[6];
    s32 c[1];
} S_42B468;


/* Moves the map held in cache slot j into slot i: copies its data (length in quadwords), its id
   and its size, and marks slot j empty. */
void map_cache_slot_move(s32 dst_slot, s32 src_slot) {
    ((void (*)(s32, s32, s32))copy_qwords)((*(S_42B468 *)&map_state).a[dst_slot], (*(S_42B468 *)&map_state).a[src_slot], (*(S_42B468 *)&map_state).c[src_slot] << 4);
    (*(S_42B468 *)&map_state).b[dst_slot] = (*(S_42B468 *)&map_state).b[src_slot];
    (*(S_42B468 *)&map_state).c[dst_slot] = (*(S_42B468 *)&map_state).c[src_slot];
    (*(S_42B468 *)&map_state).b[src_slot] = -1;
}
/* localdecomp:end func_L01_0042E278 */

/* localdecomp:start func_L01_0042E318 */
typedef struct {
    char pad[1128];
    int active[5];
    int id[5];
} Unk1F4020;


/* Returns the map cache slot holding map `id`, or -1. */
int find_map_entry_slot(int id)
{
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if ((*(Unk1F4020 *)&map_state).active[slot] != 0 && (*(Unk1F4020 *)&map_state).id[slot] == id) {
            return slot;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_0042E318 */

/* localdecomp:start func_L01_0042E360 */
/* Returns whether map `map_id` has any data on disc: bit 0x100 of the id selects which of the
   two per-level tables is checked, the low byte is the level. */
int map_data_exists(int map_id) {
    if ((map_id & 0x100) == 0) {
        MapDiscToc *toc;
        MapDiscEntry *entries;

        map_id &= 0xFF;
        toc = &disc_toc;
        entries = toc->b;
        map_id *= sizeof(MapDiscEntry);
        return ((MapDiscEntry *)((u8 *)entries + map_id))->size > 0;
    } else {
        MapDiscToc *toc;
        MapDiscEntry *entries;

        map_id &= 0xFF;
        toc = &disc_toc;
        entries = toc->a;
        map_id *= sizeof(MapDiscEntry);
        return ((MapDiscEntry *)((u8 *)entries + map_id))->size > 0;
    }
}
/* localdecomp:end func_L01_0042E360 */

/* localdecomp:start func_L01_0042E3A8 */
extern s32 *map_level_order;
extern int find_map_entry_slot(int id);
extern int map_data_exists(int id);

/* Picks the next map worth caching: the current level's if it is not cached yet, otherwise the
   nearest level in map-list order (one after, one before, two after, ...) up to three away that
   has data and is not cached. Returns the map id, or -1. */
int pick_next_map(void)
{
    int level;
    int variant;
    unsigned int map_id;
    int *entry_ptr;
    int order_index;
    unsigned int step;
    int not_cached;
    int limit;
    int one;
    int neighbor;
    int neighbor_level;

    variant = item_owned[5] ? 0x100 : 0;
    map_id = (*(struct MapState *)&map_state).level + variant;
    if (find_map_entry_slot(map_id) == -1) {
        if (map_data_exists(map_id) != 0)
            return map_id;
    }
    level = (*(struct MapState *)&map_state).level;
    order_index = 0;
    if (level < 0x3C) {
        entry_ptr = map_level_order;
        while (*entry_ptr != level) {
            entry_ptr++;
            order_index++;
        }
    }
    step = 1;
    not_cached = -1;
    one = 1;
    limit = 4;
    do {
        neighbor = order_index + step;
        if (neighbor < 0) goto update;
        if (neighbor >= 0x3C) goto update;
        {
            neighbor_level = map_level_order[neighbor];
            if (neighbor_level != 0) {
                map_id = neighbor_level + variant;
                if (find_map_entry_slot(map_id) == not_cached && map_data_exists(map_id) != 0)
                    return map_id;
            }
        }
update:
        step = ((int)step > 0) ? -step : (one - step);
    } while (step != limit);
    return -1;
}
/* localdecomp:end func_L01_0042E3A8 */

/* localdecomp:start func_L01_0042E500 */

/* Returns the position of `level` in the map list, or -1 if it has no place there (also for
   entry 1 when the current level is not 1, and for entry 0xB). */
s32 map_list_position(s32 level) {
    s32 position = -1;
    s32 i = 0;
    for (i = 0; i < 60; i++) {
        if (map_level_order[i] == level) {
            position = i;
            break;
        }
    }
    if (map_level_order[position] == 1) {
        if (level_current != 1) {
            position = -1;
        }
    }
    return (map_level_order[position] != 0xB) ? position : -1;
}
/* localdecomp:end func_L01_0042E500 */

/* localdecomp:start func_L01_0042E598 */
typedef struct {
    u8 pad0[0x410];
    s32 level;
    u8 pad414[0x468 - 0x414];
    s32 active[5];
    s32 id[5];
    s32 cur;
} S_0042E598;
extern s32 map_list_position(s32 p);

/* Chooses which map cache slot to reuse: an empty one if there is one, else the one whose level
   is furthest from the current level in map-list order (never the slot in use). Marks the slot
   empty and returns it. */
s32 map_cache_slot_evict(void) {
    s32 best_distance = 0;
    s32 best_slot = -1;
    s32 i;
    s32 j;
    s32 current_position;
    s32 distance;

    if ((*(S_0042E598 *)&map_state).level == 0) {
        for (j = 4; j >= 0; j--) {
            if ((*(S_0042E598 *)&map_state).active[j] == 0) {
                continue;
            }
            if (j == (*(S_0042E598 *)&map_state).cur) {
                continue;
            }
            if ((*(S_0042E598 *)&map_state).id[j] == -1) {
                return j;
            }
        }
    }
    current_position = map_list_position((*(S_0042E598 *)&map_state).level);
    if (current_position == -1) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if ((*(S_0042E598 *)&map_state).active[i] == 0) {
            continue;
        }
        if (i == (*(S_0042E598 *)&map_state).cur) {
            continue;
        }
        if ((*(S_0042E598 *)&map_state).id[i] == -1) {
            return i;
        }
        distance = abs_asm(map_list_position((*(S_0042E598 *)&map_state).id[i] & 0xFF) - current_position);
        if (best_distance < distance) {
            best_distance = distance;
            best_slot = i;
        }
    }
    if (best_slot == -1) {
        best_slot = 0;
    }
    (*(S_0042E598 *)&map_state).id[best_slot] = -1;
    return best_slot;
}
/* localdecomp:end func_L01_0042E598 */

LINKER_REMNANT("asm/levels", func_L01_0042E6F8);

/* localdecomp:start func_L01_0042E700 */

/* from rac2-decomp's func_00295BE8, renamed */
void compose_bitmap_from_mask(u8 *out,u8 *src_set,u8 *src_clear,u8 *mask_ptr) {
 s32 i=0;
 do {
  s32 next_i=i+1;
  u32 bit=1;
  u8 *next_mask=mask_ptr+1;
  s32 j=7;
  do {
   u8 byte;
   j--;
   if(*mask_ptr&bit) byte=*src_set; else byte=*src_clear;
   bit<<=1;
   *out=byte;
   src_set++;src_clear++;out++;
  } while(j>=0);
  i=next_i;
  mask_ptr=next_mask;
 } while(i<0x8000);
}
/* localdecomp:end func_L01_0042E700 */

/* localdecomp:start func_L01_0042E768 */
extern s32 map_update_available(void);
extern s32 map_shown_level[];
/* Sets the level the map screen shows and refreshes whether it has data. */
void map_set_level(s32 level) {
    map_shown_level[0] = level;
    ((void (*)(void))map_update_available)();
}
/* localdecomp:end func_L01_0042E768 */

/* localdecomp:start func_L01_0042E788 */
extern s32 map_data_exists(s32);
/* Clamps the map's level to 59 and records whether there is a map to show for it (never for
   level 0 unless level 0 is being played). Returns that flag. */
s32 map_update_available(void) {
    if (((struct MapState *)&map_state)->level >= 60) {
        ((struct MapState *)&map_state)->level = 59;
    }
    if (map_data_exists(((struct MapState *)&map_state)->level)) {
        ((struct MapState *)&map_state)->unk_24 = 1;
    } else {
        ((struct MapState *)&map_state)->unk_24 = 0;
    }
    if (((struct MapState *)&map_state)->level == 0 && level_current != 0) {
        ((struct MapState *)&map_state)->unk_24 = 0;
    }
    return ((struct MapState *)&map_state)->unk_24 != 0;
}
/* localdecomp:end func_L01_0042E788 */

/* localdecomp:start func_L01_0042E818 */
extern struct Pad *hero_pad;
extern s32 map_view_half_width;
extern s32 map_view_half_height;
__asm__(".extern D_L01_001D7140, 4");
__asm__(".extern D_L01_001D7144, 4");
extern void map_empty_hook_0042E818(void);

/* Per-frame input for the map screen: returns 1 (after a sound) when a close button is pressed;
   otherwise applies zoom (held between 0.65 and 1.0) and panning from the sticks, keeping the
   view inside the map. */
s32 map_screen_update(void) {
    f32 pan_speed;
    s32 half_width;
    s32 half_height;
    s32 min_x;
    s32 min_y;
    s32 max_x;
    s32 max_y;

    map_empty_hook_0042E818();
    map_update_available();
    if (hero_pad->menu_pressed & 0x510) {
        level_sound_play(0x13, 0, 0);
        return 1;
    }
    if (((struct MapState *)&map_state)->unk_24 == 0) {
        return 0;
    }
    if (((struct MapState *)&map_state)->cur < 0) {
        return 0;
    }
    ((struct MapState *)&map_state)->scale[((struct MapState *)&map_state)->cur] *= 1.0f - hero_pad->ry_unblocked * 0.02f;
    if (1.0f < ((struct MapState *)&map_state)->scale[((struct MapState *)&map_state)->cur]) {
        ((struct MapState *)&map_state)->scale[((struct MapState *)&map_state)->cur] = 1.0f;
    }
    if (((struct MapState *)&map_state)->scale[((struct MapState *)&map_state)->cur] < 0.65f) {
        ((struct MapState *)&map_state)->scale[((struct MapState *)&map_state)->cur] = 0.65f;
    }
    pan_speed = 3000000.0f / ((struct MapState *)&map_state)->scale[((struct MapState *)&map_state)->cur];
    half_width = 0x1000 - (map_view_half_width << 4);
    half_height = 0xD00 - (map_view_half_height << 4);
    ((struct MapState *)&map_state)->unk_1A8[((struct MapState *)&map_state)->cur] += (s32)(hero_pad->lx_unblocked * pan_speed);
    ((struct MapState *)&map_state)->unk_29C[((struct MapState *)&map_state)->cur] += (s32)(hero_pad->ly_unblocked * pan_speed);
    min_x = (s32)((f32)half_width / ((struct MapState *)&map_state)->scale[((struct MapState *)&map_state)->cur]) << 15;
    min_y = (s32)((f32)half_height / ((struct MapState *)&map_state)->scale[((struct MapState *)&map_state)->cur]) << 15;
    max_x = 0x10000000 - min_x;
    max_y = 0x10000000 - min_y;
    if (((struct MapState *)&map_state)->unk_1A8[((struct MapState *)&map_state)->cur] < min_x) {
        ((struct MapState *)&map_state)->unk_1A8[((struct MapState *)&map_state)->cur] = min_x;
    }
    if (max_x < ((struct MapState *)&map_state)->unk_1A8[((struct MapState *)&map_state)->cur]) {
        ((struct MapState *)&map_state)->unk_1A8[((struct MapState *)&map_state)->cur] = max_x;
    }
    if (((struct MapState *)&map_state)->unk_29C[((struct MapState *)&map_state)->cur] < min_y) {
        ((struct MapState *)&map_state)->unk_29C[((struct MapState *)&map_state)->cur] = min_y;
    }
    if (max_y < ((struct MapState *)&map_state)->unk_29C[((struct MapState *)&map_state)->cur]) {
        ((struct MapState *)&map_state)->unk_29C[((struct MapState *)&map_state)->cur] = max_y;
    }
    return 0;
}
/* localdecomp:end func_L01_0042E818 */

/* localdecomp:start func_L01_0042EA78 */
extern f32 map_pulse_value;
extern f32 map_pulse_direction;
extern s32 map_pulse_color;
__asm__(".extern D_L01_001D7148, 4");
__asm__(".extern D_L01_001D714C, 4");
__asm__(".extern D_L01_001D7150, 4");
extern f32 quad_ease_out(f32 f12);
extern s32 colour_lerp(s32, s32, f32);

/* Advances the map's pulse value back and forth between 0 and 1 and derives the pulsing marker
   color from it. */
void map_pulse_color_update(void) {
    f32 direction;

    map_pulse_value += map_pulse_direction * 0.0249999985f;
    direction = map_pulse_direction;
    if (map_pulse_value < 0.0f || 1.0f < map_pulse_value) {
        direction = -direction;
    }
    map_pulse_direction = direction;
    map_pulse_color = colour_lerp(0x20, 0x2020FF, quad_ease_out(map_pulse_value));
}
/* localdecomp:end func_L01_0042EA78 */

/* localdecomp:start func_L01_0042EB08 */
typedef struct {
    s32 id;
    s32 color;
} MapIconTint;
extern MapIconTint map_icon_tints[1];
__asm__(".extern D_L01_001D7158, 8");

/* Returns the tint for a map icon. For sprite class 0xE99A the tint depends on `frame`: 5-8 come
   from a small table, 1 and 3 pulse, 0 is red; everything else is neutral gray. */
s32 map_icon_color(s32 sprite, s32 frame) {
    s32 color = 0x7F7F7F;
    s32 i;

    if (sprite == 0xE99A) {
        if ((u32)(frame - 5) < 4) {
            for (i = 0; map_icon_tints[i].id != -1; i++) {
                if (map_icon_tints[i].id == frame) {
                    break;
                }
            }
            if (map_icon_tints[i].id != -1) {
                color = map_icon_tints[i].color;
            }
        } else if (frame == 1) {
            color = map_pulse_color;
        } else if (frame == 3) {
            color = colour_lerp(0x20, 0xE0FFE0, quad_ease_out(map_pulse_value));
        } else if (frame == 0) {
            color = 0x2020E0;
        }
    }
    return color;
}
/* localdecomp:end func_L01_0042EB08 */

/* localdecomp:start func_L01_0042EBF0 */


extern struct MapState map_state_0042EBF0;

extern u8 map_draw_disabled;
extern f32 D_L01_001D7194;
extern s32 map_scissor_left;
extern s32 map_scissor_top;
extern s32 map_scissor_right;
extern s32 map_scissor_bottom;
extern s32 map_tint_red;
extern s32 map_tint_green;
extern s32 map_tint_blue;
extern s32 map_tint_alpha;
extern u8 map_background_enabled;
extern u8 map_dragged_icon_enabled;
extern s32 map_dragged_icon_index;
extern f32 map_dragged_icon_x;
extern f32 map_dragged_icon_y;
extern MapArrowColors map_arrow_shadow_colors;
__asm__(".extern D_L01_001D7190, 1");
__asm__(".extern D_L01_001D7194, 4");
__asm__(".extern D_L01_001D7198, 4");
__asm__(".extern D_L01_001D719C, 4");
__asm__(".extern D_L01_001D71A0, 4");
__asm__(".extern D_L01_001D71A4, 4");
__asm__(".extern D_L01_001D71A8, 4");
__asm__(".extern D_L01_001D71B8, 1");
__asm__(".extern D_L01_001D71B9, 1");
__asm__(".extern D_L01_001D71BC, 4");
__asm__(".extern D_L01_001D71C0, 4");
__asm__(".extern D_L01_001D71C4, 4");
extern s32 dma_packet_cursor;
extern s32 level_gui_aspect_mode;
extern f32 screen_scale_y;
extern MapSpriteRecord *hud_sprite_records;
extern struct HudSpriteTextures *hud_sprite_textures;
extern f32 map_level_zoom[];
extern s32 screen_width;
extern s32 screen_height;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern struct Hero hero;

extern void packet_set_gs_register(s32, unsigned long);
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 hud_get_texture(s32, s32);
extern unsigned long hud_texture_tex0(s32);
extern void append_screen_rect_packet(s32, s32, s32, s32, long, s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern void DrawHudSpriteSubpixel(s32, s32, s32, s32, s32, s32, s32);
extern void map_icon_label(s32, u8 *);
extern s32 mem_set(void *, s32, s32);
extern void font1_text_box_draw(void *, unsigned long, char *, s32);
extern f32 angle_add(f32, f32);
extern s32 map_position_override(f32 *x, f32 *y);
extern void map_world_to_map(f32 x, f32 y, f32 *u, f32 *v, s32 level, s32 m);
extern void hud_quad_draw_rotated(f32, f32, f32, f32, f32, s32, s32, unsigned long, s32, void *);
extern void map_draw_class_markers(f32, f32, f32, f32, f32);
extern void map_draw_moby_icons(f32, f32, f32, f32, f32);


/* Draws the map screen: the zoomed and panned map with its fog, the level's icons (pushed apart
   where they overlap) with their labels, the hero's arrow and the extra markers. `set_scissor`
   first limits drawing to the map window. */
void map_screen_draw(s32 set_scissor) {
    s32 left, top, right, bottom;
    s32 ia, pan_x, pan_y, tile_size, map_size;
    s32 q1, q2, q3, q4;
    s32 bg_u, bg_v;
    s32 bg_left, bg_top, bg_right, bg_bottom;
    s32 xx, yy;
    s32 id;
    long lo, clut, t0;
    unsigned long tex;
    f32 zoom, k;
    f32 icon_scale;
    s32 i, ii, j, slot, m;
    struct MapScreenRecord *p;
    MapIconRect *icon_rects;

    if (map_draw_disabled != 0) return;
    if (map_state_0042EBF0.unk_24 == 0) return;
    if (map_state_0042EBF0.cur >= 61) return;
    if (map_state_0042EBF0.cur < 0) return;

    zoom = map_state_0042EBF0.scale[map_state_0042EBF0.cur];
    k = D_L01_001D7194;
    ia = k * 0.65f + (1.0f - zoom) * k;
    pan_x = zoom * (f32)(map_state_0042EBF0.unk_1A8[map_state_0042EBF0.cur] >> 15);
    tile_size = zoom * 512.0f;
    map_size = zoom * 8192.0f;
    pan_y = zoom * (f32)((map_state_0042EBF0.unk_29C[map_state_0042EBF0.cur] >> 15) - ia);
    left = 0x1000;
    top = 0x800;
    left -= pan_x;
    right = left + map_size;
    top -= pan_y;
    bottom = top + map_size;
    q1 = (left + tile_size - 1) / tile_size;
    q2 = (0x2000 - right + tile_size - 1) / tile_size;
    bg_u = (q1 + q2) * 512 + 0x2000;
    q3 = (top + tile_size - 1) / tile_size;
    q4 = (0x2000 - bottom + tile_size - 1) / tile_size;
    bg_v = (q3 + q4) * 512 + 0x2000;
    bg_left = left - tile_size * q1;
    bg_right = right + tile_size * q2;
    bg_top = top - tile_size * q3;
    bg_bottom = bottom + tile_size * q4;
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x47, 0);
    if (set_scissor) {
        { f32 z0 = 0.0f, z1 = 0.0f; xx = (s32)((f32)map_scissor_top * screen_scale_y + 0.5f + (level_gui_aspect_mode == 1 ? z0 : z1)); }
        { f32 z0 = 0.0f, z1 = 0.0f; yy = (s32)((f32)map_scissor_bottom * screen_scale_y + 0.5f + (level_gui_aspect_mode == 1 ? z0 : z1)); }
        packet_set_scissor(map_scissor_left, map_scissor_right, xx, yy);
    }
    tex = hud_texture_tex0(hud_get_texture(0xE999, map_state_0042EBF0.cur));
    if (map_background_enabled != 0) {
        *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x10000005;
        *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = 0;
        *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
        *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000005;
        dma_packet_cursor += 0x10;
        p = (struct MapScreenRecord *)dma_packet_cursor;
        p->unk_00 = 0x7400000000008001UL;
        *(long *)&p->unk_08 = 0x5353106;
        p->tex = tex;
        *(long *)&p->unk_18 = 342;
        *(long *)&p->unk_20 = map_tint_red | ((long)map_tint_green << 8) | ((long)map_tint_blue << 16) | ((long)map_tint_alpha << 24);
        p->unk_28 = 0;
        *(long *)&p->unk_30 = (bg_left + screen_offset_x - 8) | ((long)(bg_top + screen_offset_y - 8) << 16) | ((long)map_state_0042EBF0.unk_18 << 32);
        p->unk_38 = bg_u | ((long)bg_v << 16);
        *(long *)&p->unk_40 = (bg_right + screen_offset_x - 8) | ((long)(bg_bottom + screen_offset_y - 8) << 16) | ((long)map_state_0042EBF0.unk_18 << 32);
        p->unk_48 = 0;
        dma_packet_cursor = dma_packet_cursor + 0x50;
    }
    packet_set_gs_register(8, 5);
    packet_set_gs_register(0x47, 0x60B);
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x10000005;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000005;
    lo = (map_state_0042EBF0.image_vram >> 8) | 0x25320000;
    clut = ((long)(s32)((tex >> 37) & 0x3FFF) << 37) | 0x640000000UL;
    t0 = lo | clut | 0x8000000000000000UL;
    dma_packet_cursor += 0x10;
    p = (struct MapScreenRecord *)dma_packet_cursor;
    p->unk_00 = 0x7400000000008001UL;
    *(long *)&p->unk_08 = 0x5353106;
    *(long *)&p->tex = t0;
    p->unk_18 = 342;
    *(long *)&p->unk_20 = map_tint_red | ((long)map_tint_green << 8) | ((long)map_tint_blue << 16) | ((long)map_tint_alpha << 24);
    p->unk_28 = 0;
    *(long *)&p->unk_30 = (left + screen_offset_x - 8) | ((long)(top + screen_offset_y - 8) << 16) | ((long)map_state_0042EBF0.unk_18 << 32);
    p->unk_38 = 0x20002000;
    *(long *)&p->unk_40 = (right + screen_offset_x - 8) | ((long)(bottom + screen_offset_y - 8) << 16) | ((long)map_state_0042EBF0.unk_18 << 32);
    p->unk_48 = 0;
    dma_packet_cursor = dma_packet_cursor + 0x50;
    packet_set_gs_register(0x47, 0x360B);

    if (map_state_0042EBF0.unk_2C != 0 && map_state_0042EBF0.unk_08 != 0) {
        s32 dx = right - left;
        s32 dy = bottom - top;
        for (slot = 0; slot < 8; slot++) {
            s32 c = ((MapExploredSaveExistsView *)&map_state_0042EBF0.unk_30)[slot].a;
            if (c >= 0) {
                s32 col = c % 16;
                s32 row = c / 16;
                append_screen_rect_packet(left + col * dx / 16, top + row * dy / 16,
                                  left + (col + 1) * dx / 16, top + (row + 1) * dy / 16, 0x20000000, 1);
            }
        }
    }
    map_pulse_color_update();
    if ((MapIcon *)map_state_0042EBF0.list != 0) {
        /* First pass: each visible icon's rectangle, built in scratchpad. Flags: 1 hidden, 2 not
           pushed apart, 4 end of list, 0x10 labeled, 0x40 dark backing, 0x80 half as big again,
           0x100 rotated, 0x200 scales with the zoom. */
        icon_rects = (MapIconRect *)0x70000000;
        icon_scale = (map_state_0042EBF0.scale[map_state_0042EBF0.cur] + map_state_0042EBF0.scale[map_state_0042EBF0.cur] + 5.0f) / 13.0f;
        for (i = 0; !(((MapIcon *)map_state_0042EBF0.list)[i].flags & 4); i++) {
            f32 mul;
            f32 fw, fh, bx0, by0, px, py, sel, ss;
            struct HudSpriteTextures *t;
            s32 n;
            if (((MapIcon *)map_state_0042EBF0.list)[i].on == 0) continue;
            n = ((MapIcon *)map_state_0042EBF0.list)[i].sprite;
            if (n == 0) continue;
            if (((MapIcon *)map_state_0042EBF0.list)[i].flags & 1) continue;
            mul = 1.0f;
            if (((MapIcon *)map_state_0042EBF0.list)[i].flags & 0x80) mul = 1.5f;
            id = hud_get_texture(n, ((MapIcon *)map_state_0042EBF0.list)[i].sub);
            t = &hud_sprite_textures[hud_sprite_records[id].hud_sprite_texture_index];
            bx0 = left;
            by0 = top;
            fw = right - left;
            fh = bottom - top;
            px = bx0 + ((MapIcon *)map_state_0042EBF0.list)[i].fx * fw;
            py = by0 + ((MapIcon *)map_state_0042EBF0.list)[i].fy * fh;
            if (map_dragged_icon_enabled != 0 && i == map_dragged_icon_index) {
                px = bx0 + map_dragged_icon_x * fw;
                py = by0 + map_dragged_icon_y * fh;
            }
            sel = icon_scale;
            if (((MapIcon *)map_state_0042EBF0.list)[i].flags & 0x200) sel = map_state_0042EBF0.scale[map_state_0042EBF0.cur];
            ss = mul * sel;
            icon_rects[i].unk_00 = px - ss * (f32)(1 << (t->log2_width + 3));
            icon_rects[i].x1 = (f32)icon_rects[i].unk_00 + ss * (f32)(1 << (t->log2_width + 4));
            icon_rects[i].y0 = py - ss * (f32)(1 << (t->log2_height + 3));
            icon_rects[i].y1 = (f32)icon_rects[i].y0 + ss * (f32)(1 << (t->log2_height + 4));
        }
        /* Separate overlapping icons along the axis of least overlap, moving each by half. */
        for (ii = 0; !(((MapIcon *)map_state_0042EBF0.list)[ii + 1].flags & 4); ii++) {
            if (((MapIcon *)map_state_0042EBF0.list)[ii].on == 0 || ((MapIcon *)map_state_0042EBF0.list)[ii].sprite == 0 || (((MapIcon *)map_state_0042EBF0.list)[ii].flags & 3)) continue;
            for (j = ii + 1; !(((MapIcon *)map_state_0042EBF0.list)[j].flags & 4); j++) {
                s32 overlap_left, overlap_right, overlap_up, overlap_down;
                s32 shift_a_x, shift_a_y, shift_b_x, shift_b_y;
                if ((overlap_left = icon_rects[j].x1 - icon_rects[ii].unk_00) <= 0) continue;
                if ((overlap_right = icon_rects[ii].x1 - icon_rects[j].unk_00) <= 0) continue;
                if ((overlap_up = icon_rects[j].y1 - icon_rects[ii].y0) <= 0) continue;
                if ((overlap_down = icon_rects[ii].y1 - icon_rects[j].y0) <= 0) continue;
                if (((MapIcon *)map_state_0042EBF0.list)[j].on == 0 || ((MapIcon *)map_state_0042EBF0.list)[j].sprite == 0 || (((MapIcon *)map_state_0042EBF0.list)[j].flags & 3)) continue;
                shift_a_x = 0;
                shift_a_y = 0;
                shift_b_x = 0;
                shift_b_y = 0;
                if (overlap_left <= overlap_right && overlap_left <= overlap_up && overlap_left <= overlap_down) {
                    shift_a_x = overlap_left >> 1;
                    shift_b_x = shift_a_x - overlap_left;
                } else if (overlap_right <= overlap_up && overlap_right <= overlap_down) {
                    shift_b_x = overlap_right >> 1;
                    shift_a_x = shift_b_x - overlap_right;
                } else if (overlap_up <= overlap_down) {
                    shift_a_y = overlap_up >> 1;
                    shift_b_y = shift_a_y - overlap_up;
                } else {
                    shift_b_y = overlap_down >> 1;
                    shift_a_y = shift_b_y - overlap_down;
                }
                icon_rects[ii].unk_00 += shift_a_x;
                icon_rects[ii].x1 += shift_a_x;
                icon_rects[ii].y0 += shift_a_y;
                icon_rects[ii].y1 += shift_a_y;
                icon_rects[j].unk_00 += shift_b_x;
                icon_rects[j].x1 += shift_b_x;
                icon_rects[j].y0 += shift_b_y;
                icon_rects[j].y1 += shift_b_y;
            }
        }
        for (m = 0; !(((MapIcon *)map_state_0042EBF0.list)[m].flags & 4); m++) {
            u16 fl;
            s32 n6, sub;
            f32 ss;
            if (((MapIcon *)map_state_0042EBF0.list)[m].on == 0) continue;
            fl = ((MapIcon *)map_state_0042EBF0.list)[m].flags;
            if (fl & 1) continue;
            n6 = ((MapIcon *)map_state_0042EBF0.list)[m].sprite;
            sub = ((MapIcon *)map_state_0042EBF0.list)[m].sub;
            if (n6 == 0) continue;
            if (fl & 0x40) {
                append_screen_rect_packet(icon_rects[m].unk_00 - 0x20, icon_rects[m].y0 - 0x20, icon_rects[m].x1 + 0x20, icon_rects[m].y1 + 0x20, 0x80000000, 1);
            }
            if (((MapIcon *)map_state_0042EBF0.list)[m].flags & 0x200) ss = map_level_zoom[map_state_0042EBF0.cur];
            else ss = icon_scale;
            if (((MapIcon *)map_state_0042EBF0.list)[m].flags & 0x100) {
                f32 arrow_size = ss * 256.0f;
                f32 cx = (f32)(icon_rects[m].unk_00 + icon_rects[m].x1) * 0.5f;
                f32 cy = (f32)(icon_rects[m].y0 + icon_rects[m].y1) * 0.5f;
                f32 heading = ((MapIcon *)map_state_0042EBF0.list)[m].ang;
                draw_rotated_quad(cx, cy, arrow_size, arrow_size, heading, 0x20, 0x20, hud_texture_tex0(hud_get_texture(n6, sub)));
            } else {
                s32 col = map_icon_color(((MapIcon *)map_state_0042EBF0.list)[m].sprite, ((MapIcon *)map_state_0042EBF0.list)[m].sub);
                DrawHudSpriteSubpixel(hud_get_texture(n6, sub), icon_rects[m].unk_00 + 0x10, icon_rects[m].y0 + 0x10, icon_rects[m].x1 - icon_rects[m].unk_00 + 0x10, icon_rects[m].y1 - icon_rects[m].y0 + 0x10, 0x80, 0);
                DrawHudSpriteSubpixel(hud_get_texture(n6, sub), icon_rects[m].unk_00, icon_rects[m].y0, icon_rects[m].x1 - icon_rects[m].unk_00, icon_rects[m].y1 - icon_rects[m].y0, 0x80, col);
            }
            if (((MapIcon *)map_state_0042EBF0.list)[m].flags & 0x10) {
                s32 label_w, label_h, label_dx, label_dy, label_x, label_y, label_right;
                char text[0x50];
                MapLabelBox label;
                label_w = (s16)((MapIcon *)map_state_0042EBF0.list)[m].w;
                label_h = ((MapIcon *)map_state_0042EBF0.list)[m].label_h;
                label_dx = ((MapIcon *)map_state_0042EBF0.list)[m].label_dx;
                label_dy = ((MapIcon *)map_state_0042EBF0.list)[m].label_dy;
                if (label_dx == 0) {
                    label_x = ((icon_rects[m].unk_00 + icon_rects[m].x1) >> 5) - label_w / 2;
                } else if (label_dx > 0) {
                    label_x = (icon_rects[m].x1 >> 4) - label_w / 2 + label_dx;
                } else {
                    label_x = (icon_rects[m].unk_00 >> 4) - label_w / 2 + label_dx;
                }
                if (label_dy == 0) {
                    label_y = ((icon_rects[m].y0 + icon_rects[m].y1) >> 5) - label_h / 2;
                } else if (label_dy > 0) {
                    label_y = (icon_rects[m].y1 >> 4) - label_h / 2 + label_dy;
                } else {
                    label_y = (icon_rects[m].y0 >> 4) - label_h / 2 + label_dy;
                }
                label_right = label_x + label_w;
                append_screen_rect_packet(label_x, label_y, label_right, label_y + label_h * 2, 0x40000000, 0);
                map_icon_label(m, (u8 *)text);
                mem_set(&label, 0, sizeof(label));
                label.label_y = label_y;
                label.y1 = label_y + label_h;
                label.label_x = label_x;
                label.label_right = label_right;
                label.cx = label_x + label_w / 2;
                label.ty = label_y + 4;
                label.c = 0xF;
                label.d = 0x11;
                font1_text_box_draw(&label, 0x80FFA888, text, -1);
            }
        }
    }
    if (level_current == map_state_0042EBF0.cur) {
        s32 arrow_sprite, c;
        f32 heading, arrow_size, arrow_angle;
        f32 arrow_pos[2];
        s32 arrow_colors[4];
        MapArrowColors uv;
        struct Hero *ratchet;
        s32 st;
        arrow_sprite = hud_get_texture(0xE99A, 3);
        icon_scale = (map_state_0042EBF0.scale[map_state_0042EBF0.cur] * 4.0f + 10.0f) * 0.75f / 13.0f;
        ratchet = &hero;
        heading = ratchet->rot.z;
        st = ratchet->state_type == 0xF;
        if (st) heading = angle_add(heading, 1.5707964f);
        if (level_current == 0xC) heading = angle_add(heading, 3.1415927f);
        if (!((s32 (*)(f32, f32, f32 *, f32 *, s32))map_position_override)(ratchet->pos.x, ratchet->pos.y, &arrow_pos[0], &arrow_pos[1], level_current)) {
            map_world_to_map(ratchet->pos.x, ratchet->pos.y, &arrow_pos[0], &arrow_pos[1], level_current, -1);
        }
        arrow_pos[0] = (f32)left + arrow_pos[0] * (f32)(right - left);
        arrow_pos[1] = (f32)top + arrow_pos[1] * (f32)(bottom - top);
        c = map_icon_color(0xE99A, 3) | 0x80000000;
        arrow_colors[0] = c;
        arrow_colors[1] = c;
        arrow_colors[2] = c;
        arrow_colors[3] = c;
        uv = map_arrow_shadow_colors;
        arrow_size = icon_scale * 256.0f;
        arrow_angle = heading - 1.5707964f;
        hud_quad_draw_rotated(arrow_pos[0] + 32.0f, arrow_pos[1] + 32.0f, arrow_size, arrow_size, arrow_angle, 0x20, 0x20, hud_texture_tex0(arrow_sprite), 0, &uv);
        hud_quad_draw_rotated(arrow_pos[0], arrow_pos[1], arrow_size, arrow_size, arrow_angle, 0x20, 0x20, hud_texture_tex0(arrow_sprite), 0, arrow_colors);
    }
    if (item_owned[5] != 0 && map_state_0042EBF0.level == 0x1C) {
        map_draw_class_markers(left, right, top, bottom, 2.5f);
    }
    if (level_current == map_state_0042EBF0.cur) {
        map_draw_moby_icons(left, right, top, bottom, 2.5f);
    }
    packet_set_scissor(0, screen_width - 1, 0, screen_height - 1);
}
/* localdecomp:end func_L01_0042EBF0 */

/* localdecomp:start func_L01_0042FE48 */
extern s32 challenge_current_index;
extern f32 map_challenge_nine_position[2];
extern f32 map_challenge_low_position[2];
__asm__(".extern D_L01_001D71D8, 4");
__asm__(".extern D_L01_001D71E0, 4");

/* In level 3, gives the hero's map position a fixed value while a challenge numbered 9 or lower
   is running (one spot for 9, another below it). Returns 1 if it set x and y, else 0. */
s32 map_position_override(f32 *out_x, f32 *out_y) {
    s32 handled = 0;

    if (level_current == 3) {
        if (challenge_current_index == 9) {
            *out_x = map_challenge_nine_position[0];
            *out_y = map_challenge_nine_position[1];
            handled = 1;
        } else if ((u32)challenge_current_index < 9) {
            handled = 1;
            *out_x = map_challenge_low_position[0];
            *out_y = map_challenge_low_position[1];
        }
    }
    return handled;
}
/* localdecomp:end func_L01_0042FE48 */

/* localdecomp:start func_L01_0042FEB0 */
extern void decode_map_rle_row(u8 *, s32, s32, s32);

/* Builds the initial fog mask: decodes each of the 256 map tiles into scratchpad and sets the
   mask bit of every pixel where the map has something. */
void map_fog_init(s32 *fog_mask, s32 tile_data, s32 tile_offsets) {
    s32 i;
    s32 j;
    s32 k;
    s32 *dst;
    s32 word;
    u8 pixel;
    u8 *tile;
    s32 tile_x;
    s32 tile_y;

    tile = (u8 *)0x70000000;
    for (i = 0; i < 256; i++) {
        decode_map_rle_row((u8 *)0x70000000, i, tile_data, tile_offsets);
        tile_x = i % 16;
        tile_y = i / 16;
        dst = &fog_mask[tile_x + tile_y * 512];
        for (j = 0; j < 32; j++) {
            word = 0;
            for (k = 0; k < 32; k++) {
                pixel = tile[j * 16 + (k >> 1)];
                if (k & 1) {
                    pixel >>= 4;
                } else {
                    pixel &= 0xF;
                }
                if (pixel != 0) {
                    word |= 1 << k;
                }
                if ((k & 31) == 31) {
                    *dst++ = word;
                    word = 0;
                }
            }
            dst += 15;
        }
    }
}
/* localdecomp:end func_L01_0042FEB0 */

/* localdecomp:start func_L01_00430000 */

/* Decodes map tile `tile` into `out`. The tile is a run-length stream of 4-bit pixels, 3 nibbles
   per record (color, run length; 0 means 256), packed two pixels to the byte. */
void decode_map_rle_row(u8 *out,s32 tile,s32 data_addr,s32 offsets_addr) {
    u8 *base=(u8 *)data_addr;short *offsets=(short *)offsets_addr;
    s32 half_byte=0;
    u8 *start;
    short *table;
    s32 record_count,i;
    if (tile!=0) start=base+(offsets+tile)[-1];
    else start=base+0x200;
    table=(short *)(tile*2+(s32)offsets);
    record_count=((base+*table-start)*2)/3;
    for(i=0;i<record_count;i++) {
        s32 nibble_pos=i*2+i;
        u8 *p=start+(nibble_pos>>1);
        u8 color=p[0],run_byte=p[1],fill;
        s32 run;
        if ((nibble_pos&1)!=0) color>>=4;
        else {
            run_byte=(u8)((run_byte<<4)|(color>>4));
            color&=15;
        }
        run=256;
        if(run_byte!=0) run=run_byte;
        fill=(u8)(color|(color<<4));
        if(half_byte) {
            half_byte=0;run--;
            *out |= color<<4;
            out++;
        }
        if(run!=0) {
            do {*out++=fill;run-=2;} while(run>0);
            if(run!=0) {out--;half_byte=1;*out=color;}
        }
    }
}
/* localdecomp:end func_L01_00430000 */

/* localdecomp:start func_L01_00430110 */
extern u8 map_reveal_disabled;
/* Sets the flag that, when nonzero, stops exploration from revealing the map. */
void map_reveal_set_disabled(u8 disabled) { map_reveal_disabled = disabled; }
/* localdecomp:end func_L01_00430110 */

/* localdecomp:start func_L01_00430118 */
typedef struct Map_430118 {
    unsigned char pad00[0xc];
    unsigned char *bitmap;
    unsigned char pad10[0x18];
    int active;
    unsigned char pad2c[0xc];
    unsigned char *samples;
    unsigned char pad3c[0x354];
    unsigned char mask[32 * 4];
} Map_430118;
extern s32 map_tile_cache_get(s32);
__asm__(".extern D_L01_001D71E8, 1");
extern s32 map_fog_locked_areas(void);
extern void map_world_to_map(f32, f32, f32 *, f32 *, s32, s32);

/* Reveals the map around `position`: within 16 pixels, clears the fog from pixels that show the
   same map color as the one under the position, so only the connected kind of area opens up. */
void map_reveal_around(float *position)
{
    float map_u, map_v;
    int x, y, maxY, maxX, minY, minX;
    int row, col;
    int region;
    int tile_row, sample_offset;
    unsigned int sample;
    unsigned char *fog_byte;
    int bit;
    if (map_reveal_disabled != 0)
        return;
    if (((Map_430118 *)&map_state)->active == 0)
        return;
    if (map_fog_locked_areas())
        return;
    map_world_to_map(position[0], position[1], &map_u, &map_v, level_current, -1);
    x = (int)(map_u * 512.0f) + 1;
    y = (int)(map_v * 512.0f) + 1;
    if (x < 0 || y < 0 || x >= 512 || y >= 512)
        return;
    minY = y - 16;
    minX = x - 16;
    maxY = y + 16;
    maxX = x + 16;
    if (minY < 0) minY = 0;
    if (maxY >= 512) maxY = 511;
    if (minX < 0) minX = 0;
    if (maxX >= 512) maxX = 511;
    tile_row = (y >> 5) * 16;
    map_tile_cache_get((x >> 5) + tile_row);
    sample_offset = y & 31;
    sample_offset *= 16;
    {
        unsigned char value;
        int index;
        sample = x & 31;
        index = (int)sample >> 1;
        value = *(((Map_430118 *)&map_state)->samples + index + sample_offset);
        if (x & 1) value >>= 4;
        else value &= 15;
        region = value;
    }
    for (row = minY; row < maxY; row++) {
        int dy;
        dy = row - y + 16;
        tile_row = (row >> 5) * 16;
        sample_offset = row & 31;
        sample_offset *= 16;
        for (col = minX; col < maxX; col++) {
            fog_byte = ((Map_430118 *)&map_state)->bitmap + row * 64 + col / 8;
            if (*fog_byte != 0) {
                bit = 1 << (col & 7);
                if (*fog_byte & bit) {
                    int dx = col - x + 16;
                    if ((*(((Map_430118 *)&map_state)->mask + (dx / 8 + (dy << 2))) >> (dx % 8)) & 1)
                        continue;
                    map_tile_cache_get((col >> 5) + tile_row);
                    sample = (col & 31) / 2;
                    sample = *(((Map_430118 *)&map_state)->samples + sample + sample_offset);
                    if (col & 1) sample >>= 4;
                    else sample &= 15;
                    if (region == sample)
                        *fog_byte &= ~bit;
                }
            }
        }
    }
}/* localdecomp:end func_L01_00430118 */

/* localdecomp:start func_L01_00430460 */
typedef struct {
    u8 pad0[0xC];
    u8 *bits;
    u8 pad10[0x18];
    s32 active;
    u8 pad2C[0xC];
    u8 *samples;
    u8 pad3C[0x390 - 0x3C];
    u8 mask[32 * 4];
} S_00430460;


/* Returns 1 if any map pixel within `radius` of the world position is already revealed (or lies
   outside the 16-pixel reveal disc), else 0. */
s32 map_area_explored(f32 *position, s32 radius) {
    f32 map_u, map_v;
    s32 x, y;
    s32 x0, x1, y0, y1;
    s32 i, j;
    u8 *fog_byte;
    s32 k;
    u8 region;
    s32 bit;

    if ((*(S_00430460 *)&map_state).active == 0) {
        return 0;
    }
    map_world_to_map(position[0], position[1], &map_u, &map_v, level_current, -1);
    x = (s32)(map_u * 512.0f) + 1;
    y = (s32)(map_v * 512.0f) + 1;
    if (x < 0 || y < 0 || x >= 512 || y >= 512) {
        return 0;
    }
    y0 = y - radius;
    if (y0 < 0) y0 = 0;
    y1 = y + radius;
    if (y1 >= 512) y1 = 511;
    x0 = x - radius;
    if (x0 < 0) x0 = 0;
    x1 = x + radius;
    if (x1 >= 512) x1 = 511;
    map_tile_cache_get((x >> 5) + ((y >> 5) << 4));
    region = *((*(S_00430460 *)&map_state).samples + ((x & 31) >> 1) + (y & 31) * 16);
    if (x & 1) {
        region >>= 4;
    } else {
        region &= 15;
    }
    for (j = y0; j < y1; j++) {
        for (i = x0; i < x1; i++) {
            fog_byte = (*(S_00430460 *)&map_state).bits + (j << 6) + i / 8;
            if (*fog_byte == 0) {
                return 1;
            }
            bit = 1 << (i & 7);
            if ((*fog_byte & bit) == 0) {
                return 1;
            }
            k = i - x + 16;
            if (((*(S_00430460 *)&map_state).mask[k / 8 + (j - y + 16) * 4] >> (k % 8)) & 1) {
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00430460 */

/* localdecomp:start func_L01_00430660 */
/* Puts fog back over a rectangle of the map (pixel coordinates). */
void map_fog_rect(s32 left, s32 top, s32 width, s32 height) {
    s32 x, y;
    u8 *fog_byte;
    s32 bit;
    s32 tile_row;
    for (y = top; y < top + height; y++) {
        tile_row = (y >> 5) << 4;
        for (x = left; x < left + width; x++) {
            fog_byte = ((struct MapState *)&map_state)->fog_mask + (y << 6) + x / 8;
            bit = 1 << (x & 7);
            map_tile_cache_get((x >> 5) + tile_row);
            *fog_byte |= bit;
        }
    }
}
/* localdecomp:end func_L01_00430660 */

/* localdecomp:start func_L01_00430778 */
extern u8 D_001BBB80[];
extern s32 map_locked_fog_rect_first[4] __attribute__((section(".sdata")));
extern s32 map_locked_fog_rect_second[4] __attribute__((section(".sdata")));
extern s32 map_locked_fog_rect_third[4] __attribute__((section(".sdata")));
extern void map_fog_rect(s32 x0, s32 y0, s32 w, s32 h);

/* Level 13 only: once, while item 5 is owned and the matching story flag is still clear, fogs
   over three map rectangles for areas that are not open yet. Always returns 0. */
s32 map_fog_locked_areas(void) {
    if (level_current == 13) {
        if (story_flags[0xE9] == 0 && item_owned[5] != 0 && D_001BBB80[3] == 0) {
            map_fog_rect(map_locked_fog_rect_first[0], map_locked_fog_rect_first[1], map_locked_fog_rect_first[2], map_locked_fog_rect_first[3]);
            story_flags[0xE9] = 1;
        }
        if (story_flags[0xEA] == 0 && item_owned[5] != 0 && story_flags[0xB1] == 0) {
            map_fog_rect(map_locked_fog_rect_second[0], map_locked_fog_rect_second[1], map_locked_fog_rect_second[2], map_locked_fog_rect_second[3]);
            story_flags[0xEA] = 1;
        }
        if (story_flags[0xEB] == 0 && item_owned[5] != 0 && D_001BBB80[1] == 0) {
            map_fog_rect(map_locked_fog_rect_third[0], map_locked_fog_rect_third[1], map_locked_fog_rect_third[2], map_locked_fog_rect_third[3]);
            story_flags[0xEB] = 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00430778 */

/* localdecomp:start func_L01_004308B0 */

typedef struct {
    s32 tile;
    s32 val;
    s32 unk_08;
    s32 unk_0C;
} S_42DA20e;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 pad8[0x20];
    s32 unk_28;
    u8 pad2C[4];
    S_42DA20e e[8];
} S_42DA20;

extern vu0_q map_tile_cache_entries[];
extern s32 frame_flip_count;

/* Makes sure map tile `tile` is decoded in the eight-entry tile cache, decoding it over the
   least recently used entry if not, and moves it to the front. Returns 1 if it had to decode. */
s32 map_tile_cache_get(s32 tile) {

    s32 decoded;
    s32 oldest;
    s32 i;
    vu0_q swap;


    if ((*(S_42DA20 *)&map_state).unk_28 == 0) {
        return 0;
    }
    decoded = 0;
    oldest = 0;
    for (i = 0; i < 8 && (*(S_42DA20 *)&map_state).e[i].tile != tile; i++) {
        if ((*(S_42DA20 *)&map_state).e[i].val < (*(S_42DA20 *)&map_state).e[oldest].val) {
            oldest = i;
        }
    }
    if (i == 8) {
        ((void (*)(s32, s32, s32, s32))decode_map_rle_row)((*(S_42DA20 *)&map_state).e[oldest].unk_08, tile, (*(S_42DA20 *)&map_state).unk_00, (*(S_42DA20 *)&map_state).unk_04);
        (*(S_42DA20 *)&map_state).e[oldest].tile = tile;
        i = oldest;
        decoded = 1;
    }
    if (i != 0) {
        swap = map_tile_cache_entries[0];
        map_tile_cache_entries[0] = map_tile_cache_entries[i];
        map_tile_cache_entries[i] = swap;
    }
    (*(S_42DA20 *)&map_state).e[0].val = frame_flip_count;
    return decoded;
}
/* localdecomp:end func_L01_004308B0 */
