/*
 * This file is part of MyCppTraderProject
 *
 * Some code is adapted from CppTrader (https://github.com/hongmings/CppTrader)
 * Licensed under the MIT License.
 * Original Copyright (c) 2017-2024 Ivan Shynkarenka
 *
 * My modifications copyright (c) 2025 Tiger Schweiger
 */

#ifndef CPPTRADER_MATCHING_ORDER_H
#define CPPTRADER_MATCHING_ORDER_H

#include "containers/list.h"
#include "error.h"
#include "utility/iostream.h"

#include <algorithm>
#include <cstdint>
#include <limits>

namespace CppTrader {
namespace Matching {
enum class OrderSide : uint8_t { BUY, SELL };

template <class TOutputStream>
TOutputStream &operator<<(TOutputStream &stream, OrderSide side);

enum class OrderType : uint8_t {
  MARKET,        // matched with the best price in the market
  LIMIT,         // matched unitl a limited price occurs
  STOP,          // submit a market order when the price reaches a "stop price"
  STOP_LIMIT,    // submit a limit order when the price reaches a "stop price"
  TRAILING_STOP, // submit a market order when the price reaches a "stop price",
                 // which adjusts dynamically with market
  TRAILING_STOP_LIMIT // submit a limit order when the price reaches a "stop
                      // price", which adjusts dynamically with market
};

template <class TOutputStream>
TOutputStream &operator<<(TOutputStream &stream, OrderType type);

enum class OrderTimeInForce : uint8_t {
  GTC, // good till cancelled; default, remain on the market until executed or
       // manually cancelled
  IOC, // immediate or cancel; execute immediately, cancel the rest
  FOK, // fill or kill; Execute immediately in full(one matching attempt is
       // allowed), or cancel the entire order
  AON  // all or none; can wait until fully matched at once or cancel entirely
};

template <class TOutputStream>
TOutputStream &operator<<(TOutputStream &stream, OrderTimeInForce tif);

struct Order {
  uint64_t Id;
  uint32_t SymbolId;
  OrderType Type;
  OrderSide Side;
  uint64_t Price;
  uint64_t StopPrice;
  uint64_t Quantity;
  uint64_t ExecuteQuantity;
  uint64_t LeavesQuantity;

  OrderTimeInForce TimeInForce;

  uint64_t MaxVisibleQuantity;
  uint64_t GetHiddenQuantity() const noexcept {
    return (LeavesQuantity > MaxVisibleQuantity)
               ? (LeavesQuantity - MaxVisibleQuantity)
               : 0;
  }
  uint64_t GetVisibleQuantity() const noexcept {
    return std::min(LeavesQuantity, MaxVisibleQuantity);
  }

  uint64_t Slippage;
  int64_t TrailingDistance;
  int64_t TrailingStep;

  Order() noexcept = default;
  Order(uint64_t id, uint32_t symbol, OrderType type, OrderSide side,
        uint64_t price, uint64_t stop_price, uint64_t quantity,
        OrderTimeInForce tif = OrderTimeInForce::GTC,
        uint64_t max_visible_quantity = std::numeric_limits<uint64_t>::max(),
        uint64_t slippage = std::numeric_limits<uint64_t>::max(),
        int64_t trailing_distance = 0, int64_t trailing_step = 0) noexcept;
  Order(const Order &) noexcept = default;
  Order(Order &&) noexcept = default;
  ~Order() noexcept = default;

  Order &operator=(const Order &) noexcept = default;
  Order &operator=(Order &&) noexcept = default;

  //! Is the market order?
  bool IsMarket() const noexcept { return Type == OrderType::MARKET; }
  //! Is the limit order?
  bool IsLimit() const noexcept { return Type == OrderType::LIMIT; }
  //! Is the stop order?
  bool IsStop() const noexcept { return Type == OrderType::STOP; }
  //! Is the stop-limit order?
  bool IsStopLimit() const noexcept { return Type == OrderType::STOP_LIMIT; }
  //! Is the trailing stop order?
  bool IsTrailingStop() const noexcept {
    return Type == OrderType::TRAILING_STOP;
  }
  //! Is the trailing stop-limit order?
  bool IsTrailingStopLimit() const noexcept {
    return Type == OrderType::TRAILING_STOP_LIMIT;
  }

