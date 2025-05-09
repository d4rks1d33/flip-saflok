#pragma once

#include <furi/core/string.h>

#include <nfc/nfc.h>
#include <nfc/nfc_device.h>

#define SAFLOK_SUPPORTED_CARD_PLUGIN_APP_ID "SaflokSupportedCardPlugin"

#define SAFLOK_SUPPORTED_CARD_PLUGIN_API_VERSION 1

typedef bool (*SaflokSupportedCardPluginVerify)(Nfc* nfc);

typedef bool (*SaflokSupportedCardPluginRead)(Nfc* nfc, NfcDevice* device);

typedef bool (*SaflokSupportedCardPluginParse)(const NfcDevice* device, FuriString* parsed_data);

typedef struct {
    NfcProtocol protocol;
    SaflokSupportedCardPluginVerify verify;
    SaflokSupportedCardPluginRead read;
    SaflokSupportedCardPluginParse parse;
} SaflokSupportedCardsPlugin;
