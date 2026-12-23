#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/map_explored_save_exists.h"
#include "vu0.h"

typedef struct {
    char pad[0x410];
    int level;
} Unk1F3FA0_0042E3A8;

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
    s32 a;
    s32 b;
    s32 p;
    s32 pad;
} MapTileCacheEntry;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 fog_mask;
    s32 w16;
    s32 span_table;
    u8 pad18[40 - 24];
    s32 loaded;
    u8 pad2c[48 - 44];
    MapTileCacheEntry e[8];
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
    u8 pad0[18772];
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
extern s32 wad_decompress(s32 *, s32 *);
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
    s32 *unpacked;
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
        load_buffer = (s32 *)((u8 *)unpacked + 0x9A800);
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
        size = unpacked[1] - unpacked[0];
        map_state.w0 = hud_heap_alloc(size, 0, source_file, 876);
        copy_qwords(map_state.w0, (u8 *)unpacked + unpacked[0], size);
        map_state.w0 += 8;
        map_state.w4 = map_state.w0;
        size2 = unpacked[2] - unpacked[1];
        map_state.span_table = hud_heap_alloc(size2, 0, source_file, 893);
        copy_qwords(map_state.span_table, (u8 *)unpacked + unpacked[1], size2);
        map_state.w8 = hud_heap_alloc(4096, 0, source_file, 900);
        for (slot = 0; slot < 8; slot++) {
            map_state.e[slot].a = -1;
            map_state.e[slot].b = -1;
            map_state.e[slot].p = map_state.w8 + (slot << 9);
        }
        map_state.fog_mask = hud_heap_alloc(0x8000, 0, map_alloc_source_name, 909);
        if (map_explored_save_exists(map_state.idx)) {
            map_fog_restore(map_state.fog_mask, map_record_buffers + (map_state.idx << 11), map_state.span_table);
        } else {
            ((void (*)(s32, s32, s32))map_fog_init)(map_state.fog_mask, map_state.w0, map_state.w4);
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
        map_state.w0 = 0;
        map_state.w8 = 0;
        map_state.fog_mask = 0;
        map_state.w4 = 0;
        map_state.loaded = 0;
    }
}
/* localdecomp:end func_L01_0042DB70 */