  //! Is the 'Good-Till-Cancelled' order?
  bool IsGTC() const noexcept { return TimeInForce == OrderTimeInForce::GTC; }
  //! Is the 'Immediate-Or-Cancel' order?
  bool IsIOC() const noexcept { return TimeInForce == OrderTimeInForce::IOC; }
  //! Is the 'Fill-Or-Kill' order?
  bool IsFOK() const noexcept { return TimeInForce == OrderTimeInForce::FOK; }
  //! Is the 'All-Or-None' order?
  bool IsAON() const noexcept { return TimeInForce == OrderTimeInForce::AON; }

  //! Is the 'Iceberg' order?
  bool IsIceberg() const noexcept {
    return MaxVisibleQuantity < std::numeric_limits<uint64_t>::max();
  }
  //! Is the order have slippage?
  bool IsSlippage() const noexcept {
    return Slippage < std::numeric_limits<uint64_t>::max();
  }

  //! Is the order with buy side?
  bool IsBuy() const noexcept { return Side == OrderSide::BUY; }
  //! Is the order with sell side?
  bool IsSell() const noexcept { return Side == OrderSide::SELL; }

  ErrorCode Validate() const noexcept;

  // Prepare a new market order:
  static Order
  Market(uint64_t id, uint32_t symbol, OrderSide side, uint64_t quantity,
         uint64_t slippage = std::numeric_limits<uint64_t>::max()) noexcept;

