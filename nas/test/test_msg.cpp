/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */
#include "AuthenticationResponse.hpp"
#include "EapMessage.hpp"
#include "AuthenticationFailure.hpp"
#include "IdentityResponse.hpp"
#include "_5gsMobileIdentity.hpp"
#include "RegistrationAccept.hpp"
#include "RegistrationComplete.hpp"
#include "RegistrationRequest.hpp"
#include "SecurityModeComplete.hpp"
#include "ServiceRequest.hpp"
#include "NssrgInformation.hpp"
#include "NsagInformation.hpp"
#include "PriorityIndicator.hpp"
#include "PduSessionAuthenticationCommand.hpp"
#include "PduSessionAuthenticationComplete.hpp"
#include "PduSessionAuthenticationResult.hpp"
#include "PduSessionModificationCommand.hpp"
#include "PduSessionModificationCommandReject.hpp"
#include "PduSessionModificationComplete.hpp"
#include "PduSessionModificationReject.hpp"
#include "PduSessionReleaseCommand.hpp"
#include "PduSessionReleaseComplete.hpp"
#include "PduSessionReleaseReject.hpp"
#include "PduSessionReleaseRequest.hpp"
#include "IeConst.hpp"
#include "endian.h"

#include <gtest/gtest.h>
#include "logger_base.hpp"

#include <algorithm>
#include <array>
#include <cstring>
// ---------------------------------------------------------------------------
class NasLoggerEnvironment : public ::testing::Environment {
 public:
  void SetUp() override {
    static oai::logger::logger_common s_logger(
        "NasTest", /*stdout=*/false,
        /*rotfile=*/false);
  }
};

// Registers the environment globally; gtest calls SetUp() before test suite.
static const ::testing::Environment* const kNasLogEnv =
    ::testing::AddGlobalTestEnvironment(new NasLoggerEnvironment);

#include <string>

using ::testing::Test;

TEST(TestSuiteNasMsg, positiveTestingRegistrationRequestSuci) {
  /* Non - Access - Stratum 5GS(NAS)PDU
      Plain NAS 5GS Message
          Extended protocol discriminator: 5G mobility management messages (126)
          0000 .... = Spare Half Octet: 0
          .... 0000 = Security header type: Plain NAS message, not security
     protected (0) Message type: Registration request (0x41) 5GS registration
     type
              .... 1... = Follow-On Request bit (FOR): Follow-on request pending
              .... .001 = 5GS registration type: initial registration (1)
          NAS key set identifier
              0... .... = Type of security context flag (TSC): Native security
     context (for KSIAMF) .001 .... = NAS key set identifier: 1 5GS mobile
     identity Length: 13 0... .... = Spare: 0 .000 .... = SUPI format: IMSI (0)
              .... 0... = Spare: 0
              .... .001 = Type of identity: SUCI (1)
              Mobile Country Code (MCC): Unknown (1)
              Mobile Network Code (MNC): Unknown (01)
              Routing indicator: 0000
              .... 0000 = Protection scheme Id: NULL scheme (0)
              Home network public key identifier: 0
              MSIN: 0000000100
          UE security capability
              Element ID: 0x2e
              Length: 8
              1... .... = 5G-EA0: Supported
              .0.. .... = 128-5G-EA1: Not supported
              ..0. .... = 128-5G-EA2: Not supported
              ...0 .... = 128-5G-EA3: Not supported
              .... 0... = 5G-EA4: Not supported
              .... .0.. = 5G-EA5: Not supported
              .... ..0. = 5G-EA6: Not supported
              .... ...0 = 5G-EA7: Not supported
              0... .... = 5G-IA0: Not #include "RegistrationRequest.hppSupported
              ...0 .... = 128-5G-IA3: Not supported
              .... 0... = 5G-IA4: Not supported
              .... .0.. = 5G-IA5: Not supported
              .... ..0. = 5G-IA6: Not supported
              .... ...0 = 5G-IA7: Not supported
              0... .... = EEA0: Not supported
              .0.. .... = 128-EEA1: Not supported
              ..0. .... = 128-EEA2: Not supported
              ...0 .... = 128-EEA3: Not supported
              .... 0... = EEA4: Not supported
              .... .0.. = EEA5: Not supported
              .... ..0. = EEA6: Not supported
              .... ...0 = EEA7: Not supported
              0... .... = EIA0: Not supported
              .0.. .... = 128-EIA1: Not supported
              ..0. .... = 128-EIA2: Not supported
              ...0 .... = 128-EIA3: Not supported
              .... 0... = EIA4: Not supported
              .... .0.. = EIA5: Not supported
              .... ..0. = EIA6: Not supported
              .... ...0 = EIA7: Not supported */
  uint8_t packet_bytes[] = {0x7e, 0x00, 0x41, 0x19, 0x00, 0x0d, 0x01, 0x02,
                            0xf8, 0x29, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x11, 0x2e, 0x08, 0x80, 0x20, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00};

  oai::nas::RegistrationRequest rr = {};
  int decode_result = rr.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));

  // TODO Decide if necessary to test this for all unit tests
  // (may be usefull if common nas used for UE)
  // std::vector<uint8_t> msg_encoded_bin(sizeof(packet_bytes));
  // int encode_result = rr.Encode(msg_encoded_bin.data(),
  // msg_encoded_bin.size()); EXPECT_EQ(encode_result, msg_encoded_bin.size());
}

