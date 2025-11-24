/*
 * This file is part of MyCppTraderProject
 *
 * Some code is adapted from CppTrader (https://github.com/hongmings/CppTrader)
 * Licensed under the MIT License.
 * Original Copyright (c) 2017-2024 Ivan Shynkarenka
 *
 * My modifications copyright (c) 2025 Tiger Schweiger
 */

#include "benchmark/reporter_console.h"
#include "filesystem/file.h" //Reader, File;ID inclu:Path
#include "system/stream.h"   //StdInput
#include "time/timestamp.h"
#include <OptionParser.h>

#pragma once
#include <atomic>
#include <cassert>
#include <cstdint>
#include <memory>
#include <thread>
#include <vector>

#include "handler/itch_handler.h"
#include "matching/market_manager.h"

using namespace CppCommon;
using namespace CppTrader::ITCH;
using namespace CppTrader::Matching;

class MyMarketHandler : public MarketHandler {
public:
  MyMarketHandler()
      : _updates(0), _symbols(0), _max_symbols(0), _order_books(0),
        _max_order_books(0), _max_order_book_levels(0),
        _max_order_book_orders(0), _orders(0), _max_orders(0), _add_orders(0),
        _update_orders(0), _delete_orders(0), _execute_orders(0) {}

  size_t get_updates() const { return _updates; }
  size_t get_max_symbols() const { return _max_symbols; }
  size_t get_max_order_books() const { return _max_order_books; }
  size_t get_max_order_book_levels() const { return _max_order_book_levels; }
  size_t get_max_order_book_orders() const { return _max_order_book_orders; }
  size_t get_max_orders() const { return _max_orders; }
  size_t get_add_orders() const { return _add_orders; }
  size_t get_update_orders() const { return _update_orders; }
  size_t get_delete_orders() const { return _delete_orders; }
  size_t get_execute_orders() const { return _execute_orders; }

protected:
  void onAddSymbol(const Symbol &symbol) override /// why const + &?
  {
    ++_updates;
    ++_symbols;
    _max_symbols = std::max(_symbols, _max_symbols);
  }
  void onDeleteSymbol(const Symbol &symbol) override {
    ++_updates;
    --_symbols;
  }
  void onAddOrderBook(const OrderBook &order_book) override {
    ++_updates;
    ++_order_books;
    _max_order_books = std::max(_order_books, _max_order_books);
  }
  void onUpdateOrderBook(const OrderBook &order_book, bool top) override {
    _max_order_book_levels =
        std::max(std::max(order_book.bids().size(), order_book.asks().size()),
                 _max_order_book_levels);
  }
  void onDeleteOrderBook(const OrderBook &order_book) override {
    ++_updates;
    --_order_books;
  }
  void onAddLevel(const OrderBook &order_book, const Level &level,
                  bool top) override {
    ++_updates;
  }
  void onUpdateLevel(const OrderBook &order_book, const Level &level,
                     bool top) override {
    ++_updates;
    _max_order_book_orders = std::max(level.Orders, _max_order_book_orders);
  }
  void onDeleteLevel(const OrderBook &order_book, const Level &level,
                     bool top) override {
    ++_updates;
  }
  void onAddOrder(const Order &order) override {
    ++_updates;
    ++_orders;
    _max_orders = std::max(_orders, _max_orders);
    ++_add_orders;
    ///
    // std::cout << "onAddOrder in class MyMarketHandler has been called!"
    //           << std::endl;
  }
  void onUpdateOrder(const Order &order) override {
    ++_updates;
    ++_update_orders;
  }
  void onDeleteOrder(const Order &order) override {
    ++_updates;
    --_orders;
    ++_delete_orders;
  }
  void onExecuteOrder(const Order &order, uint64_t price,
                      uint64_t quantity) override {
    ++_updates;
    ++_execute_orders;
  }

private:
  size_t _updates;
  size_t _symbols;
  size_t _max_symbols;
  size_t _order_books;
  size_t _max_order_books;
  size_t _max_order_book_levels;
  size_t _max_order_book_orders;
  size_t _orders;
  size_t _max_orders;
  size_t _add_orders;
  size_t _update_orders;
  size_t _delete_orders;
  size_t _execute_orders;
};

class MyITCHHandler : public ITCHHandler {
public:
  MyITCHHandler(MarketManager &market)
      : _messages(0), _errors(0), _market(market) {}
  size_t get_messages() const { return _messages; } // why const?
  size_t get_errors() const { return _errors; }

protected: // why protected?
  bool onMessage(const SystemEventMessage &message) override {
    ++_messages;
    return true;
  }

  bool onMessage(const StockDirectoryMessage &message) override {
    ++_messages;
    Symbol symbol(message.StockLocate, message.Stock);
    _market.AddSymbol(symbol);
    _market.AddOrderBook(symbol);
    return true;
  }
  bool onMessage(const StockTradingActionMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const RegSHOMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const MarketParticipantPositionMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const MWCBDeclineMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const MWCBStatusMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const IPOQuotingMessage &message) override {
    ++_messages;
    return true;
  }

