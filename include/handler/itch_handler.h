/*
 * This file is part of MyCppTraderProject
 *
 * Some code is adapted from CppTrader (https://github.com/hongmings/CppTrader)
 * Licensed under the MIT License.
 * Original Copyright (c) 2017-2024 Ivan Shynkarenka
 *
 * My modifications copyright (c) 2025 Tiger Schweiger
 */

#ifndef CPPTRADER_ITCH_HANDLER_H // avoid over including itch_handler.h
#define CPPTRADER_ITCH_HANDLER_H

#include "utility/endian.h"
#include "utility/iostream.h"

#include <vector>

namespace CppTrader {
namespace ITCH {

struct alignas(64) SystemEventMessage {
  char Type;
  uint16_t StockLopcate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  char EventCode;

  // used for logging, i.e. std::cout << msg(same: operator<<(std::cout,
  // message);)
  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const SystemEventMessage &message);
  // All TOutputStreams are uncopyable, copy consturctor is deleted. So pass by
  // value is impossible. Return must be a referance thus enables chained call.
  // std::cout << obj1 << obj2; same: (((std::cout << obj1) << obj2) << ...),
  // (std::cout << obj1) is treated as TOutputStream &stream
};

struct alignas(64) StockDirectoryMessage {
  char Type;
  uint16_t StockLocate; // Id
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  char Stock[8];
  char MarketCategory;
  char FinancialStatusIndicator;
  uint32_t RoundLotSize;
  char RoundLotsOnly;
  char IssueClassification;
  char IssueSubType[2];
  char Authenticity;
  char ShortSaleThresholdIndicator;
  char IPOFlag;
  char LULDReferencePriceTier;
  char ETPFlag;
  uint32_t ETPLeverageFactor;
  char InverseIndicator;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const StockDirectoryMessage &message);
};

//! Stock Trading Action Message
struct alignas(64) StockTradingActionMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  char Stock[8];
  char TradingState;
  char Reserved;
  char Reason;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const StockTradingActionMessage &message);
};

//! Reg SHO Short Sale Price Test Restricted Indicator Message
struct alignas(64) RegSHOMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  char Stock[8];
  char RegSHOAction;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const RegSHOMessage &message);
};

//! Market Participant Position Message
struct alignas(64) MarketParticipantPositionMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  char MPID[4];
  char Stock[8];
  char PrimaryMarketMaker;
  char MarketMakerMode;
  char MarketParticipantState;

  template <class TOutputStream>
  friend TOutputStream &
  operator<<(TOutputStream &stream,
             const MarketParticipantPositionMessage &message);
};

//! MWCB Decline Level Message
struct alignas(64) MWCBDeclineMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t Level1;
  uint64_t Level2;
  uint64_t Level3;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const MWCBDeclineMessage &message);
};

//! MWCB Status Message
struct alignas(64) MWCBStatusMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  char BreachedLevel;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const MWCBStatusMessage &message);
};

//! IPO Quoting Period Update Message
struct alignas(64) IPOQuotingMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  char Stock[8];
  uint32_t IPOReleaseTime;
  char IPOReleaseQualifier;
  uint32_t IPOPrice;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const IPOQuotingMessage &message);
};

//! Add Order Message
/// struct alignas(64) AddOrderMessage///Processing time: 3.629 s
struct alignas(64)
    AddOrderMessage     /// one typical data  struct, from buffer[0] to buffer[]
{                       /// Processing time: 3.707 s
  char Type;            // 1 Byte
  uint16_t StockLocate; // 2 Bytes//Symbol//Id
  uint16_t TrackingNumber;
  uint64_t Timestamp; // 8 Bytes
  uint64_t OrderReferenceNumber;
  char BuySellIndicator;
  uint32_t Shares; // 4 Bytes
  char Stock[8];
  uint32_t Price;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const AddOrderMessage &message);
}; /// Processing time: 3.629 s
///}__attribute__((aligned(8)));///Processing time: 3.602 s
///}__attribute__((aligned(2)));///Processing time: 3.619 s

//! Add Order with MPID Attribution Message
struct alignas(64) AddOrderMPIDMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t OrderReferenceNumber;
  char BuySellIndicator;
  uint32_t Shares;
  char Stock[8];
  uint32_t Price;
  char Attribution;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const AddOrderMPIDMessage &message);
};

//! Order Executed Message
struct alignas(64) OrderExecutedMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t OrderReferenceNumber;
  uint32_t ExecutedShares;
  uint64_t MatchNumber;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const OrderExecutedMessage &message);
};

//! Order Executed With Price Message
struct alignas(64) OrderExecutedWithPriceMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t OrderReferenceNumber;
  uint32_t ExecutedShares;
  uint64_t MatchNumber;
  char Printable;
  uint32_t ExecutionPrice;

  template <class TOutputStream>
  friend TOutputStream &
  operator<<(TOutputStream &stream,
             const OrderExecutedWithPriceMessage &message);
};

//! Order Cancel Message
struct alignas(64) OrderCancelMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t OrderReferenceNumber;
  uint32_t CanceledShares;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const OrderCancelMessage &message);
};

//! Order Delete Message
struct alignas(64) OrderDeleteMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t OrderReferenceNumber;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const OrderDeleteMessage &message);
};

//! Order Replace Message
struct alignas(64) OrderReplaceMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t OriginalOrderReferenceNumber;
  uint64_t NewOrderReferenceNumber;
  uint32_t Shares;
  uint32_t Price;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const OrderReplaceMessage &message);
};

//! Trade Message
struct alignas(64) TradeMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t OrderReferenceNumber;
  char BuySellIndicator;
  uint32_t Shares;
  char Stock[8];
  uint32_t Price;
  uint64_t MatchNumber;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const TradeMessage &message);
};

