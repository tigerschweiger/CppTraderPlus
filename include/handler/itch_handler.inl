/*
 * This file is part of MyCppTraderProject
 *
 * Some code is adapted from CppTrader (https://github.com/hongmings/CppTrader)
 * Licensed under the MIT License.
 * Original Copyright (c) 2017-2024 Ivan Shynkarenka
 *
 * My modifications copyright (c) 2025 Tiger Schweiger
 */

namespace CppTrader {
namespace ITCH {

inline size_t ITCHHandler::ReadTimestamp(const void *buffer, uint64_t &value) {
  if (CppCommon::Endian::IsBigEndian()) {
    ((uint8_t *)&value)[0] = 0;
    ((uint8_t *)&value)[1] = 0;
    ((uint8_t *)&value)[2] = 0;
    ((uint8_t *)&value)[3] = 0;
    ((uint8_t *)&value)[4] = 0;
    ((uint8_t *)&value)[5] =
        ((const uint8_t *)
             buffer)[0]; // transfer this uint64_t(8 bytes) to a byte array
    ((uint8_t *)&value)[6] = ((const uint8_t *)buffer)[1];
    ((uint8_t *)&value)[7] = ((const uint8_t *)buffer)[2];
  } else {
    ((uint8_t *)&value)[0] = ((const uint8_t *)buffer)[2];
    ((uint8_t *)&value)[1] = ((const uint8_t *)buffer)[1];
    ((uint8_t *)&value)[2] = ((const uint8_t *)buffer)[0];
    ((uint8_t *)&value)[3] = 0;
    ((uint8_t *)&value)[4] = 0;
    ((uint8_t *)&value)[5] = 0;
    ((uint8_t *)&value)[6] = 0;
    ((uint8_t *)&value)[7] = 0;
  }

  return 6;
}

template <size_t N> // non-type template parameter; type parameter: typename
inline size_t ITCHHandler::ReadString(const void *buffer, char (&value)[N]) {
  // correct: reference to array
  // this is illegal: char& value[N], which means array of references
  std::memcpy(value, buffer, N); // Array-to-Pointer Decay, char& [] -> char*
  return N;
}

} // namespace ITCH
} // namespace CppTrader
