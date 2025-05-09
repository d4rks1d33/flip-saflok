#include "saflok_supported_cards.h"
#include "../api/saflok_app_api_interface.h"

#include "../plugins/supported_cards/saflok_supported_card_plugin.h"

#include <flipper_application/flipper_application.h>
#include <flipper_application/plugins/plugin_manager.h>
#include <flipper_application/plugins/composite_resolver.h>
#include <loader/firmware_api/firmware_api.h>

#include <furi.h>
#include <path.h>
#include <m-array.h>

#define TAG "SaflokSupportedCards"

#define SAFLOK_SUPPORTED_CARDS_PLUGINS_PATH  APP_DATA_PATH("plugins")
#define SAFLOK_SUPPORTED_CARDS_PLUGIN_SUFFIX "_parser.fal"

typedef enum {
    SaflokSupportedCardsPluginFeatureHasVerify = (1U << 0),
    SaflokSupportedCardsPluginFeatureHasRead = (1U << 1),
    SaflokSupportedCardsPluginFeatureHasParse = (1U << 2),
} SaflokSupportedCardsPluginFeature;

typedef struct {
    FuriString* name;
    NfcProtocol protocol;
    SaflokSupportedCardsPluginFeature feature;
} SaflokSupportedCardsPluginCache;

ARRAY_DEF(SaflokSupportedCardsPluginCache, SaflokSupportedCardsPluginCache, M_POD_OPLIST);

typedef enum {
    SaflokSupportedCardsLoadStateIdle,
    SaflokSupportedCardsLoadStateInProgress,
    SaflokSupportedCardsLoadStateSuccess,
    SaflokSupportedCardsLoadStateFail,
} SaflokSupportedCardsLoadState;

typedef struct {
    Storage* storage;
    File* directory;
    char file_name[256];
    FlipperApplication* app;
} SaflokSupportedCardsLoadContext;

struct SaflokSupportedCards {
    CompositeApiResolver* api_resolver;
    SaflokSupportedCardsPluginCache_t plugins_cache_arr;
    SaflokSupportedCardsLoadState load_state;
    SaflokSupportedCardsLoadContext* load_context;
};

SaflokSupportedCards* saflok_supported_cards_alloc(void) {
    SaflokSupportedCards* supportedCards = malloc(sizeof(SaflokSupportedCards));

    supportedCards->api_resolver = composite_api_resolver_alloc();
    composite_api_resolver_add(supportedCards->api_resolver, firmware_api_interface);
    composite_api_resolver_add(supportedCards->api_resolver, saflok_application_api_interface);

    SaflokSupportedCardsPluginCache_init(supportedCards->plugins_cache_arr);

    return supportedCards;
}

void saflok_supported_cards_free(SaflokSupportedCards* supportedCards) {
    furi_assert(supportedCards);

    SaflokSupportedCardsPluginCache_it_t iter;
    for(SaflokSupportedCardsPluginCache_it(iter, supportedCards->plugins_cache_arr);
        !SaflokSupportedCardsPluginCache_end_p(iter);
        SaflokSupportedCardsPluginCache_next(iter)) {
        SaflokSupportedCardsPluginCache* plugin_cache = SaflokSupportedCardsPluginCache_ref(iter);
        furi_string_free(plugin_cache->name);
    }
    SaflokSupportedCardsPluginCache_clear(supportedCards->plugins_cache_arr);

    composite_api_resolver_free(supportedCards->api_resolver);
    free(supportedCards);
}

static SaflokSupportedCardsLoadContext* saflok_supported_cards_load_context_alloc(void) {
    SaflokSupportedCardsLoadContext* loadContext = malloc(sizeof(SaflokSupportedCardsLoadContext));

    loadContext->storage = furi_record_open(RECORD_STORAGE);
    loadContext->directory = storage_file_alloc(loadContext->storage);

    if(!storage_dir_open(loadContext->directory, SAFLOK_SUPPORTED_CARDS_PLUGINS_PATH)) {
        FURI_LOG_D(TAG, "Failed to open directory: %s", SAFLOK_SUPPORTED_CARDS_PLUGINS_PATH);
    }

    return loadContext;
}

