#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/galaxy_map_animate.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} CollectionItemText;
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

/* localdecomp:start func_L01_0048B738 */
typedef struct {
    s32 w0;
    s32 w4;
} P_0048B738;
typedef struct {
    u8 pad0[0xA8];
    P_0048B738 *pA8;
    u8 padAC[4];
} S_0048B738;

extern S_0048B738 galaxy_map_entries_0048B738[];
extern f32 galaxy_map_view_point[] __attribute__((section(".sdata")));
extern f32 galaxy_map_pan_step_0048B738[] __attribute__((section(".sdata")));
extern s32 galaxy_map_anim_state[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D8A5C, 4");
__asm__(".extern D_L01_001D8A60_0048B738, 4");
__asm__(".extern D_L01_001D8A58, 4");
__asm__(".extern D_L01_001D8A14, 4");
__asm__(".extern D_L01_001D8A1C, 4");
__asm__(".extern D_L01_001D8A20, 4");
__asm__(".extern D_L01_001D8A24, 4");
__asm__(".extern D_L01_001D8A2C, 4");
__asm__(".extern D_L01_001D8A34, 4");
__asm__(".extern D_L01_001D8A38, 4");
__asm__(".extern D_L01_001D8A6C, 4");
extern f32 galaxy_map_zoom;
extern f32 galaxy_map_zoom_step_0048B738;
extern f32 galaxy_map_zoom_target;
extern s32 galaxy_map_arrive_timer;
extern s32 galaxy_map_rest_timer;
extern s32 galaxy_map_info_show_tick;
extern s32 galaxy_map_pan_frames;
extern s32 galaxy_map_shown_entry;
extern s32 galaxy_map_cursor_entry;
extern s32 galaxy_map_pan_entry;
extern s32 galaxy_map_sound_slot;
extern s32 gui_element_set_visible(s32, s32);
extern void gui_element_set_sprite(s32 id, s32 v);
extern s32 level_sound_play(s32, s32, s32);
extern void sound_stop(s32);
extern O_00489FA8 *image_loader_get(s32);
extern void galaxy_map_set_state(s32);

/* Advances the planet map's animation one frame: applies the zoom and pan steps, then runs the
   state machine that zooms out, pans to the newly selected planet, waits for its image and zooms
   back in. */
void galaxy_map_animate(void) {
    galaxy_map_zoom += galaxy_map_zoom_step_0048B738;
    galaxy_map_view_point[0] += galaxy_map_pan_step_0048B738[0];
    galaxy_map_view_point[1] += galaxy_map_pan_step_0048B738[1];
    switch (galaxy_map_anim_state[0]) {
    case 0:
        if (galaxy_map_rest_timer <= 0) {
            galaxy_map_rest_timer = 0;
            if (galaxy_map_entries_0048B738[galaxy_map_shown_entry].pA8->w4) {
                gui_element_set_visible(0x130027, 1);
                gui_element_set_sprite(0x130027, galaxy_map_entries_0048B738[galaxy_map_shown_entry].pA8->w4 + 1);
            } else {
                gui_element_set_visible(0x130027, 0);
            }
        } else {
            galaxy_map_rest_timer--;
        }
        if (galaxy_map_shown_entry != galaxy_map_cursor_entry) {
            galaxy_map_sound_slot = level_sound_play(0x16, 4, 0);
            galaxy_map_set_state(1);
        }
        break;
    case 1:
        if (galaxy_map_cursor_entry == galaxy_map_shown_entry && galaxy_map_pan_entry == galaxy_map_cursor_entry) {
            galaxy_map_set_state(4);
        } else if (galaxy_map_zoom <= galaxy_map_zoom_target) {
            galaxy_map_zoom = galaxy_map_zoom_target;
            galaxy_map_set_state(2);
        }
        break;
    case 2:
        if (galaxy_map_pan_entry != galaxy_map_cursor_entry) {
            galaxy_map_set_state(2);
        } else if (--galaxy_map_pan_frames <= 0) {
            galaxy_map_set_state(3);
        }
        break;
    case 3:
        if (galaxy_map_pan_entry != galaxy_map_cursor_entry) {
            galaxy_map_set_state(2);
        } else if (galaxy_map_arrive_timer == galaxy_map_info_show_tick) {
            if (galaxy_map_entries_0048B738[galaxy_map_cursor_entry].pA8->w0) {
                gui_element_set_visible(0x13000F, 1);
                gui_element_set_sprite(0x13000F, galaxy_map_entries_0048B738[galaxy_map_cursor_entry].pA8->w0);
            } else {
                gui_element_set_visible(0x13000F, 0);
            }
        } else if (galaxy_map_arrive_timer == 0) {
            s32 done = *(s32 *)image_loader_get(1) == 2;
            if (done) {
                if (galaxy_map_sound_slot != -1) {
                    sound_stop(galaxy_map_sound_slot);
                    galaxy_map_sound_slot = -1;
                }
                galaxy_map_set_state(4);
            }
        }
        if (galaxy_map_arrive_timer != 0) {
            galaxy_map_arrive_timer--;
        }
        break;
    case 4:
        if (galaxy_map_pan_entry != galaxy_map_cursor_entry) {
            galaxy_map_set_state(1);
        } else if (galaxy_map_zoom >= galaxy_map_zoom_target) {
            galaxy_map_zoom = galaxy_map_zoom_target;
            galaxy_map_set_state(0);
        }
        break;
    }
}
/* localdecomp:end func_L01_0048B738 */

/* localdecomp:start func_L01_0048BA38 */
typedef struct {
    s32 w0;
    s32 w4;
    f32 x;
    f32 y;
    f32 z;
} GalaxyMapPlanetFocus;

typedef struct {
    u8 pad0[0xA8];
    GalaxyMapPlanetFocus *t;
    u8 padAC[4];
} S_0048BA38;

__asm__(".extern D_L01_001D8A34, 4");
__asm__(".extern D_L01_001D8A2C, 4");
__asm__(".extern D_L01_001D8A30, 4");
__asm__(".extern D_L01_001D8A38, 4");
__asm__(".extern D_L01_001D8A18, 4");
__asm__(".extern D_L01_001D8A1C, 4");
__asm__(".extern D_L01_001D8A14, 4");
__asm__(".extern D_L01_001D8A20, 4");
__asm__(".extern D_L01_001D8A24, 4");
__asm__(".extern D_L01_001D8A58, 4");
__asm__(".extern D_L01_001D8A5C, 4");
__asm__(".extern D_L01_001D8A60, 4");
extern S_0048BA38 galaxy_map_entries_0048BA38[];
extern f32 galaxy_map_view_point[] __attribute__((section(".sdata")));
extern f32 galaxy_map_pan_step[] __attribute__((section(".sdata")));
extern f32 galaxy_map_pan_step_0048BA38;
extern s32 galaxy_map_anim_state_0048BA38;
extern s32 galaxy_map_cursor_entry;
extern s32 galaxy_map_shown_entry;
extern s32 galaxy_map_overlay_entry;
extern s32 galaxy_map_pan_entry;
extern s32 galaxy_map_rest_delay;
extern s32 galaxy_map_rest_timer;
extern s32 galaxy_map_arrive_timer;
extern s32 galaxy_map_info_show_tick;
extern s32 galaxy_map_pan_frames;
extern f32 galaxy_map_zoom_target;
extern f32 galaxy_map_zoom;
extern f32 galaxy_map_zoom_step;
extern void galaxy_map_clear_pan_zoom_step(void);
extern void gui_element_set_sprite(s32, s32);
extern f32 vec_length(void *);

/* Enters a planet map animation state: 0 rests on the selected planet, 1 zooms out, 2 pans to
   the selection, 3 waits at the new point and 4 zooms in. Sets up that state's steps and frame
   counts. */
void galaxy_map_set_state(s32 state) {
    f32 sign = 1.0f;

    switch (state) {
    case 0: {
        GalaxyMapPlanetFocus *planet;
        s32 index;
        galaxy_map_clear_pan_zoom_step();
        index = galaxy_map_cursor_entry;
        galaxy_map_shown_entry = index;
        planet = galaxy_map_entries_0048BA38[index].t;
        galaxy_map_view_point[0] = planet->x;
        galaxy_map_view_point[1] = planet->y;
        galaxy_map_view_point[2] = 0.0f;
        galaxy_map_view_point[3] = 0.0f;
        galaxy_map_zoom = planet->z;
        gui_element_set_sprite(0x13000F, planet->w0);
        index = galaxy_map_rest_delay;
        galaxy_map_rest_timer = index;
        break;
    }
    case 1:
    case 4: {
        f32 distance;
        galaxy_map_clear_pan_zoom_step();
        if (state == 1) {
            galaxy_map_zoom_target = 3.5f;
        } else {
            s32 index = galaxy_map_cursor_entry;
            galaxy_map_overlay_entry = index;
            galaxy_map_zoom_target = galaxy_map_entries_0048BA38[index].t->z;
        }
        distance = galaxy_map_zoom_target - galaxy_map_zoom;
        if (distance < 0.0f) {
            distance = -distance;
            sign = -1.0f;
        }
        if ((s32)(distance / 0.1f) >= 16) {
            galaxy_map_zoom_step = sign * (distance / 15.0f);
        } else {
            galaxy_map_zoom_step = sign * 0.1f;
        }
        break;
    }
    case 2: {
        f32 target[4];
        f32 length;
        s32 frames;
        GalaxyMapPlanetFocus *planet;
        s32 index;
        galaxy_map_clear_pan_zoom_step();
        index = galaxy_map_cursor_entry;
        galaxy_map_pan_entry = index;
        planet = galaxy_map_entries_0048BA38[index].t;
        target[0] = planet->x;
        target[1] = planet->y;
        target[2] = 0.0f;
        target[3] = 1.0f;
        galaxy_map_pan_step[0] = target[0] - galaxy_map_view_point[0];
        galaxy_map_pan_step[1] = target[1] - galaxy_map_view_point[1];
        galaxy_map_pan_step[2] = 0.0f;
        galaxy_map_pan_step[3] = 0.0f;
        length = vec_length(galaxy_map_pan_step);
        frames = length / 0.01f;
        galaxy_map_pan_frames = frames;
        if (frames >= 16) {
            galaxy_map_pan_frames = 15;
            galaxy_map_arrive_timer = 15;
            galaxy_map_pan_step[0] = galaxy_map_pan_step[0] / 15.0f;
            galaxy_map_pan_step[1] = galaxy_map_pan_step[1] / 15.0f;
        } else {
            f32 scale = 0.01f / length;
            galaxy_map_arrive_timer = (30 - frames) >> 1;
            galaxy_map_pan_step_0048BA38 = galaxy_map_pan_step[0] * scale;
            galaxy_map_pan_step[1] = galaxy_map_pan_step[1] * scale;
        }
        break;
    }
    case 3: {
        GalaxyMapPlanetFocus *planet;
        galaxy_map_clear_pan_zoom_step();
        planet = galaxy_map_entries_0048BA38[galaxy_map_pan_entry].t;
        galaxy_map_view_point[0] = planet->x;
        galaxy_map_view_point[1] = planet->y;
        galaxy_map_view_point[2] = 0.0f;
        galaxy_map_view_point[3] = 0.0f;
        galaxy_map_info_show_tick = galaxy_map_arrive_timer - 2;
        break;
    }
    }
    galaxy_map_anim_state_0048BA38 = state;
}
/* localdecomp:end func_L01_0048BA38 */

/* localdecomp:start func_L01_0048BD78 */
typedef struct {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
} GalaxyMapPlanetInfo;
typedef struct {
    u8 pad0[0xA8];
    GalaxyMapPlanetInfo *pA8;
    u8 padAC[4];
} GalaxyMapInfoEntry;
extern GalaxyMapInfoEntry galaxy_map_entries[];
extern s32 galaxy_map_overlay_entry;
extern f32 galaxy_map_zoom;
extern f32 galaxy_map_center_x;
extern f32 galaxy_map_center_y;
extern f32 galaxy_map_base_width;
extern f32 galaxy_map_base_height;
extern u32 galaxy_map_overlay_color;
extern f32 galaxy_map_view_point[] __attribute__((section(".sdata")));

__asm__(".extern D_L01_001D8A30, 4");
__asm__(".extern D_L01_001D8A5C, 4");
__asm__(".extern D_L01_001D8B1C, 4");
__asm__(".extern D_L01_001D8B20, 4");
__asm__(".extern D_L01_001D8B24, 4");
__asm__(".extern D_L01_001D8B28, 4");
__asm__(".extern D_L01_001D8B8C, 4");
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);

