/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#include "PayloadContainer.hpp"

#include "3gpp_24.501.hpp"
#include "common_defs.hpp"
#include "logger_base.hpp"

using namespace oai::nas;

namespace {
//------------------------------------------------------------------------------
// PayloadContainer owns every bstring it stores, and the entry structs
// (IE_t, PayloadContainerEntry) own their own bstrings, so plain copies are
// deep everywhere. Setters take ownership of the bstrings handed to them;
// entries handed out through GetValue(std::vector<PayloadContainerEntry>&)
// are independent copies owned by the caller.
void DestroyPayloadContainerEntries(
    std::vector<PayloadContainerEntry>& entries) {
  entries.clear();  // owning element destructors release every bstring
}
}  // namespace

//------------------------------------------------------------------------------
PayloadContainer::PayloadContainer() : Type6NasIe() {
  content_  = std::nullopt;
  contents_ = std::nullopt;
  SetLengthIndicator(kPayloadContainerContentMinimumLength);
}

//------------------------------------------------------------------------------
PayloadContainer::PayloadContainer(uint8_t iei) : Type6NasIe(iei) {
  content_  = std::nullopt;
  contents_ = std::nullopt;
  SetLengthIndicator(kPayloadContainerContentMinimumLength);
}

//------------------------------------------------------------------------------
PayloadContainer::PayloadContainer(const bstring& b) : Type6NasIe() {
  content_  = std::optional<bstring>(b);
  contents_ = std::nullopt;
  SetLengthIndicator(
      (blength(b) > kPayloadContainerContentMinimumLength) ?
          blength(b) :
          kPayloadContainerContentMinimumLength);
}

//------------------------------------------------------------------------------
PayloadContainer::PayloadContainer(uint8_t iei, const bstring& b)
    : Type6NasIe(iei) {
  content_  = std::optional<bstring>(b);
  contents_ = std::nullopt;
  SetLengthIndicator(
      (blength(b) > kPayloadContainerContentMinimumLength) ?
          blength(b) :
          kPayloadContainerContentMinimumLength);
}

//------------------------------------------------------------------------------
PayloadContainer::PayloadContainer(
    const std::vector<PayloadContainerEntry>& contents)
    : Type6NasIe() {
  content_ = std::nullopt;
  if (contents.size() == 0) return;
  int length = 1;  // for number of entries
  contents_  = std::optional<std::vector<PayloadContainerEntry>>(contents);
  for (int i = 0; i < contents.size(); i++) {
    length = length + 2 +
             contents.at(i).length;  // 2 for Length of Payload container entry
  }
  SetLengthIndicator(length);
}

//------------------------------------------------------------------------------
PayloadContainer::PayloadContainer(
    uint8_t iei, const std::vector<PayloadContainerEntry>& contents)
    : Type6NasIe(iei) {
  content_ = std::nullopt;
  if (contents.size() == 0) return;

  int length = 1;  // for number of entries
  contents_  = std::optional<std::vector<PayloadContainerEntry>>(contents);
  for (int i = 0; i < contents.size(); i++) {
    length = length + 2 +
             contents.at(i).length;  // 2 for Length of Payload container entry
  }
  SetLengthIndicator(length);
}

//------------------------------------------------------------------------------
void PayloadContainer::ReleaseStorage() {
  if (content_.has_value() && content_.value() != NULL)
    bdestroy(content_.value());
  if (contents_.has_value()) DestroyPayloadContainerEntries(contents_.value());
}

PayloadContainer::~PayloadContainer() {
  ReleaseStorage();
}

PayloadContainer::PayloadContainer(const PayloadContainer& other)
    : Type6NasIe(other) {
  DeepCopyFrom(other);
}

PayloadContainer& PayloadContainer::operator=(const PayloadContainer& other) {
  if (this != &other) {
    Type6NasIe::operator=(other);
    ReleaseStorage();
    DeepCopyFrom(other);
  }
  return *this;
}

PayloadContainer::PayloadContainer(PayloadContainer&& other) noexcept
    : Type6NasIe(std::move(other)),
      content_(std::move(other.content_)),
      contents_(std::move(other.contents_)) {
  other.content_.reset();
  other.contents_.reset();
}

PayloadContainer& PayloadContainer::operator=(
    PayloadContainer&& other) noexcept {
  if (this != &other) {
    Type6NasIe::operator=(std::move(other));
    ReleaseStorage();
    content_  = std::move(other.content_);
    contents_ = std::move(other.contents_);
    other.content_.reset();
    other.contents_.reset();
  }
  return *this;
}

