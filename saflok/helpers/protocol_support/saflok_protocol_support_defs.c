#include "saflok_protocol_support_base.h"

#include <nfc/protocols/nfc_protocol.h>

#include "iso14443_3a/iso14443_3a.h"
#include "iso14443_3b/iso14443_3b.h"
#include "iso14443_4a/iso14443_4a.h"
#include "iso14443_4b/iso14443_4b.h"
#include "iso15693_3/iso15693_3.h"
#include "mf_classic/mf_classic.h"
#include "mf_plus/mf_plus.h"
#include "emv/emv.h"
#include "st25tb/st25tb.h"

const SaflokProtocolSupportBase* saflok_protocol_support[NfcProtocolNum] = {
    [NfcProtocolIso14443_3a] = &saflok_protocol_support_iso14443_3a,
    [NfcProtocolIso14443_3b] = &saflok_protocol_support_iso14443_3b,
    [NfcProtocolIso14443_4a] = &saflok_protocol_support_iso14443_4a,
    [NfcProtocolIso14443_4b] = &saflok_protocol_support_iso14443_4b,
    [NfcProtocolIso15693_3] = &saflok_protocol_support_iso15693_3,
    [NfcProtocolMfClassic] = &saflok_protocol_support_mf_classic,
    [NfcProtocolMfPlus] = &saflok_protocol_support_mf_plus,
    [NfcProtocolSt25tb] = &saflok_protocol_support_st25tb,
    [NfcProtocolEmv] = &saflok_protocol_support_emv,
};
