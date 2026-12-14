/***************************************************************************
 *             __________               __   ___.
 *   Open      \______   \ ____   ____ |  | _\_ |__   _______  ___
 *   Source     |       _//  _ \_/ ___\|  |/ /| __ \ /  _ \  \/  /
 *   Jukebox    |    |   (  <_> )  \___|    < | \_\ (  <_> > <  <
 *   Firmware   |____|_  /\____/ \___  >__|_ \|___  /\____/__/\_ \
 *                     \/            \/     \/    \/            \/
 *
 * Compiles the standalone liby1 hardware abstraction layer into Rockbox.
 ****************************************************************************/

#define RB_FILESYSTEM_OS
#if defined(__has_include) && __has_include("../../../../../vendor/liby1/src/y1_core.c")
#include "../../../../../vendor/liby1/src/y1_core.c"
#include "../../../../../vendor/liby1/src/y1_display.c"
#include "../../../../../vendor/liby1/src/y1_cpu.c"
#include "../../../../../vendor/liby1/src/y1_input.c"
#include "../../../../../vendor/liby1/src/y1_audio.c"
#include "../../../../../vendor/liby1/src/y1_tuner.c"
#include "../../../../../vendor/liby1/src/y1_usb.c"
#include "../../../../../vendor/liby1/src/y1_ipod_sync.c"
#include "../../../../../vendor/liby1/src/y1_bt.c"
#include "../../../../../vendor/liby1/src/y1_wifi.c"
#include "../../../../../vendor/liby1/src/y1_modules.c"
#include "../../../../../vendor/liby1/src/y1_a11y.c"
#include "../../../../../vendor/liby1/src/y1_kbd.c"
#elif defined(__has_include) && __has_include("../../../../../../!nugget/main/liby1/src/y1_core.c")
#include "../../../../../../!nugget/main/liby1/src/y1_core.c"
#include "../../../../../../!nugget/main/liby1/src/y1_display.c"
#include "../../../../../../!nugget/main/liby1/src/y1_cpu.c"
#include "../../../../../../!nugget/main/liby1/src/y1_input.c"
#include "../../../../../../!nugget/main/liby1/src/y1_audio.c"
#include "../../../../../../!nugget/main/liby1/src/y1_tuner.c"
#include "../../../../../../!nugget/main/liby1/src/y1_usb.c"
#include "../../../../../../!nugget/main/liby1/src/y1_ipod_sync.c"
#include "../../../../../../!nugget/main/liby1/src/y1_modules.c"
#include "../../../../../../!nugget/main/liby1/src/y1_a11y.c"
#include "../../../../../../!nugget/main/liby1/src/y1_kbd.c"
#elif defined(__has_include) && __has_include("../../../../../!nugget/main/liby1/src/y1_core.c")
#include "../../../../../!nugget/main/liby1/src/y1_core.c"
#include "../../../../../!nugget/main/liby1/src/y1_display.c"
#include "../../../../../!nugget/main/liby1/src/y1_cpu.c"
#include "../../../../../!nugget/main/liby1/src/y1_input.c"
#include "../../../../../!nugget/main/liby1/src/y1_audio.c"
#include "../../../../../!nugget/main/liby1/src/y1_tuner.c"
#include "../../../../../!nugget/main/liby1/src/y1_usb.c"
#include "../../../../../!nugget/main/liby1/src/y1_ipod_sync.c"
#include "../../../../../!nugget/main/liby1/src/y1_modules.c"
#include "../../../../../!nugget/main/liby1/src/y1_a11y.c"
#else
#include "../../../../../hosted_linux_port/liby1/src/y1_core.c"
#include "../../../../../hosted_linux_port/liby1/src/y1_display.c"
#include "../../../../../hosted_linux_port/liby1/src/y1_cpu.c"
#include "../../../../../hosted_linux_port/liby1/src/y1_input.c"
#include "../../../../../hosted_linux_port/liby1/src/y1_audio.c"
#include "../../../../../hosted_linux_port/liby1/src/y1_tuner.c"
#include "../../../../../hosted_linux_port/liby1/src/y1_usb.c"
#include "../../../../../hosted_linux_port/liby1/src/y1_ipod_sync.c"
#include "../../../../../hosted_linux_port/liby1/src/y1_modules.c"
#include "../../../../../hosted_linux_port/liby1/src/y1_a11y.c"
#endif

/* Clean C bridge for Rockbox apps/main.c (avoids glibc vs Rockbox header conflicts) */
void y1_rb_mod_publish_track(const char *ev, const char *title, const char *artist,
                             const char *album, const char *path,
                             unsigned int dur_ms, unsigned int pos_ms, int playing)
{
    struct y1_mod_track mt;
    memset(&mt, 0, sizeof(mt));
    snprintf(mt.title, sizeof(mt.title), "%s", title ? title : "");
    snprintf(mt.artist, sizeof(mt.artist), "%s", artist ? artist : "");
    snprintf(mt.album, sizeof(mt.album), "%s", album ? album : "");
    snprintf(mt.path, sizeof(mt.path), "%s", path ? path : "");
    mt.duration_ms = dur_ms;
    mt.position_ms = pos_ms;
    mt.playing = (playing != 0);
    y1_mod_publish_track(ev, &mt);
}

int y1_rb_mod_poll_cmd(char *cmd_out, int cmd_sz, char *arg_out, int arg_sz, int *ival_out)
{
    struct y1_mod_cmd mc;
    if (!y1_mod_poll_cmd(&mc)) return 0;
    if (cmd_out && cmd_sz > 0) snprintf(cmd_out, (size_t)cmd_sz, "%s", mc.cmd);
    if (arg_out && arg_sz > 0) snprintf(arg_out, (size_t)arg_sz, "%s", mc.arg);
    if (ival_out) *ival_out = mc.ival;
    return 1;
}

