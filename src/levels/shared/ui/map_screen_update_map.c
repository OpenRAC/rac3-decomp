#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/map_screen_update_map.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} E_488750;
typedef struct VT_00489FA8 { u8 p0[12]; void (*f12)(void *); } VT_00489FA8;
typedef struct O_00489FA8 { u8 p0[4]; VT_00489FA8 *vt; } O_00489FA8;
typedef struct MissionImageLoader MissionImageLoader;
typedef struct {
    void *pad0[3];
    void (*fn)(MissionImageLoader *);
} MissionImageLoaderVtable;
struct MissionImageLoader {
    s32 pad0;
    MissionImageLoaderVtable *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} MissionDiscTableView;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} E_0048D0C8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern char *text_get(s32 id);
extern void gui_element_set_text(s32 id, char *s);
extern void gui_element_set_sprite(s32 id, s32 v);
extern void gui_element_set_visible(s32 id, s32 v);
extern s32 level_sound_play(s32, s32, s32);
extern void buffer_pool_release(s32);
extern O_00489FA8 *image_loader_get(s32);
extern void disc_read_update(s32);
extern void gui_slot_release(s32);
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void objectives_refresh_all(void);
extern s32 map_screen_get(void);

/* localdecomp:start func_L01_0048F428 */
extern s32 map_screen_buffer;
extern s32 map_shown_level[];
extern s32 level_current[] __attribute__((section(".sdata")));
extern void gui_slot_release(s32);
extern void disc_read_update(s32);
extern void buffer_pool_release(s32);

/* Stop callback of the map screen: releases its GUI slots, image loader and buffer, and resets
   the map's level to the current level. */
void map_screen_stop(void)
{
    MissionImageLoader *loader;

    gui_slot_release(16);
    gui_slot_release(17);
    loader = ((MissionImageLoader * (*)(s32))image_loader_get)(0);
    loader->vtbl->fn(loader);
    disc_read_update(1);
    buffer_pool_release(map_screen_buffer);
    map_screen_buffer = 0;
    map_shown_level[0] = level_current[0];
}
/* localdecomp:end func_L01_0048F428 */

/* localdecomp:start func_L01_0048F490 */
extern void pause_menu_screen_draw_empty(void);
extern void packet_set_gs_register(s32, s32);
extern void map_screen_draw(s32);
extern void pause_menu_screen_post_draw(void);
/* Pre-draw callback of the map screen: sets two GS registers, draws the map and then runs the
   shared pause-menu drawing. */
