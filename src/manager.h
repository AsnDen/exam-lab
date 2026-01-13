#ifndef SRC_MANAGER_H
#define SRC_MANAGER_H

#include "user.h"

#include "order.h"

#include <string>
#include <cstdint>
#include <vector>
#include <memory>

class Manager : public User
{
    public:
        using User::User;
        std::string getStatus() override;
        void createOrder() override;
        void viewOrderStatus( const std::int64_t &id ) override;
        void cancelOrder( const std::int64_t &id ) override;

        void showPendingOrders();
        void approveOrder( const std::int64_t &id );
        void updateStock( const std::int64_t &id, const int &new_quantity );

        void showOrderDetails( const std::int64_t &order_id );
        void showOrdersHistory();
        void showAuditLog();
};

#endif // SRC_MANAGER_H