void PayloadContainer::DeepCopyFrom(const PayloadContainer& other) {
  if (other.content_.has_value() && other.content_.value() != NULL) {
    bstring c = bstrcpy(other.content_.value());
    if (c != NULL) content_ = std::optional<bstring>(c);
  }
  if (other.contents_.has_value())
    contents_ = other.contents_;  // deep via owning entry copies
}

//------------------------------------------------------------------------------
void PayloadContainer::SetValue(const bstring& cnt) {
  if (content_.has_value() && content_.value() != NULL)
    bdestroy(content_.value());
  content_ = std::optional<bstring>(cnt);
  SetLengthIndicator(
      (blength(cnt) > kPayloadContainerContentMinimumLength) ?
          blength(cnt) :
          kPayloadContainerContentMinimumLength);
}

//------------------------------------------------------------------------------
void PayloadContainer::SetValue(
    const std::vector<PayloadContainerEntry>& content) {
  if (content.size() == 0) return;
  int length = 1;  // for number of entries
  contents_  = std::optional<std::vector<PayloadContainerEntry>>(content);
  for (int i = 0; i < content.size(); i++) {
    length = length + 2 +
             content.at(i).length;  // 2 for Length of Payload container entry
  }
  SetLengthIndicator(length);
}

//------------------------------------------------------------------------------
bool PayloadContainer::GetValue(
    std::vector<PayloadContainerEntry>& content) const {
  if (contents_.has_value()) {
    // replaces the output; deep via owning entry copies
    content = contents_.value();
    return true;
  }
  return false;
}

//------------------------------------------------------------------------------
bool PayloadContainer::GetValue(bstring& cnt) const {
  if (content_.has_value()) {
    cnt = bstrcpy(content_.value());
    return true;
  }
  return false;
}

//------------------------------------------------------------------------------
int PayloadContainer::Encode(uint8_t* buf, int len, uint8_t type) const {
  oai::logger::logger_common::nas().debug("Encoding %s", GetIeName().c_str());

  int encoded_size = 0;
  // Validate the buffer's length and Encode IEI/Length
  int len_pos = 0;
  int encoded_header_size =
      Type6NasIe::Encode(buf + encoded_size, len, len_pos);
  if (encoded_header_size == KEncodeDecodeError) return KEncodeDecodeError;
  encoded_size += encoded_header_size;

  if (content_.has_value()) {
    uint8_t* buf_tmp = (uint8_t*) bdata(content_.value());
    if (buf_tmp != nullptr)
      memcpy(buf + encoded_size, buf_tmp, blength(content_.value()));
    encoded_size += blength(content_.value());
  } else if (contents_.has_value()) {
    // Number of entries
    ENCODE_U8(buf + encoded_size, contents_.value().size(), encoded_size);

    for (int i = 0; i < contents_.value().size(); i++) {
      // Length of Payload container entry (2 octets, covers all octets after
      // this field)
      ENCODE_U16(
          buf + encoded_size, contents_.value().at(i).length, encoded_size);
      // Number of optional IEs and Payload container type
      uint8_t octet = 0;
      octet = ((contents_.value().at(i).optionalIE.size() & 0x0f) << 4) |
              contents_.value().at(i).payloadContainerType;
      ENCODE_U8(buf + encoded_size, octet, encoded_size);
      // Optional IEs
      for (int j = 0; j < contents_.value().at(i).optionalIE.size(); j++) {
        // Type
        ENCODE_U8(
            buf + encoded_size,
            contents_.value().at(i).optionalIE.at(j).ie_type, encoded_size);
        // Length
        ENCODE_U8(
            buf + encoded_size, contents_.value().at(i).optionalIE.at(j).ie_len,
            encoded_size);
        // Value
        int size = encode_bstring(
            contents_.value().at(i).optionalIE.at(j).ie_value,
            (buf + encoded_size), len - encoded_size);
        encoded_size += size;
      }
      // Payload container entry contents
      if (contents_.value().at(i).contents != NULL) {
        if ((len - encoded_size) < blength(contents_.value().at(i).contents))
          return KEncodeDecodeError;
        memcpy(
            buf + encoded_size, bdata(contents_.value().at(i).contents),
            blength(contents_.value().at(i).contents));
        encoded_size += blength(contents_.value().at(i).contents);
      }
    }
  }

  // Encode length
  int encoded_len_ie = 0;
  ENCODE_U16(buf + len_pos, encoded_size - GetHeaderLength(), encoded_len_ie);
  oai::logger::logger_common::nas().debug(
      "Encoded %s, len (%d)", GetIeName().c_str(), encoded_size);
  return encoded_size;
}