/* Draws the planet map: sizes the map image by the zoom and places it so the current map point
   is centered, and places the selected planet's overlay on it, fading it with the zoom. */
void galaxy_map_draw(void) {
    f32 scale = galaxy_map_zoom;
    f32 w = galaxy_map_base_width * scale;
    f32 h = galaxy_map_base_height * scale;
    f32 dx = (0.5f - galaxy_map_view_point[0]) * w;
    f32 dy = (0.5f - galaxy_map_view_point[1]) * h;

    gui_element_set_size(0x13000E, w, h);
    gui_element_set_position(0x13000E, galaxy_map_center_x + dx, galaxy_map_center_y + dy);
    gui_element_set_colour(0x13000F, ((s32)((galaxy_map_zoom - 3.5f) * 128.0f / (galaxy_map_entries[galaxy_map_overlay_entry].pA8->f10 - 3.5f)) << 24) | (galaxy_map_overlay_color & 0xFFFFFF));
    gui_element_set_size(0x13000F, galaxy_map_entries[galaxy_map_overlay_entry].pA8->f1C * w, galaxy_map_entries[galaxy_map_overlay_entry].pA8->f20 * h);
    gui_element_set_position(0x13000F, galaxy_map_entries[galaxy_map_overlay_entry].pA8->f14 + galaxy_map_center_x, galaxy_map_entries[galaxy_map_overlay_entry].pA8->f18 + galaxy_map_center_y);
}
/* localdecomp:end func_L01_0048BD78 */