TEST(TestSuiteNasMsg, positiveTestingRegistrationRequestSuci2) {
  /*
    Plain NAS 5GS Message
        Extended protocol discriminator: 5G mobility management messages (126)
        0000 .... = Spare Half Octet: 0
        .... 0000 = Security header type: Plain NAS message, not security
    protected (0) Message type: Registration request (0x41) 5GS registration
    type
            .... 1... = Follow-On Request bit (FOR): Follow-on request pending
            .... .001 = 5GS registration type: initial registration (1)
        NAS key set identifier
            0... .... = Type of security context flag (TSC): Native security
    context (for KSIAMF) .111 .... = NAS key set identifier: 7 5GS mobile
    identity Length: 57 0... .... = Spare: 0 .000 .... = SUPI format: IMSI (0)
            .... 0... = Spare: 0
            .... .001 = Type of identity: SUCI (1)
            Mobile Country Code (MCC): Italy (222)
            Mobile Network Code (MNC): Unknown (456)
            Routing indicator: 0
            .... 0001 = Protection scheme Id: ECIES scheme profile A (1)
            Home network public key identifier: 5
            Scheme output:
    25b6b6df89af58b0e70787fe5277a6317c2cc47d764a81aa3eccbea37bd05740aee0d554…
                ECC ephemeral public key:
    25b6b6df89af58b0e70787fe5277a6317c2cc47d764a81aa3eccbea37bd05740 Ciphertext:
    aee0d55470bff47c08 MAC tag: 0xe31df9b855991248 UE security capability
            Element ID: 0x2e
            Length: 2
            1... .... = 5G-EA0: Supported
            .1.. .... = 128-5G-EA1: Supported
            ..1. .... = 128-5G-EA2: Supported
            ...1 .... = 128-5G-EA3: Supported
            .... 0... = 5G-EA4: Not supported
            .... .0.. = 5G-EA5: Not supported
            .... ..0. = 5G-EA6: Not supported
            .... ...0 = 5G-EA7: Not supported
            1... .... = 5G-IA0: Supported
            .1.. .... = 128-5G-IA1: Supported
            ..1. .... = 128-5G-IA2: Supported
            ...1 .... = 128-5G-IA3: Supported
            .... 0... = 5G-IA4: Not supported
            .... .0.. = 5G-IA5: Not supported
            .... ..0. = 5G-IA6: Not supported
            .... ...0 = 5G-IA7: Not supported
 */
  uint8_t packet_bytes[] = {
      0x7e, 0x00, 0x41, 0x79, 0x00, 0x39, 0x01, 0x22, 0x62, 0x54, 0xf0, 0xff,
      0x01, 0x05, 0x25, 0xb6, 0xb6, 0xdf, 0x89, 0xaf, 0x58, 0xb0, 0xe7, 0x07,
      0x87, 0xfe, 0x52, 0x77, 0xa6, 0x31, 0x7c, 0x2c, 0xc4, 0x7d, 0x76, 0x4a,
      0x81, 0xaa, 0x3e, 0xcc, 0xbe, 0xa3, 0x7b, 0xd0, 0x57, 0x40, 0xae, 0xe0,
      0xd5, 0x54, 0x70, 0xbf, 0xf4, 0x7c, 0x08, 0xe3, 0x1d, 0xf9, 0xb8, 0x55,
      0x99, 0x12, 0x48, 0x2e, 0x02, 0xf0, 0xf0};

  oai::nas::RegistrationRequest rr = {};
  int decode_result = rr.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingRegistrationRequestSuciNullScheme) {
  /*
    Plain NAS 5GS Message
        Extended protocol discriminator: 5G mobility management messages (126)
        0000 .... = Spare Half Octet: 0
        .... 0000 = Security header type: Plain NAS message, not security
    protected (0) Message type: Registration request (0x41) 5GS registration
    type
            .... 1... = Follow-On Request bit (FOR): Follow-on request pending
            .... .001 = 5GS registration type: initial registration (1)
        NAS key set identifier
            0... .... = Type of security context flag (TSC): Native security
    context (for KSIAMF) .111 .... = NAS key set identifier: 7 5GS mobile
    identity Length: 13 0... .... = Spare: 0 .000 .... = SUPI format: IMSI (0)
            .... 0... = Spare: 0
            .... .001 = Type of identity: SUCI (1)
            Mobile Country Code (MCC): Italy (222)
            Mobile Network Code (MNC): Unknown (456)
            Routing indicator: 0000
            .... 0000 = Protection scheme Id: NULL scheme (0)
            Home network public key identifier: 0
            MSIN: 0000000010
        UE security capability
            Element ID: 0x2e
            Length: 8
            1... .... = 5G-EA0: Supported
            .0.. .... = 128-5G-EA1: Not supported
            ..0. .... = 128-5G-EA2: Not supported
            ...0 .... = 128-5G-EA3: Not supported
            .... 0... = 5G-EA4: Not supported
            .... .0.. = 5G-EA5: Not supported
            .... ..0. = 5G-EA6: Not supported
            .... ...0 = 5G-EA7: Not supported
            0... .... = 5G-IA0: Not supported
            .0.. .... = 128-5G-IA1: Not supported
            ..1. .... = 128-5G-IA2: Supported
            ...0 .... = 128-5G-IA3: Not supported
            .... 0... = 5G-IA4: Not supported
            .... .0.. = 5G-IA5: Not supported
            .... ..0. = 5G-IA6: Not supported
            .... ...0 = 5G-IA7: Not supported
            0... .... = EEA0: Not supported
            .0.. .... = 128-EEA1: Not supported
            ..0. .... = 128-EEA2: Not supported
            ...0 .... = 128-EEA3: Not supported
            .... 0... = EEA4: Not supported
            .... .0.. = EEA5: Not supported
            .... ..0. = EEA6: Not supported
            .... ...0 = EEA7: Not supported
            0... .... = EIA0: Not supported
            .0.. .... = 128-EIA1: Not supported
            ..0. .... = 128-EIA2: Not supported
            ...0 .... = 128-EIA3: Not supported
            .... 0... = EIA4: Not supported
            .... .0.. = EIA5: Not supported
            .... ..0. = EIA6: Not supported
            .... ...0 = EIA7: Not supported
 */
  uint8_t packet_bytes[] = {0x7e, 0x00, 0x41, 0x79, 0x00, 0x0d, 0x01, 0x22,
                            0x62, 0x54, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x01, 0x2e, 0x08, 0x80, 0x20, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00};

  oai::nas::RegistrationRequest rr = {};
  int decode_result = rr.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingRegistrationRequestPlmnMismatch) {
  /*
    Plain NAS 5GS Message
        Extended protocol discriminator: 5G mobility management messages (126)
        0000 .... = Spare Half Octet: 0
        .... 0000 = Security header type: Plain NAS message, not security
    protected (0) Message type: Registration request (0x41) 5GS registration
    type
            .... 1... = Follow-On Request bit (FOR): Follow-on request pending
            .... .001 = 5GS registration type: initial registration (1)
        NAS key set identifier
            0... .... = Type of security context flag (TSC): Native security
    context (for KSIAMF) .111 .... = NAS key set identifier: 7 5GS mobile
    identity Length: 13 0... .... = Spare: 0 .000 .... = SUPI format: IMSI (0)
            .... 0... = Spare: 0
            .... .001 = Type of identity: SUCI (1)
            Mobile Country Code (MCC): Unknown (1)
            Mobile Network Code (MNC): Unknown (019)
            Routing indicator: 0
            .... 0000 = Protection scheme Id: NULL scheme (0)
            Home network public key identifier: 0
            MSIN: 976545664
        UE security capability
            Element ID: 0x2e
            Length: 2
            1... .... = 5G-EA0: Supported
            .1.. .... = 128-5G-EA1: Supported
            ..1. .... = 128-5G-EA2: Supported
            ...1 .... = 128-5G-EA3: Supported
            .... 0... = 5G-EA4: Not supported
            .... .0.. = 5G-EA5: Not supported
            .... ..0. = 5G-EA6: Not supported
            .... ...0 = 5G-EA7: Not supported
            1... .... = 5G-IA0: Supported
            .1.. .... = 128-5G-IA1: Supported
            ..1. .... = 128-5G-IA2: Supported
            ...1 .... = 128-5G-IA3: Supported
            .... 0... = 5G-IA4: Not supported
            .... .0.. = 5G-IA5: Not supported
            .... ..0. = 5G-IA6: Not supported
            .... ...0 = 5G-IA7: Not supported
 */
  uint8_t packet_bytes[] = {0x7e, 0x00, 0x41, 0x79, 0x00, 0x0d, 0x01, 0x00,
                            0x91, 0x10, 0xf0, 0xff, 0x00, 0x00, 0x79, 0x56,
                            0x54, 0x66, 0xf4, 0x2e, 0x02, 0xf0, 0xf0};

  oai::nas::RegistrationRequest rr = {};
  int decode_result = rr.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingRegistrationRequestGuti) {
  /*
  // TODO security header
  Plain NAS 5GS Message
    Extended protocol discriminator: 5G mobility management messages (126)
    0000 .... = Spare Half Octet: 0
    .... 0000 = Security header type: Plain NAS message, not security protected
  (0) Message type: Registration request (0x41) 5GS registration type
        .... 1... = Follow-On Request bit (FOR): Follow-on request pending
        .... .001 = 5GS registration type: initial registration (1)
    NAS key set identifier
        0... .... = Type of security context flag (TSC): Native security context
  (for KSIAMF) .000 .... = NAS key set identifier: 0 5GS mobile identity Length:
  11 1... .... = Spare: 1 .1.. .... = Spare: 1
        ..1. .... = Spare: 1
        ...1 .... = Spare: 1
        .... 0... = Spare: 0
        .... .010 = Type of identity: 5G-GUTI (2)
        Mobile Country Code (MCC): Italy (222)
        Mobile Network Code (MNC): Unknown (456)
        AMF Region ID: 1
        0000 0000 01.. .... = AMF Set ID: 1
        ..00 0000 = AMF Pointer: 0
        5G-TMSI: 309346679 (0x12704177)
    5GMM capability
        Element ID: 0x10
        Length: 1
        0... .... = Service gap control (SGC): Not supported
        .0.. .... = IP header compression for control plane CIoT 5GS
  optimization (5G-IPHC-CP CIoT): Not supported
        ..0. .... = N3 data transfer (N3 data): Not supported
        ...0 .... = Control plane CIoT 5GS optimization (5G-CP CIoT): Not
  supported
        .... 0... = Restriction on use of enhanced coverage support
  (RestrictEC): Not supported
        .... .0.. = LTE Positioning Protocol (LPP) capability: Not supported
        .... ..1. = ATTACH REQUEST message containing PDN CONNECTIVITY REQUEST
  message for handover support (HO attach): Supported
        .... ...1 = EPC NAS supported (S1 mode): Supported
    UE security capability
        Element ID: 0x2e
        Length: 4
        1... .... = 5G-EA0: Supported
        .0.. .... = 128-5G-EA1: Not supported
        ..0. .... = 128-5G-EA2: Not supported
        ...0 .... = 128-5G-EA3: Not supported
        .... 0... = 5G-EA4: Not supported
        .... .0.. = 5G-EA5: Not supported
        .... ..0. = 5G-EA6: Not supported
        .... ...0 = 5G-EA7: Not supported
        1... .... = 5G-IA0: Supported
        .1.. .... = 128-5G-IA1: Supported
        ..1. .... = 128-5G-IA2: Supported
        ...0 .... = 128-5G-IA3: Not supported
        .... 0... = 5G-IA4: Not supported
        .... .0.. = 5G-IA5: Not supported
        .... ..0. = 5G-IA6: Not supported
        .... ...0 = 5G-IA7: Not supported
        1... .... = EEA0: Supported
        .0.. .... = 128-EEA1: Not supported
        ..0. .... = 128-EEA2: Not supported
        ...0 .... = 128-EEA3: Not supported
        .... 0... = EEA4: Not supported
        .... .0.. = EEA5: Not supported
        .... ..0. = EEA6: Not supported
        .... ...0 = EEA7: Not supported
        1... .... = EIA0: Supported
        .1.. .... = 128-EIA1: Supported
        ..1. .... = 128-EIA2: Supported
        ...0 .... = 128-EIA3: Not supported
        .... 0... = EIA4: Not supported
        .... .0.. = EIA5: Not supported
        .... ..0. = EIA6: Not supported
        .... ...0 = EIA7: Not supported
    NSSAI - Requested NSSAI
        Element ID: 0x2f
        Length: 2
        S-NSSAI 1
            Length: 1
            Slice/service type (SST): eMBB (1)
    5GS tracking area identity - Last visited registered TAI
        Element ID: 0x52
        Mobile Country Code (MCC): Italy (222)
        Mobile Network Code (MNC): Unknown (456)
        TAC: 1
    UE network capability
        Element ID: 0x17
        Length: 7
        1... .... = EEA0: Supported
        .0.. .... = 128-EEA1: Not supported
        ..0. .... = 128-EEA2: Not supported
        ...0 .... = 128-EEA3: Not supported
        .... 0... = EEA4: Not supported
        .... .0.. = EEA5: Not supported
        .... ..0. = EEA6: Not supported
        .... ...0 = EEA7: Not supported
        1... .... = EIA0: Supported
        .1.. .... = 128-EIA1: Supported
        ..1. .... = 128-EIA2: Supported
        ...0 .... = 128-EIA3: Not supported
        .... 0... = EIA4: Not supported
        .... .0.. = EIA5: Not supported
        .... ..0. = EIA6: Not supported
        .... ...0 = EIA7: Not supported
        1... .... = UEA0: Supported
        .1.. .... = UEA1: Supported
        ..1. .... = UEA2: Supported
        ...0 .... = UEA3: Not supported
        .... 0... = UEA4: Not supported
        .... .0.. = UEA5: Not supported
        .... ..0. = UEA6: Not supported
        .... ...0 = UEA7: Not supported
        0... .... = UCS2 support (UCS2): The UE has a preference for the default
  alphabet .1.. .... = UMTS integrity algorithm UIA1: Supported
        ..1. .... = UMTS integrity algorithm UIA2: Supported
        ...0 .... = UMTS integrity algorithm UIA3: Not supported
        .... 0... = UMTS integrity algorithm UIA4: Not supported
        .... .0.. = UMTS integrity algorithm UIA5: Not supported
        .... ..0. = UMTS integrity algorithm UIA6: Not supported
        .... ...0 = UMTS integrity algorithm UIA7: Not supported
        0... .... = ProSe direct discovery: Not supported
        .0.. .... = ProSe: Not supported
        ..0. .... = H.245 After SRVCC Handover: Not supported
        ...0 .... = Access class control for CSFB: Not supported
        .... 0... = LTE Positioning Protocol: Not supported
        .... .0.. = Location services (LCS) notification mechanisms: Not
  supported
        .... ..0. = SRVCC from E-UTRAN to cdma2000 1xCS: Not supported
        .... ...0 = Notification procedure: Not supported
        0... .... = Extended protocol configuration options: Not supported
        .0.. .... = Header compression for control plane CIoT EPS optimization:
  Not supported
        ..0. .... = EMM-REGISTERED w/o PDN connectivity: Not supported
        ...1 .... = S1-U data transfer: Supported
        .... 1... = User plane CIoT EPS optimization: Supported
        .... .1.. = Control plane CIoT EPS optimization: Supported
        .... ..0. = ProSe UE-to-network relay: Not supported
        .... ...0 = ProSe direct communication: Not supported
        0... .... = Signalling for a maximum number of 15 EPS bearer contexts:
  Not supported .0.. .... = Service gap control: Not supported
        ..1. .... = N1 mode: Supported
        ...1 .... = Dual connectivity with NR: Supported
        .... 0... = Control plane data backoff: Not supported
        .... .0.. = Restriction on use of enhanced coverage: Not supported
        .... ..0. = V2X communication over PC5: Not supported
        .... ...0 = Multiple DRB: Not supported
    UE's usage setting
        Element ID: 0x18
        Length: 1
        .... 0... = Spare: 0
        .... .0.. = Spare: 0
        .... ..0. = Spare: 0
        .... ...0 = UE's usage setting: Voice centric
    LADN indication
        Element ID: 0x74
        Length: 10
        LADN DNN value 1
            Length: 9
            DNN: internet
    5GS update type
        Element ID: 0x53
        Length: 1
        0... .... = Spare: 0
        .0.. .... = Spare: 0
        ..00 .... = EPS Preferred CIoT network behaviour (EPS-PNB-CIoT): no
  additional information (0)
        .... 00.. = 5GS Preferred CIoT network behaviour (5GS PNB-CIoT): no
  additional information (0)
        .... ..0. = NG-RAN Radio Capability Update (NG-RAN-RCU): Not Needed
        .... ...1 = SMS over NAS transport requested (SMS requested): Supported
  */
  uint8_t packet_bytes[] = {
      // TODO security header
      // 0x7e, 0x01, 0x67, 0xb7, 0x6f, 0xc6, 0x03, 0x7e, 0x00, 0x41, 0x09,
      // 0x00, 0x0b, 0xf2, 0x22, 0x62, 0x54, 0x01, 0x00, 0x40, 0x12, 0x70,
      // 0x41, 0x77, 0x2e, 0x04, 0x80, 0xe0, 0x80, 0xe0, 0x71, 0x00, 0x41,
      0x7e, 0x00, 0x41, 0x09, 0x00, 0x0b, 0xf2, 0x22, 0x62, 0x54, 0x01,
      0x00, 0x40, 0x12, 0x70, 0x41, 0x77, 0x10, 0x01, 0x03, 0x2e, 0x04,
      0x80, 0xe0, 0x80, 0xe0, 0x2f, 0x02, 0x01, 0x01, 0x52, 0x22, 0x62,
      0x54, 0x00, 0x00, 0x01, 0x17, 0x07, 0x80, 0xe0, 0xe0, 0x60, 0x00,
      0x1c, 0x30, 0x18, 0x01, 0x00, 0x74, 0x00, 0x0a, 0x09, 0x08, 0x69,
      0x6e, 0x74, 0x65, 0x72, 0x6e, 0x65, 0x74, 0x53, 0x01, 0x01};

  oai::nas::RegistrationRequest rr = {};
  int decode_result = rr.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingReRegistrationRequestGuti) {
  /*
Plain NAS 5GS Message
    Extended protocol discriminator: 5G mobility management messages (126)
    0000 .... = Spare Half Octet: 0
    .... 0000 = Security header type: Plain NAS message, not security protected
(0) Message type: Registration request (0x41) 5GS registration type
        .... 0... = Follow-On Request bit (FOR): No follow-on request pending
        .... .001 = 5GS registration type: initial registration (1)
    NAS key set identifier
        0... .... = Type of security context flag (TSC): Native security context
(for KSIAMF) .000 .... = NAS key set identifier: 0 5GS mobile identity Length:
11 1... .... = Spare: 1 .1.. .... = Spare: 1
        ..1. .... = Spare: 1
        ...1 .... = Spare: 1
        .... 0... = Spare: 0
        .... .010 = Type of identity: 5G-GUTI (2)
        Mobile Country Code (MCC): Italy (222)
        Mobile Network Code (MNC): Unknown (456)
        AMF Region ID: 1
        0000 0000 01.. .... = AMF Set ID: 1
        ..00 0000 = AMF Pointer: 0
        5G-TMSI: 3649718909 (0xd98a4a7d)
    5GMM capability
        Element ID: 0x10
        Length: 1
        0... .... = Service gap control (SGC): Not supported
        .0.. .... = IP header compression for control plane CIoT 5GS
optimization (5G-IPHC-CP CIoT): Not supported
        ..0. .... = N3 data transfer (N3 data): Not supported
        ...0 .... = Control plane CIoT 5GS optimization (5G-CP CIoT): Not
supported
        .... 0... = Restriction on use of enhanced coverage support
(RestrictEC): Not supported
        .... .0.. = LTE Positioning Protocol (LPP) capability: Not supported
        .... ..0. = ATTACH REQUEST message containing PDN CONNECTIVITY REQUEST
message for handover support (HO attach): Not supported
        .... ...0 = EPC NAS supported (S1 mode): Not supported
    UE security capability
        Element ID: 0x2e
        Length: 2
        1... .... = 5G-EA0: Supported
        .1.. .... = 128-5G-EA1: Supported
        ..0. .... = 128-5G-EA2: Not supported
        ...0 .... = 128-5G-EA3: Not supported
        .... 0... = 5G-EA4: Not supported
        .... .0.. = 5G-EA5: Not supported
        .... ..0. = 5G-EA6: Not supported
        .... ...0 = 5G-EA7: Not supported
        1... .... = 5G-IA0: Supported
        .1.. .... = 128-5G-IA1: Supported
        ..0. .... = 128-5G-IA2: Not supported
        ...0 .... = 128-5G-IA3: Not supported
        .... 0... = 5G-IA4: Not supported
        .... .0.. = 5G-IA5: Not supported
        .... ..0. = 5G-IA6: Not supported
        .... ...0 = 5G-IA7: Not supported
    NSSAI - Requested NSSAI
        Element ID: 0x2f
        Length: 2
        S-NSSAI 1
            Length: 1
            Slice/service type (SST): URLLC (2)
    UE network capability
        Element ID: 0x17
        Length: 2
        1... .... = EEA0: Supported
        .1.. .... = 128-EEA1: Supported
        ..0. .... = 128-EEA2: Not supported
        ...0 .... = 128-EEA3: Not supported
        .... 0... = EEA4: Not supported
        .... .0.. = EEA5: Not supported
        .... ..0. = EEA6: Not supported
        .... ...0 = EEA7: Not supported
        1... .... = EIA0: Supported
        .1.. .... = 128-EIA1: Supported
        ..0. .... = 128-EIA2: Not supported
        ...0 .... = 128-EIA3: Not supported
        .... 0... = EIA4: Not supported
        .... .0.. = EIA5: Not supported
        .... ..0. = EIA6: Not supported
        .... ...0 = EIA7: Not supported
    MICO indication
        1011 .... = Element ID: 0xb-
        .... 0... = Spare: 0
        .... .0.. = Spare: 0
        .... ..0. = Strictly Periodic Registration Timer Indication (SPRTI): Not
supported
        .... ...0 = Registration Area Allocation Indication (RAAI): all PLMN
registration area not allocated UE status Element ID: 0x2b Length: 1 0... .... =
Spare: 0 .0.. .... = Spare: 0
        ..0. .... = Spare: 0
        ...0 .... = Spare: 0
        .... 0... = Spare: 0
        .... .0.. = Spare: 0
        .... ..0. = N1 mode reg: UE is not in 5GMM-REGISTERED state
        .... ...0 = S1 mode reg: UE is not in EMM-REGISTERED state

  */
  uint8_t packet_bytes[] = {
      0x7e, 0x00, 0x41, 0x01, 0x00, 0x0b, 0xf2, 0x22, 0x62, 0x54, 0x01, 0x00,
      0x40, 0xd9, 0x8a, 0x4a, 0x7d, 0x10, 0x01, 0x00, 0x2e, 0x02, 0xc0, 0xc0,
      0x2f, 0x02, 0x01, 0x02, 0x17, 0x02, 0xc0, 0xc0, 0xb0, 0x2b, 0x01, 0x00};

  oai::nas::RegistrationRequest rr = {};
  int decode_result = rr.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingIdentityResponse) {
  /*
NAS-PDU: 7e01e21dd9e5047e005c000d01226254f0ff00000000000001
    Non-Access-Stratum 5GS (NAS)PDU
        Security protected NAS 5GS message
            Extended protocol discriminator: 5G mobility management messages
(126) 0000 .... = Spare Half Octet: 0
            .... 0001 = Security header type: Integrity protected (1)
            Message authentication code: 0xe21dd9e5
            Sequence number: 4
        Plain NAS 5GS Message
            Extended protocol discriminator: 5G mobility management messages
(126) 0000 .... = Spare Half Octet: 0
            .... 0000 = Security header type: Plain NAS message, not security
protected (0) Message type: Identity response (0x5c) 5GS mobile identity Length:
13 0... .... = Spare: 0 .000 .... = SUPI format: IMSI (0)
                .... 0... = Spare: 0
                .... .001 = Type of identity: SUCI (1)
                Mobile Country Code (MCC): Italy (222)
                Mobile Network Code (MNC): Unknown (456)
                Routing indicator: 0
                .... 0000 = Protection scheme Id: NULL scheme (0)
                Home network public key identifier: 0
                MSIN: 0000000010
  */
  uint8_t packet_bytes[] = {
      // TODO security header 0x7e, 0x01, 0xe2, 0x1d, 0xd9, 0xe5, 0x04,
      0x7e, 0x00, 0x5c, 0x00, 0x0d, 0x01, 0x22, 0x62, 0x54,
      0xf0, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01};

  oai::nas::IdentityResponse nas_obj = {};
  int decode_result = nas_obj.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingIdentityResponseProfileA) {
  /*
Plain NAS 5GS Message
    Extended protocol discriminator: 5G mobility management messages (126)
    0000 .... = Spare Half Octet: 0
    .... 0000 = Security header type: Plain NAS message, not security protected
(0) Message type: Identity response (0x5c) 5GS mobile identity Length: 53 0...
.... = Spare: 0 .000 .... = SUPI format: IMSI (0)
        .... 0... = Spare: 0
        .... .001 = Type of identity: SUCI (1)
        Mobile Country Code (MCC): Italy (222)
        Mobile Network Code (MNC): Unknown (456)
        Routing indicator: 0
        .... 0001 = Protection scheme Id: ECIES scheme profile A (1)
        Home network public key identifier: 1
        Scheme output:
a1ae7e561b544b7c74030989a92155d78bbf28535fb59423b4cb640e6c1ed43715e83c72… ECC
ephemeral public key:
a1ae7e561b544b7c74030989a92155d78bbf28535fb59423b4cb640e6c1ed437 Ciphertext:
15e83c7239 MAC tag: 0x1f158a9d7acc094b
  */
  uint8_t packet_bytes[] = {0x7e, 0x00, 0x5c, 0x00, 0x35, 0x01, 0x22, 0x62,
                            0x54, 0xf0, 0xff, 0x01, 0x01, 0xa1, 0xae, 0x7e,
                            0x56, 0x1b, 0x54, 0x4b, 0x7c, 0x74, 0x03, 0x09,
                            0x89, 0xa9, 0x21, 0x55, 0xd7, 0x8b, 0xbf, 0x28,
                            0x53, 0x5f, 0xb5, 0x94, 0x23, 0xb4, 0xcb, 0x64,
                            0x0e, 0x6c, 0x1e, 0xd4, 0x37, 0x15, 0xe8, 0x3c,
                            0x72, 0x39, 0x1f, 0x15, 0x8a, 0x9d, 0x7a, 0xcc,
                            0x09, 0x4b};  // TODO check may add 0x00 ?};

  oai::nas::IdentityResponse nas_obj = {};
  int decode_result = nas_obj.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingUeAuthResponse) {
  /*
Plain NAS 5GS Message
    Extended protocol discriminator: 5G mobility management messages (126)
    0000 .... = Spare Half Octet: 0
    .... 0000 = Security header type: Plain NAS message, not security protected
(0) Message type: Authentication response (0x57) Authentication response
parameter Element ID: 0x2d Length: 16 RES: 25706f9a5b90b6c957506c883d76cc63
  */
  uint8_t packet_bytes[] = {0x7e, 0x0,  0x57, 0x2d, 0x10, 0x25, 0x70,
                            0x6f, 0x9a, 0x5b, 0x90, 0xb6, 0xc9, 0x57,
                            0x50, 0x6c, 0x88, 0x3d, 0x76, 0xcc, 0x63};

  oai::nas::AuthenticationResponse nas_obj = {};
  int decode_result = nas_obj.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingUeAuthFailureSecurityCapabilityMismatch) {
  /*
Plain NAS 5GS Message
    Extended protocol discriminator: 5G mobility management messages (126)
    0000 .... = Spare Half Octet: 0
    .... 0000 = Security header type: Plain NAS message, not security protected
(0) Message type: Authentication failure (0x59) 5GMM cause 5GMM cause: UE
security capabilities mismatch (23)
  */
  uint8_t packet_bytes[] = {0x7e, 0x0, 0x59, 0x17};

  oai::nas::AuthenticationFailure nas_obj = {};
  int decode_result = nas_obj.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingUeAuthFailureSecurityModeReject) {
  /*
Non-Access-Stratum 5GS (NAS)PDU
    Plain NAS 5GS Message
        Extended protocol discriminator: 5G mobility management messages (126)
        0000 .... = Spare Half Octet: 0
        .... 0000 = Security header type: Plain NAS message, not security
protected (0) Message type: Authentication failure (0x59) 5GMM cause 5GMM cause:
Security mode rejected, unspecified (24)
  */
  uint8_t packet_bytes[] = {0x7e, 0x0, 0x59, 0x18};

  oai::nas::AuthenticationFailure nas_obj = {};
  int decode_result = nas_obj.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingSecurityModeComplete) {
  /*
Security protected NAS 5GS message
    Extended protocol discriminator: 5G mobility management messages (126)
    0000 .... = Spare Half Octet: 0
    .... 0100 = Security header type: Integrity protected and ciphered with new
5GS security context (4) Message authentication code: 0x54f6e12a Sequence
number: 0 Plain NAS 5GS Message Extended protocol discriminator: 5G mobility
management messages (126) 0000 .... = Spare Half Octet: 0
    .... 0000 = Security header type: Plain NAS message, not security protected
(0) Message type: Security mode complete (0x5e) 5GS mobile identity Element ID:
0x77 Length: 9
        .... 0... = Odd/even indication: Even number of identity digits
        .... .101 = Type of identity: IMEISV (5)
        IMEISV: 4370816125816151
    NAS message container
        Element ID: 0x71
        Length: 35
        Non-Access-Stratum 5GS (NAS)PDU
            Plain NAS 5GS Message
                Extended protocol discriminator: 5G mobility management messages
(126) 0000 .... = Spare Half Octet: 0
                .... 0000 = Security header type: Plain NAS message, not
security protected (0) Message type: Registration request (0x41) 5GS
registration type
                    .... 1... = Follow-On Request bit (FOR): Follow-on request
pending
                    .... .001 = 5GS registration type: initial registration (1)
                NAS key set identifier
                    0... .... = Type of security context flag (TSC): Native
security context (for KSIAMF) .111 .... = NAS key set identifier: 7 5GS mobile
identity Length: 13 0... .... = Spare: 0 .000 .... = SUPI format: IMSI (0)
                    .... 0... = Spare: 0
                    .... .001 = Type of identity: SUCI (1)
                    Mobile Country Code (MCC): Italy (222)
                    Mobile Network Code (MNC): Unknown (456)
                    Routing indicator: 0000
                    .... 0000 = Protection scheme Id: NULL scheme (0)
                    Home network public key identifier: 0
                    MSIN: 000000001
                5GMM capability
                    Element ID: 0x10
                    Length: 1
                    0... .... = Service gap control (SGC): Not supported
                    .0.. .... = IP header compression for control plane CIoT 5GS
optimization (5G-IPHC-CP CIoT): Not supported
                    ..0. .... = N3 data transfer (N3 data): Not supported
                    ...0 .... = Control plane CIoT 5GS optimization (5G-CP
CIoT): Not supported
                    .... 0... = Restriction on use of enhanced coverage support
(RestrictEC): Not supported
                    .... .0.. = LTE Positioning Protocol (LPP) capability: Not
supported
                    .... ..0. = ATTACH REQUEST message containing PDN
CONNECTIVITY REQUEST message for handover support (HO attach): Not supported
                    .... ...0 = EPC NAS supported (S1 mode): Not supported
                UE security capability
                    Element ID: 0x2e
                    Length: 8
                    1... .... = 5G-EA0: Supported
                    .0.. .... = 128-5G-EA1: Not supported
                    ..0. .... = 128-5G-EA2: Not supported
                    ...0 .... = 128-5G-EA3: Not supported
                    .... 0... = 5G-EA4: Not supported
                    .... .0.. = 5G-EA5: Not supported
                    .... ..0. = 5G-EA6: Not supported
                    .... ...0 = 5G-EA7: Not supported
                    0... .... = 5G-IA0: Not supported
                    .0.. .... = 128-5G-IA1: Not supported
                    ..1. .... = 128-5G-IA2: Supported
                    ...0 .... = 128-5G-IA3: Not supported
                    .... 0... = 5G-IA4: Not supported
                    .... .0.. = 5G-IA5: Not supported
                    .... ..0. = 5G-IA6: Not supported
                    .... ...0 = 5G-IA7: Not supported
                    0... .... = EEA0: Not supported
                    .0.. .... = 128-EEA1: Not supported
                    ..0. .... = 128-EEA2: Not supported
                    ...0 .... = 128-EEA3: Not supported
                    .... 0... = EEA4: Not supported
                    .... .0.. = EEA5: Not supported
                    .... ..0. = EEA6: Not supported
                    .... ...0 = EEA7: Not supported
                    0... .... = EIA0: Not supported
                    .0.. .... = 128-EIA1: Not supported
                    ..0. .... = 128-EIA2: Not supported
                    ...0 .... = 128-EIA3: Not supported
                    .... 0... = EIA4: Not supported
                    .... .0.. = EIA5: Not supported
                    .... ..0. = EIA6: Not supported
                    .... ...0 = EIA7: Not supported

  */
  uint8_t packet_bytes[] = {
      // TODO Security protected NAS 5G msg
      // 0x7e, 0x4, 0x54, 0xf6, 0xe1, 0x2a, 0x0,
      0x7e, 0x00, 0x5e, 0x77, 0x00, 0x09, 0x45, 0x73, 0x80, 0x61, 0x21,
      0x85, 0x61, 0x51, 0xf1, 0x71, 0x00, 0x23, 0x7e, 0x00, 0x41, 0x79,
      0x00, 0x0d, 0x01, 0x22, 0x62, 0x54, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0xf1, 0x10, 0x01, 0x00, 0x2e, 0x08, 0x80, 0x20,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2f, 0x02, 0x01};
  //, 0x01, 0x53, 0x01,
  //    0x00};

  oai::nas::SecurityModeComplete nas_obj = {};
  int decode_result = nas_obj.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingRegistrationComplete) {
  /*
NAS-PDU: 7e025d5f4918017e0043
    Non-Access-Stratum 5GS (NAS)PDU
        Security protected NAS 5GS message
            Extended protocol discriminator: 5G mobility management messages
(126) 0000 .... = Spare Half Octet: 0
            .... 0010 = Security header type: Integrity protected and ciphered
(2) Message authentication code: 0x5d5f4918 Sequence number: 1 Plain NAS 5GS
Message Extended protocol discriminator: 5G mobility management messages (126)
            0000 .... = Spare Half Octet: 0
            .... 0000 = Security header type: Plain NAS message, not security
protected (0) Message type: Registration complete (0x43)

  */
  uint8_t packet_bytes[] = {// TODO Security protected NAS 5G msg with
                            // 0x7e, 0x02, 0x5d, 0x5f, 0x49, 0x18, 0x01,
                            0x7e, 0x00, 0x43};

  oai::nas::RegistrationComplete nas_obj = {};
  int decode_result = nas_obj.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));
}