static void saflok_supported_cards_load_context_free(SaflokSupportedCardsLoadContext* loadContext) {
    if(loadContext->app) {
        flipper_application_free(loadContext->app);
    }

    storage_dir_close(loadContext->directory);
    storage_file_free(loadContext->directory);

    furi_record_close(RECORD_STORAGE);
    free(loadContext);
}

static const SaflokSupportedCardsPlugin* saflok_supported_cards_get_plugin(
    SaflokSupportedCardsLoadContext* loadContext,
    const char* name,
    const ElfApiInterface* api_interface) {
    furi_assert(loadContext);
    furi_assert(name);

    const SaflokSupportedCardsPlugin* plugin = NULL;
    FuriString* plugin_path = furi_string_alloc_printf(
        "%s/%s%s", SAFLOK_SUPPORTED_CARDS_PLUGINS_PATH, name, SAFLOK_SUPPORTED_CARDS_PLUGIN_SUFFIX);
    do {
        if(loadContext->app) flipper_application_free(loadContext->app);
        loadContext->app = flipper_application_alloc(loadContext->storage, api_interface);

        if(flipper_application_preload(loadContext->app, furi_string_get_cstr(plugin_path)) !=
           FlipperApplicationPreloadStatusSuccess)
            break;
        if(!flipper_application_is_plugin(loadContext->app)) break;
        if(flipper_application_map_to_memory(loadContext->app) != FlipperApplicationLoadStatusSuccess)
            break;
        const FlipperAppPluginDescriptor* descriptor =
            flipper_application_plugin_get_descriptor(loadContext->app);

        if(descriptor == NULL) break;

        if(strcmp(descriptor->appid, SAFLOK_SUPPORTED_CARD_PLUGIN_APP_ID) != 0) break;
        if(descriptor->ep_api_version != SAFLOK_SUPPORTED_CARD_PLUGIN_API_VERSION) break;

        plugin = descriptor->entry_point;
    } while(false);
    furi_string_free(plugin_path);

    return plugin;
}

static const SaflokSupportedCardsPlugin* saflok_supported_cards_get_next_plugin(
    SaflokSupportedCardsLoadContext* loadContext,
    const ElfApiInterface* api_interface) {
    const SaflokSupportedCardsPlugin* plugin = NULL;

    do {
        if(!storage_file_is_open(loadContext->directory)) break;
        if(!storage_dir_read(
               loadContext->directory, NULL, loadContext->file_name, sizeof(loadContext->file_name)))
            break;

        const size_t suffix_len = strlen(SAFLOK_SUPPORTED_CARDS_PLUGIN_SUFFIX);
        const size_t file_name_len = strlen(loadContext->file_name);
        if(file_name_len <= suffix_len) break;

        size_t suffix_start_pos = file_name_len - suffix_len;
        if(memcmp(
               &loadContext->file_name[suffix_start_pos],
               SAFLOK_SUPPORTED_CARDS_PLUGIN_SUFFIX,
               suffix_len) != 0)
            break;

        loadContext->file_name[suffix_start_pos] = '\0';

        plugin = saflok_supported_cards_get_plugin(loadContext, loadContext->file_name, api_interface);
    } while(plugin == NULL);

    return plugin;
}

void saflok_supported_cards_load_cache(SaflokSupportedCards* supportedCards) {
    furi_assert(supportedCards);

    do {
        if((supportedCards->load_state == SaflokSupportedCardsLoadStateSuccess) ||
           (supportedCards->load_state == SaflokSupportedCardsLoadStateFail))
            break;

        supportedCards->load_context = saflok_supported_cards_load_context_alloc();

        while(true) {
            const ElfApiInterface* api_interface =
                composite_api_resolver_get(supportedCards->api_resolver);
            const SaflokSupportedCardsPlugin* plugin =
                saflok_supported_cards_get_next_plugin(supportedCards->load_context, api_interface);
            if(plugin == NULL) break;

            SaflokSupportedCardsPluginCache plugin_cache = {};
            plugin_cache.name = furi_string_alloc_set(supportedCards->load_context->file_name);
            plugin_cache.protocol = plugin->protocol;
            if(plugin->verify) {
                plugin_cache.feature |= SaflokSupportedCardsPluginFeatureHasVerify;
            }
            if(plugin->read) {
                plugin_cache.feature |= SaflokSupportedCardsPluginFeatureHasRead;
            }
            if(plugin->parse) {
                plugin_cache.feature |= SaflokSupportedCardsPluginFeatureHasParse;
            }
            SaflokSupportedCardsPluginCache_push_back(supportedCards->plugins_cache_arr, plugin_cache);
        }

        saflok_supported_cards_load_context_free(supportedCards->load_context);

        size_t plugins_loaded = SaflokSupportedCardsPluginCache_size(supportedCards->plugins_cache_arr);
        if(plugins_loaded == 0) {
            FURI_LOG_D(TAG, "Plugins not found");
            supportedCards->load_state = SaflokSupportedCardsLoadStateFail;
        } else {
            FURI_LOG_D(TAG, "Loaded %zu plugins", plugins_loaded);
            supportedCards->load_state = SaflokSupportedCardsLoadStateSuccess;
        }

    } while(false);
}

