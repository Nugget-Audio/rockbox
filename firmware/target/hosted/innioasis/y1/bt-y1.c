/***************************************************************************
 *             __________               __   ___.
 *   Open      \______   \ ____   ____ |  | _\_ |__   _______  ___
 *   Source     |       _//  _ \_/ ___\|  |/ /| __ \ /  _ \  \/  /
 *   Jukebox    |    |   (  <_> )  \___|    < | \_\ (  <_> > <  <
 *   Firmware   |____|_  /\____/ \___  >__|_ \|___  /\____/__/\_ \
 *                     \/            \/     \/    \/            \/
 *
 * Copyright (C) 2026 Nugget Y1
 * Rockbox glue for liby1 Bluetooth stack (y1_bt.c).
 ****************************************************************************/

#define RB_FILESYSTEM_OS
#include "autoconf.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "system.h"
#include "kernel.h"
#include "button.h"
#include "settings.h"
#include "sound.h"
#include "bt-y1.h"
#include "pcm-eac.h"

static volatile int pending_bt_abs_vol = -1;

void y1_bt_apply_pending_volume(void)
{
    int abs_vol = pending_bt_abs_vol;
    if (abs_vol < 0)
        return;
    pending_bt_abs_vol = -1;

    int min_v = sound_min(SOUND_VOLUME);
    int max_v = sound_max(SOUND_VOLUME);
    int vol = min_v + (abs_vol * (max_v - min_v) + 63) / 127;
    if (vol < min_v) vol = min_v;
    if (vol > max_v) vol = max_v;
    global_status.volume = vol;
    y1_audio_set_bt_vol_syncing(true);
    sound_set_volume(vol);
    y1_audio_set_bt_vol_syncing(false);
}

static void rb_bt_avrcp_volume_changed(uint8_t abs_vol)
{
    /* Defer sound_set_volume() to the Rockbox UI thread so bt_worker_thread
     * never touches Rockbox audio/mixer state concurrently. */
    pending_bt_abs_vol = (int)(abs_vol & 0x7F);
    sim_enter_irq_handler();
    button_queue_post(BUTTON_NONE, 0);
    sim_exit_irq_handler();
}

static void rb_bt_avrcp_passthrough(uint8_t op_id)
{
    int btn = 0;
    switch (op_id) {
        case 0x44: /* PLAY */
        case 0x46: /* PAUSE */
        case 0x45: /* STOP */
            btn = BUTTON_MULTIMEDIA_PLAYPAUSE;
            break;
        case 0x4B: /* FORWARD / NEXT */
            btn = BUTTON_MULTIMEDIA_NEXT;
            break;
        case 0x4C: /* BACKWARD / PREV */
            btn = BUTTON_MULTIMEDIA_PREV;
            break;
        case 0x41: /* VOLUME UP */
            btn = BUTTON_MULTIMEDIA_VOLUME_UP;
            break;
        case 0x42: /* VOLUME DOWN */
            btn = BUTTON_MULTIMEDIA_VOLUME_DOWN;
            break;
        default:
            break;
    }
    if (btn != 0) {
        sim_enter_irq_handler();
        button_queue_post(btn, 0);
        sim_exit_irq_handler();
    }
}

void y1_bt_rockbox_init(void)
{
    static const struct y1_bt_callbacks cbs = {
        .on_audio_connect = y1_bt_audio_connect_hook,
        .on_audio_disconnect = y1_bt_audio_disconnect_hook,
        .on_receiver_mode_changed = y1_audio_receiver_mode_set,
        .on_receiver_stream_state = y1_audio_receiver_set_active,
        .on_receiver_pcm = y1_audio_receiver_write,
        .on_avrcp_passthrough = rb_bt_avrcp_passthrough,
    };

    y1_bt_set_callbacks(&cbs);
    y1_bt_set_volume_callback(rb_bt_avrcp_volume_changed);
    y1_bt_set_receiver_auto_connect(global_settings.bt_receiver_auto_connect);
    y1_bt_set_enabled(global_settings.bt_enabled);
}
