#include "mf_plus.h"
#include "mf_plus_render.h"

#include <nfc/protocols/mf_plus/mf_plus_poller.h>

#include "saflok/saflok_app_i.h"

#include "../saflok_protocol_support_common.h"
#include "../saflok_protocol_support_gui_common.h"
#include "../iso14443_4a/iso14443_4a_i.h"

static void saflok_scene_info_on_enter_mf_plus(SaflokApp* app) {
    const NfcDevice* device = app->saflok_device;
    const MfPlusData* data = nfc_device_get_data(device, NfcProtocolMfPlus);

    FuriString* temp_str = furi_string_alloc();
    saflok_append_filename_string_when_present(app, temp_str);
    furi_string_cat_printf(
        temp_str, "\e#%s\n", nfc_device_get_name(device, NfcDeviceNameTypeFull));
    furi_string_replace(temp_str, "Mifare", "MIFARE");
    saflok_render_mf_plus_info(data, SaflokProtocolFormatTypeFull, temp_str);

    widget_add_text_scroll_element(
        app->widget, 0, 0, 128, 64, furi_string_get_cstr(temp_str));

    furi_string_free(temp_str);
}
static NfcCommand saflok_scene_read_poller_callback_mf_plus(NfcGenericEvent event, void* context) {
    furi_assert(context);
    furi_assert(event.protocol == NfcProtocolMfPlus);
    furi_assert(event.event_data);

    SaflokApp* app = context;
    const MfPlusPollerEvent* mf_plus_event = event.event_data;

    NfcCommand command = NfcCommandContinue;

    if(mf_plus_event->type == MfPlusPollerEventTypeReadSuccess) {
        nfc_device_set_data(
            app->saflok_device, NfcProtocolMfPlus, nfc_poller_get_data(app->poller));
        view_dispatcher_send_custom_event(app->view_dispatcher, SaflokCustomEventPollerSuccess);
        command = NfcCommandStop;
    } else if(mf_plus_event->type == MfPlusPollerEventTypeReadFailed) {
        command = NfcCommandReset;
    }

    return command;
}

static void saflok_scene_read_on_enter_mf_plus(SaflokApp* app) {
    nfc_poller_start(app->poller, saflok_scene_read_poller_callback_mf_plus, app);
}

static void saflok_scene_read_success_on_enter_mf_plus(SaflokApp* app) {
    const NfcDevice* device = app->saflok_device;
    const MfPlusData* data = nfc_device_get_data(device, NfcProtocolMfPlus);

    FuriString* temp_str = furi_string_alloc();
    furi_string_cat_printf(
        temp_str, "\e#%s\n", nfc_device_get_name(device, NfcDeviceNameTypeFull));
    furi_string_replace(temp_str, "Mifare", "MIFARE");
    saflok_render_mf_plus_info(data, SaflokProtocolFormatTypeShort, temp_str);

    widget_add_text_scroll_element(
        app->widget, 0, 0, 128, 52, furi_string_get_cstr(temp_str));

    furi_string_free(temp_str);
}

static void saflok_scene_emulate_on_enter_mf_plus(SaflokApp* app) {
    const Iso14443_4aData* iso14443_4a_data =
        nfc_device_get_data(app->saflok_device, NfcProtocolIso14443_4a);

    app->listener =
        nfc_listener_alloc(app->nfc, NfcProtocolIso14443_4a, iso14443_4a_data);
    nfc_listener_start(
        app->listener, saflok_scene_emulate_listener_callback_iso14443_4a, app);
}

const SaflokProtocolSupportBase saflok_protocol_support_mf_plus = {
    .features = SaflokProtocolFeatureEmulateUid,

    .scene_info =
        {
            .on_enter = saflok_scene_info_on_enter_mf_plus,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_more_info =
        {
            .on_enter = saflok_protocol_support_common_on_enter_empty,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_read =
        {
            .on_enter = saflok_scene_read_on_enter_mf_plus,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_read_menu =
        {
            .on_enter = saflok_protocol_support_common_on_enter_empty,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
    .scene_read_success =
        {
            .on_enter = saflok_scene_read_success_on_enter_mf_plus,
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
    .scene_emulate =
        {
            .on_enter = saflok_scene_emulate_on_enter_mf_plus,
            .on_event = saflok_protocol_support_common_on_event_empty,
        },
};
