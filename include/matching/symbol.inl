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
namespace Matching {

inline Symbol::Symbol(uint32_t id, const char name[8]) noexcept : Id(id) {
  std::memcpy(Name, name, sizeof(Name));
}

template <class TOutputStream>
inline TOutputStream &operator<<(TOutputStream &stream, const Symbol &symbol) {
  stream << "Symbol(Id=" << symbol.Id
         << "; Name=" << CppCommon::WriteString(symbol.Name) << ")";
  return stream;
}

} // namespace Matching
} // namespace CppTrader
