#include "emv.h"
#include "emv_render.h"

#include <nfc/protocols/emv/emv_poller.h>

#include "saflok/saflok_app_i.h"

#include "../saflok_protocol_support_common.h"
#include "../saflok_protocol_support_gui_common.h"
#include "../iso14443_4a/iso14443_4a_i.h"

enum {
    SubmenuIndexTransactions = SubmenuIndexCommonMax,
};

static void saflok_scene_info_on_enter_emv(SaflokApp* app) {
    const NfcDevice* device = app->saflok_device;
    const EmvData* data = nfc_device_get_data(device, NfcProtocolEmv);

    FuriString* temp_str = furi_string_alloc();
    saflok_render_emv_info(data, SaflokProtocolFormatTypeFull, temp_str);

    widget_add_text_scroll_element(
        app->widget, 0, 0, 128, 52, furi_string_get_cstr(temp_str));

    furi_string_free(temp_str);
}

static NfcCommand saflok_scene_read_poller_callback_emv(NfcGenericEvent event, void* context) {
    furi_assert(event.protocol == NfcProtocolEmv);

    SaflokApp* app = context;
    const EmvPollerEvent* emv_event = event.event_data;

    if(emv_event->type == EmvPollerEventTypeReadSuccess) {
        nfc_device_set_data(
            app->saflok_device, NfcProtocolEmv, nfc_poller_get_data(app->poller));
        view_dispatcher_send_custom_event(app->view_dispatcher, SaflokCustomEventPollerSuccess);
        return NfcCommandStop;
    }

    return NfcCommandContinue;
}

static void saflok_scene_read_on_enter_emv(SaflokApp* app) {
    nfc_poller_start(app->poller, saflok_scene_read_poller_callback_emv, app);
}

static void saflok_scene_read_menu_on_enter_emv(SaflokApp* app) {
    Submenu* submenu = app->submenu;
    const EmvData* data = nfc_device_get_data(app->saflok_device, NfcProtocolEmv);

    if(data->emv_application.active_tr > 0) {
        submenu_add_item(
            submenu,
            "Transactions",
            SubmenuIndexTransactions,
            saflok_protocol_support_common_submenu_callback,
            app);
    }
}

static void saflok_scene_read_success_on_enter_emv(SaflokApp* app) {
    const NfcDevice* device = app->saflok_device;
    const EmvData* data = nfc_device_get_data(device, NfcProtocolEmv);

    FuriString* temp_str = furi_string_alloc();
    saflok_render_emv_info(data, SaflokProtocolFormatTypeShort, temp_str);

    widget_add_text_scroll_element(
        app->widget, 0, 0, 128, 52, furi_string_get_cstr(temp_str));

    furi_string_free(temp_str);
}

static bool saflok_scene_read_menu_on_event_emv(SaflokApp* app, SceneManagerEvent event) {
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom) {
        if(event.event == SubmenuIndexTransactions) {
            scene_manager_next_scene(app->scene_manager, SaflokSceneEmvTransactions);
            consumed = true;
        }
    }

    return consumed;
}

const SaflokProtocolSupportBase saflok_protocol_support_emv = {
    .features = SaflokProtocolFeatureNone,

    .scene_info =
        {
            .on_enter = saflok_scene_info_on_enter_emv,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_more_info =
        {
            .on_enter = saflok_protocol_support_common_on_enter_empty,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_read =
        {
            .on_enter = saflok_scene_read_on_enter_emv,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_read_menu =
        {
            .on_enter = saflok_scene_read_menu_on_enter_emv,
            .on_event = saflok_scene_read_menu_on_event_emv,
        },
    .scene_read_success =
        {
            .on_enter = saflok_scene_read_success_on_enter_emv,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_saved_menu =
        {
            .on_enter = saflok_protocol_support_common_on_enter_empty,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_save_name =
        {
            .on_enter = saflok_protocol_support_common_on_enter_empty,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
};
