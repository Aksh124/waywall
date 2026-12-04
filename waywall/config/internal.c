#include "config/internal.h"
#include "config/config.h"
#include <luajit-2.1/lauxlib.h>
#include <luajit-2.1/lua.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

// This function is intended for debugging purposes.
// Adapted from: https://stackoverflow.com/a/59097940
void
config_dump_stack(lua_State *L) {
    int n = lua_gettop(L);
    fprintf(stderr, "--- stack (%d)\n", n);

    for (int i = 1; i <= n; i++) {
        fprintf(stderr, "%d\t%s\t", i, luaL_typename(L, i));

        switch (lua_type(L, i)) {
        case LUA_TBOOLEAN:
            fprintf(stderr, lua_toboolean(L, i) ? "true\n" : "false\n");
            break;
        case LUA_TNUMBER:
            fprintf(stderr, "%lf\n", lua_tonumber(L, i));
            break;
        case LUA_TSTRING:
            fprintf(stderr, "%s\n", lua_tostring(L, i));
            break;
        default:
            fprintf(stderr, "%p\n", lua_topointer(L, i));
            break;
        }
    }
}

static int
hex_digit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

int
config_parse_hex(uint8_t rgba[static 4], const char *raw) {
    // Accepts RGB, RGBA, RRGGBB, and RRGGBBAA hex colors, with or without a leading '#'. The short
    // forms expand each digit (e.g. "#6cf" is equivalent to "#66ccff").
    if (raw[0] == '#') {
        raw++;
    }

    size_t len = strlen(raw);
    if (len != 3 && len != 4 && len != 6 && len != 8) {
        return 1;
    }

    int digits[8];
    for (size_t i = 0; i < len; i++) {
        digits[i] = hex_digit(raw[i]);
        if (digits[i] < 0) {
            return 1;
        }
    }

    bool short_form = (len == 3 || len == 4);
    size_t num_channels = short_form ? len : len / 2;

    uint8_t out[4] = {0, 0, 0, 255};
    for (size_t i = 0; i < num_channels; i++) {
        if (short_form) {
            out[i] = digits[i] * 17;
        } else {
            out[i] = digits[i * 2] * 16 + digits[i * 2 + 1];
        }
    }

    memcpy(rgba, out, sizeof(out));
    return 0;
}
