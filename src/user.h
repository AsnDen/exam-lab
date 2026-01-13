#ifndef SRC_USER_H
#define SRC_USER_H

#include "order.h"

#include <string>
#include <vector>
#include <memory>
#include <cstdint>

/**
 * Basic class for all users
 */

enum class loyaltyLevel {
    Basic = 0,
    Premium = 1
};

class User
{
    protected:
        std::int64_t id;
        std::string name;
        std::string email;
        size_t password_hash;
        loyaltyLevel loyalty_level;
        std::map<std::int64_t, std::shared_ptr<Order>> orders;

    public:
        User( const std::int64_t &id,
              const std::string &name,
              const std::string &email,
              const size_t &password_hash,
              const loyaltyLevel &loyalty_level,
              const std::map<std::int64_t, std::shared_ptr<Order>> &orders );

        virtual void createOrder() = 0;
        virtual void viewOrderStatus( const std::int64_t &id ) = 0;
        virtual void cancelOrder( const std::int64_t &id ) = 0;
        virtual std::string getStatus() = 0;

        std::string getName();
        std::string getEmail();
        loyaltyLevel getLoyalty();
        size_t getPasswordHash();

        void viewAllProducts();

        virtual ~User() = default;
};

#endif // SRC_USER_H
