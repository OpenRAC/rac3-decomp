#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050D5B0 */
typedef struct { u8 pad[0x10]; char *name; } Asn1NamedItem;
extern void path_drop_first_component(char **);
extern s32 lib_strlen(char *);
extern char *lib_realloc(char *, s32);
extern char *mem_move_checked(char *, char *, s32);
extern char *mem_copy_checked(char *, char *, s32);
/* asn1_path_append_index: Builds a dotted path for error messages: it puts the object name and,
   when index is not -1, the index in brackets (name[index]), in front of the existing path
   string; the old first component is dropped first when an index is given. Parameters: status is
   returned unchanged, obj the object (name at +0x10), old_path the existing path, index the
   index or -1, out receives the new string (0 on failure). */
s32 asn1_path_append_index(s32 status, Asn1NamedItem *obj, char *old_path, u32 index, char **out) {
    char *new_path;
    char *p;
    s32 digits;
    s32 prefix_len;
    s32 name_len;
    u32 rest;
    char *path = old_path;

    new_path = path;
    if (obj->name != 0) {
        digits = 0;
        if (index != (u32)-1) {
            digits = 3;
            for (rest = index; rest > 10; rest /= 10) {
                digits++;
            }
        }
        if (digits != 0) {
            path_drop_first_component(&path);
        }
        prefix_len = 0;
        if (path != 0) {
            prefix_len = lib_strlen(path) + 1;
        }
        name_len = lib_strlen(obj->name);
        new_path = lib_realloc(path, name_len + (prefix_len + digits) + 1);
        if (new_path == 0) {
            *out = 0;
            return status;
        }
        if (prefix_len != 0) {
            p = new_path + (digits + name_len);
            mem_move_checked(p + 1, new_path, prefix_len + 1);
            *p = '.';
        } else {
            new_path[name_len + digits] = 0;
        }
        mem_copy_checked(new_path, obj->name, name_len);
        if (index != (u32)-1) {
            digits--;
            new_path[name_len + digits] = ']';
            do {
                digits--;
                p = &new_path[name_len + digits];
                *p = index % 10 + '0';
                index = index / 10;
            } while (index != 0);
            new_path[name_len] = '[';
        }
    }
    *out = new_path;
    return status;
}
/* localdecomp:end func_L39_0050D5B0 */

/* localdecomp:start func_L39_0050D780 */
extern void lib_free(void *);

/* path_drop_first_component: Removes the first dotted component of a path string in place, or frees the string and sets it to 0 when it was the last one.
 * Parameter arg0 points to the path string pointer. */
void path_drop_first_component(char **path_ptr) {
    char *path;
    s32 i;
    s32 rest_len;

    path = *path_ptr;
    if (path == 0)
        return;
    for (i = 0; (*path_ptr)[i] != '.' && (*path_ptr)[i] != 0; i++)
        ;
    if ((*path_ptr)[i] == 0) {
        lib_free(*path_ptr);
        *path_ptr = 0;
    } else {
        rest_len = lib_strlen(*path_ptr + i + 1) + 1;
        mem_move_checked(*path_ptr, *path_ptr + i + 1, rest_len);
    }
}
/* localdecomp:end func_L39_0050D780 */

/* localdecomp:start func_L39_0050D838 */
/* codec_error_to_class_a: Maps the codec errors 0x800 to 0x804 to a small code (6, 5, 10, 16 and 2). Other codes pass through.
 * Parameter a0 is the code. */
s32 codec_error_to_class_a(s32 code) {
    switch (code) {
    case 0x800: return 6;
    case 0x801: return 5;
    case 0x802: return 10;
    case 0x803: return 16;
    case 0x804: return 2;
    }
    return code;
}
/* localdecomp:end func_L39_0050D838 */

/* localdecomp:start func_L39_0050D890 */
/* codec_error_to_public: Maps the codec errors 0x258 and 0x800 to 0x809 to the public codes 0x206, 0x20D, 0x20C, 0x218 and 0x208. Other codes pass through.
 * Parameter code is the internal code. */
s32 codec_error_to_public(s32 code) {
    switch (code) {
    case 0x258: return 0x206;
    case 0x800: return 0x20D;
    case 0x801:
    case 0x805 ... 0x808: return 0x20C;
    case 0x802: return 0x218;
    case 0x803: return 0x206;
    case 0x804:
    case 0x809: return 0x208;
    }
    return code;
}
/* localdecomp:end func_L39_0050D890 */

/* localdecomp:start func_L39_0050D938 */
extern s32 codec_error_to_public(s32 code);
extern s32 ber_decode_u16_expect(void *a0, void *a1);

/* codec_encode_checked_a: Calls `ber_decode_u16_expect` and maps its error with codec_error_to_public.
 * Parameters: a0 and a1 are passed on. Returns the mapped result. */
s32 codec_encode_checked_a(void *a0, void *a1)
{
    return codec_error_to_public(ber_decode_u16_expect(a0, a1));
}
/* localdecomp:end func_L39_0050D938 */

/* localdecomp:start func_L39_0050D958 */
extern s32 codec_error_to_public(s32 code);
extern s32 ber_decode_bit_string(void *a0);

