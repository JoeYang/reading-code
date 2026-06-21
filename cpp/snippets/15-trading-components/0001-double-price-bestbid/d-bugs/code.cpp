#include <iostream>
#include <vector>

// A tiny bid book: a list of price levels. Supports finding the best (highest)
// bid and removing a level at an exact price.
// Claim: prints the best bid, then prints it again after removing 100.10.

struct Level {
    double price;
    int qty;
};

class BidBook {
public:
    void add(double price, int qty) { levels_.push_back({price, qty}); }

    // Best bid = highest price. Linear scan over all levels.
    double best_bid() const {
        double best = -1.0;
        for (const auto& l : levels_) {
            if (l.price > best) best = l.price;
        }
        return best;
    }

    // Remove the level whose price equals `price`.
    void remove(double price) {
        for (size_t i = 0; i < levels_.size(); ++i) {
            if (levels_[i].price == price) {   // exact double comparison
                levels_.erase(levels_.begin() + i);
                return;
            }
        }
    }

private:
    std::vector<Level> levels_;
};

int main() {
    BidBook book;
    book.add(100.10, 5);
    book.add(100.05, 3);
    book.add(99.95, 7);

    std::cout << "best bid = " << book.best_bid() << '\n';
    book.remove(100.10);
    std::cout << "best bid = " << book.best_bid() << '\n';
    return 0;
}
