#include "OrderBook.h"
#include <iostream>

int main() {
    OrderBook engine;
    long long orderId;

    // 1. Place resting orders
    std::cout << "--- Resting Orders ---\n";
    engine.placeLimitOrder(SELL, 101.0, 50); // Sell 50 @ 101.0 (Order #1)
    engine.placeLimitOrder(SELL, 102.0, 100); // Sell 100 @ 102.0 (Order #2)
    engine.placeLimitOrder(BUY, 99.0, 75);  // Buy 75 @ 99.0 (Order #3)
    engine.placeLimitOrder(BUY, 98.0, 120); // Buy 120 @ 98.0 (Order #4)
    engine.printOrderBook();

    // 2. Place a matchable order (Buy at a better price)
    std::cout << "\n--- Matching Order (Buy 150 @ 105.0) ---\n";
    // This buy order should match the 101.0 sell and partially the 102.0 sell
    orderId = engine.placeLimitOrder(BUY, 105.0, 150); 
    std::cout << "New Buy Order ID: " << orderId << "\n";
    engine.printTradeHistory();
    engine.printOrderBook();

    // 3. Place a non-matchable order
    std::cout << "\n--- Non-Matching Order (Sell 10 @ 105.0) ---\n";
    engine.placeLimitOrder(SELL, 105.0, 10);
    engine.printOrderBook();

    return 0;
}