#include "../saflok_app_i.h"

#include "../helpers/protocol_support/saflok_protocol_support_gui_common.h"
#include "../helpers/protocol_support/emv/emv_render.h"

#undef TAG
#define TAG "SaflokSceneEmvTransactions"

void saflok_scene_emv_transactions_on_enter(void* context) {
    SaflokApp* app = context;
    
    FURI_LOG_D(TAG, "on_enter");

    Widget* widget = app->widget;
    const EmvData* data = nfc_device_get_data(app->saflok_device, NfcProtocolEmv);

    FuriString* temp_str = furi_string_alloc();
    saflok_render_emv_transactions(&data->emv_application, temp_str);

    widget_add_text_scroll_element(widget, 0, 0, 128, 52, furi_string_get_cstr(temp_str));

    furi_string_free(temp_str);

    view_dispatcher_switch_to_view(app->view_dispatcher, SaflokViewWidget);
}

bool saflok_scene_emv_transactions_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    
    FURI_LOG_D(TAG, "on_event");
    
    return false;
}

void saflok_scene_emv_transactions_on_exit(void* context) {
    SaflokApp* app = context;

    FURI_LOG_D(TAG, "on_exit");
    
    widget_reset(app->widget);
}
