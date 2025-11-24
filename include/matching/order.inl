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

template <class TOutputStream>
inline TOutputStream &operator<<(TOutputStream &stream, OrderSide side) {
  switch (side) {
  case OrderSide::BUY:
    stream << "BUY";
    break;
  case OrderSide::SELL:
    stream << "SELL";
    break;
  default:
    stream << "<unknown>";
    break;
  }
  return stream;
}

template <class TOutputStream>
inline TOutputStream &operator<<(TOutputStream &stream, OrderType type) {
  switch (type) {
  case OrderType::MARKET:
    stream << "MARKET";
    break;
  case OrderType::LIMIT:
    stream << "LIMIT";
    break;
  case OrderType::STOP:
    stream << "STOP";
    break;
  case OrderType::STOP_LIMIT:
    stream << "STOP-LIMIT";
    break;
  case OrderType::TRAILING_STOP:
    stream << "TRAILING-STOP";
    break;
  case OrderType::TRAILING_STOP_LIMIT:
    stream << "TRAILING-STOP-LIMIT";
    break;
  default:
    stream << "<unknown>";
    break;
  }
  return stream;
}

template <class TOutputStream>
inline TOutputStream &operator<<(TOutputStream &stream, OrderTimeInForce tif) {
  switch (tif) {
  case OrderTimeInForce::GTC:
    stream << "GTC";
    break;
  case OrderTimeInForce::IOC:
    stream << "IOC";
    break;
  case OrderTimeInForce::FOK:
    stream << "FOK";
    break;
  case OrderTimeInForce::AON:
    stream << "AON";
    break;
  default:
    stream << "<unknown>";
    break;
  }
  return stream;
}

inline Order::Order(uint64_t id, uint32_t symbol, OrderType type,
                    OrderSide side, uint64_t price, uint64_t stop_price,
                    uint64_t quantity, OrderTimeInForce tif,
                    uint64_t max_visible_quantity, uint64_t slippage,
                    int64_t trailing_distance, int64_t trailing_step) noexcept
    : Id(id), SymbolId(symbol), Type(type), Side(side), Price(price),
      StopPrice(stop_price), Quantity(quantity), ExecuteQuantity(0),
      LeavesQuantity(quantity), TimeInForce(tif),
      MaxVisibleQuantity(max_visible_quantity), Slippage(slippage),
      TrailingDistance(trailing_distance), TrailingStep(trailing_step) {}

inline Order Order::Limit(uint64_t id, uint32_t symbol, OrderSide side,
                          uint64_t price, uint64_t quantity,
                          OrderTimeInForce tif,
                          uint64_t max_visible_quantity) noexcept {
  return Order(id, symbol, OrderType::LIMIT, side, price, 0, quantity, tif,
               max_visible_quantity, std::numeric_limits<uint64_t>::max(), 0,
               0);
}

inline OrderNode::OrderNode(const Order &order) noexcept
    : Order(order), Level(nullptr) {}

} // namespace Matching
} // namespace CppTrader