/* localdecomp:start func_L01_0042DF90 */
extern MapState map_state;
extern MapDiscToc disc_toc;
extern u8 item_owned[];
extern s32 level_current;
typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x410 - 0x28];
    s32 idx;
    s32 w414;
    s32 w418;
    s32 w41C;
    s32 w420;
    u8 pad424[0x428 - 0x424];
    s32 w428;
    u8 pad42C[0x468 - 0x42C];
    s32 w468;
    s32 w46C;
    s32 w470;
    s32 w474;
    s32 w478;
    s32 w47C;
    s32 w480;
    s32 w484;
    s32 w488;
    s32 w48C;
    s32 w490;
    u8 pad494[0x498 - 0x494];
    s32 w498;
} G_42DF90;
extern void map_empty_hook_0042DF90(void);
extern void map_icons_setup(s32, s32);
extern s32 disc_read(s32 *, s32, s32);
extern void disc_read_update(s32);
extern void func_L01_004B1160(s32, s32, s32, s32);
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
    (*(G_42DF90 *)&map_state).w428 = *cursor_a;
    *cursor_a += 0x9A800;
    (*(G_42DF90 *)&map_state).w468 = 0;
    (*(G_42DF90 *)&map_state).w46C = *cursor_a;
    *cursor_a += 0x48000;
    (*(G_42DF90 *)&map_state).w470 = *cursor_b;
    *cursor_b += 0x48000;
    (*(G_42DF90 *)&map_state).w474 = 0;
    (*(G_42DF90 *)&map_state).w478 = 0;
    (*(G_42DF90 *)&map_state).w47C = -1;
    (*(G_42DF90 *)&map_state).w480 = -1;
    (*(G_42DF90 *)&map_state).w484 = -1;
    (*(G_42DF90 *)&map_state).w488 = -1;
    (*(G_42DF90 *)&map_state).w48C = -1;
    (*(G_42DF90 *)&map_state).w490 = -1;
    if ((*(G_42DF90 *)&map_state).w418 != -1 && (*(G_42DF90 *)&map_state).w41C == 0 && item_owned[5] != 0) {
        map_bytes = disc_toc.b[(*(G_42DF90 *)&map_state).idx].size << 7;
        disc_read((s32 *)(*(G_42DF90 *)&map_state).w46C, disc_toc.b[(*(G_42DF90 *)&map_state).idx].off + disc_toc.base, disc_toc.b[(*(G_42DF90 *)&map_state).idx].size);
        disc_read_update(1);
        (*(G_42DF90 *)&map_state).w41C = 1;
        (*(G_42DF90 *)&map_state).w420 = map_bytes;
        (*(G_42DF90 *)&map_state).w498 = map_bytes;
        func_L01_004B1160((*(G_42DF90 *)&map_state).w46C, (*(G_42DF90 *)&map_state).w418, 0, map_bytes);
        (*(G_42DF90 *)&map_state).w414 = -2;
        (*(G_42DF90 *)&map_state).w24 = 1;
        (*(G_42DF90 *)&map_state).w480 = level_current + 0x100;
    } else if ((*(G_42DF90 *)&map_state).w418 != -1) {
        (*(G_42DF90 *)&map_state).w498 = (*(G_42DF90 *)&map_state).w420;
        stash_read((*(G_42DF90 *)&map_state).w46C, (*(G_42DF90 *)&map_state).w418, 0, (*(G_42DF90 *)&map_state).w420, 0);
        frame_target = level_current;
        if (item_owned[5] != 0) {
            frame_target += 0x100;
        }
        (*(G_42DF90 *)&map_state).w480 = frame_target;
        (*(G_42DF90 *)&map_state).w24 = 1;
        (*(G_42DF90 *)&map_state).w414 = -2;
    } else {
        (*(G_42DF90 *)&map_state).w24 = 0;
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
extern MapState map_state;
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
extern MapState map_state;
extern void copy_qwords(s32, void *, s32);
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
extern MapState map_state;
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
extern MapState map_state;
extern s32 *map_level_order;
extern u8 item_owned[];
extern int find_map_entry_slot(int id);
extern int map_data_exists(int id);

/* Picks the next map worth caching: the current level's if it is not cached yet, otherwise the
   nearest level in map-list order (one after, one before, two after, ...) up to three away that
   has data and is not cached. Returns the map id, or -1. */
int func_L01_0042E3A8(void)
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
    map_id = (*(Unk1F3FA0_0042E3A8 *)&map_state).level + variant;
    if (find_map_entry_slot(map_id) == -1) {
        if (map_data_exists(map_id) != 0)
            return map_id;
    }
    level = (*(Unk1F3FA0_0042E3A8 *)&map_state).level;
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
        step = ((int)step > 0) ? -(int)step : (one - step);
    } while (step != limit);
    return -1;
}
/* localdecomp:end func_L01_0042E3A8 */

/* localdecomp:start func_L01_0042E500 */
extern s32 *map_level_order;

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
extern MapState map_state;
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
extern void (*D_002560D0[])(void);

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
extern MapState map_state;
typedef struct {
    u8 pad0[36];
    s32 flag;
    u8 pad1[1000];
    s32 val;
} St0042B978;
extern s32 level_current;
extern s32 map_data_exists(s32);
/* Clamps the map's level to 59 and records whether there is a map to show for it (never for
   level 0 unless level 0 is being played). Returns that flag. */