  // ITCH does not support market order, only limit order?
  bool onMessage(const AddOrderMessage &message) override {
    ++_messages;
    _market.AddOrder(Order::Limit(
        message.OrderReferenceNumber, message.StockLocate,
        (message.BuySellIndicator == 'B') ? OrderSide::BUY : OrderSide::SELL,
        message.Price, message.Shares));
    ///
    // std::cout << "AddOrderMessage in class MyITCHHandler has been called!"
    //           << std::endl;
    return true;
  }
  bool onMessage(const AddOrderMPIDMessage &message) override {
    ++_messages;
    _market.AddOrder(Order::Limit(
        message.OrderReferenceNumber, message.StockLocate,
        (message.BuySellIndicator == 'B') ? OrderSide::BUY : OrderSide::SELL,
        message.Price, message.Shares));
    return true;
  }
  bool onMessage(const OrderExecutedMessage &message) override {
    ++_messages;
    _market.ExecuteOrder(message.OrderReferenceNumber, message.ExecutedShares);
    return true;
  }
  bool onMessage(const OrderExecutedWithPriceMessage &message) override {
    ++_messages;
    _market.ExecuteOrder(message.OrderReferenceNumber, message.ExecutionPrice,
                         message.ExecutedShares);
    return true;
  }
  bool onMessage(const OrderCancelMessage &message) override {
    ++_messages;
    _market.ReduceOrder(message.OrderReferenceNumber, message.CanceledShares);
    return true;
  }
  bool onMessage(const OrderDeleteMessage &message) override {
    ++_messages;
    _market.DeleteOrder(message.OrderReferenceNumber);
    return true;
  }
  bool onMessage(const OrderReplaceMessage &message) override {
    ++_messages;
    _market.ReplaceOrder(message.OriginalOrderReferenceNumber,
                         message.NewOrderReferenceNumber, message.Price,
                         message.Shares);
    return true;
  }

  bool onMessage(const TradeMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const CrossTradeMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const BrokenTradeMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const NOIIMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const RPIIMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const LULDAuctionCollarMessage &message) override {
    ++_messages;
    return true;
  }
  bool onMessage(const UnknownMessage &message) override {
    ++_errors;
    return true;
  }

private:
  MarketManager &_market;
  size_t _messages;
  size_t _errors;
};

// ========== Lock-free SPSC ring buffer ==========
template <typename T> class SpscRing {
public:
  explicit SpscRing(size_t capacity_power_of_two) {
    assert((capacity_power_of_two & (capacity_power_of_two - 1)) == 0);
    cap = capacity_power_of_two;
    mask = cap - 1;
    buffer.resize(cap);
    head_.idx = 0;
    tail_.idx = 0;
  }

  // bool push(const T &v) {
  bool push(T &&v) {
    size_t h = head_.idx.load(std::memory_order_relaxed);
    size_t next = (h + 1) & mask;
    if (next == tail_.idx.load(std::memory_order_acquire))
      return false;                 // full
    buffer[h].value = std::move(v); // v; // buffer[h] = v;
    head_.idx.store(next, std::memory_order_release);
    return true;
  }

  bool push(const T &v) = delete; // 禁止复制

  // bool pop(T &out) {
  //   size_t t = tail_.idx.load(std::memory_order_relaxed);
  //   if (t == head_.idx.load(std::memory_order_acquire))
  //     return false;                   // empty
  //   out = std::move(buffer[t].value); // out = std::move(buffer[t]);
  //   tail_.idx.store((t + 1) & mask, std::memory_order_release);
  //   return true;
  // }

  bool pop(T &out) {
    size_t t = tail_.idx.load(std::memory_order_relaxed);
    if (t == head_.idx.load(std::memory_order_acquire))
      return false;                   // empty
    out = std::move(buffer[t].value); // out = std::move(buffer[t]);
    tail_.idx.store((t + 1) & mask, std::memory_order_release);
    return true;
  }

private:
  struct alignas(64) AlignedAtomic {
    std::atomic<size_t> idx;
    char pad[64 - sizeof(std::atomic<size_t>)];
  };

  template <typename U> struct alignas(64) PaddedElement {
    U value;
    char pad[64 - sizeof(U) > 0 ? 64 - sizeof(U) : 0];
  };

  AlignedAtomic head_;
  AlignedAtomic tail_;
  size_t cap;
  size_t mask;
  // std::vector<T> buffer;
  std::vector<PaddedElement<T>> buffer;
};

// ========== 消息封装：存放原始字节块 ==========
struct Chunk {
  size_t size;
  std::vector<uint8_t> data;
  Chunk() : size(0) {}
  Chunk(const uint8_t *buf, size_t n) : size(n), data(buf, buf + n) {}

  Chunk(Chunk &&other) noexcept
      : size(other.size), data(std::move(other.data)) {}

