/*
 * This file is part of MyCppTraderProject
 *
 * Some code is adapted from CppTrader (https://github.com/hongmings/CppTrader)
 * Licensed under the MIT License.
 * Original Copyright (c) 2017-2024 Ivan Shynkarenka
 *
 * My modifications copyright (c) 2025 Tiger Schweiger
 */

#include "containers/hashmap.h"
#include "fast_hash.h"
#include "market_handler.h"
#include "memory/allocator_pool.h"

#ifndef CPPTRADER_MATCHING_MARKET_MANAGER_H
#define CPPTRADER_MATCHING_MARKET_MANAGER_H

namespace CppTrader {
namespace Matching {
class MarketManager {
  friend class OrderBook;

public:
  typedef std::vector<Symbol *> Symbols;
  typedef std::vector<OrderBook *> OrderBooks;
  typedef CppCommon::HashMap<uint64_t, OrderNode *, FastHash>
      Orders; // where the orders is inserted, using insert function in
              // hashmap,inl

  MarketManager();
  MarketManager(MarketHandler &market_handler);
  MarketManager(const MarketManager &) = delete;
  MarketManager(MarketManager &&) = delete;
  ~MarketManager();

  MarketManager &operator=(const MarketManager &) = delete;
  MarketManager &operator=(MarketManager &&) = delete;

  const Symbols &get_symbols() const noexcept { return _symbols; }
  const OrderBooks &get_order_books() const noexcept { return _order_books; }
  const Orders &get_orders() const noexcept { return _orders; }

  const Symbol *GetSymbol(uint32_t id) const noexcept;
  // Is guaranteed not to throw exceptions, allowing the compiler to perfom more
  // aggressive optimizations, such  as move semantics optimizations Returning
  // by reference avoids unnecessary copies
  const OrderBook *GetOrderBook(uint32_t id) const noexcept;
  const Order *GetOrder(uint32_t id) const noexcept;

  ErrorCode AddSymbol(const Symbol &symbol);
  // ErrorCode DeleteSymbol(const Symbol &symbol);

  ErrorCode AddOrderBook(const Symbol &symbol);
  // ErrorCode DeleteOrderBook(uint32_t id);

  ErrorCode AddOrder(const Order &order);
  ErrorCode ExecuteOrder(uint64_t id, uint64_t quantity);
  ErrorCode ExecuteOrder(uint64_t id, uint64_t price, uint64_t quantity);
  ErrorCode ReduceOrder(uint64_t id, uint64_t quantity);
  ErrorCode DeleteOrder(uint64_t id);
  ErrorCode ReplaceOrder(uint64_t id, uint64_t new_id, uint64_t new_price,
                         uint64_t new_quantity);
  ErrorCode ReplaceOrder(uint64_t id, const Order &new_order);
  // ErrorCode ModifyOrder(uint64_t id, uint64_t new_price, uint64_t
  // new_quantity); ErrorCode MitigateOrder(uint64_t id, uint64_t new_price,
  // uint64_t new_quantity);

  bool IsMatchingEnabled() const noexcept { return _matching; }
  void EnableMatching() {
    _matching = true;
    Match();
  }
  void DisableMatching() { _matching = false; }

  void Match();

private:
  // Market handler
  static MarketHandler _default;
  MarketHandler &_market_handler;

  // Auxiliary memory manager
  CppCommon::DefaultMemoryManager _auxiliary_memory_manager;

  // Bid/Ask price levels
  CppCommon::PoolMemoryManager<CppCommon::DefaultMemoryManager>
      _level_memory_manager;
  CppCommon::PoolAllocator<LevelNode, CppCommon::DefaultMemoryManager>
      _level_pool;

  // Symbols
  Symbols _symbols; // written in the line:_symbols[symbol.Id] = symbol_ptr;
  CppCommon::PoolMemoryManager<CppCommon::DefaultMemoryManager>
      _symbol_memory_manager; // what is this memory??
  CppCommon::PoolAllocator<Symbol, CppCommon::DefaultMemoryManager>
      _symbol_pool;

  // Order books
  OrderBooks _order_books; // written in the line:_order_books[symbol.Id] =
                           // order_book_ptr;
  CppCommon::PoolAllocator<OrderBook, CppCommon::DefaultMemoryManager>
      _order_book_pool;
  CppCommon::PoolMemoryManager<CppCommon::DefaultMemoryManager>
      _order_book_memory_manager;

  // Orders
  Orders _orders;
  CppCommon::PoolAllocator<OrderNode, CppCommon::DefaultMemoryManager>
      _order_pool;
  CppCommon::PoolMemoryManager<CppCommon::DefaultMemoryManager>
      _order_memory_manager;

  ErrorCode AddMarketOrder(const Order &order, bool recursive);
  ErrorCode AddLimitOrder(const Order &order, bool recursive);
  ErrorCode AddStopOrder(const Order &order, bool recursive);
  ErrorCode AddStopLimitOrder(const Order &order, bool recursive);
  ErrorCode ReduceOrder(uint64_t id, uint64_t quantity, bool recursive);
  ErrorCode DeleteOrder(uint64_t id, bool recursive);
  ErrorCode ReplaceOrder(uint64_t id, uint64_t new_id, uint64_t new_price,
                         uint64_t new_quantity, bool recursive);
  ErrorCode ModifyOrder(uint64_t id, uint64_t new_price, uint64_t new_quantity,
                        bool mitigate, bool recursive);

  // Macthing:
  bool _matching;

  void Match(OrderBook *order_book_ptr);
  void MatchMarket(OrderBook *order_book_ptr, Order *order_ptr);
  void MatchLimit(OrderBook *order_book_ptr, Order *order_ptr);
  void MatchOrder(OrderBook *order_book_ptr, Order *order_ptr);

  bool ActivateStopOrders(OrderBook *order_book_ptr);
  bool ActivateStopOrders(OrderBook *order_book_ptr, LevelNode *level_ptr,
                          uint64_t stop_price);
  bool ActivateStopOrder(OrderBook *order_book_ptr, OrderNode *order_ptr);
  bool ActivateStopLimitOrder(OrderBook *order_book_ptr, OrderNode *order_ptr);

  uint64_t CalculateMatchingChain(OrderBook *order_book_ptr,
                                  LevelNode *level_ptr, uint64_t price,
                                  uint64_t volumn);
  uint64_t CalculateMatchingChain(OrderBook *order_book_ptr,
                                  LevelNode *bid_level_ptr,
                                  LevelNode *ask_level_ptr);
  void ExecuteMatchingChain(OrderBook *order_book_ptr, LevelNode *level_ptr,
                            uint64_t price, uint64_t volumn);
  void RecalculateTrailingStopPrice(OrderBook *order_book_ptr,
                                    LevelNode *level_ptr);

  void UpdateLevel(const OrderBook &order_book,
                   const LevelUpdate &update) const;
};

} // namespace Matching
} // namespace CppTrader

#include "market_manager.inl"

#endif // CPPTRADER_MATCHING_MARKET_MANAGER_H