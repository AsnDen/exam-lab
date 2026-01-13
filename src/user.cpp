#include "user.h"

#include "globals.h"
#include "database_connection.h"

#include <string>
#include <vector>
#include <memory>
#include <cstdint>
#include <iostream>

User::User( const std::int64_t &id,
            const std::string &name,
            const std::string &email,
            const size_t &password_hash,
            const loyaltyLevel& loyalty_level,
            const std::map<std::int64_t, std::shared_ptr<Order>> &orders )
    : id{id},
      name{name},
      email{email},
      password_hash{password_hash},
      loyalty_level{loyalty_level},
      orders{orders}
{
}


size_t User::getPasswordHash()
{
    return password_hash;
}


std::string User::getName()
{
    return name;
}

std::string User::getEmail()
{
    return email;
}

loyaltyLevel User::getLoyalty()
{
    return loyalty_level;
}

void User::viewAllProducts()
{
    try {
        DatabaseConnection<Product> conn{database_password, id};

        std::map<std::int64_t, std::shared_ptr<Product>> products
        {conn.executeQuery( "SELECT * FROM products" )};

        for( const auto& [key, product] : products ) {
            printf(
                "Id: %lld\n"
                "Name: %s\n"
                "Price: %f\n"
                "Quantity in stock: %d\n",
                key,
                product->getName().c_str(),
                product->getPrice(),
                product->getQuantity()
            );
        }
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

