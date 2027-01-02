/***************************************************************************
 *             __________               __   ___.
 *   Open      \______   \ ____   ____ |  | _\_ |__   _______  ___
 *   Source     |       _//  _ \_/ ___\|  |/ /| __ \ /  _ \  \/  /
 *   Jukebox    |    |   (  <_> )  \___|    < | \_\ (  <_> > <  <
 *   Firmware   |____|_  /\____/ \___  >__|_ \|___  /\____/__/\_ \
 *                     \/            \/     \/    \/            \/
 *
 * Compiles the standalone InniLib hardware abstraction layer into Rockbox,
 * including ABI-level y1_* compatibility wrappers (inni_compat_y1.c).
 ****************************************************************************/

#define RB_FILESYSTEM_OS
#if defined(__has_include) && __has_include("../../../../../vendor/innilib/src/inni_core.c")
#include "../../../../../vendor/innilib/src/backends/inni_backend.c"
#include "../../../../../vendor/innilib/src/backends/backend_y1.c"
#include "../../../../../vendor/innilib/src/backends/backend_y2.c"
#include "../../../../../vendor/innilib/src/backends/backend_generic.c"
#include "../../../../../vendor/innilib/src/inni_core.c"
#include "../../../../../vendor/innilib/src/inni_display.c"
#include "../../../../../vendor/innilib/src/inni_cpu.c"
#include "../../../../../vendor/innilib/src/inni_input.c"
#include "../../../../../vendor/innilib/src/inni_audio.c"
#include "../../../../../vendor/innilib/src/inni_video.c"
#include "../../../../../vendor/innilib/src/inni_video_y1.c"
#include "../../../../../vendor/innilib/src/inni_video_y2.c"
#include "../../../../../vendor/innilib/src/inni_video_y2_h264.c"
#include "../../../../../vendor/innilib/src/inni_tuner.c"
#include "../../../../../vendor/innilib/src/inni_usb.c"
#include "../../../../../vendor/innilib/src/inni_ipod_sync.c"
#include "../../../../../vendor/innilib/src/inni_bt.c"
#include "../../../../../vendor/innilib/src/inni_wifi.c"
#include "../../../../../vendor/innilib/src/inni_modules.c"
#include "../../../../../vendor/innilib/src/inni_a11y.c"
#include "../../../../../vendor/innilib/src/inni_kbd.c"
#include "../../../../../vendor/innilib/src/inni_compat_y1.c"
#elif defined(__has_include) && __has_include("../../../../../../!nugget/main/innilib/src/inni_core.c")
#include "../../../../../../!nugget/main/innilib/src/backends/inni_backend.c"
#include "../../../../../../!nugget/main/innilib/src/backends/backend_y1.c"
#include "../../../../../../!nugget/main/innilib/src/backends/backend_y2.c"
#include "../../../../../../!nugget/main/innilib/src/backends/backend_generic.c"
#include "../../../../../../!nugget/main/innilib/src/inni_core.c"
#include "../../../../../../!nugget/main/innilib/src/inni_display.c"
#include "../../../../../../!nugget/main/innilib/src/inni_cpu.c"
#include "../../../../../../!nugget/main/innilib/src/inni_input.c"
#include "../../../../../../!nugget/main/innilib/src/inni_audio.c"
#include "../../../../../../!nugget/main/innilib/src/inni_video.c"
#include "../../../../../../!nugget/main/innilib/src/inni_video_y1.c"
#include "../../../../../../!nugget/main/innilib/src/inni_video_y2.c"
#include "../../../../../../!nugget/main/innilib/src/inni_video_y2_h264.c"
#include "../../../../../../!nugget/main/innilib/src/inni_tuner.c"
#include "../../../../../../!nugget/main/innilib/src/inni_usb.c"
#include "../../../../../../!nugget/main/innilib/src/inni_ipod_sync.c"
#include "../../../../../../!nugget/main/innilib/src/inni_bt.c"
#include "../../../../../../!nugget/main/innilib/src/inni_wifi.c"
#include "../../../../../../!nugget/main/innilib/src/inni_modules.c"
#include "../../../../../../!nugget/main/innilib/src/inni_a11y.c"
#include "../../../../../../!nugget/main/innilib/src/inni_kbd.c"
#include "../../../../../../!nugget/main/innilib/src/inni_compat_y1.c"
#else
#include "../../../../../!nugget/main/innilib/src/backends/inni_backend.c"
#include "../../../../../!nugget/main/innilib/src/backends/backend_y1.c"
#include "../../../../../!nugget/main/innilib/src/backends/backend_y2.c"
#include "../../../../../!nugget/main/innilib/src/backends/backend_generic.c"
#include "../../../../../!nugget/main/innilib/src/inni_core.c"
#include "../../../../../!nugget/main/innilib/src/inni_display.c"
#include "../../../../../!nugget/main/innilib/src/inni_cpu.c"
#include "../../../../../!nugget/main/innilib/src/inni_input.c"
#include "../../../../../!nugget/main/innilib/src/inni_audio.c"
#include "../../../../../!nugget/main/innilib/src/inni_video.c"
#include "../../../../../!nugget/main/innilib/src/inni_video_y1.c"
#include "../../../../../!nugget/main/innilib/src/inni_video_y2.c"
#include "../../../../../!nugget/main/innilib/src/inni_video_y2_h264.c"
#include "../../../../../!nugget/main/innilib/src/inni_tuner.c"
#include "../../../../../!nugget/main/innilib/src/inni_usb.c"
#include "../../../../../!nugget/main/innilib/src/inni_ipod_sync.c"
#include "../../../../../!nugget/main/innilib/src/inni_bt.c"
#include "../../../../../!nugget/main/innilib/src/inni_wifi.c"
#include "../../../../../!nugget/main/innilib/src/inni_modules.c"
#include "../../../../../!nugget/main/innilib/src/inni_a11y.c"
#include "../../../../../!nugget/main/innilib/src/inni_kbd.c"
#include "../../../../../!nugget/main/innilib/src/inni_compat_y1.c"
#endif

/* Clean C bridge for Rockbox apps/main.c (avoids glibc vs Rockbox header conflicts) */
void y1_rb_mod_publish_track(const char *ev, const char *title, const char *artist,
                             const char *album, const char *path,
                             unsigned int dur_ms, unsigned int pos_ms, int playing)
{
    struct inni_mod_track mt;
    memset(&mt, 0, sizeof(mt));
    snprintf(mt.title, sizeof(mt.title), "%s", title ? title : "");
    snprintf(mt.artist, sizeof(mt.artist), "%s", artist ? artist : "");
    snprintf(mt.album, sizeof(mt.album), "%s", album ? album : "");
    snprintf(mt.path, sizeof(mt.path), "%s", path ? path : "");
    mt.duration_ms = dur_ms;
    mt.position_ms = pos_ms;
    mt.playing = (playing != 0);
    inni_mod_publish_track(ev, &mt);
}

int y1_rb_mod_poll_cmd(char *cmd_out, int cmd_sz, char *arg_out, int arg_sz, int *ival_out)
{
    struct inni_mod_cmd mc;
    if (!inni_mod_poll_cmd(&mc)) return 0;
    if (cmd_out && cmd_sz > 0) snprintf(cmd_out, (size_t)cmd_sz, "%s", mc.cmd);
    if (arg_out && arg_sz > 0) snprintf(arg_out, (size_t)arg_sz, "%s", mc.arg);
    if (ival_out) *ival_out = mc.ival;
    return 1;
}