TEST(TestSuiteNasMsg, positiveTestingServiceRequestWithPdu) {
  /*
  Plain NAS 5GS Message
      Extended protocol discriminator: 5G mobility management messages (126)
      0000 .... = Spare Half Octet: 0
      .... 0000 = Security header type: Plain NAS message, not security
  protected (0) Message type: Service request (0x4c) NAS key set identifier
          .... 0... = Type of security context flag (TSC): Native security
  context (for KSIAMF)
          .... .000 = NAS key set identifier: 0
      Service type
          .010 .... = Service type: Mobile terminated services (2)
      5GS mobile identity
          Length: 7
          .... 0... = Odd/even indication: Even number of identity digits
          .... .100 = Type of identity: 5G-S-TMSI (4)
          0000 0000 01.. .... = AMF Set ID: 1
          ..00 0000 = AMF Pointer: 0
          5G-TMSI: 4294967295 (0xffffffff)
      Uplink data status
          Element ID: 0x40
          Length: 2
          0... .... = PSI(7): no uplink data are pending
          .0.. .... = PSI(6): no uplink data are pending
          ..1. .... = PSI(5): uplink data are pending
          ...0 .... = PSI(4): no uplink data are pending
          .... 0... = PSI(3): no uplink data are pending
          .... .0.. = PSI(2): no uplink data are pending
          .... ..0. = PSI(1): no uplink data are pending
          .... ...0 = Spare: False
          0... .... = PSI(15): no uplink data are pending
          .0.. .... = PSI(14): no uplink data are pending
          ..0. .... = PSI(13): no uplink data are pending
          ...0 .... = PSI(12): no uplink data are pending
          .... 0... = PSI(11): no uplink data are pending
          .... .0.. = PSI(10): no uplink data are pending
          .... ..0. = PSI(9): no uplink data are pending
          .... ...0 = PSI(8): no uplink data are pending
      PDU session status
          Element ID: 0x50
          Length: 2
          0... .... = PSI(7): PDU SESSION INACTIVE
          .0.. .... = PSI(6): PDU SESSION INACTIVE
          ..1. .... = PSI(5): Not PDU SESSION INACTIVE
          ...0 .... = PSI(4): PDU SESSION INACTIVE
          .... 0... = PSI(3): PDU SESSION INACTIVE
          .... .0.. = PSI(2): PDU SESSION INACTIVE
          .... ..0. = PSI(1): PDU SESSION INACTIVE
          .... ...0 = Spare: False
          0... .... = PSI(15): PDU SESSION INACTIVE
          .0.. .... = PSI(14): PDU SESSION INACTIVE
          ..0. .... = PSI(13): PDU SESSION INACTIVE
          ...0 .... = PSI(12): PDU SESSION INACTIVE
          .... 0... = PSI(11): PDU SESSION INACTIVE
          .... .0.. = PSI(10): PDU SESSION INACTIVE
          .... ..0. = PSI(9): PDU SESSION INACTIVE
          .... ...0 = PSI(8): PDU SESSION INACTIVE
  */
  uint8_t packet_bytes[] = {
      // TODO Security protected NAS 5G msg with
      // Mobility mgmt msg with security header and auth code
      // 0x7e, 0x01, 0xca, 0x3f, 0x92, 0xbe,
      // seq no
      // 0x03,
      // Plain NAS 5G msg with
      0x7e, 0x00, 0x4c, 0x20, 0x00, 0x07, 0xf4, 0x00, 0x40, 0xff, 0xff,
      0xff, 0xff, 0x40, 0x02, 0x20, 0x00, 0x50, 0x02, 0x20, 0x00};

  oai::nas::ServiceRequest nas_obj = {};
  int decode_result = nas_obj.Decode(packet_bytes, sizeof(packet_bytes));
  ASSERT_EQ(decode_result, sizeof(packet_bytes));

  // First quartet
  uint8_t service_type;
  nas_obj.GetServiceType(service_type);
  // pending issue in gitlab EXPECT_EQ(service_type, 0x02);

  // Last quartet
  uint8_t ng_ksi;
  nas_obj.GetNgKsi(ng_ksi);
  EXPECT_EQ(ng_ksi, 0x00);

  uint16_t amf_set_id;
  uint8_t amf_pointer;
  std::string tmsi;
  ASSERT_TRUE(nas_obj.Get5gSTmsi(amf_set_id, amf_pointer, tmsi));
  EXPECT_EQ(amf_set_id, 0x0001);
  EXPECT_EQ(amf_pointer, 0x00);
  // warning base10 format
  EXPECT_STREQ(tmsi.c_str(), "4294967295");

  uint16_t uplink_data_status;
  nas_obj.GetUplinkDataStatus(uplink_data_status);
  EXPECT_EQ(uplink_data_status, 0x2000);

  uint16_t pdu_session_status;
  nas_obj.GetPduSessionStatus(pdu_session_status);
  EXPECT_EQ(pdu_session_status, 0x2000);
}

