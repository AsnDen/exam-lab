#include "manager.h"

#include "globals.h"
#include "database_connection.h"
#include "order_history.h"
#include "audit_log.h"

#include <iostream>
#include <format>
#include <string>

std::string Manager::getStatus()
{
    return "manager";
}

void Manager::showPendingOrders()
{
    try {
        DatabaseConnection<Order> conn( database_password, id );
        orders = conn.executeQuery( "SELECT * FROM orders o "
                                    "WHERE o.status = 'pending'" );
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

void Manager::approveOrder( const std::int64_t &order_id )
{
    try {
        DatabaseConnection<Order> conn( database_password, id );
        conn.executeNonQuery(
            std::format(
                "UPDATE orders o "
                "SET status = 'completed' "
                "WHERE o.order_id = {}",
                order_id
            )
        );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Manager::updateStock( const std::int64_t &product_id,
                           const int &new_quantity )
{
    try {
        DatabaseConnection<Order> conn( database_password, id );
        conn.executeNonQuery(
            std::format(
                "UPDATE products p "
                "SET stock_quantity = {} "
                "WHERE o.product_id = {}",
                new_quantity, product_id
            )
        );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Manager::showOrderDetails( const std::int64_t &order_id )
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

void Manager::createOrder()
{}

void Manager::viewOrderStatus( const std::int64_t &v_id )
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


void Manager::cancelOrder( const std::int64_t &v_id )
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

void Manager::showOrdersHistory()
{
    try {
        DatabaseConnection<OrderHistory> conn( database_password, id );
        std::map<std::int64_t, std::shared_ptr<OrderHistory>> history {
            conn.executeQuery( std::format( "SELECT * FROM order_status_history o "
                                            "WHERE o.changed_by = {}", id ) )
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

void Manager::showAuditLog()
{
    try {
        DatabaseConnection<AuditLog> conn( database_password, id );
        std::map<std::int64_t, std::shared_ptr<AuditLog>> history {
            conn.executeQuery(
                std::format(
                    "SELECT * FROM audit_log a "
                    "WHERE a.performed_by = {}",
                    id
                )
            )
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