bool saflok_supported_cards_read(SaflokSupportedCards* supportedCards, NfcDevice* device, Nfc* nfc) {
    furi_assert(supportedCards);
    furi_assert(device);
    furi_assert(nfc);

    bool card_read = false;
    NfcProtocol protocol = nfc_device_get_protocol(device);

    do {
        if(supportedCards->load_state != SaflokSupportedCardsLoadStateSuccess) break;

        supportedCards->load_context = saflok_supported_cards_load_context_alloc();

        SaflokSupportedCardsPluginCache_it_t iter;
        for(SaflokSupportedCardsPluginCache_it(iter, supportedCards->plugins_cache_arr);
            !SaflokSupportedCardsPluginCache_end_p(iter);
            SaflokSupportedCardsPluginCache_next(iter)) {
            SaflokSupportedCardsPluginCache* plugin_cache = SaflokSupportedCardsPluginCache_ref(iter);
            if(plugin_cache->protocol != protocol) continue;
            if((plugin_cache->feature & SaflokSupportedCardsPluginFeatureHasRead) == 0) continue;

            const ElfApiInterface* api_interface =
                composite_api_resolver_get(supportedCards->api_resolver);
            const SaflokSupportedCardsPlugin* plugin = saflok_supported_cards_get_plugin(
                supportedCards->load_context, furi_string_get_cstr(plugin_cache->name), api_interface);
            if(plugin == NULL) continue;

            if(plugin->verify) {
                if(!plugin->verify(nfc)) continue;
            }

            if(plugin->read) {
                if(plugin->read(nfc, device)) {
                    card_read = true;
                    break;
                }
            }
        }

        saflok_supported_cards_load_context_free(supportedCards->load_context);
    } while(false);

    return card_read;
}

bool saflok_supported_cards_parse(
    SaflokSupportedCards* supportedCards,
    NfcDevice* device,
    FuriString* parsed_data) {
    furi_assert(supportedCards);
    furi_assert(device);
    furi_assert(parsed_data);

    bool card_parsed = false;
    NfcProtocol protocol = nfc_device_get_protocol(device);

    do {
        if(supportedCards->load_state != SaflokSupportedCardsLoadStateSuccess) break;

        supportedCards->load_context = saflok_supported_cards_load_context_alloc();

        SaflokSupportedCardsPluginCache_it_t iter;
        for(SaflokSupportedCardsPluginCache_it(iter, supportedCards->plugins_cache_arr);
            !SaflokSupportedCardsPluginCache_end_p(iter);
            SaflokSupportedCardsPluginCache_next(iter)) {
            SaflokSupportedCardsPluginCache* plugin_cache = SaflokSupportedCardsPluginCache_ref(iter);
            if(plugin_cache->protocol != protocol) continue;
            if((plugin_cache->feature & SaflokSupportedCardsPluginFeatureHasParse) == 0) continue;

            const ElfApiInterface* api_interface =
                composite_api_resolver_get(supportedCards->api_resolver);
            const SaflokSupportedCardsPlugin* plugin = saflok_supported_cards_get_plugin(
                supportedCards->load_context, furi_string_get_cstr(plugin_cache->name), api_interface);
            if(plugin == NULL) continue;

            if(plugin->parse) {
                if(plugin->parse(device, parsed_data)) {
                    card_parsed = true;
                    break;
                }
            }
        }

        saflok_supported_cards_load_context_free(supportedCards->load_context);
    } while(false);

    return card_parsed;
}
