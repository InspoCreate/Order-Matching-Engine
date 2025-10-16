#include "OrderBook.h"
#include <iostream>

// Replace the non-standard <bits/stdc++.h> includes with standard ones
using namespace std;

void OrderBook::matchBuy(Order &buy) {
    while (buy.quantity > 0 && !sells.empty()) {
        auto bestSellIt = sells.begin();
        double sellPrice = bestSellIt->first;
        if (sellPrice > buy.price) break;
        deque<Order> &q = bestSellIt->second;
        while (buy.quantity > 0 && !q.empty()) {
            Order &sell = q.front();
            long long tradeQty = min(buy.quantity, sell.quantity);
            tradeHistory.push(Trade(buy.id, sell.id, sell.price, tradeQty));
            buy.quantity -= tradeQty;
            sell.quantity -= tradeQty;
            if (sell.quantity == 0) q.pop_front();
        }
        if (q.empty()) sells.erase(bestSellIt); else break;
    }
}

void OrderBook::matchSell(Order &sell) {
    while (sell.quantity > 0 && !buys.empty()) {
        auto bestBuyIt = buys.begin();
        double buyPrice = bestBuyIt->first;
        if (buyPrice < sell.price) break;
        deque<Order> &q = bestBuyIt->second;
        while (sell.quantity > 0 && !q.empty()) {
            Order &buy = q.front();
            long long tradeQty = min(sell.quantity, buy.quantity);
            tradeHistory.push(Trade(buy.id, sell.id, buy.price, tradeQty));
            sell.quantity -= tradeQty;
            buy.quantity -= tradeQty;
            if (buy.quantity == 0) q.pop_front();
        }
        if (q.empty()) buys.erase(bestBuyIt); else break;
    }
}

long long OrderBook::placeLimitOrder(OrderType type, double price, long long quantity) {
    long long id = nextOrderId++;
    Order ord(id, type, price, quantity);
    if (type == BUY) { matchBuy(ord); if (ord.quantity > 0) buys[price].push_back(ord); }
    else { matchSell(ord); if (ord.quantity > 0) sells[price].push_back(ord); }
    return id;
}

bool OrderBook::undoLastTrade() {
    if (tradeHistory.empty()) return false;
    Trade t = tradeHistory.top(); tradeHistory.pop();
    // NOTE: Undoing a trade is complex in a real engine. 
    // This simple implementation re-adds the quantity to the book at the traded price.
    buys[t.price].push_front(Order(t.buyOrderId, BUY, t.price, t.quantity));
    sells[t.price].push_front(Order(t.sellOrderId, SELL, t.price, t.quantity));
    return true;
}

void OrderBook::printOrderBook() {
    cout << "BUYS:\n";
    for (auto &p : buys) { 
        cout << "Price: " << p.first << " Qty:"; 
        for (auto &o : p.second) cout << " " << o.quantity; 
        cout << "\n"; 
    }
    cout << "SELLS:\n";
    for (auto &p : sells) { 
        cout << "Price: " << p.first << " Qty:"; 
        for (auto &o : p.second) cout << " " << o.quantity; 
        cout << "\n"; 
    }
}

void OrderBook::printTradeHistory() {
    cout << "TRADE HISTORY:\n";
    stack<Trade> tmp = tradeHistory;
    stack<Trade> reversedHistory;
    while (!tmp.empty()) {
        reversedHistory.push(tmp.top());
        tmp.pop();
    }
    while (!reversedHistory.empty()) { 
        Trade t = reversedHistory.top(); 
        reversedHistory.pop();
        cout << "Buy#" << t.buyOrderId << " Sell#" << t.sellOrderId << " Price:" << t.price << " Qty:" << t.quantity << "\n"; 
    }
}