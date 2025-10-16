#pragma once

#include <map>
#include <deque>
#include <stack>
#include <algorithm> // for std::min

enum OrderType { BUY, SELL };

struct Order {
    long long id;
    OrderType type;
    double price;
    long long quantity;
    Order() {}
    Order(long long _id, OrderType _t, double _p, long long _q)
        : id(_id), type(_t), price(_p), quantity(_q) {}
};

struct Trade {
    long long buyOrderId, sellOrderId;
    double price; long long quantity;
    Trade(long long b, long long s, double p, long long q)
        : buyOrderId(b), sellOrderId(s), price(p), quantity(q) {}
};

class OrderBook {
private:
    std::map<double, std::deque<Order>, std::greater<double>> buys;
    std::map<double, std::deque<Order>> sells;
    std::stack<Trade> tradeHistory;
    long long nextOrderId = 1;

    void matchBuy(Order &buy);
    void matchSell(Order &sell);

public:
    long long placeLimitOrder(OrderType type, double price, long long quantity);
    bool undoLastTrade();
    void printOrderBook();
    void printTradeHistory();
};