  Chunk &operator=(Chunk &&other) noexcept {
    size = other.size;
    data = std::move(other.data);
    return *this;
  }

  Chunk(const Chunk &) = delete;
  Chunk &operator=(const Chunk &) = delete;
};

void pinThreadToCore(size_t core_id) {
  cpu_set_t cpuset;
  CPU_ZERO(&cpuset);
  CPU_SET(core_id, &cpuset);

  pthread_t current_thread = pthread_self();
  pthread_setaffinity_np(current_thread, sizeof(cpu_set_t), &cpuset);
}

int main(int argc, char **argv) {
  auto parser = optparse::OptionParser().version("1.0.0.0");

  parser.add_option("-i", "--input")
      .dest("input_command")
      .help("Input file name");

  optparse::Values options = parser.parse_args(argc, argv);

  if (options.get("help")) {
    parser.print_help();
    return 0;
  }

  // storage the bin data into a ptr
  std::unique_ptr<Reader> input_data(new StdInput());
  if (options.is_set("input_command")) {
    File *file = new File(Path(options.get("input_command")));
    file->Open(true, false);
    input_data.reset(file);
  }

  // perform the input data:
  std::cout << "ITCH processing...";
  uint64_t timestamp_start = Timestamp::nano();

  MyMarketHandler mymarket_handler;
  MarketManager market(mymarket_handler);
  MyITCHHandler myitch_handler(market);

  // ring buffer + 控制标志
  SpscRing<Chunk> ring(1 << 16); // 65536 slots
  std::atomic<bool> done{false};

  // Producer thread: 读文件并 push chunk
  std::thread reader([&] {
    pinThreadToCore(0);
    uint8_t buffer[8192];
    size_t n;
    while ((n = input_data->Read(buffer, sizeof(buffer))) > 0) {
      Chunk c(buffer, n);
      // while (!ring.push(c)) {
      while (!ring.push(std::move(c))) {
        std::this_thread::yield(); // ring 满了，等待
      }
    }
    done.store(true, std::memory_order_release);
  });

  // Consumer thread: pop chunk 并调用 Process()
  std::thread consumer([&] {
    pinThreadToCore(1);
    Chunk c;
    while (!done.load(std::memory_order_acquire) || ring.pop(c)) {
      while (ring.pop(c)) {
      //while (ring.pop(std::move(c))) {
        myitch_handler.Process(c.data.data(), c.size);
      }
      // 避免空转 CPU100%
      std::this_thread::yield();
    }
  });

  reader.join();
  consumer.join();

  uint64_t timestamp_stop = Timestamp::nano();
  std::cout << "Done!" << std::endl;

  std::cout << std::endl;

  std::cout << "Errors: " << myitch_handler.get_errors() << std::endl;

  std::cout << std::endl;

  size_t total_messages = myitch_handler.get_messages();
  size_t total_updates = mymarket_handler.get_updates();

  std::cout << "Processing time: "
            << CppBenchmark::ReporterConsole::GenerateTimePeriod(
                   timestamp_stop - timestamp_start)
            << std::endl;
  std::cout << "Total ITCH messages: " << total_messages << std::endl;
  std::cout << "ITCH message latency: "
            << CppBenchmark::ReporterConsole::GenerateTimePeriod(
                   (timestamp_stop - timestamp_start) / total_messages)
            << std::endl;
  std::cout << "ITCH message throughput: "
            << total_messages * 1000000000 / (timestamp_stop - timestamp_start)
            << " msg/s" << std::endl;
  std::cout << "Total market updates: " << total_updates << std::endl;
  std::cout << "Market update latency: "
            << CppBenchmark::ReporterConsole::GenerateTimePeriod(
                   (timestamp_stop - timestamp_start) / total_updates)
            << std::endl;
  std::cout << "Market update throughput: "
            << total_updates * 1000000000 / (timestamp_stop - timestamp_start)
            << " upd/s" << std::endl;

  std::cout << std::endl;

  std::cout << "Market statistics: " << std::endl;
  std::cout << "Max symbols: " << mymarket_handler.get_max_symbols()
            << std::endl;
  std::cout << "Max order books: " << mymarket_handler.get_max_order_books()
            << std::endl;
  std::cout << "Max order book levels: "
            << mymarket_handler.get_max_order_book_levels() << std::endl;
  std::cout << "Max order book orders: "
            << mymarket_handler.get_max_order_book_orders() << std::endl;
  std::cout << "Max orders: " << mymarket_handler.get_max_orders() << std::endl;

  std::cout << std::endl;

  std::cout << "Order statistics: " << std::endl;
  std::cout << "Add order operations: " << mymarket_handler.get_add_orders()
            << std::endl;
  std::cout << "Update order operations: "
            << mymarket_handler.get_update_orders() << std::endl;
  std::cout << "Delete order operations: "
            << mymarket_handler.get_delete_orders() << std::endl;
  std::cout << "Execute order operations: "
            << mymarket_handler.get_execute_orders() << std::endl;

  return 0;
}