//! Cross Trade Message
struct alignas(64) CrossTradeMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t Shares;
  char Stock[8];
  uint32_t CrossPrice;
  uint64_t MatchNumber;
  char CrossType;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const CrossTradeMessage &message);
};

//! Broken Trade Message
struct alignas(64) BrokenTradeMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t MatchNumber;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const BrokenTradeMessage &message);
};

//! Net Order Imbalance Indicator (NOII) Message
struct alignas(64) NOIIMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  uint64_t PairedShares;
  uint64_t ImbalanceShares;
  char ImbalanceDirection;
  char Stock[8];
  uint32_t FarPrice;
  uint32_t NearPrice;
  uint32_t CurrentReferencePrice;
  char CrossType;
  char PriceVariationIndicator;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const NOIIMessage &message);
};

//! Retail Price Improvement Indicator (RPII) Message
struct alignas(64) RPIIMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  char Stock[8];
  char InterestFlag;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const RPIIMessage &message);
};

//! Limit Up – Limit Down (LULD) Auction Collar Message
struct alignas(64) LULDAuctionCollarMessage {
  char Type;
  uint16_t StockLocate;
  uint16_t TrackingNumber;
  uint64_t Timestamp;
  char Stock[8];
  uint32_t AuctionCollarReferencePrice;
  uint32_t UpperAuctionCollarPrice;
  uint32_t LowerAuctionCollarPrice;
  uint32_t AuctionCollarExtension;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const LULDAuctionCollarMessage &message);
};

//! Unknown message
struct alignas(64) UnknownMessage {
  char Type;

  template <class TOutputStream>
  friend TOutputStream &operator<<(TOutputStream &stream,
                                   const UnknownMessage &message);
};

class ITCHHandler {
public:
  ITCHHandler() { Reset(); }
  bool Process(void *buffer, size_t size);
  bool ProcessMessage(void *buffer, size_t size);

  void Reset();

protected:
  virtual bool onMessage(const SystemEventMessage &message) { return true; }
  virtual bool onMessage(const StockDirectoryMessage &message) { return true; }
  virtual bool onMessage(const StockTradingActionMessage &message) {
    return true;
  }
  virtual bool onMessage(const RegSHOMessage &message) { return true; }
  virtual bool onMessage(const MarketParticipantPositionMessage &message) {
    return true;
  }
  virtual bool onMessage(const MWCBDeclineMessage &message) { return true; }
  virtual bool onMessage(const MWCBStatusMessage &message) { return true; }
  virtual bool onMessage(const IPOQuotingMessage &message) { return true; }
  virtual bool onMessage(const AddOrderMessage &message) { return true; }
  virtual bool onMessage(const AddOrderMPIDMessage &message) { return true; }
  virtual bool onMessage(const OrderExecutedMessage &message) { return true; }
  virtual bool onMessage(const OrderExecutedWithPriceMessage &message) {
    return true;
  }
  virtual bool onMessage(const OrderCancelMessage &message) { return true; }
  virtual bool onMessage(const OrderDeleteMessage &message) { return true; }
  virtual bool onMessage(const OrderReplaceMessage &message) { return true; }
  virtual bool onMessage(const TradeMessage &message) { return true; }
  virtual bool onMessage(const CrossTradeMessage &message) { return true; }
  virtual bool onMessage(const BrokenTradeMessage &message) { return true; }
  virtual bool onMessage(const NOIIMessage &message) { return true; }
  virtual bool onMessage(const RPIIMessage &message) { return true; }
  virtual bool onMessage(const LULDAuctionCollarMessage &message) {
    return true;
  }
  virtual bool onMessage(const UnknownMessage &message) { return true; }

private:
  size_t _size;
  std::vector<uint8_t> _cache;

  bool ProcessSystemEventMessage(void *buffer, size_t size);
  bool ProcessStockDirectoryMessage(void *buffer, size_t size);
  bool ProcessStockTradingActionMessage(void *buffer, size_t size);
  bool ProcessRegSHOMessage(void *buffer, size_t size);
  bool ProcessMarketParticipantPositionMessage(void *buffer, size_t size);
  bool ProcessMWCBDeclineMessage(void *buffer, size_t size);
  bool ProcessMWCBStatusMessage(void *buffer, size_t size);
  bool ProcessIPOQuotingMessage(void *buffer, size_t size);
  bool ProcessAddOrderMessage(void *buffer, size_t size);
  bool ProcessAddOrderMPIDMessage(void *buffer, size_t size);
  bool ProcessOrderExecutedMessage(void *buffer, size_t size);
  bool ProcessOrderExecutedWithPriceMessage(void *buffer, size_t size);
  bool ProcessOrderCancelMessage(void *buffer, size_t size);
  bool ProcessOrderDeleteMessage(void *buffer, size_t size);
  bool ProcessOrderReplaceMessage(void *buffer, size_t size);
  bool ProcessTradeMessage(void *buffer, size_t size);
  bool ProcessCrossTradeMessage(void *buffer, size_t size);
  bool ProcessBrokenTradeMessage(void *buffer, size_t size);
  bool ProcessNOIIMessage(void *buffer, size_t size);
  bool ProcessRPIIMessage(void *buffer, size_t size);
  bool ProcessLULDAuctionCollarMessage(void *buffer, size_t size);
  bool ProcessUnknownMessage(void *buffer, size_t size);

  template <size_t N> size_t ReadString(const void *buffer, char (&value)[N]);
  size_t ReadTimestamp(const void *buffer, uint64_t &value);
};

} // namespace ITCH
} // namespace CppTrader

#include "itch_handler.inl"

#endif // CPPTRADER_ITCH_HANDLER_H