// ============================================================================
// Release 17.10 Tests
// ============================================================================

static_assert(
    kIeiNssrgInformation == 0x70, "kIeiNssrgInformation must be 0x70");
static_assert(
    kIeiNssrgInformation == kIeiEpsNasMessageContainer,
    "NSSRG and EPS NAS Message Container share value 0x70 (different "
    "contexts)");
static_assert(
    kIeiServiceLevelAaContainerRegistrationRequest == 0x72,
    "Service-level-AA container (RR) must be 0x72");
static_assert(
    kIeiServiceLevelAaContainerRegistrationRequest ==
        kIeiPduSessionReactivationResultErrorCause,
    "Service-level-AA container and PDU Session Reactivation Error Cause share "
    "0x72 (different contexts)");
static_assert(kIeiNsagInformationCuc == 0x73, "NSAG (CUC) must be 0x73");
static_assert(
    kIeiNsagInformationRegistrationAccept == 0x7C,
    "NSAG (Registration Accept) must be 0x7C");
static_assert(
    kIeiNsagInformationRegistrationAccept != kIeiNsagInformationCuc,
    "NSAG IEI differs between Registration Accept (0x7C) and CUC (0x73)");

// Registration Request with Service-level-AA container TLV-E
// Verifies decode does NOT truncate and does NOT confuse 0x72 with
// kIeiPduSessionReactivationResultErrorCause in Registration Accept context.
TEST(TestSuiteNasMsg, rel1710RegistrationRequestSkipServiceLevelAAContainer) {
  // Build a Registration Request containing a Service-level-AA container
  // (IEI 0x72, TLV-E format) after a valid 5GS mobile identity.
  // The decoder must silently skip the container and report success.
  //
  // Mobile identity: 13-byte SUCI (IMSI/null-scheme) matching the format
  // used in positiveTestingRegistrationRequestSuci.
  //   Header (3) + RegType+KSI (1) + MobileId (15) + SvcLvlAA (9) = 28 bytes
  uint8_t packet[] = {
      // Header: EPD=5GMM, plain, Registration Request
      0x7e,
      0x00,
      0x41,
      // Registration type (initial) + KSI=1
      0x09,
      // 5GS Mobile Identity: length=13, SUCI IMSI null-scheme
      0x00,
      0x0d,
      0x01,
      0x02,
      0xf8,
      0x29,  // identity-type=SUCI, MCC=208, MNC=92
      0x00,
      0x00,  // routing indicator (no indicator)
      0x00,  // protection scheme ID = null
      0x00,  // home network public key ID = 0
      0x00,
      0x00,
      0x00,
      0x11,  // MSIN digits
      // Service-level-AA container: IEI=0x72, TLV-E: len=6, content=6 bytes
      0x72,
      0x00,
      0x06,
      0xAA,
      0xBB,
      0xCC,
      0xDD,
      0xEE,
      0xFF,
  };
  oai::nas::RegistrationRequest rr = {};
  int result                       = rr.Decode(packet, sizeof(packet));
  // Decode must succeed (not return KEncodeDecodeError = -1).
  EXPECT_NE(result, KEncodeDecodeError);
}

