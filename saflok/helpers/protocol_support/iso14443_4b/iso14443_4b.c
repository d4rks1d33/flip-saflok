#include "iso14443_4b.h"
#include "iso14443_4b_render.h"

#include <nfc/protocols/iso14443_4b/iso14443_4b_poller.h>

#include "saflok/saflok_app_i.h"

#include "../saflok_protocol_support_common.h"
#include "../saflok_protocol_support_gui_common.h"
#include "../iso14443_3b/iso14443_3b_i.h"

static void saflok_scene_info_on_enter_iso14443_4b(SaflokApp* app) {
    const NfcDevice* device = app->saflok_device;
    const Iso14443_4bData* data = nfc_device_get_data(device, NfcProtocolIso14443_4b);

    FuriString* temp_str = furi_string_alloc();
    saflok_append_filename_string_when_present(app, temp_str);
    furi_string_cat_printf(
        temp_str, "\e#%s\n", nfc_device_get_name(device, NfcDeviceNameTypeFull));
    saflok_render_iso14443_4b_info(data, SaflokProtocolFormatTypeFull, temp_str);

    widget_add_text_scroll_element(
        app->widget, 0, 0, 128, 64, furi_string_get_cstr(temp_str));

    furi_string_free(temp_str);
}

static NfcCommand
    saflok_scene_read_poller_callback_iso14443_4b(NfcGenericEvent event, void* context) {
    furi_assert(event.protocol == NfcProtocolIso14443_4b);

    SaflokApp* app = context;
    const Iso14443_4bPollerEvent* iso14443_4b_event = event.event_data;

    if(iso14443_4b_event->type == Iso14443_4bPollerEventTypeReady) {
        nfc_device_set_data(
            app->saflok_device, NfcProtocolIso14443_4b, nfc_poller_get_data(app->poller));
        view_dispatcher_send_custom_event(app->view_dispatcher, SaflokCustomEventPollerSuccess);
        return NfcCommandStop;
    }

    return NfcCommandContinue;
}

static void saflok_scene_read_on_enter_iso14443_4b(SaflokApp* app) {
    nfc_poller_start(app->poller, saflok_scene_read_poller_callback_iso14443_4b, app);
}

static void saflok_scene_read_success_on_enter_iso14443_4b(SaflokApp* app) {
    const NfcDevice* device = app->saflok_device;
    const Iso14443_4bData* data = nfc_device_get_data(device, NfcProtocolIso14443_4b);

    FuriString* temp_str = furi_string_alloc();
    furi_string_cat_printf(
        temp_str, "\e#%s\n", nfc_device_get_name(device, NfcDeviceNameTypeFull));
    saflok_render_iso14443_4b_info(data, SaflokProtocolFormatTypeShort, temp_str);

    widget_add_text_scroll_element(
        app->widget, 0, 0, 128, 52, furi_string_get_cstr(temp_str));

    furi_string_free(temp_str);
}

static void saflok_scene_saved_menu_on_enter_iso14443_4b(SaflokApp* app) {
    UNUSED(app);
}

static bool saflok_scene_read_menu_on_event_iso14443_4b(SaflokApp* app, SceneManagerEvent event) {
    if(event.type == SceneManagerEventTypeCustom && event.event == SubmenuIndexCommonEmulate) {
        scene_manager_next_scene(app->scene_manager, SaflokSceneEmulate);
        return true;
    }

    return false;
}

static bool saflok_scene_saved_menu_on_event_iso14443_4b(SaflokApp* app, SceneManagerEvent event) {
    return saflok_scene_saved_menu_on_event_iso14443_3b_common(app, event);
}

const SaflokProtocolSupportBase saflok_protocol_support_iso14443_4b = {
    .features = SaflokProtocolFeatureNone,

    .scene_info =
        {
            .on_enter = saflok_scene_info_on_enter_iso14443_4b,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_read =
        {
            .on_enter = saflok_scene_read_on_enter_iso14443_4b,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_read_menu =
        {
            .on_enter = saflok_protocol_support_common_on_enter_empty,
            .on_event = saflok_scene_read_menu_on_event_iso14443_4b,
        },
    .scene_read_success =
        {
            .on_enter = saflok_scene_read_success_on_enter_iso14443_4b,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_saved_menu =
        {
            .on_enter = saflok_scene_saved_menu_on_enter_iso14443_4b,
            .on_event = saflok_scene_saved_menu_on_event_iso14443_4b,
        },
    .scene_save_name =
        {
            .on_enter = saflok_protocol_support_common_on_enter_empty,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_emulate =
        {
            .on_enter = saflok_protocol_support_common_on_enter_empty,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
};
