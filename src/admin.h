#ifndef SRC_ADMIN_H
#define SRC_ADMIN_H

#include "user.h"
#include "order.h"

#include <string>
#include <cstdint>

/**
 * User with admin access
 */

class Admin : public User
{
    public:
        using User::User;
        std::string getStatus() override;

        void addProduct( const std::string &name,
                         const double &price,
                         const int &quantity );
        void updateProduct( const std::int64_t &id,
                            const std::string &name,
                            const double &price,
                            const int &quantity );
        void deleteProduct( const std::int64_t &id );

        void viewAllUsers();
        void changeUserStatus( const std::int64_t &id,
                               const std::string &status );

        void viewAllOrders();
        void showOrderDetails( const std::int64_t &order_id );
        void createOrder() override;
        void cancelOrder( const std::int64_t &id ) override;
        void viewOrderStatus( const std::int64_t &id ) override;
        void updateOrderStatus( const std::int64_t &id,
                                const std::string &status );

        void showOrdersHistory();
        void showAuditLog();
        void makeReport();
};

#endif
