#ifndef SRC_CUSTOMER_H
#define SRC_CUSTOMER_H

#include "user.h"
#include "payment_stategy.h"

#include "order.h"

#include <string>
#include <cstdint>
#include <vector>
#include <memory>

class Customer : public User
{
    public:
        using User::User;
        std::string getStatus() override;
        void createOrder() override;
        void viewOrderStatus( const std::int64_t &id ) override;
        void cancelOrder( const std::int64_t &id ) override;
        void returnOrder( const std::int64_t &id );
        void viewOrderItems( const std::int64_t &id );
        void showCustomerOrders();
        void addToOrder( const std::int64_t &order_id,
                         const std::int64_t &product_id,
                         const int &quantity );
        void removeFromOrder( const std::int64_t &order_id,
                              const std::int64_t &item_id );
        void makePayment( const std::int64_t &order_id,
                          const PaymentStategy &payment_strategy );
        void showOrdersHistory();

};

#endif // SRC_CUSTOMER_H
