#ifndef SRC_ORDER_H
#define SRC_ORDER_H

#include "product.h"

#include <vector>
#include <map>
#include <memory>

enum class OrderStatus {
    Pending = 0,
    Completed = 1,
    Canceled = 2,
    Returned = 3
};

class Order
{
    public:
        class OrderItem
        {
            private:
                Product product;
                int quantity;
                double price;
            public:
                OrderItem( const Product &product,
                           const int &quantity,
                           const double &price );
                Product getProduct();
                int getQuantity();
                double getPrice();
        };
    private:
        OrderStatus status;
        double total_price;
        std::string date;
        std::map<std::int64_t, std::shared_ptr<OrderItem>> items;
    public:
        Order( const std::string &status,
               const double &total_price,
               const std::string &date,
               const std::map<std::int64_t, std::shared_ptr<OrderItem>> &items );
        std::string getStatus();
        double getTotalPrice();
        std::string getDate();
        std::map<std::int64_t, std::shared_ptr<OrderItem>> getItems();

};

#endif // SRC_ORDER_H
