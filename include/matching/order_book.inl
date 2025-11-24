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
// Pointer to the order book bid price level with the given price or nullptr
inline const LevelNode *OrderBook::GetBid(uint64_t price) const noexcept {
  auto it = _bids.find(LevelNode(
      LevelType::BID,
      price)); // find return:const_iterator(this, InternalFind(item));
  return (it != _bids.end()) ? it.operator->()
                             : nullptr; // return _bids's _node, how would _bids
                                        // be inserted?_bids.insert(*level_ptr)
}
// Pointer to the order book ask price level with the given price or nullptr
inline const LevelNode *OrderBook::GetAsk(uint64_t price) const noexcept {
  auto it = _asks.find(LevelNode(LevelType::ASK, price));
  return (it != _asks.end()) ? it.operator->() : nullptr;
}

inline const LevelNode *
OrderBook::GetBuyStopLevel(uint64_t price) const noexcept {
  auto it = _buy_stop.find(LevelNode(LevelType::ASK, price));
  return (it != _buy_stop.end()) ? it.operator->() : nullptr;
}

inline const LevelNode *
OrderBook::GetSellStopLevel(uint64_t price) const noexcept {
  auto it = _sell_stop.find(LevelNode(LevelType::BID, price));
  return (it != _sell_stop.end()) ? it.operator->() : nullptr;
}

inline const LevelNode *
OrderBook::GetTrailingBuyStopLevel(uint64_t price) const noexcept {
  auto it = _trailing_buy_stop.find(LevelNode(LevelType::ASK, price));
  return (it != _trailing_buy_stop.end()) ? it.operator->() : nullptr;
}

inline const LevelNode *
OrderBook::GetTrailingSellStopLevel(uint64_t price) const noexcept {
  auto it = _trailing_sell_stop.find(LevelNode(LevelType::BID, price));
  return (it != _trailing_sell_stop.end()) ? it.operator->() : nullptr;
}

inline LevelNode *OrderBook::GetNextLevel(LevelNode *level) noexcept {
  if (level->IsBid()) {
    Levels::reverse_iterator it(
        &_bids, level); // Levels is a bin tree class and has iterator function
    ++it;               // go to next level
    return it.operator->();
  } else {
    Levels::iterator it(&_buy_stop, level);
    ++it;
    return it.operator->();
  }
}

inline LevelNode *
OrderBook::GetNextTrailingStopLevel(LevelNode *level) noexcept {
  if (level->IsBid()) {
    Levels::reverse_iterator it(&_trailing_sell_stop, level);
    ++it;
    return it.operator->();
  } else {
    Levels::iterator it(&_trailing_buy_stop, level);
    ++it;
    return it.operator->();
  }
}

inline void OrderBook::UpdateLastPrice(const Order &order,
                                       uint64_t price) noexcept {
  if (order.IsBuy())
    _last_bid_price = price;
  else
    _last_ask_price = price;
}

inline void OrderBook::UpdateMatchingPrice(const Order &order,
                                           uint64_t price) noexcept {
  if (order.IsBuy())
    _matching_bid_price = price;
  else
    _matching_ask_price = price;
}

inline uint64_t OrderBook::GetMarketPriceBid() const noexcept {
  uint64_t matching_price = _matching_bid_price;
  uint64_t best_price = (_best_bid != nullptr) ? _best_bid->Price : 0;
  return std::max(matching_price, best_price);
}

inline uint64_t OrderBook::GetMarketPriceAsk() const noexcept {
  uint64_t matching_price = _matching_ask_price;
  uint64_t best_price = (_best_ask != nullptr)
                            ? _best_ask->Price
                            : std::numeric_limits<uint64_t>::max();
  return std::min(matching_price, best_price);
}

inline uint64_t OrderBook::GetMarketTrailingStopPriceBid() const noexcept {
  uint64_t last_price = _last_bid_price;
  uint64_t best_price = (_best_bid != nullptr) ? _best_bid->Price : 0;
  return std::min(last_price, best_price);
}

inline uint64_t OrderBook::GetMarketTrailingStopPriceAsk() const noexcept {
  uint64_t last_price = _last_ask_price;
  uint64_t best_price = (_best_ask != nullptr)
                            ? _best_ask->Price
                            : std::numeric_limits<uint64_t>::max();
  return std::max(last_price, best_price);
}

inline void OrderBook::ResetMatchingPrice() noexcept {
  _matching_bid_price = 0;
  _matching_ask_price = std::numeric_limits<uint64_t>::max();
}

} // namespace Matching
} // namespace CppTrader