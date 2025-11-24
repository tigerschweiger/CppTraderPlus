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

inline MarketManager::MarketManager(MarketHandler &market_handler)
    : _market_handler(market_handler), _auxiliary_memory_manager(),
      _level_memory_manager(_auxiliary_memory_manager),
      _level_pool(_level_memory_manager),
      _symbol_memory_manager(_auxiliary_memory_manager),
      _symbol_pool(_symbol_memory_manager),
      _order_book_memory_manager(_auxiliary_memory_manager),
      _order_book_pool(_order_book_memory_manager),
      _order_memory_manager(_auxiliary_memory_manager),
      _order_pool(_order_memory_manager), _orders(16384, 0), _matching(false) {}

inline const OrderBook *
MarketManager::GetOrderBook(uint32_t id) const noexcept {
  return ((id < _order_books.size()) ? _order_books[id] : nullptr);
}

} // namespace Matching
} // namespace CppTrader