  //! Prepare a new buy market order
  static Order
  BuyMarket(uint64_t id, uint32_t symbol, uint64_t quantity,
            uint64_t slippage = std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new sell market order
  static Order
  SellMarket(uint64_t id, uint32_t symbol, uint64_t quantity,
             uint64_t slippage = std::numeric_limits<uint64_t>::max()) noexcept;

  // Prepare a new limit order:
  // static factory function: Encapsulate the process of creating objects, just
  // like a factory mass-producing products This function is not called on a
  // specific Order instance, it belongs to Class itself, which does not need to
  // construct an Order case firstly but Order::Limit Advantages: 1 More
  // semantic meaningful naming 2 Avoid constructor overload ambiguity:  you
  // cannot define multiple constructors with the same number and types of
  // parameters, but with static factory methods, you can give each a distinct
  // name.
  static Order
  Limit(uint64_t id,
        uint32_t symbol, // uint16_t could be passed, which will undergo integer
                         // promotion.
        OrderSide side,  // uint32_t could be passed, which result in data loss.
        uint64_t price,  // if explicit, the types must match exactly, otherwise
                         // it won't complie.
        uint64_t quantity, OrderTimeInForce tif = OrderTimeInForce::GTC,
        uint64_t max_visible_quantity =
            std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new buy limit order
  static Order BuyLimit(uint64_t id, uint32_t symbol, uint64_t price,
                        uint64_t quantity,
                        OrderTimeInForce tif = OrderTimeInForce::GTC,
                        uint64_t max_visible_quantity =
                            std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new sell limit order
  static Order SellLimit(uint64_t id, uint32_t symbol, uint64_t price,
                         uint64_t quantity,
                         OrderTimeInForce tif = OrderTimeInForce::GTC,
                         uint64_t max_visible_quantity =
                             std::numeric_limits<uint64_t>::max()) noexcept;

  //! Prepare a new stop order
  static Order
  Stop(uint64_t id, uint32_t symbol, OrderSide side, uint64_t stop_price,
       uint64_t quantity, OrderTimeInForce tif = OrderTimeInForce::GTC,
       uint64_t slippage = std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new buy stop order
  static Order
  BuyStop(uint64_t id, uint32_t symbol, uint64_t stop_price, uint64_t quantity,
          OrderTimeInForce tif = OrderTimeInForce::GTC,
          uint64_t slippage = std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new sell stop order
  static Order
  SellStop(uint64_t id, uint32_t symbol, uint64_t stop_price, uint64_t quantity,
           OrderTimeInForce tif = OrderTimeInForce::GTC,
           uint64_t slippage = std::numeric_limits<uint64_t>::max()) noexcept;

  //! Prepare a new stop-limit order
  static Order StopLimit(uint64_t id, uint32_t symbol, OrderSide side,
                         uint64_t stop_price, uint64_t price, uint64_t quantity,
                         OrderTimeInForce tif = OrderTimeInForce::GTC,
                         uint64_t max_visible_quantity =
                             std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new buy stop-limit order
  static Order BuyStopLimit(uint64_t id, uint32_t symbol, uint64_t stop_price,
                            uint64_t price, uint64_t quantity,
                            OrderTimeInForce tif = OrderTimeInForce::GTC,
                            uint64_t max_visible_quantity =
                                std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new sell stop-limit order
  static Order SellStopLimit(uint64_t id, uint32_t symbol, uint64_t stop_price,
                             uint64_t price, uint64_t quantity,
                             OrderTimeInForce tif = OrderTimeInForce::GTC,
                             uint64_t max_visible_quantity =
                                 std::numeric_limits<uint64_t>::max()) noexcept;

  //! Prepare a new trailing stop order
  static Order TrailingStop(
      uint64_t id, uint32_t symbol, OrderSide side, uint64_t stop_price,
      uint64_t quantity, int64_t trailing_distance, int64_t trailing_step = 0,
      OrderTimeInForce tif = OrderTimeInForce::GTC,
      uint64_t slippage = std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new trailing buy stop order
  static Order TrailingBuyStop(
      uint64_t id, uint32_t symbol, uint64_t stop_price, uint64_t quantity,
      int64_t trailing_distance, int64_t trailing_step = 0,
      OrderTimeInForce tif = OrderTimeInForce::GTC,
      uint64_t slippage = std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new trailing sell stop order
  static Order TrailingSellStop(
      uint64_t id, uint32_t symbol, uint64_t stop_price, uint64_t quantity,
      int64_t trailing_distance, int64_t trailing_step = 0,
      OrderTimeInForce tif = OrderTimeInForce::GTC,
      uint64_t slippage = std::numeric_limits<uint64_t>::max()) noexcept;

  //! Prepare a new trailing stop-limit order
  static Order
  TrailingStopLimit(uint64_t id, uint32_t symbol, OrderSide side,
                    uint64_t stop_price, uint64_t price, uint64_t quantity,
                    int64_t trailing_distance, int64_t trailing_step = 0,
                    OrderTimeInForce tif = OrderTimeInForce::GTC,
                    uint64_t max_visible_quantity =
                        std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new trailing buy stop-limit order
  static Order
  TrailingBuyStopLimit(uint64_t id, uint32_t symbol, uint64_t stop_price,
                       uint64_t price, uint64_t quantity,
                       int64_t trailing_distance, int64_t trailing_step = 0,
                       OrderTimeInForce tif = OrderTimeInForce::GTC,
                       uint64_t max_visible_quantity =
                           std::numeric_limits<uint64_t>::max()) noexcept;
  //! Prepare a new trailing sell stop-limit order
  static Order
  TrailingSellStopLimit(uint64_t id, uint32_t symbol, uint64_t stop_price,
                        uint64_t price, uint64_t quantity,
                        int64_t trailing_distance, int64_t trailing_step = 0,
                        OrderTimeInForce tif = OrderTimeInForce::GTC,
                        uint64_t max_visible_quantity =
                            std::numeric_limits<uint64_t>::max()) noexcept;
};

struct LevelNode; // why??

struct OrderNode : public Order, public CppCommon::List<OrderNode>::Node {
  LevelNode *Level;
  // Owning a resource (e.g. dynamically allocated memory) means using `new` —
  // and in this case, there's no `new` involved (nullptr doesn't count).
  //  This is just a reference to a LevelNode (non-owning):
  //  it must not and should not `delete Level`; use std::weak_ptr<LevelNode>
  //  for that.
  // The rule is: whoever creates the resource is responsible for destroying it
  // (RAII). If you use `new`, you must `delete` it yourself. Later,
  // `order_ptr->Level = level_ptr` is set externally and manually; this
  // assignment makes the Level member inside `order_ptr` point to the same
  // memory address as `level_ptr` — both pointers now refer to the same object.

  OrderNode(const Order &order) noexcept;
  OrderNode(const OrderNode &) noexcept = default;
  OrderNode(OrderNode &&) noexcept = default;
  ~OrderNode() noexcept = default;

  OrderNode &operator=(const Order &order) noexcept;
  OrderNode &operator=(const OrderNode &) noexcept = default;
  OrderNode &operator=(OrderNode &&) noexcept = default;
};

} // namespace Matching
} // namespace CppTrader

#include "order.inl"

#endif // CPPTRADER_MATCHING_ORDER_H