/*
 * This file is part of MyCppTraderProject
 *
 * Some code is adapted from CppTrader (https://github.com/hongmings/CppTrader)
 * Licensed under the MIT License.
 * Original Copyright (c) 2017-2024 Ivan Shynkarenka
 *
 * My modifications copyright (c) 2025 Tiger Schweiger
 */

#ifndef CPPTRADER_MATCHING_ERRORS_H
#define CPPTRADER_MATCHING_ERRORS_H

#include "utility/iostream.h"

#include <cstdint>

namespace CppTrader {
namespace Matching {

enum class ErrorCode : uint8_t // uint8_t is recommended, default is int
// the function of class: avoiding name conflicts with identical identifiers
// enum: strongly typed, cannot be implicitly converted to int
{

  OK,
  SYMBOL_DUPLICATE,
  SYMBOL_NOT_FOUND,
  ORDER_BOOK_DUPLICATE,
  ORDER_BOOK_NOT_FOUND,
  ORDER_DUPLICATE,
  ORDER_NOT_FOUND,
  ORDER_ID_INVALID,
  ORDER_TYPE_INVALID,
  ORDER_PARAMETER_INVALID,
  ORDER_QUANTITY_INVALID
};

} // namespace Matching
} // namespace CppTrader

// #include "errors.inl"

#endif // CPPTRADER_MATCHING_ERRORS_H