s32 map_update_available(void) {
    if ((*(St0042B978 *)&map_state).val >= 60) {
        (*(St0042B978 *)&map_state).val = 59;
    }
    if (map_data_exists((*(St0042B978 *)&map_state).val)) {
        (*(St0042B978 *)&map_state).flag = 1;
    } else {
        (*(St0042B978 *)&map_state).flag = 0;
    }
    if ((*(St0042B978 *)&map_state).val == 0 && level_current != 0) {
        (*(St0042B978 *)&map_state).flag = 0;
    }
    return (*(St0042B978 *)&map_state).flag != 0;
}
/* localdecomp:end func_L01_0042E788 */

/* localdecomp:start func_L01_0042E818 */
extern MapState map_state;
typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0xB4 - 0x28];
    f32 scale[61];
    s32 x[61];
    s32 y[61];
    u8 pad390[0x414 - 0x390];
    s32 cur;
} S_0042E818;
extern u8 *hero_pad;
extern s32 map_view_half_width;
extern s32 map_view_half_height;
__asm__(".extern D_L01_001D7140, 4");
__asm__(".extern D_L01_001D7144, 4");
extern void map_empty_hook_0042E818(void);
extern s32 map_update_available(void);
extern void level_sound_play(s32, s32, s32);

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
    if (*(s32 *)(hero_pad + 0x1C4) & 0x510) {
        level_sound_play(0x13, 0, 0);
        return 1;
    }
    if ((*(S_0042E818 *)&map_state).w24 == 0) {
        return 0;
    }
    if ((*(S_0042E818 *)&map_state).cur < 0) {
        return 0;
    }
    (*(S_0042E818 *)&map_state).scale[(*(S_0042E818 *)&map_state).cur] *= 1.0f - *(f32 *)(hero_pad + 0x144) * 0.02f;
    if (1.0f < (*(S_0042E818 *)&map_state).scale[(*(S_0042E818 *)&map_state).cur]) {
        (*(S_0042E818 *)&map_state).scale[(*(S_0042E818 *)&map_state).cur] = 1.0f;
    }
    if ((*(S_0042E818 *)&map_state).scale[(*(S_0042E818 *)&map_state).cur] < 0.65f) {
        (*(S_0042E818 *)&map_state).scale[(*(S_0042E818 *)&map_state).cur] = 0.65f;
    }
    pan_speed = 3000000.0f / (*(S_0042E818 *)&map_state).scale[(*(S_0042E818 *)&map_state).cur];
    half_width = 0x1000 - (map_view_half_width << 4);
    half_height = 0xD00 - (map_view_half_height << 4);
    (*(S_0042E818 *)&map_state).x[(*(S_0042E818 *)&map_state).cur] += (s32)(*(f32 *)(hero_pad + 0x148) * pan_speed);
    (*(S_0042E818 *)&map_state).y[(*(S_0042E818 *)&map_state).cur] += (s32)(*(f32 *)(hero_pad + 0x14C) * pan_speed);
    min_x = (s32)((f32)half_width / (*(S_0042E818 *)&map_state).scale[(*(S_0042E818 *)&map_state).cur]) << 15;
    min_y = (s32)((f32)half_height / (*(S_0042E818 *)&map_state).scale[(*(S_0042E818 *)&map_state).cur]) << 15;
    max_x = 0x10000000 - min_x;
    max_y = 0x10000000 - min_y;
    if ((*(S_0042E818 *)&map_state).x[(*(S_0042E818 *)&map_state).cur] < min_x) {
        (*(S_0042E818 *)&map_state).x[(*(S_0042E818 *)&map_state).cur] = min_x;
    }
    if (max_x < (*(S_0042E818 *)&map_state).x[(*(S_0042E818 *)&map_state).cur]) {
        (*(S_0042E818 *)&map_state).x[(*(S_0042E818 *)&map_state).cur] = max_x;
    }
    if ((*(S_0042E818 *)&map_state).y[(*(S_0042E818 *)&map_state).cur] < min_y) {
        (*(S_0042E818 *)&map_state).y[(*(S_0042E818 *)&map_state).cur] = min_y;
    }
    if (max_y < (*(S_0042E818 *)&map_state).y[(*(S_0042E818 *)&map_state).cur]) {
        (*(S_0042E818 *)&map_state).y[(*(S_0042E818 *)&map_state).cur] = max_y;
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
extern f32 map_pulse_value;
extern s32 map_pulse_color;
extern f32 quad_ease_out(f32 f12);
extern s32 colour_lerp(s32, s32, f32);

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
typedef struct {
    u8 pad0[4];
    u16 flags;
    u16 id;
    s16 sub;
    u8 padA[4];
    u16 w;
    s16 h;
    s16 ox;
    s16 oy;
    u8 pad16[2];
    f32 fx;
    f32 fy;
    f32 ang;
    s32 on;
} MapIcon;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} T_0042EBF0;

typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 padC[0x18 - 0xC];
    s32 w18;
    u8 pad1C[4];
    MapIcon *list;
    s32 w24;
    u8 pad28[4];
    s32 w2C;
    T_0042EBF0 e[8];
    u8 padB0[4];
    f32 scale[61];
    s32 a[61];
    s32 b[61];
    u8 pad390[0x410 - 0x390];
    s32 level;
    s32 cur;
    u8 pad418[0x42C - 0x418];
    s32 w42C;
} G_0042EBF0;

typedef struct {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} MapIconRect;

typedef struct {
    s16 h0;
    s16 h2;
} MapSpriteRecord;

typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 b7;
} MapSpriteTexture;

typedef struct {
    f32 v[4];
} MapArrowColors;

typedef struct {
    s16 y0;
    s16 y1;
    s16 x0;
    s16 x1;
    s16 cx;
    s16 ty;
    s16 padC[2];
    s16 c;
    s16 d;
    s16 pad14[4];
} MapLabelBox;

extern G_0042EBF0 map_state_0042EBF0;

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
extern MapSpriteTexture *hud_sprite_textures;
extern f32 map_level_zoom[];
extern s32 screen_width;
extern s32 screen_height;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern u8 hero[];

extern void packet_set_gs_register(s32, unsigned long);
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 hud_get_texture(s32, s32);
extern unsigned long hud_texture_tex0(s32);
extern void func_L01_00421738(s32, s32, s32, s32, long, s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern void DrawHudSpriteSubpixel(s32, s32, s32, s32, s32, s32, s32);
extern void map_icon_label(s32, u8 *);
extern s32 func_0011A264(void *, s32, s32);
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
    u8 *p;
    MapIconRect *icon_rects;

    if (map_draw_disabled != 0) return;
    if (map_state_0042EBF0.w24 == 0) return;
    if (map_state_0042EBF0.cur >= 61) return;
    if (map_state_0042EBF0.cur < 0) return;

    zoom = map_state_0042EBF0.scale[map_state_0042EBF0.cur];
    k = D_L01_001D7194;
    ia = k * 0.65f + (1.0f - zoom) * k;
    pan_x = zoom * (f32)(map_state_0042EBF0.a[map_state_0042EBF0.cur] >> 15);
    tile_size = zoom * 512.0f;
    map_size = zoom * 8192.0f;
    pan_y = zoom * (f32)((map_state_0042EBF0.b[map_state_0042EBF0.cur] >> 15) - ia);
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
        *(s32 *)(dma_packet_cursor + 0) = 0x10000005;
        *(s32 *)(dma_packet_cursor + 4) = 0;
        *(s32 *)(dma_packet_cursor + 8) = 0;
        *(s32 *)(dma_packet_cursor + 0xC) = 0x50000005;
        dma_packet_cursor += 0x10;
        p = (u8 *)dma_packet_cursor;
        *(long *)(p + 0) = 0x7400000000008001UL;
        *(long *)(p + 8) = 0x5353106;
        *(long *)(p + 0x10) = tex;
        *(long *)(p + 0x18) = 342;
        *(long *)(p + 0x20) = map_tint_red | ((long)map_tint_green << 8) | ((long)map_tint_blue << 16) | ((long)map_tint_alpha << 24);
        *(long *)(p + 0x28) = 0;
        *(long *)(p + 0x30) = (bg_left + screen_offset_x - 8) | ((long)(bg_top + screen_offset_y - 8) << 16) | ((long)map_state_0042EBF0.w18 << 32);
        *(long *)(p + 0x38) = bg_u | ((long)bg_v << 16);
        *(long *)(p + 0x40) = (bg_right + screen_offset_x - 8) | ((long)(bg_bottom + screen_offset_y - 8) << 16) | ((long)map_state_0042EBF0.w18 << 32);
        *(long *)(p + 0x48) = 0;
        dma_packet_cursor = dma_packet_cursor + 0x50;
    }
    packet_set_gs_register(8, 5);
    packet_set_gs_register(0x47, 0x60B);
    *(s32 *)(dma_packet_cursor + 0) = 0x10000005;
    *(s32 *)(dma_packet_cursor + 4) = 0;
    *(s32 *)(dma_packet_cursor + 8) = 0;
    *(s32 *)(dma_packet_cursor + 0xC) = 0x50000005;
    lo = (map_state_0042EBF0.w42C >> 8) | 0x25320000;
    clut = ((long)(s32)((tex >> 37) & 0x3FFF) << 37) | 0x640000000UL;
    t0 = lo | clut | 0x8000000000000000UL;
    dma_packet_cursor += 0x10;
    p = (u8 *)dma_packet_cursor;
    *(long *)(p + 0) = 0x7400000000008001UL;
    *(long *)(p + 8) = 0x5353106;
    *(long *)(p + 0x10) = t0;
    *(long *)(p + 0x18) = 342;
    *(long *)(p + 0x20) = map_tint_red | ((long)map_tint_green << 8) | ((long)map_tint_blue << 16) | ((long)map_tint_alpha << 24);
    *(long *)(p + 0x28) = 0;
    *(long *)(p + 0x30) = (left + screen_offset_x - 8) | ((long)(top + screen_offset_y - 8) << 16) | ((long)map_state_0042EBF0.w18 << 32);
    *(long *)(p + 0x38) = 0x20002000;
    *(long *)(p + 0x40) = (right + screen_offset_x - 8) | ((long)(bottom + screen_offset_y - 8) << 16) | ((long)map_state_0042EBF0.w18 << 32);
    *(long *)(p + 0x48) = 0;
    dma_packet_cursor = dma_packet_cursor + 0x50;
    packet_set_gs_register(0x47, 0x360B);

    if (map_state_0042EBF0.w2C != 0 && map_state_0042EBF0.w8 != 0) {
        s32 dx = right - left;
        s32 dy = bottom - top;
        for (slot = 0; slot < 8; slot++) {
            s32 c = map_state_0042EBF0.e[slot].a;
            if (c >= 0) {
                s32 col = c % 16;
                s32 row = c / 16;
                func_L01_00421738(left + col * dx / 16, top + row * dy / 16,
                                  left + (col + 1) * dx / 16, top + (row + 1) * dy / 16, 0x20000000, 1);
            }
        }
    }
    map_pulse_color_update();
    if (map_state_0042EBF0.list != 0) {
        /* First pass: each visible icon's rectangle, built in scratchpad. Flags: 1 hidden, 2 not
           pushed apart, 4 end of list, 0x10 labeled, 0x40 dark backing, 0x80 half as big again,
           0x100 rotated, 0x200 scales with the zoom. */
        icon_rects = (MapIconRect *)0x70000000;
        icon_scale = (map_state_0042EBF0.scale[map_state_0042EBF0.cur] + map_state_0042EBF0.scale[map_state_0042EBF0.cur] + 5.0f) / 13.0f;
        for (i = 0; !(map_state_0042EBF0.list[i].flags & 4); i++) {
            f32 mul;
            f32 fw, fh, bx0, by0, px, py, sel, ss;
            MapSpriteTexture *t;
            s32 n;
            if (map_state_0042EBF0.list[i].on == 0) continue;
            n = map_state_0042EBF0.list[i].id;
            if (n == 0) continue;
            if (map_state_0042EBF0.list[i].flags & 1) continue;
            mul = 1.0f;
            if (map_state_0042EBF0.list[i].flags & 0x80) mul = 1.5f;
            id = hud_get_texture(n, map_state_0042EBF0.list[i].sub);
            t = &hud_sprite_textures[hud_sprite_records[id].h2];
            bx0 = left;
            by0 = top;
            fw = right - left;
            fh = bottom - top;
            px = bx0 + map_state_0042EBF0.list[i].fx * fw;
            py = by0 + map_state_0042EBF0.list[i].fy * fh;
            if (map_dragged_icon_enabled != 0 && i == map_dragged_icon_index) {
                px = bx0 + map_dragged_icon_x * fw;
                py = by0 + map_dragged_icon_y * fh;
            }
            sel = icon_scale;
            if (map_state_0042EBF0.list[i].flags & 0x200) sel = map_state_0042EBF0.scale[map_state_0042EBF0.cur];
            ss = mul * sel;
            icon_rects[i].x0 = px - ss * (f32)(1 << (t->b6 + 3));
            icon_rects[i].x1 = (f32)icon_rects[i].x0 + ss * (f32)(1 << (t->b6 + 4));
            icon_rects[i].y0 = py - ss * (f32)(1 << (t->b7 + 3));
            icon_rects[i].y1 = (f32)icon_rects[i].y0 + ss * (f32)(1 << (t->b7 + 4));
        }
        /* Separate overlapping icons along the axis of least overlap, moving each by half. */
        for (ii = 0; !(map_state_0042EBF0.list[ii + 1].flags & 4); ii++) {
            if (map_state_0042EBF0.list[ii].on == 0 || map_state_0042EBF0.list[ii].id == 0 || (map_state_0042EBF0.list[ii].flags & 3)) continue;
            for (j = ii + 1; !(map_state_0042EBF0.list[j].flags & 4); j++) {
                s32 overlap_left, overlap_right, overlap_up, overlap_down;
                s32 shift_a_x, shift_a_y, shift_b_x, shift_b_y;
                if ((overlap_left = icon_rects[j].x1 - icon_rects[ii].x0) <= 0) continue;
                if ((overlap_right = icon_rects[ii].x1 - icon_rects[j].x0) <= 0) continue;
                if ((overlap_up = icon_rects[j].y1 - icon_rects[ii].y0) <= 0) continue;
                if ((overlap_down = icon_rects[ii].y1 - icon_rects[j].y0) <= 0) continue;
                if (map_state_0042EBF0.list[j].on == 0 || map_state_0042EBF0.list[j].id == 0 || (map_state_0042EBF0.list[j].flags & 3)) continue;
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
                icon_rects[ii].x0 += shift_a_x;
                icon_rects[ii].x1 += shift_a_x;
                icon_rects[ii].y0 += shift_a_y;
                icon_rects[ii].y1 += shift_a_y;
                icon_rects[j].x0 += shift_b_x;
                icon_rects[j].x1 += shift_b_x;
                icon_rects[j].y0 += shift_b_y;
                icon_rects[j].y1 += shift_b_y;
            }
        }
        for (m = 0; !(map_state_0042EBF0.list[m].flags & 4); m++) {
            u16 fl;
            s32 n6, sub;
            f32 ss;
            if (map_state_0042EBF0.list[m].on == 0) continue;
            fl = map_state_0042EBF0.list[m].flags;
            if (fl & 1) continue;
            n6 = map_state_0042EBF0.list[m].id;
            sub = map_state_0042EBF0.list[m].sub;
            if (n6 == 0) continue;
            if (fl & 0x40) {
                func_L01_00421738(icon_rects[m].x0 - 0x20, icon_rects[m].y0 - 0x20, icon_rects[m].x1 + 0x20, icon_rects[m].y1 + 0x20, 0x80000000, 1);
            }
            if (map_state_0042EBF0.list[m].flags & 0x200) ss = map_level_zoom[map_state_0042EBF0.cur];
            else ss = icon_scale;
            if (map_state_0042EBF0.list[m].flags & 0x100) {
                f32 arrow_size = ss * 256.0f;
                f32 cx = (f32)(icon_rects[m].x0 + icon_rects[m].x1) * 0.5f;
                f32 cy = (f32)(icon_rects[m].y0 + icon_rects[m].y1) * 0.5f;
                f32 heading = map_state_0042EBF0.list[m].ang;
                draw_rotated_quad(cx, cy, arrow_size, arrow_size, heading, 0x20, 0x20, hud_texture_tex0(hud_get_texture(n6, sub)));
            } else {
                s32 col = map_icon_color(map_state_0042EBF0.list[m].id, map_state_0042EBF0.list[m].sub);
                DrawHudSpriteSubpixel(hud_get_texture(n6, sub), icon_rects[m].x0 + 0x10, icon_rects[m].y0 + 0x10, icon_rects[m].x1 - icon_rects[m].x0 + 0x10, icon_rects[m].y1 - icon_rects[m].y0 + 0x10, 0x80, 0);
                DrawHudSpriteSubpixel(hud_get_texture(n6, sub), icon_rects[m].x0, icon_rects[m].y0, icon_rects[m].x1 - icon_rects[m].x0, icon_rects[m].y1 - icon_rects[m].y0, 0x80, col);
            }
            if (map_state_0042EBF0.list[m].flags & 0x10) {
                s32 label_w, label_h, label_dx, label_dy, label_x, label_y, label_right;
                char text[0x50];
                MapLabelBox label;
                label_w = (s16)map_state_0042EBF0.list[m].w;
                label_h = map_state_0042EBF0.list[m].h;
                label_dx = map_state_0042EBF0.list[m].ox;
                label_dy = map_state_0042EBF0.list[m].oy;
                if (label_dx == 0) {
                    label_x = ((icon_rects[m].x0 + icon_rects[m].x1) >> 5) - label_w / 2;
                } else if (label_dx > 0) {
                    label_x = (icon_rects[m].x1 >> 4) - label_w / 2 + label_dx;
                } else {
                    label_x = (icon_rects[m].x0 >> 4) - label_w / 2 + label_dx;
                }
                if (label_dy == 0) {
                    label_y = ((icon_rects[m].y0 + icon_rects[m].y1) >> 5) - label_h / 2;
                } else if (label_dy > 0) {
                    label_y = (icon_rects[m].y1 >> 4) - label_h / 2 + label_dy;
                } else {
                    label_y = (icon_rects[m].y0 >> 4) - label_h / 2 + label_dy;
                }
                label_right = label_x + label_w;
                func_L01_00421738(label_x, label_y, label_right, label_y + label_h * 2, 0x40000000, 0);
                map_icon_label(m, (u8 *)text);
                func_0011A264(&label, 0, sizeof(label));
                label.y0 = label_y;
                label.y1 = label_y + label_h;
                label.x0 = label_x;
                label.x1 = label_right;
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
        u8 *ratchet;
        s32 st;
        arrow_sprite = hud_get_texture(0xE99A, 3);
        icon_scale = (map_state_0042EBF0.scale[map_state_0042EBF0.cur] * 4.0f + 10.0f) * 0.75f / 13.0f;
        ratchet = hero;
        heading = *(f32 *)(ratchet + 0x98);
        st = *(s32 *)(ratchet + 0x25CC) == 0xF;
        if (st) heading = angle_add(heading, 1.5707964f);
        if (level_current == 0xC) heading = angle_add(heading, 3.1415927f);
        if (!((s32 (*)(f32, f32, f32 *, f32 *, s32))map_position_override)(*(f32 *)(ratchet + 0x80), *(f32 *)(ratchet + 0x84), &arrow_pos[0], &arrow_pos[1], level_current)) {
            map_world_to_map(*(f32 *)(ratchet + 0x80), *(f32 *)(ratchet + 0x84), &arrow_pos[0], &arrow_pos[1], level_current, -1);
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
extern s32 level_current;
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
extern void func_L01_00430000(u8 *, s32, s32, s32);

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
        func_L01_00430000((u8 *)0x70000000, i, tile_data, tile_offsets);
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
extern void (*D_002560D0[])(void);

/* Decodes map tile `tile` into `out`. The tile is a run-length stream of 4-bit pixels, 3 nibbles
   per record (color, run length; 0 means 256), packed two pixels to the byte. */
void func_L01_00430000(u8 *out,s32 tile,s32 data_addr,s32 offsets_addr) {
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
extern s32 level_current;
__asm__(".extern D_L01_001D71E8, 1");
extern u8 map_reveal_disabled;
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

extern void map_world_to_map(f32 x, f32 y, f32 *u, f32 *v, s32 level, s32 m);
extern s32 map_tile_cache_get(s32);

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
extern MapState map_state;
typedef struct {
    u8 pad[12];
    u8 *bits;
} S_0042D7D0;
extern s32 map_tile_cache_get(s32);
/* Puts fog back over a rectangle of the map (pixel coordinates). */
void map_fog_rect(s32 left, s32 top, s32 width, s32 height) {
    s32 x, y;
    u8 *fog_byte;
    s32 bit;
    s32 tile_row;
    for (y = top; y < top + height; y++) {
        tile_row = (y >> 5) << 4;
        for (x = left; x < left + width; x++) {
            fog_byte = (*(S_0042D7D0 *)&map_state).bits + (y << 6) + x / 8;
            bit = 1 << (x & 7);
            map_tile_cache_get((x >> 5) + tile_row);
            *fog_byte |= bit;
        }
    }
}
/* localdecomp:end func_L01_00430660 */

/* localdecomp:start func_L01_00430778 */
extern s32 level_current;
extern u8 story_flags[];
extern u8 item_owned[];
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
extern void func_L01_00430000(u8 *, s32, s32, s32);
extern MapState map_state;
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s32 id;
    s32 val;
    s32 w8;
    s32 wC;
} S_42DA20e;

typedef struct {
    s32 w0;
    s32 w4;
    u8 pad8[0x20];
    s32 w28;
    u8 pad2C[4];
    S_42DA20e e[8];
} S_42DA20;

extern s128 map_tile_cache_entries[];
extern s32 frame_flip_count;

/* Makes sure map tile `tile` is decoded in the eight-entry tile cache, decoding it over the
   least recently used entry if not, and moves it to the front. Returns 1 if it had to decode. */
s32 map_tile_cache_get(s32 tile) {

    s32 decoded;
    s32 oldest;
    s32 i;
    s128 swap;


    if ((*(S_42DA20 *)&map_state).w28 == 0) {
        return 0;
    }
    decoded = 0;
    oldest = 0;
    for (i = 0; i < 8 && (*(S_42DA20 *)&map_state).e[i].id != tile; i++) {
        if ((*(S_42DA20 *)&map_state).e[i].val < (*(S_42DA20 *)&map_state).e[oldest].val) {
            oldest = i;
        }
    }
    if (i == 8) {
        ((void (*)(s32, s32, s32, s32))func_L01_00430000)((*(S_42DA20 *)&map_state).e[oldest].w8, tile, (*(S_42DA20 *)&map_state).w0, (*(S_42DA20 *)&map_state).w4);
        (*(S_42DA20 *)&map_state).e[oldest].id = tile;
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