// Registration Request with malformed TLV-E length
// Verifies decode returns error when length field claims more bytes than
// available.
TEST(TestSuiteNasMsg, rel1710RegistrationRequestMalformedTlvE) {
  uint8_t packet[] = {
      // Header
      0x7e,
      0x00,
      0x41,
      // Registration type + KSI
      0x09,
      // 5GS Mobile Identity: valid 13-byte SUCI (IMSI null-scheme)
      0x00,
      0x0d,
      0x01,
      0x02,
      0xf8,
      0x29,
      0x00,
      0x00,
      0x00,
      0x00,
      0x00,
      0x00,
      0x00,
      0x00,
      0x11,
      // Service-level-AA container: IEI=0x72, TLV-E: claims 100 bytes but
      // only 2 content bytes follow
      0x72,
      0x00,
      0x64,
      0xAA,
      0xBB,
  };
  oai::nas::RegistrationRequest rr = {};
  int result                       = rr.Decode(packet, sizeof(packet));
  EXPECT_EQ(result, KEncodeDecodeError);
}

// NSSRG and NSAG encode/decode round-trip in Registration
// Accept
TEST(TestSuiteNasMsg, rel1710RegistrationAcceptNssrgNsagRoundTrip) {
  // Build a Registration Accept, set NSSRG and NSAG, encode, then decode.
  oai::nas::RegistrationAccept ra_enc = {};
  ra_enc.SetHeader(0);
  ra_enc.Set5gsRegistrationResult(false, false, false, 1);

  // Set NSSRG with 7 content bytes
  oai::nas::NssrgInformation nssrg;
  nssrg.SetIei(kIeiNssrgInformation);
  std::vector<uint8_t> nssrg_data = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06};
  nssrg.SetValue(nssrg_data);
  ra_enc.SetNssrgInformation(nssrg);

  // Set NSAG with 9 content bytes
  oai::nas::NsagInformation nsag;
  nsag.SetIei(kIeiNsagInformationRegistrationAccept);
  std::vector<uint8_t> nsag_data = {0x10, 0x11, 0x12, 0x13, 0x14,
                                    0x15, 0x16, 0x17, 0x18};
  nsag.SetValue(nsag_data);
  ra_enc.SetNsagInformation(nsag);

  // Encode
  std::vector<uint8_t> buf(512, 0);
  int enc_len = ra_enc.Encode(buf.data(), buf.size());
  ASSERT_GT(enc_len, 0);

  // Decode
  oai::nas::RegistrationAccept ra_dec = {};
  int dec_len                         = ra_dec.Decode(buf.data(), enc_len);
  EXPECT_EQ(dec_len, enc_len);

  // Verify NSSRG recovered
  auto got_nssrg = ra_dec.GetNssrgInformation();
  ASSERT_TRUE(got_nssrg.has_value());
  EXPECT_EQ(got_nssrg.value().GetValue(), nssrg_data);

  // Verify NSAG recovered
  auto got_nsag = ra_dec.GetNsagInformation();
  ASSERT_TRUE(got_nsag.has_value());
  EXPECT_EQ(got_nsag.value().GetValue(), nsag_data);

  // Verify NSAG IEI 0x7C (RA) != NSAG IEI 0x73 (CUC)
  EXPECT_NE(kIeiNsagInformationRegistrationAccept, kIeiNsagInformationCuc);
}

