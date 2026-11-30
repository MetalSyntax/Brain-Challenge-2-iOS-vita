/**
 * @file patch.c
 * @brief Game-specific hooks, memory patches, and custom symbol intercepts.
 */
#include <stdio.h>
#include <string.h>

#include "foundation.h"
#include "imports.h"
#include "log.h"
#include "macho.h"
#include "options.h"
#include "patch.h"

// Game-specific import tables for the port being developed.
// Register any guest binary symbols you wish to intercept or replace here.
const import_entry patch_imports[] = {
    // Example:
    // F(my_custom_function, my_implementation),
};
const int patch_imports_count = sizeof(patch_imports) / sizeof(patch_imports[0]);

static int last_fps = -1;

static void apply_fps_patch(void) {
    ns_timer_set_draw_interval(options_fps_interval());
    last_fps = opt_fps;
}

void patch_init(void) {
    l_info("Initializing game-specific patches...");
    apply_fps_patch();
}

void patch_frame(void) {
    if (opt_fps != last_fps)
        apply_fps_patch();
}