//------------------------------------------------------------------------------
int PayloadContainer::Decode(
    const uint8_t* const buf, int len, bool is_iei, uint8_t type) {
  oai::logger::logger_common::nas().debug("Decoding %s", GetIeName().c_str());
  int decoded_size = 0;

  // IEI and Length
  uint16_t ie_len         = 0;
  int decoded_header_size = Type6NasIe::Decode(buf + decoded_size, len, is_iei);
  if (decoded_header_size == KEncodeDecodeError) return KEncodeDecodeError;
  decoded_size += decoded_header_size;
  ie_len = GetLengthIndicator();
  // Restrict this IE's decoding to its declared extent: the buffer may hold
  // further UL NAS TRANSPORT IEs beyond this Payload Container.
  len = decoded_header_size + ie_len;

  if (type != kMultiplePayloads) {  // not multiple payloads
    uint8_t octet = 0;
    if (content_.has_value() && content_.value() != NULL)
      bdestroy(content_.value());
    content_ = std::optional<bstring>(blk2bstr(buf + decoded_size, ie_len));
    decoded_size += ie_len;
    return decoded_size;
  }

  // Multiple payloads
  std::vector<PayloadContainerEntry> CONTENT_tmp;
  if (!DecodeMultiplePayloads(buf, decoded_size, len, CONTENT_tmp)) {
    DestroyPayloadContainerEntries(CONTENT_tmp);
    return KEncodeDecodeError;
  }
  if (contents_.has_value()) DestroyPayloadContainerEntries(contents_.value());
  contents_.emplace(std::move(CONTENT_tmp));
  oai::logger::logger_common::nas().debug(
      "Decoded %s (len %d)", GetIeName().c_str(), decoded_size);
  return decoded_size;
}

//------------------------------------------------------------------------------
// Decodes the multiple-payloads entry list into entries, advancing
// decoded_size by the consumed octets. Returns false on malformed input; on
// failure entries may hold partial state that the caller must release via
// DestroyPayloadContainerEntries().
bool PayloadContainer::DecodeMultiplePayloads(
    const uint8_t* const buf, int& decoded_size, int len,
    std::vector<PayloadContainerEntry>& entries) {
  uint8_t num_entries = {};
  if (decoded_size >= len) return false;
  DECODE_U8(buf + decoded_size, num_entries, decoded_size);

  while (num_entries) {
    if ((decoded_size + 2) > len) return false;
    uint16_t length_entry = 0;
    DECODE_U16(buf + decoded_size, length_entry, decoded_size);
    uint8_t octet = 0;

    int entry_end = decoded_size + length_entry;
    if (entry_end > len || length_entry == 0) return false;

    entries.emplace_back();
    PayloadContainerEntry& payloadcontainerentry = entries.back();
    // Number of optional IEs and Payload container type
    DECODE_U8(buf + decoded_size, octet, decoded_size);
    payloadcontainerentry.payloadContainerType = octet & 0x0f;
    uint8_t num_optional                       = (octet & 0xf0) >> 4;
    payloadcontainerentry.length               = length_entry;

    while (num_optional) {
      IE_t value;  // fresh each iteration: ie_value starts NULL
      if ((decoded_size + 2) > entry_end) return false;
      DECODE_U8(buf + decoded_size, value.ie_type, decoded_size);
      DECODE_U8(buf + decoded_size, value.ie_len, decoded_size);

      if ((decoded_size + value.ie_len) > entry_end) return false;
      int decoded_bstring_size = decode_bstring(
          &value.ie_value, value.ie_len, (buf + decoded_size),
          len - decoded_size);
      if (decoded_bstring_size < 0) return false;
      decoded_size += decoded_bstring_size;
      payloadcontainerentry.optionalIE.push_back(std::move(value));
      num_optional--;
    }
    // Payload container entry contents: the remaining octets of the entry
    int entry_contents_size = entry_end - decoded_size;
    if (entry_contents_size <= 0) return false;
    payloadcontainerentry.contents =
        blk2bstr(buf + decoded_size, entry_contents_size);
    if (payloadcontainerentry.contents == NULL) return false;
    decoded_size += entry_contents_size;
    num_entries--;
  }
  return decoded_size == len;
}
