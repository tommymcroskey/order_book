#include <cstdint>
#include <memory>
#include <stdexcept>
#include <vector>

enum class Side {
	BUY,
	SELL
};

enum class Symbol {
	AAPL,
	AMZN,
	GOOGL,
};

struct ID {
	uint32_t value;
	explicit ID(uint32_t val) : value(val) {}
	bool operator==(const ID& o) const { return value == o.value; }
	bool operator<(const ID& o) const { return value < o.value; }
};

struct Price {
	double value;
	explicit Price(double val) : value(val) {}
	bool operator<(const Price& o) const { return value < o.value; }
	bool operator>(const Price& o) const { return value > o.value; }
	bool operator==(const Price& o) const { return value == o.value; }
	bool operator!=(const Price& o) const { return value != o.value; }
};

struct Quantity {
	uint32_t value;
	explicit Quantity(uint32_t val) : value(val) {}
	bool operator<(const Quantity& o) const { return value < o.value; }
	bool operator>(const Quantity& o) const { return value > o.value; }
	bool operator==(const Quantity& o) const { return value == o.value; }
	Quantity operator-(const Quantity& o) const { return Quantity(value - o.value); }
	Quantity& operator+=(const Quantity& o) { value += o.value; return *this; }
};

class Order {

	private:
	const ID id_;
	const Side side_;
	const Symbol symbol_;
	const Price price_;
	Quantity quantity_;
	Quantity filled_;

	public:
	Order(ID id, Side side, Symbol symbol, Price price, Quantity quantity) :
		id_(id),
		side_(side),
		symbol_(symbol),
		price_(price),
		quantity_(quantity),
		filled_(Quantity(0))
	{}

	/**
	 * @brief Increases fill by offered quantity unless offered exceeds quantity to purchase
	 * 
	 * @warning This should be the only function in which member filled_ is modified
	 */
	Quantity fill(const Quantity& offered) {
		Quantity needed = quantity_ - filled_;
		if (offered > needed) {
			filled_ = quantity_;
			// set status when implemented
			return offered - needed;
		}
		filled_ += offered;
		return Quantity(0);
	}
	
	Side side() const { return side_; }
	Price price() const { return price_; }

	/**
	 * @brief compare orders by price, break ties with id
	 * 
	 * @details will result in newest orders evaluating as
	 * greater than older orders due to strictly increasing
	 * quality of id
	 */
	bool operator<(const Order& o) const { return (price_ != o.price_) ? (price_ < o.price_) : (id_ < o.id_); }
};

class OrderBook {
	private:
	std::vector<std::unique_ptr<Order> > buys;
	std::vector<std::unique_ptr<Order> > sells;

	public:
	void place(ID id, Side side, Symbol symbol, Price price, Quantity quantity) {
		auto order_ptr = std::make_unique<Order>(id, side, symbol, price, quantity);
		switch (side) {
			case Side::BUY: buys.push_back(std::move(order_ptr)); break;
			case Side::SELL: sells.push_back(std::move(order_ptr)); break;
			default:
				throw std::logic_error("tried to place order with invalid side");
		}
	}

	void remove(ID id) {
    // TODO - should be easier with std::map instead of vector, worth changing
	}
};
