#pragma once

#include "config/config.h"
#include "util/box.h"
#include "util/prelude.h"
#include <wayland-server-core.h>
#include <wayland-util.h>

[[maybe_unused]] static constexpr int SHADER_SRC_POS_ATTRIB_LOC = 0;
[[maybe_unused]] static constexpr int SHADER_DST_POS_ATTRIB_LOC = 1;
[[maybe_unused]] static constexpr int SHADER_SRC_RGBA_ATTRIB_LOC = 2;
[[maybe_unused]] static constexpr int SHADER_DST_RGBA_ATTRIB_LOC = 3;

[[maybe_unused]] static constexpr size_t SCENE_TRAIL_MAX_POINTS = 256;

struct scene {
    struct server_gl *gl;
    struct server_ui *ui;

    uint32_t image_max_size;

    struct {
        struct scene_shader *data;
        size_t count;
    } shaders;

    struct {
        unsigned int debug;
        size_t debug_vtxcount;

        unsigned int stencil_rect;

        unsigned int font_tex;
    } buffers;

    struct {
        int32_t width, height;
        int32_t tex_width, tex_height;
        uint32_t equal_frames;
    } prev_frame;

    struct {
        struct wl_list sorted; // scene_object.link

        struct wl_list unsorted_images;  // scene_object.link
        struct wl_list unsorted_mirrors; // scene_object.link
        struct wl_list unsorted_text;    // scene_object.link
    } objects;

    int skipped_frames;

    struct scene_cursor_trail {
        bool enabled;
        float rgba[4];
        int32_t size;
        uint32_t duration_ms;

        // Ring buffer of recent cursor positions (in render coordinates), oldest first.
        struct scene_trail_point {
            float x, y;
            uint64_t time_ms;
        } points[SCENE_TRAIL_MAX_POINTS];
        size_t start, count;

        // The last sampled cursor position. This is kept separately from the trail points so that
        // a stationary cursor does not keep adding new points as the old ones expire.
        float last_x, last_y;
        bool has_last;

        struct server_gl_shader *shader;
        int shader_u_src_size, shader_u_dst_size;
        unsigned int vbo;
    } trail;

    struct wl_listener on_gl_frame;
};

struct scene_shader {
    struct server_gl_shader *shader;
    int shader_u_src_size, shader_u_dst_size;

    char *name;
};

struct scene_image_options {
    struct box dst;

    int32_t depth;
    char *shader_name;
};

struct scene_mirror_options {
    struct box src, dst;
    float src_rgba[4];
    float dst_rgba[4];

    int32_t depth;
    char *shader_name;
};

struct scene_text_options {
    int32_t x;
    int32_t y;

    float rgba[4];
    int32_t size_multiplier;

    int32_t depth;
    char *shader_name;
};

struct scene_object;

struct scene *scene_create(struct config *cfg, struct server_gl *gl, struct server_ui *ui);
void scene_destroy(struct scene *scene);
void scene_use_config(struct scene *scene, struct config *cfg);

struct scene_image *scene_add_image(struct scene *scene, const struct scene_image_options *options,
                                    const char *path);
struct scene_mirror *scene_add_mirror(struct scene *scene,
                                      const struct scene_mirror_options *options);
struct scene_text *scene_add_text(struct scene *scene, const char *data,
                                  const struct scene_text_options *options);

void scene_object_destroy(struct scene_object *object);
int32_t scene_object_get_depth(struct scene_object *object);
void scene_object_set_depth(struct scene_object *object, int32_t depth);
