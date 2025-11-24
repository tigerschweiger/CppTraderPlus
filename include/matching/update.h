/*
 * This file is part of MyCppTraderProject
 *
 * Some code is adapted from CppTrader (https://github.com/hongmings/CppTrader)
 * Licensed under the MIT License.
 * Original Copyright (c) 2017-2024 Ivan Shynkarenka
 *
 * My modifications copyright (c) 2025 Tiger Schweiger
 */

#ifndef CPPTRADER_MATCHING_UPDATE_H
#define CPPTRADER_MATCHING_UPDATE_H

#include "utility/iostream.h"

#include <cstdint>

namespace CppTrader {
namespace Matching {

//! Update type
enum class UpdateType : uint8_t { NONE, ADD, UPDATE, DELETE };

template <class TOutputStream>
TOutputStream &operator<<(TOutputStream &stream, UpdateType type);

} // namespace Matching
} // namespace CppTrader

// #include "update.inl"

#endif // CPPTRADER_MATCHING_UPDATE_H