// NSAG wire format tests per TS 24.501 §9.11.3.87
//
// Wire format for one entry (no TAI):
//   [entry_length][nsag_id][snssai_list_length][snssai_content_length][SST]
//                                              [optional: SD byte0 byte1 byte2]
//   [nsag_priority]
//
// Test: single NSAG entry with one SST-only S-NSSAI (no SD)
// Expected bytes:
//   entry_length = 1+1+2+1 = 5  (nsag_id + snssai_list_len + 2 snssai bytes +
//                                 priority)
//   nsag_id = 0x01
//   snssai_list_length = 2  (content_len(1) + SST(1))
//   snssai_content_length = 1  (SST only)
//   SST = 0x01
//   nsag_priority = 0x01
TEST(TestSuiteNasMsg, NsagWireFormat_SingleEntrySstOnly) {
  // Build the expected wire bytes manually
  //   [5][0x01][2][1][0x01][0x01]
  std::vector<uint8_t> expected = {
      0x05,  // entry_length
      0x01,  // nsag_id
      0x02,  // snssai_list_length (1 byte content_len + 1 byte SST)
      0x01,  // snssai content_length (SST only)
      0x01,  // SST = 1
      0x01   // nsag_priority
  };

  // Encode via NsagInformation IE and verify round-trip
  oai::nas::NsagInformation nsag_ie(kIeiNsagInformationRegistrationAccept);
  nsag_ie.SetValue(expected);
  ASSERT_EQ(nsag_ie.GetValue(), expected);

  // Encode to buffer
  std::vector<uint8_t> buf(32, 0);
  int enc_len = nsag_ie.Encode(buf.data(), buf.size());
  ASSERT_GT(enc_len, 0);

  // Decode from buffer and verify content bytes are preserved
  oai::nas::NsagInformation nsag_dec(kIeiNsagInformationRegistrationAccept);
  int dec_len = nsag_dec.Decode(buf.data(), enc_len, true);
  ASSERT_EQ(dec_len, enc_len);
  EXPECT_EQ(nsag_dec.GetValue(), expected);

  // Check the wire format length >= kNsagInformationMinimumContentLength
  EXPECT_GE(
      static_cast<int>(expected.size()), kNsagInformationMinimumContentLength);
}

// Test: single NSAG entry with one S-NSSAI that includes SD
// Expected bytes:
//   snssai_content_length = 4  (SST + 3 SD bytes)
//   snssai_list_length = 5  (content_len(1) + SST(1) + SD(3))
//   entry_length = 1+1+5+1 = 8  (nsag_id + snssai_list_len + 5 snssai bytes +
//                                 priority)
TEST(TestSuiteNasMsg, NsagWireFormat_SingleEntryWithSd) {
  // SST=0x01, SD=0x000001
  std::vector<uint8_t> expected = {
      0x08,  // entry_length (1+1+5+1)
      0x02,  // nsag_id
      0x05,  // snssai_list_length (1+1+3)
      0x04,  // snssai content_length (SST + 3-byte SD)
      0x01,  // SST = 1
      0x00,  // SD byte 0 (MSB)
      0x00,  // SD byte 1
      0x01,  // SD byte 2 (LSB)
      0x01   // nsag_priority
  };

  oai::nas::NsagInformation nsag_ie(kIeiNsagInformationRegistrationAccept);
  nsag_ie.SetValue(expected);
  ASSERT_EQ(nsag_ie.GetValue(), expected);

  // Round-trip encode/decode
  std::vector<uint8_t> buf(32, 0);
  int enc_len = nsag_ie.Encode(buf.data(), buf.size());
  ASSERT_GT(enc_len, 0);

  oai::nas::NsagInformation nsag_dec(kIeiNsagInformationRegistrationAccept);
  int dec_len = nsag_dec.Decode(buf.data(), enc_len, true);
  ASSERT_EQ(dec_len, enc_len);
  EXPECT_EQ(nsag_dec.GetValue(), expected);
}

// Test: Registration Accept round-trip with a §9.11.3.87 wire-format NSAG entry
TEST(TestSuiteNasMsg, NsagWireFormat_RegistrationAcceptRoundTrip) {
  // Two NSAG entries — SST-only S-NSSAI
  // Entry 1: nsag_id=0x01, SST=0x01, priority=0x01
  //   entry_length=5, [5][1][2][1][1][1]
  // Entry 2: nsag_id=0x02, SST=0x02, priority=0x01
  //   entry_length=5, [5][2][2][1][2][1]
  std::vector<uint8_t> nsag_content = {
      0x05, 0x01, 0x02, 0x01, 0x01, 0x01,  // entry 1
      0x05, 0x02, 0x02, 0x01, 0x02, 0x01   // entry 2
  };

  oai::nas::RegistrationAccept ra_enc = {};
  ra_enc.SetHeader(0);
  ra_enc.Set5gsRegistrationResult(false, false, false, 1);

  oai::nas::NsagInformation nsag_ie(kIeiNsagInformationRegistrationAccept);
  nsag_ie.SetValue(nsag_content);
  ra_enc.SetNsagInformation(nsag_ie);

  // Encode
  std::vector<uint8_t> buf(512, 0);
  int enc_len = ra_enc.Encode(buf.data(), buf.size());
  ASSERT_GT(enc_len, 0);

  // Decode
  oai::nas::RegistrationAccept ra_dec = {};
  int dec_len                         = ra_dec.Decode(buf.data(), enc_len);
  EXPECT_EQ(dec_len, enc_len);

  // Verify NSAG content recovered
  auto got_nsag = ra_dec.GetNsagInformation();
  ASSERT_TRUE(got_nsag.has_value());
  EXPECT_EQ(got_nsag.value().GetValue(), nsag_content);
}

// Priority indicator encode/decode
TEST(TestSuiteNasMsg, rel1710PriorityIndicatorEncodeDecodeValue) {
  // Encode PriorityIndicator with MPSI=1, verify encoded byte = 0xE1
  oai::nas::PriorityIndicator pi1(kPriorityIndicatorIei, 1);
  uint8_t buf1[4] = {0};
  int len1        = pi1.Encode(buf1, sizeof(buf1));
  ASSERT_EQ(len1, 1);
  // Type 1 TV: upper nibble = IEI (0xE), lower nibble = value (MPSI=1)
  EXPECT_EQ(buf1[0], 0xE1);

  // Encode PriorityIndicator with MPSI=0, verify encoded byte = 0xE0
  oai::nas::PriorityIndicator pi0(kPriorityIndicatorIei, 0);
  uint8_t buf0[4] = {0};
  int len0        = pi0.Encode(buf0, sizeof(buf0));
  ASSERT_EQ(len0, 1);
  EXPECT_EQ(buf0[0], 0xE0);

  // Decode round-trip
  oai::nas::PriorityIndicator pi_dec;
  int dec_len = pi_dec.Decode(buf1, sizeof(buf1), true);
  ASSERT_EQ(dec_len, 1);
  EXPECT_EQ(pi_dec.GetMpsi(), 1);

  // MPS Indicator Update via CUC
  //   - MPSI=1 encodes as 0xE1 (IEI nibble 0xE, value nibble 0x1).
  //   - MPSI=0 encodes as 0xE0 (IEI nibble 0xE, value nibble 0x0).
  //   - Spare bits (value nibble bits 2-4) are forced to zero by the
  //     Type1NasIeFormatTv base class — the SetValue(v & 0x0F) mask in
  //     Type1NasIeFormatTv::Encode() ensures no spare bits leak through.
  //   - trigger_mps_indicator_update() uses PriorityIndicator(0x0E, mpsi)
  //     to build the IE and calls send_configuration_update_command() with
  //     ack_requested=false per TS 24.501 §5.4.4.2 (ack optional for MPS).
}

// ============================================================================
// Stage 1: 5GMM Capability — Missing, One-Octet, and Octet-7 vectors
// TS 24.501 table 9.11.3.1.1
// ============================================================================

// Stage 1 test 1: Missing 5GMM Capability IE
// Verifies that Get5gmmCapabilityIe() returns nullopt and that the legacy
// accessor returns false when the capability IE (IEI 0x10) is absent from
// the Registration Request.
TEST(TestSuiteNasMsg, stage1_5gmmCapabilityMissingIE) {
  // Registration Request with SUCI identity but no 5GMM Capability IE.
  // (Same bytes as positiveTestingRegistrationRequestSuci — no 0x10 present.)
  uint8_t packet[] = {0x7e, 0x00, 0x41, 0x19, 0x00, 0x0d, 0x01, 0x02,
                      0xf8, 0x29, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                      0x00, 0x00, 0x11, 0x2e, 0x08, 0x80, 0x20, 0x00,
                      0x00, 0x00, 0x00, 0x00, 0x00};
  oai::nas::RegistrationRequest rr = {};
  ASSERT_EQ(
      rr.Decode(packet, sizeof(packet)), static_cast<int>(sizeof(packet)));

  // Full IE accessor: absent
  EXPECT_FALSE(rr.Get5gmmCapabilityIe().has_value());

  // Legacy one-octet accessor also returns false
  uint8_t cap_octet = 0xFF;
  EXPECT_FALSE(rr.Get5gmmCapability(cap_octet));
}