void map_screen_pre_draw(void) {
    pause_menu_screen_draw_empty();
    packet_set_gs_register(66, 68);
    packet_set_gs_register(71, 11);
    map_screen_draw(1);
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_0048F490 */

/* localdecomp:start func_L01_0048F4D8 */
/* Post-draw callback of the map screen; does nothing. */
void map_screen_post_draw(void) {

}
/* localdecomp:end func_L01_0048F4D8 */

/* localdecomp:start func_L01_0048F4E0 */
/* map screen update; follows rac2-decomp's func_002D6F38 (nonmatching draft) */
typedef struct {
    s32 offset;
    s32 size;
} MapSectorEntry;

typedef struct {
    u8 pad0[0x4954];
    s32 base;
    u8 pad4958[0x5DC8 - 0x4958];
    MapSectorEntry maps[60];
    MapSectorEntry alt_maps[60];
} MapScreenDiscToc;

typedef struct {
    s32 mask;
    s32 chunks;
    s32 pixels;
    s32 palette;
    s32 texture;
    s32 layer1;
    s32 layer2;
} MapImageHeader;

typedef struct {
    u8 pad0[0xC];
    void *mask;
    u8 pad10[0x28 - 0x10];
    s32 stream;
    u8 pad2C[0x410 - 0x2C];
    s32 level;
    s32 loaded;
    void *source;
    s32 source_level;
    s32 source_size;
    s32 pad424;
    MapImageHeader *header;
    s32 image_vram;
    s32 clut_vram;
    s32 texture_vram[3];
    u8 pad440[0x448 - 0x440];
    unsigned long texture[3];
    u8 pad460[0x468 - 0x460];
    s32 slots[5];
    s32 ids[5];
    s32 selected;
    s32 sizes[5];
} MapScreenStream;

typedef struct {
    s32 w0;
    s32 w4;
} MapLevelNameIds;

typedef struct {
    u8 pad0[4];
    s16 mode;
    u8 pad6[0x78 - 6];
} MapDiscReadState;

extern MapScreenStream map_state;
extern MapLevelNameIds level_name_text_table[];
extern MapDiscReadState sound_stream_state;
extern MapScreenDiscToc disc_toc;
extern s32 *map_level_order;
__asm__(".extern D_L01_001D8D50, 4");
extern char map_screen_title_text[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D8D10, 8");
extern char map_screen_title_format[];
extern u8 *hero_pad;
__asm__(".extern D_001D52FC_0048F4E0, 4");
extern s32 level_current_0048F4E0;
__asm__(".extern D_001D545C_0048F4E0, 4");
extern s32 level_current[] __attribute__((section(".sdata")));
extern u8 item_owned[];
extern u8 level_visited[];
extern u8 map_record_buffers[];

extern s32 map_screen_update(void);
extern s32 level_picture_id(s32);
extern char *text_get(s32 id);
extern void gui_element_set_text(s32 id, char *s);
extern void gui_element_set_sprite(s32 id, s32 v);
extern void gui_element_set_visible(s32 id, s32 v);
extern void libc_sprintf(char *dst, char *fmt, ...);
extern s32 map_list_position(s32 p);
extern void map_set_level(s32 a);
extern s32 level_sound_play(s32, s32, s32);
extern void objectives_refresh_all(void);
extern int find_map_entry_slot(int id);
extern s32 map_cache_slot_evict(void);
extern void map_cache_slot_move(s32, s32);
extern void wad_decompress(s32, void *);
extern void *buffer_pool_take(s32);
extern void compose_bitmap_from_mask(u8 *a0, u8 *a1, u8 *a2, u8 *a3);
extern void map_fog_restore(s32, u8 *, s32);
extern void map_fog_init(s32 *out, s32 a1, s32 a2);
extern unsigned long register_8bit_texture(int a0, int a1, u32 a2, u32 a3, int arg5, int arg6);
extern void texture_upload_queue_flush();
extern void buffer_pool_release(s32);
extern void map_icons_setup(s32, s32);
extern s32 map_cache_slot_take(void);
extern int func_L01_0042E3A8(void);
extern s32 stash_read(s32, void *, s32, s32, s32);
extern s32 disc_read_start(s32, s32, s32);

/* Per-frame work of the map screen: shows the planet's image and names, steps through the level
   list with L1 and R1, unpacks a newly selected level's map into textures, and streams other
   maps from disc into free slots. Owning item 5 selects the alternate maps. */
void map_screen_update_map(void) {
    s32 previous_level, list_index, map_id, slot, free_slot, load_slot, next_map, current_map, work_buffer, planet_image;
    s32 second_name_id, first_name_id;
    MapImageHeader *header;
    u8 *pixels, *palette, *header_bytes, *mask_data, *texture_data, *layer1_data, *layer2_data, *texture_base;

    map_screen_update();
    planet_image = level_picture_id(map_state.level);
    if (planet_image == -1) {
        gui_element_set_sprite(0x180006, 0);
        gui_element_set_visible(0x180006, 0);
        gui_element_set_visible(0x180007, 0);
    } else {
        gui_element_set_sprite(0x180006, planet_image);
        gui_element_set_visible(0x180006, 1);
        gui_element_set_visible(0x180007, 1);
        second_name_id = map_state.level > 0 ? level_name_text_table[map_state.level % 60].w4 : level_name_text_table[1].w4;
        first_name_id = map_state.level > 0 ? level_name_text_table[map_state.level % 60].w0 : level_name_text_table[1].w0;
        if (second_name_id == 0 || first_name_id == 0) {
            gui_element_set_visible(0x180007, 0);
        } else {
            libc_sprintf(map_screen_title_text, map_screen_title_format, text_get(first_name_id), text_get(second_name_id));
            gui_element_set_text(0x180007, map_screen_title_text);
        }
    }

    previous_level = map_state.level;
    list_index = map_list_position(previous_level);
    if (list_index >= 0) {
        if ((*(s32 *)(hero_pad + 0x1C4) & 8) && list_index < 59) {
            if (map_level_order[list_index + 1] == 3 && level_current[0] == 6) {
                map_set_level(6);
            } else if (map_level_order[list_index + 1] == 11) {
                if (map_level_order[list_index + 2] != 0) {
                    map_set_level(map_level_order[list_index + 2]);
                }
            } else if ((u32)map_level_order[list_index + 1] >= 2) {
                map_set_level(map_level_order[list_index + 1]);
            }
        } else if ((*(s32 *)(hero_pad + 0x1C4) & 4) && list_index != 0) {
            if (map_level_order[list_index - 1] == 3 && level_current[0] == 6) {
                map_set_level(6);
            } else if (map_level_order[list_index - 1] == 11) {
                if (map_level_order[list_index - 2] != 0) {
                    map_set_level(map_level_order[list_index - 2]);
                }
            } else if ((u32)map_level_order[list_index - 1] >= 2) {
                map_set_level(map_level_order[list_index - 1]);
            }
        }
    }
    if (map_state.level != previous_level) {
        level_sound_play(3, 0, 0);
        objectives_refresh_all();
    }

    map_id = map_state.level;
    if (item_owned[5]) map_id += 0x100;
    slot = find_map_entry_slot(map_id);
    if (map_state.level != map_state.loaded && slot != -1) {
        free_slot = map_cache_slot_evict();
        if (map_state.slots[0] && free_slot > 0) {
            map_cache_slot_move(free_slot, 0);
            if (!slot) slot = free_slot;
        }
        wad_decompress(map_state.slots[slot], map_state.header);
        header = map_state.header;
        pixels = (u8 *)header + header->pixels;
        palette = (u8 *)header + header->palette;
        work_buffer = (s32)buffer_pool_take(0);
        if (work_buffer) {
            header_bytes = (u8 *)map_state.header;
            mask_data = header_bytes + header->mask + 8;
            if (map_state.level == level_current_0048F4E0) {
                compose_bitmap_from_mask(palette, pixels, palette, map_state.mask);
            } else {
                if (level_visited[map_state.level]) {
                    map_fog_restore(work_buffer, map_record_buffers + (map_state.level << 11), (s32)(header_bytes + header->chunks));
                } else {
                    map_fog_init((s32 *)work_buffer, (s32)mask_data, (s32)mask_data);
                }
                compose_bitmap_from_mask(palette, pixels, palette, (u8 *)work_buffer);
            }
        }
        texture_base = (u8 *)map_state.header;
        texture_data = texture_base + header->texture;
        layer1_data = texture_base + header->layer1 + 0x420;
        layer2_data = texture_base + header->layer2 + 0x420;
        map_state.texture[0] = register_8bit_texture(7, 7, (u32)(texture_data + 32), (u32)(texture_data + 0x420), map_state.clut_vram, map_state.texture_vram[0]);
        map_state.texture[1] = register_8bit_texture(7, 7, (u32)(texture_data + 32), (u32)layer1_data, map_state.clut_vram, map_state.texture_vram[1]);
        map_state.texture[2] = register_8bit_texture(7, 7, (u32)(texture_data + 32), (u32)layer2_data, map_state.clut_vram, map_state.texture_vram[2]);
        if (work_buffer) register_8bit_texture(9, 9, (u32)palette, (u32)palette, 0x3FF000, map_state.image_vram);
        texture_upload_queue_flush();
        if (work_buffer) buffer_pool_release(work_buffer);
        map_state.slots[0] = (s32)pixels;
        map_state.loaded = map_state.level;
        map_icons_setup(map_state.level, 0);
    }

    if (!sound_stream_state.mode && map_state.selected != -1) {
        map_state.ids[map_state.selected] ^= 0x1000;
        map_state.selected = -1;
    }
    load_slot = -1;
    if (map_state.stream && !sound_stream_state.mode) {
        load_slot = map_cache_slot_take();
        if (load_slot != -1) {
            next_map = func_L01_0042E3A8();
            if (next_map != -1) {
                current_map = (level_current_0048F4E0 + map_state.source_level == 0) ? 0 : 0x100;
                if (current_map == next_map) {
                    stash_read(map_state.slots[load_slot], map_state.source, 0, map_state.source_size, 0);
                    map_state.sizes[load_slot] = map_state.source_size;
                } else {
                    if (next_map & 0x100) {
                        s32 sector, disc_base;
                        s32 *sector_count;

                        disc_base = disc_toc.base;
                        sector = disc_toc.alt_maps[next_map ^ 0x100].offset;
                        sector_count = &disc_toc.alt_maps[next_map ^ 0x100].size;
                        disc_read_start(map_state.slots[load_slot], sector + disc_base, *sector_count);
                        map_state.sizes[load_slot] = (*sector_count << 11) >> 4;
                    } else {
                        s32 sector, disc_base;
                        s32 *sector_count;

                        disc_base = disc_toc.base;
                        sector = disc_toc.maps[next_map].offset;
                        sector_count = &disc_toc.maps[next_map].size;
                        disc_read_start(map_state.slots[load_slot], sector + disc_base, *sector_count);
                        map_state.sizes[load_slot] = (*sector_count << 11) >> 4;
                    }
                }
                map_state.ids[load_slot] = next_map | 0x1000;
                map_state.selected = load_slot;
            }
        }
    }
    slot = find_map_entry_slot(map_id);
    if (map_state.level != map_state.loaded && !sound_stream_state.mode && slot == -1 && load_slot == slot) {
        map_cache_slot_evict();
    }
}
/* localdecomp:end func_L01_0048F4E0 */

/* localdecomp:start func_L01_0048FB98 */
extern s32 map_screen_get(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 map_screen_constructed;
extern s32 map_screen_record[2];
extern void map_screen_start();
extern void map_screen_stop();
extern void map_screen_input_update();
extern void map_screen_pre_draw(void);
extern void map_screen_post_draw_0048FB98();
/* Returns the map screen's record, constructing it with its callbacks on first use. */
s32 map_screen_get(void) {
    if (map_screen_constructed == 0) {
        gui_screen_init(map_screen_record, (s32)map_screen_start, (s32)map_screen_stop, (s32)map_screen_input_update, (s32)map_screen_pre_draw, (s32)map_screen_post_draw_0048FB98);
        map_screen_constructed = 1;
    }
    return (s32)map_screen_record;
}
/* localdecomp:end func_L01_0048FB98 */
