#include "admin.h"

#include "globals.h"
#include "database_connection.h"
#include "product.h"
#include "order_history.h"
#include "audit_log.h"

#include <iostream>
#include <format>
#include <cstdint>
#include <memory>
#include <fstream>

std::string Admin::getStatus()
{
    return "admin";
}

void Admin::addProduct( const std::string &name,
                        const double &price,
                        const int &quantity )
{
    try {
        DatabaseConnection<Product> conn{database_password, id};
        conn.executeNonQuery( std::format(
                                  "INSERT "
                                  "INTO products (name, price, stock_quantity) "
                                  "VALUES ('{}', {}, {})",
                                  name, price, quantity ) );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::updateProduct( const std::int64_t &v_id,
                           const std::string &name,
                           const double &price,
                           const int &quantity )
{
    try {
        DatabaseConnection<Product> conn{database_password, id};
        conn.executeNonQuery( std::format(
                                  "UPDATE products p "
                                  "SET p.name = '{}', p.price = {}, stock_quantity = {} "
                                  "WHERE p.product_id = {}",
                                  name, price, quantity, v_id ) );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::deleteProduct( const int64_t &product_id )
{
    try {
        DatabaseConnection<Product> conn{database_password, id};
        conn.executeNonQuery( std::format(
                                  "DELETE FROM products p "
                                  "WHERE p.product_id = {}",
                                  product_id ) );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::viewAllUsers()
{
    try {
        DatabaseConnection<User> conn{database_password, id};

        std::map<std::int64_t, std::shared_ptr<User>> users
        {conn.executeQuery( "SELECT * FROM users" )};

        for( const auto& [key, user] : users ) {
            printf(
                "Id: %lld\n"
                "Name: %s\n"
                "Email: %s\n"
                "Loyalty_level: %d\n"
                "Status: %s\n",
                key,
                user->getName().c_str(),
                user->getEmail().c_str(),
                int( user->getLoyalty() ),
                user->getStatus().c_str()
            );
        }
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::changeUserStatus( const std::int64_t &v_id,
                              const std::string &status )
{
    if( v_id == id ) {
        return;
    }
    try {
        DatabaseConnection<User> conn{database_password, id};
        {
            conn.executeNonQuery(
                std::format(
                    "UPDATE users u "
                    "SET role = '{}' "
                    "WHERE u.user_id = {}",
                    status, v_id
                )
            );
        };
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::showOrderDetails( const std::int64_t &order_id )
{
    try {
        DatabaseConnection<Order> conn( database_password, id );
        orders = conn.executeQuery( std::format( "SELECT * FROM orders o "
                                                 "WHERE o.order_id = {}", order_id ) );
        for( auto &[key, order] : orders ) {
            printf( "Id: %lld\n"
                    "Status: %s\n"
                    "Total price: %f\n"
                    "Date: %s\n",
                    key,
                    order->getStatus().c_str(),
                    order->getTotalPrice(),
                    order->getDate().c_str() );
        }
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::viewAllOrders()
{
    try {
        DatabaseConnection<Order> conn{database_password, id};

        std::map<std::int64_t, std::shared_ptr<Order>> orders
        {conn.executeQuery( "SELECT * FROM orders" )};

        for( const auto& [key, order] : orders ) {
            printf(
                "Id: %lld\n"
                "Status: %s\n"
                "Total price: %f\n"
                "Date: %s\n",
                key,
                order->getStatus().c_str(),
                order->getTotalPrice(),
                order->getDate().c_str()
            );
        }
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::updateOrderStatus( const std::int64_t &order_id,
                               const std::string &status )
{
    try {
        DatabaseConnection<Order> conn{database_password, id};
        {
            conn.executeNonQuery(
                std::format(
                    "UPDATE orders o "
                    "SET status = '{}' "
                    "WHERE u.order_id = {}",
                    status, order_id
                )
            );
        };
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

// Can't create orders cause can't add anything to it :nerd:
void Admin::createOrder()
{}

void Admin::viewOrderStatus( const std::int64_t &v_id )
{
    try {
        DatabaseConnection<Order> conn( database_password, id );
        orders = conn.executeQuery( std::format( "SELECT * FROM orders o "
                                                 "WHERE o.user_id = {}", id ) );
        std::shared_ptr<Order> order = orders[v_id];

        std::cout << std::format( "Status is: {}\n", order->getStatus() );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::cancelOrder( const std::int64_t &v_id )
{
    try {
        DatabaseConnection<Order> conn{database_password, id};
        conn.executeNonQuery(
            std::format(
                "UPDATE orders o"
                "SET status = 'canceled'"
                "WHERE {} = o.order_id",
                v_id
            )
        );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::showOrdersHistory()
{
    try {
        DatabaseConnection<OrderHistory> conn( database_password, id );
        std::map<std::int64_t, std::shared_ptr<OrderHistory>> history {
            conn.executeQuery( "SELECT * FROM order_status_history" )
        };
        for( auto &[key, value] : history ) {
            printf( "Id: %lld\n"
                    "Order id: %lld\n"
                    "Old status: %s\n"
                    "New status: %s\n"
                    "Date: %s\n"
                    "Changed by: %lld\n",
                    key,
                    value->getOrderId(),
                    value->getOldStatus().c_str(),
                    value->getNewStatus().c_str(),
                    value->getDate().c_str(),
                    value->getUserId()
                  );
        }
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::showAuditLog()
{
    try {
        DatabaseConnection<AuditLog> conn( database_password, id );
        std::map<std::int64_t, std::shared_ptr<AuditLog>> history {
            conn.executeQuery( "SELECT * FROM audit_log" )
        };
        for( auto &[key, log] : history ) {
            printf( "Id: %lld\n"
                    "Entity type: %s\n"
                    "Entity id: %lld\n"
                    "Operation : %s\n"
                    "Performed by: %lld\n"
                    "Performed at: %s\n",
                    key,
                    log->getEntityType().c_str(),
                    log->getEntityId(),
                    log->getOperation().c_str(),
                    log->getUserId(),
                    log->getDate().c_str()
                  );
        }
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Admin::makeReport()
{
    try {
        std::ofstream file{"report.csv"};
        file << "log_id,entity_type,entity_id,operation,performed_by,performed_at\n";
        DatabaseConnection<AuditLog> conn( database_password, id );
        std::map<std::int64_t, std::shared_ptr<AuditLog>> history {
            conn.executeQuery( "SELECT * FROM audit_log" )
        };
        for( auto &[key, log] : history ) {
            file << key << ','
                 << log->getEntityType() << ','
                 << log->getEntityId() << ','
                 << log->getOperation() << ','
                 << log->getUserId() << ','
                 << log->getDate() << '\n';
        }
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}