// Stage 1 test 2: One-octet 5GMM Capability (legacy UE, TS 24.501 §9.11.3.1)
// Verifies that octet 3 is decoded correctly and that all four Release 17
// accessors return false (octet 7 is absent in a one-byte capability IE).
TEST(TestSuiteNasMsg, stage1_5gmmCapabilityLegacyOneOctet) {
  // TLV: IEI=0x10, Length=0x01, octet3=0x03
  uint8_t ie_bytes[] = {0x10, 0x01, 0x03};
  oai::nas::_5gmmCapability cap;
  int decoded = cap.Decode(ie_bytes, sizeof(ie_bytes), true);
  ASSERT_EQ(decoded, static_cast<int>(sizeof(ie_bytes)));

  // Octet 3 present and correct
  EXPECT_EQ(cap.GetOctet3(), 0x03);

  // Release 17 octet-7 bits: all false (octet 7 absent)
  EXPECT_FALSE(cap.SupportsNssrg());
  EXPECT_FALSE(cap.SupportsNsag());
  EXPECT_FALSE(cap.SupportsUas());
  EXPECT_FALSE(cap.SupportsMpsIndicatorUpdate());
}

// Stage 1 test 3: Five-octet 5GMM Capability with all Release 17 bits set
// TS 24.501 table 9.11.3.1.1, octet 7: MPSIU=bit8, UAS=bit7, NSAG=bit6,
// NSSRG=bit1 octet7 = 0xE1 = 0x80(MPSIU) | 0x40(UAS) | 0x20(NSAG) | 0x01(NSSRG)
TEST(TestSuiteNasMsg, stage1_5gmmCapabilityOctet7AllRel17Bits) {
  // TLV: IEI=0x10, Length=0x05, octets 3-7: 0x03, 0x00, 0x00, 0x00, 0xE1
  uint8_t ie_bytes[] = {0x10, 0x05, 0x03, 0x00, 0x00, 0x00, 0xE1};
  oai::nas::_5gmmCapability cap;
  int decoded = cap.Decode(ie_bytes, sizeof(ie_bytes), true);
  ASSERT_EQ(decoded, static_cast<int>(sizeof(ie_bytes)));

  // Octet 3 present and correct
  EXPECT_EQ(cap.GetOctet3(), 0x03);

  // All four Release 17 bits set in octet 7
  EXPECT_TRUE(cap.SupportsNssrg());               // bit 1 = 0x01
  EXPECT_TRUE(cap.SupportsNsag());                // bit 6 = 0x20
  EXPECT_TRUE(cap.SupportsUas());                 // bit 7 = 0x40
  EXPECT_TRUE(cap.SupportsMpsIndicatorUpdate());  // bit 8 = 0x80
}

// ==========================================================================
// 5GS Mobile Identity declared-length regression tests
// The dispatcher must bound decoding to the IE's declared extent
// (header length + ie_len) and reject any identity whose content does
// not occupy exactly that extent. A containing-buffer length check
// alone accepts a 5G-S-TMSI declaring fewer than its 7 octets whenever
// trailing message bytes exist, consuming the following IEs' data.
// ==========================================================================

// Valid 5G-S-TMSI: declared length 7 and 7 content octets. Decoding must
// succeed and land exactly on the declared extent.
TEST(TestSuiteNasMsg, mobileIdentity5gSTmsiValidDecode) {
  uint8_t packet[] = {
      0x00, 0x07,              // length = 7
      0xf4,                    // 0xf0 | k5gSTmsi
      0x54, 0xc0,              // AMF set id / pointer
      0x0f, 0x11, 0x22, 0x33,  // 5G-TMSI
  };

  oai::nas::_5gsMobileIdentity id = {};
  int decode_result               = id.Decode(packet, sizeof(packet));
  ASSERT_EQ(decode_result, static_cast<int>(sizeof(packet)));
  EXPECT_EQ(id.GetTypeOfIdentity(), k5gSTmsi);
}

// 5G-S-TMSI whose length indicator declares 5 octets while the six bytes
// of the next message IE are physically present in the buffer: the
// containing-buffer check alone passes (11 bytes remain), and the decoder
// would read 2 trailing bytes as 5G-TMSI data and land the cursor inside
// the neighbour IE. The decoder must reject the identity instead.
TEST(TestSuiteNasMsg, mobileIdentity5gSTmsiUnderDeclaredWithTrailingData) {
  uint8_t packet[] = {
      0x00, 0x05,                          // length = 5 (< 7)
      0xf4, 0x54, 0xc0, 0x0f, 0x11,        // 5 declared content octets
      0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,  // trailing next-IE bytes
  };

  oai::nas::_5gsMobileIdentity id = {};
  int decode_result               = id.Decode(packet, sizeof(packet));
  EXPECT_EQ(decode_result, KEncodeDecodeError);
}

// 5G-S-TMSI over-declared: length 9 with all 9 declared octets present,
// while the fixed 7-octet layout consumes only 7. Without the exact
// consumption check the cursor stops 2 octets short of the IE end,
// desyncing every following IE. The decoder must reject it.
TEST(TestSuiteNasMsg, mobileIdentity5gSTmsiOverDeclared) {
  uint8_t packet[] = {
      0x00, 0x09,              // length = 9
      0xf4,                    // 0xf0 | k5gSTmsi
      0x54, 0xc0,              // AMF set id / pointer
      0x0f, 0x11, 0x22, 0x33,  // 5G-TMSI
      0xbb, 0xcc,              // 2 stray octets inside the extent
  };

  oai::nas::_5gsMobileIdentity id = {};
  int decode_result               = id.Decode(packet, sizeof(packet));
  EXPECT_EQ(decode_result, KEncodeDecodeError);
}

// Valid 5G-GUTI: declared length 11 and 11 content octets. Decoding must
// succeed and land exactly on the declared extent.
TEST(TestSuiteNasMsg, mobileIdentity5gGutiValidDecode) {
  uint8_t packet[] = {
      0x00, 0x0b,              // length = 11
      0xf2,                    // 0xf0 | k5gGuti
      0x21, 0xf3, 0x54,        // MCC/MNC
      0x01,                    // AMF region id
      0x54, 0xc0,              // AMF set id / pointer
      0x0f, 0x11, 0x22, 0x33,  // 5G-TMSI
  };

  oai::nas::_5gsMobileIdentity id = {};
  int decode_result               = id.Decode(packet, sizeof(packet));
  ASSERT_EQ(decode_result, static_cast<int>(sizeof(packet)));
  EXPECT_EQ(id.GetTypeOfIdentity(), k5gGuti);
}

// 5G-GUTI under-declared (length 9) with trailing message bytes: the
// fixed 11-octet layout has no containing-buffer guard of its own, so
// without the declared-extent bound the decoder reads 2 bytes beyond the
// IE (into the next IE, or past the buffer when nothing follows).
TEST(TestSuiteNasMsg, mobileIdentity5gGutiUnderDeclaredWithTrailingData) {
  uint8_t packet[] = {
      0x00, 0x09,        // length = 9 (< 11)
      0xf2,              // 0xf0 | k5gGuti
      0x21, 0xf3, 0x54,  // MCC/MNC
      0x01,              // AMF region id
      0x54, 0xc0,        // AMF set id / pointer
      0x0f, 0x11,        // 5G-TMSI (truncated)
      0xaa, 0xbb,        // trailing next-IE bytes
  };

  oai::nas::_5gsMobileIdentity id = {};
  int decode_result               = id.Decode(packet, sizeof(packet));
  EXPECT_EQ(decode_result, KEncodeDecodeError);
}

// Zero declared length: no type-of-identity octet exists at all, so the
// type peek itself must not read beyond the declared extent.
TEST(TestSuiteNasMsg, mobileIdentityZeroLengthRejected) {
  uint8_t packet[] = {
      0x00, 0x00,  // length = 0, nothing follows
  };

  oai::nas::_5gsMobileIdentity id = {};
  int decode_result               = id.Decode(packet, sizeof(packet));
  EXPECT_EQ(decode_result, KEncodeDecodeError);
}

// Valid IMEISV: variable-length identity consuming exactly its declared
// extent; the exact-consumption check must keep accepting it.
TEST(TestSuiteNasMsg, mobileIdentityImeisvValidDecode) {
  uint8_t packet[] = {
      0x00, 0x09,              // length = 9
      0x15,                    //  kImeisv
      0x51, 0x12, 0x34, 0x56,  // IMEI digits
      0x78, 0x90, 0x12, 0x34,  // IMEI digits + SVN
  };

  oai::nas::_5gsMobileIdentity id = {};
  int decode_result               = id.Decode(packet, sizeof(packet));
  ASSERT_EQ(decode_result, static_cast<int>(sizeof(packet)));
  EXPECT_EQ(id.GetTypeOfIdentity(), kImeisv);
}

// =============================================================================
// 5GSM decoders that handle only TLV/TLV-E optional IEs stop decoding at an
// IEI they do not know (here 1EH, a TLV) instead of looping on it
// =============================================================================
extern std::vector<uint8_t> hexStringToByteArray(const std::string& hexString);

TEST(TestSuiteNasMsg, rel1710PduSessionReleaseRequestUnknownIeiStopsDecoding) {
  std::vector<uint8_t> packet = hexStringToByteArray("2e0101d11e020000");
  oai::nas::PduSessionReleaseRequest message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 4);
}

TEST(TestSuiteNasMsg, rel1710PduSessionReleaseCompleteUnknownIeiStopsDecoding) {
  std::vector<uint8_t> packet = hexStringToByteArray("2e0101d41e020000");
  oai::nas::PduSessionReleaseComplete message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 4);
}

TEST(
    TestSuiteNasMsg,
    rel1710PduSessionModificationCommandRejectUnknownIeiStopsDecoding) {
  // 5GSM cause 1AH (insufficient resources) is mandatory
  std::vector<uint8_t> packet = hexStringToByteArray("2e0101cd1a1e020000");
  oai::nas::PduSessionModificationCommandReject message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 5);
}

