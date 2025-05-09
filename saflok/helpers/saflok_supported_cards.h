#pragma once

#include <core/string.h>

#include <nfc/nfc.h>
#include <nfc/nfc_device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SaflokSupportedCards SaflokSupportedCards;

SaflokSupportedCards* saflok_supported_cards_alloc(void);

void saflok_supported_cards_free(SaflokSupportedCards* supportedCards);

void saflok_supported_cards_load_cache(SaflokSupportedCards* supportedCards);

bool saflok_supported_cards_read(SaflokSupportedCards* supportedCards, NfcDevice* device, Nfc* nfc);

bool saflok_supported_cards_parse(
    SaflokSupportedCards* supportedCards,
    NfcDevice* device,
    FuriString* parsed_data);

#ifdef __cplusplus
}
#endif
