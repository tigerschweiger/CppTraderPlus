/*
 * This file is part of MyCppTraderProject
 *
 * Some code is adapted from CppTrader (https://github.com/hongmings/CppTrader)
 * Licensed under the MIT License.
 * Original Copyright (c) 2017-2024 Ivan Shynkarenka
 *
 * My modifications copyright (c) 2025 Tiger Schweiger
 */

#ifndef CPPTRADER_MATCHING_SYMBOL_H
#define CPPTRADER_MATCHING_SYMBOL_H

#include "utility/iostream.h"

#include <cstdint>
#include <cstring> //In symbol.inl std::memcpy could be used

namespace CppTrader {
namespace Matching {
// The Symbol represents a type of stock, with its id determined by StockLocate
// and it is unique across the entire NASDAQ
struct Symbol {
  // Symbol Id:
  uint32_t Id;
  // Symbol name:
  char Name[8];

  Symbol() noexcept = default;
  Symbol(uint32_t id, const char name[8]) noexcept;
  Symbol(const Symbol &) noexcept = default;
  Symbol(Symbol &&) noexcept = default;
  ~Symbol() noexcept = default;

  Symbol &operator=(const Symbol &) noexcept = default;
  Symbol &operator=(Symbol &&) noexcept = default;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream, const Symbol &symbol);
};
} // namespace Matching
} // namespace CppTrader

#include "symbol.inl"

#endif // CPPTRADER_MATCHING_SYMBOL_H