TEST(
    TestSuiteNasMsg,
    rel1710PduSessionAuthenticationCompleteUnknownIeiStopsDecoding) {
  // The EAP message (LV-E, 4 octets) is mandatory
  std::vector<uint8_t> packet =
      hexStringToByteArray("2e0101c6000402010004" + std::string("1e020000"));
  oai::nas::PduSessionAuthenticationComplete message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 10);
}

TEST(
    TestSuiteNasMsg,
    rel1710PduSessionAuthenticationCommandUnknownIeiStopsDecoding) {
  // The EAP message (LV-E, 4 octets) is mandatory
  std::vector<uint8_t> packet =
      hexStringToByteArray("2e0101c5000401010004" + std::string("1e020000"));
  oai::nas::PduSessionAuthenticationCommand message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 10);
}

TEST(
    TestSuiteNasMsg,
    rel1710PduSessionAuthenticationResultUnknownIeiStopsDecoding) {
  // The decoder reads an EAP message (TLV-E, 4 octets) before the other IEs
  std::vector<uint8_t> packet =
      hexStringToByteArray("2e0101c778000403010004" + std::string("1e020000"));
  oai::nas::PduSessionAuthenticationResult message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 11);
}

TEST(
    TestSuiteNasMsg,
    rel1710PduSessionModificationRejectUnknownIeiStopsDecoding) {
  // 5GSM cause 1AH (insufficient resources) is mandatory
  std::vector<uint8_t> packet = hexStringToByteArray("2e0101ca1a1e020000");
  oai::nas::PduSessionModificationReject message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 5);
}

TEST(
    TestSuiteNasMsg,
    rel1710PduSessionModificationCompleteUnknownIeiStopsDecoding) {
  std::vector<uint8_t> packet = hexStringToByteArray("2e0101cc1e020000");
  oai::nas::PduSessionModificationComplete message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 4);
}

TEST(TestSuiteNasMsg, rel1710PduSessionReleaseRejectUnknownIeiStopsDecoding) {
  // 5GSM cause 2BH (invalid PDU session identity) is mandatory
  std::vector<uint8_t> packet = hexStringToByteArray("2e0101d22b1e020000");
  oai::nas::PduSessionReleaseReject message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 5);
}

TEST(TestSuiteNasMsg, rel1710PduSessionReleaseCommandUnknownIeiStopsDecoding) {
  // 5GSM cause 24H (regular deactivation) is mandatory
  std::vector<uint8_t> packet = hexStringToByteArray("2e0101d3241e020000");
  oai::nas::PduSessionReleaseCommand message = {};
  EXPECT_EQ(message.Decode(packet.data(), packet.size()), 5);
}

// A type 6 IE decoded with its IEI needs 3 octets of header (IEI and a
// 2-octet length): 2 octets are refused before the length is read
TEST(TestSuiteNasMsg, rel1710Type6IeShorterThanItsHeaderIsRejected) {
  const uint8_t packet[]   = {0x78, 0x00, 0x05};
  oai::nas::EapMessage eap = {};
  EXPECT_EQ(eap.Decode(packet, 2, true), KEncodeDecodeError);
}

// =============================================================================
// PDU SESSION MODIFICATION COMMAND (TS 24.501 §8.3.9.1): every IE after the
// header is optional, so each is encoded with its IEI even when it was built
// without one, as the SMF builds the Session-AMBR, QoS rules and QoS flow
// descriptions (LV and LV-E IEs in the PDU SESSION ESTABLISHMENT ACCEPT)
// =============================================================================
TEST(
    TestSuiteNasMsg,
    positiveTestingPduSessionModificationCommandOptionalIesCarryTheirIei) {
  oai::nas::PduSessionModificationCommand command = {};
  command.SetHeader(2, 0);

  // 10 Mbps in each direction (unit 06H = 1 Mbps)
  oai::nas::SessionAmbr session_ambr = {};
  session_ambr.SetUnitForDownlink(0x06);
  session_ambr.SetSessionAmbrForDownlink(10);
  session_ambr.SetUnitForUplink(0x06);
  session_ambr.SetSessionAmbrForUplink(10);
  command.SetSessionAmbr(session_ambr);

  oai::nas::AlwaysOnPduSessionIndication always_on = {};
  always_on.SetApsi(oai::nas::kAlwaysOnPduSessionRequired);
  command.SetAlwaysOnPduSessionIndication(always_on);

  // Default QoS rule 1: match-all packet filter, precedence 255, QFI 1
  oai::nas::PacketFilterComponent component = {};
  component.type = oai::nas::kQosRulePfctiMatchAllType;
  oai::nas::PacketFilterCreateAndModifyAndReplace match_all = {};
  match_all.packet_filter_direction = 0b11;  // bidirectional
  match_all.packet_filter_id        = 1;
  match_all.content.length          = 1;
  match_all.content.packet_filter_components.push_back(component);
  oai::nas::QosRule rule = {};
  rule.SetQosRuleId(1);
  rule.SetRuleOperationCode(
      oai::nas::kQosRuleRuleOperationCodeCreateNewQosRule);
  rule.SetDqrBit(true);
  rule.SetNumberOfPacketFilters(1);
  rule.AddPacketFilterCreateAndModifyAndReplace(match_all);
  rule.SetPrecedence(0xff);
  rule.SetQfi(1);
  oai::nas::QosRules qos_rules = {};
  qos_rules.Set({rule});
  command.SetAuthorizedQosRules(qos_rules);

  // QoS flow 1 with 5QI 9
  oai::nas::QosFlowDescriptionParameter _5qi = {};
  _5qi.Set5qi(9);
  oai::nas::QosFlowDescription flow = {};
  flow.SetQfi(1);
  flow.SetOperationCode(
      oai::nas::
          kQosFlowDescriptionRuleOperationCodeCreateNewQosFlowDescription);
  flow.SetEBit(true);
  flow.SetParametersList({_5qi});
  oai::nas::QosFlowDescriptions flow_descriptions = {};
  flow_descriptions.Set({flow});
  command.SetAuthorizedQosFlowDescriptions(flow_descriptions);

  // Header, then IEs 2A, 8-, 7A and 79 with their IEIs
  const std::vector<uint8_t> expected = hexStringToByteArray(
      "2e0200cb" + std::string("2a0606000a06000a") + "81" +
      "7a000901000631310101ff01" + "790006012041010109");
  std::vector<uint8_t> buf(command.GetLength());
  ASSERT_EQ(buf.size(), expected.size());
  ASSERT_EQ(
      command.Encode(buf.data(), buf.size()),
      static_cast<int>(expected.size()));
  EXPECT_EQ(buf[4], kIeiSessionAmbr);
  EXPECT_EQ(buf[12] >> 4, kIeiAlwaysOnPduSessionIndication);
  EXPECT_EQ(buf[13], kIeiAuthorizedQosRules);
  EXPECT_EQ(buf[25], kIeiAuthorizedQosFlowDescriptions);
  EXPECT_EQ(buf, expected);

  // Decode back without QoS rules: QosRule::Decode skips precedence and QFI
  std::vector<uint8_t> packet = buf;
  packet.erase(packet.begin() + 13, packet.begin() + 25);
  oai::nas::PduSessionModificationCommand decoded = {};
  ASSERT_EQ(
      decoded.Decode(packet.data(), packet.size()),
      static_cast<int>(packet.size()));
  std::optional<oai::nas::SessionAmbr> got_ambr = std::nullopt;
  decoded.GetSessionAmbr(got_ambr);
  ASSERT_TRUE(got_ambr.has_value());
  EXPECT_EQ(got_ambr.value().GetSessionAmbrForDownlink(), 10);
  EXPECT_EQ(got_ambr.value().GetSessionAmbrForUplink(), 10);
  std::optional<oai::nas::AlwaysOnPduSessionIndication> got_always_on =
      std::nullopt;
  decoded.GetAlwaysOnPduSessionIndication(got_always_on);
  ASSERT_TRUE(got_always_on.has_value());
  EXPECT_TRUE(got_always_on.value().IsApsi());
  std::optional<oai::nas::QosFlowDescriptions> got_flows = std::nullopt;
  decoded.GetAuthorizedQosFlowDescriptions(got_flows);
  ASSERT_TRUE(got_flows.has_value());
  std::vector<oai::nas::QosFlowDescription> flows = {};
  got_flows.value().Get(flows);
  ASSERT_EQ(flows.size(), 1u);
  EXPECT_EQ(flows[0].GetQfi(), 1);
  const std::vector<oai::nas::QosFlowDescriptionParameter> parameters =
      flows[0].GetParametersList();
  ASSERT_EQ(parameters.size(), 1u);
  ASSERT_TRUE(parameters[0].Get5qi().has_value());
  EXPECT_EQ(parameters[0].Get5qi().value(), 9);
}

// A Payload container keeps its own copy of the contents (TS 24.501
// 9.11.3.39): the caller may reuse or free its buffer afterwards, and a copy
// of the container encodes the same octets
TEST(TestSuiteNasMsg, positiveTestingPayloadContainerOwnsContents) {
  const uint8_t contents[] = {0x2e, 0x02, 0x00, 0xcb, 0x74, 0x00, 0x00};
  bstring caller_buf       = blk2bstr(contents, sizeof(contents));

  oai::nas::PayloadContainer original;
  original.SetValue(caller_buf);
  caller_buf->data[0] = 0xff;  // the caller reuses its buffer

  oai::nas::PayloadContainer copy = original;

  std::array<uint8_t, 16> buf = {};
  ASSERT_EQ(
      copy.Encode(buf.data(), static_cast<int>(buf.size()), kN1SmInformation),
      static_cast<int>(2 + sizeof(contents)));
  EXPECT_EQ(buf[0], 0x00);  // contents length 7, big-endian
  EXPECT_EQ(buf[1], 0x07);
  EXPECT_TRUE(
      std::equal(contents, contents + sizeof(contents), buf.begin() + 2));

  bstring out = nullptr;
  ASSERT_TRUE(original.GetValue(out));
  ASSERT_NE(out, nullptr);
  ASSERT_EQ(blength(out), static_cast<int>(sizeof(contents)));
  EXPECT_EQ(memcmp(bdata(out), contents, sizeof(contents)), 0);
  bdestroy(out);
  bdestroy(caller_buf);
}
