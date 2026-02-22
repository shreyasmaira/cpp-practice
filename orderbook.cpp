#include<iostream>
#include<queue>
#include<map>
#include<algorithm>

enum class Side
{
	Buy,
	Sell
};

struct Order
{
	int id;
	Side side;
	int price;
	int quantity;
	Order(int id,Side side,int price,int quantity)
		:id(id), side(side), price(price), quantity(quantity) {}
};

class OrderBook{
	private:
		std::map<double,std::queue<Order>,std::greater<double>> bids;
		std::map<double, std::queue<Order>> asks;
	public:
		void addOrder(const Order& order);
		void printBook() const;
};

void OrderBook ::addOrder(const Order& order)
{
	if(order.side == Side::Buy)
	{
		bids[order.price].push(order);
	}
	else
	{
		asks[order.price].push(order);


	}
}

//-----------------------------PRINT FUNCTION ----------------------------------------------------

void OrderBook::printBook() const
{
	std::cout << "------BIDS ------------------\n";
	for(const auto& [price, q] : bids)
	{
		std::cout<< "Price:"
			<<price
			<<"Orders:"
			<<q.size()
			<<"\n";
	}
	std::cout<<"---------ASKS-------------------\n";
	for(const auto& [price, q] : asks)
	{
		std::cout<< "Price:"
			<<price
			<<"Qty:"
			<<q.size()
			<<"\n";
	}
}



int main()
{
	OrderBook book;

	book.addOrder(Order(1, Side::Buy, 100,10));
	book.addOrder(Order(2, Side::Buy, 105,5));
	book.addOrder(Order(3, Side::Sell, 110,7));
	book.addOrder(Order(4, Side::Sell, 108,3));
	book.addOrder(Order(5, Side::Buy, 100,6));
	book.printBook();
	return 0;

}