/* codec_encode_checked_b: Calls `ber_decode_bit_string` and maps its error with codec_error_to_public.
 * Parameter a0 is passed on. Returns the mapped result. */
s32 codec_encode_checked_b(void *a0)
{
    return codec_error_to_public(ber_decode_bit_string(a0));
}
/* localdecomp:end func_L39_0050D958 */

/* localdecomp:start func_L39_0050D978 */
extern s32 codec_error_to_public(s32 code);
extern s32 ber_input_cursor_get(const void *src, void *dst);

/* codec_encode_checked_c: Calls `ber_input_cursor_get` and maps its error with codec_error_to_public.
 * Parameters: src and dst are passed on. Returns the mapped result. */
s32 codec_encode_checked_c(const void *src, void *dst)
{
    return codec_error_to_public(ber_input_cursor_get(src, dst));
}
/* localdecomp:end func_L39_0050D978 */

/* localdecomp:start func_L39_0050D998 */
extern s32 codec_error_to_public(s32 code);
extern s32 ber_decode_unsigned_integer(const void *input, void *output);

/* codec_encode_checked_d: Calls `ber_decode_unsigned_integer` and maps its error with codec_error_to_public.
 * Parameters: input and output are passed on. Returns the mapped result. */
s32 codec_encode_checked_d(const void *input, void *output)
{
    return codec_error_to_public(ber_decode_unsigned_integer(input, output));
}
/* localdecomp:end func_L39_0050D998 */

/* localdecomp:start func_L39_0050D9B8 */
extern s32 codec_error_to_public(s32 code);
extern s32 ber_encode_bit_string(void *a0, void *a1, void *a2, void *a3);

/* codec_encode_checked_e: Calls `ber_encode_bit_string` and maps its error with codec_error_to_public.
 * Parameters: a0 to a3 are passed on. Returns the mapped result. */
s32 codec_encode_checked_e(void *a0, void *a1, void *a2, void *a3)
{
    return codec_error_to_public(ber_encode_bit_string(a0, a1, a2, a3));
}
/* localdecomp:end func_L39_0050D9B8 */

/* localdecomp:start func_L39_0050D9D8 */
extern s32 codec_error_to_public(s32 code);
extern s32 ber_encode_octets(void *a0, void *a1, void *a2, void *a3);

/* codec_encode_checked_f: Calls `ber_encode_octets` and maps its error with codec_error_to_public.
 * Parameters: a0 to a3 are passed on. Returns the mapped result. */
s32 codec_encode_checked_f(void *a0, void *a1, void *a2, void *a3)
{
    return codec_error_to_public(ber_encode_octets(a0, a1, a2, a3));
}
/* localdecomp:end func_L39_0050D9D8 */

/* localdecomp:start func_L39_0050D9F8 */
extern s32 ber_encode_unsigned_integer(void *a0, void *a1, void *a2, void *a3);

/* codec_encode_checked_g: Calls `ber_encode_unsigned_integer` and maps its error with codec_error_to_public.
 * Parameters: a0 to a3 are passed on. Returns the mapped result. */
s32 codec_encode_checked_g(void *a0, void *a1, void *a2, void *a3)
{
    return codec_error_to_public(ber_encode_unsigned_integer(a0, a1, a2, a3));
}
/* localdecomp:end func_L39_0050D9F8 */

/* localdecomp:start func_L39_0050DA18 */
extern s32 ber_encode_u16(void *a0, void *a1, void *a2, void *a3);

/* codec_encode_checked_h: Calls `ber_encode_u16` and maps its error with codec_error_to_public.
 * Parameters: a0 to a3 are passed on. Returns the mapped result. */
s32 codec_encode_checked_h(void *a0, void *a1, void *a2, void *a3)
{
    return codec_error_to_public(ber_encode_u16(a0, a1, a2, a3));
}
/* localdecomp:end func_L39_0050DA18 */

/* localdecomp:start func_L39_0050DA38 */
extern void mem_set_checked(void *, s32, s32);
extern void byte_sink_init(void *, void *);
extern s32 asn1_encode_ctx_init(void *, void *);
extern s32 codec_error_to_public(s32);
extern s32 asn1_encode_item(void *, s32, s32, void **);
extern void asn1_encode_ctx_free(void *);
extern void lib_free(void *);

/* Runs the codec with the supplied output sink and frees any temporary output. Returns zero on
   success or the mapped error code. */
s32 codec_run_with_output_sink(s32 input, s32 a1, s32 input_len, void *sink_rec) {
    u8 sink[8];
    u8 ctx[0x20];
    void *output;
    s32 status;

    mem_set_checked(sink, 0, sizeof(sink));
    mem_set_checked(ctx, 0, sizeof(ctx));
    byte_sink_init(sink, sink_rec);
    status = codec_error_to_public(asn1_encode_ctx_init(ctx, sink));
    if (status == 0) {
        output = 0;
        status = codec_error_to_public(asn1_encode_item(ctx, input, input_len, &output));
        if (output != 0) {
            lib_free(output);
        }
        asn1_encode_ctx_free(ctx);
    }
    return status;
}
/* localdecomp:end func_L39_0050DA38 */
