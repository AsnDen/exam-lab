#include "customer.h"

#include "globals.h"
#include "database_connection.h"
#include "order_history.h"

#include <format>
#include <iostream>

std::string Customer::getStatus()
{
    return "customer";
}

void Customer::createOrder()
{
    try {
        DatabaseConnection<Order> conn{database_password, id};
        conn.executeNonQuery(
            std::format(
                "INSERT INTO orders (user_id, status, total_price, order_date) "
                "VALUES ({}, 'pending', 0, now())",
                id
            )
        );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Customer::addToOrder( const std::int64_t &order_id,
                           const std::int64_t &product_id,
                           const int &quantity )
{
    try {
        DatabaseConnection<Product> conn{database_password, id};
        std::map<std::int64_t, std::shared_ptr<Product>> products {
            conn.executeQuery( "SELECT * FROM products" )
        };
        conn.beginTransaction();
        conn.executeNonQuery(
            std::format(
                "INSERT INTO order_items (order_id, product_id, quantity, price) "
                "VALUES ({}, {}, {}, {})",
                order_id, product_id, quantity, products[product_id]->getPrice()
            )
        );
        conn.executeNonQuery(
            std::format(
                "UPDATE products p "
                "SET stock_quantity = stock_quantity - {} "
                "WHERE p.product_id = {}",
                quantity, product_id
            )
        );
        conn.commitTransaction();
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Customer::removeFromOrder( const std::int64_t &order_id,
                                const std::int64_t &item_id )
{
    try {
        DatabaseConnection<Product> conn{database_password, id};
        int quantity {orders[order_id]->getItems()[item_id]->getQuantity()};
        Product product {orders[order_id]->getItems()[item_id]->getProduct()};

        std::map<std::int64_t, std::shared_ptr<Product>> products
        {conn.executeQuery( "SELECT * FROM products" )};

        std::int64_t product_id;
        for( const auto& [key, s_product] : products ) {
            if( *s_product == product ) {
                product_id = key;
            }
            break;
        }

        conn.beginTransaction();
        conn.executeNonQuery(
            std::format(
                "DELETE FROM order_items i "
                "WHERE i.order_id = {} AND i.order_item_id = {}",
                order_id, item_id
            )
        );
        conn.executeNonQuery(
            std::format(
                "UPDATE products p "
                "SET stock_quantity = stock_quantity + {} "
                "WHERE p.product_id = {}",
                quantity, product_id
            )
        );
        conn.commitTransaction();
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Customer::viewOrderStatus( const std::int64_t &v_id )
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


void Customer::viewOrderItems( const std::int64_t &order_id )
{
    try {
        DatabaseConnection<Order> conn( database_password, id );
        orders = conn.executeQuery( std::format( "SELECT * FROM orders o "
                                                 "WHERE o.user_id = {}", id ) );
        std::shared_ptr<Order> order = orders[order_id];
        for( auto &[key, order_item] : order->getItems() ) {
            printf(
                "Id: %lld\n"
                "Product: %s\n"
                "Price: %f\n"
                "Quantity: %d\n",
                key,
                order_item->getProduct().getName().c_str(),
                order_item->getPrice(),
                order_item->getQuantity()
            );
        }
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}


void Customer::cancelOrder( const std::int64_t &v_id )
{
    try {
        DatabaseConnection<Order> conn{database_password, id};
        conn.executeNonQuery(
            std::format(
                "UPDATE orders o"
                "SET status = 'canceled'"
                "WHERE {} = o.order_id AND {} = o.user_id",
                v_id, id
            )
        );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Customer::returnOrder( const std::int64_t &v_id )
{
    try {
        DatabaseConnection<Order> conn{database_password, id};
        conn.executeNonQuery(
            std::format(
                "UPDATE orders o"
                "SET status = 'returned'"
                "WHERE {} = o.order_id AND {} = o.user_id AND canReturnOrder({}) = TRUE",
                v_id, id, id
            )
        );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
}

void Customer::showCustomerOrders()
{
    try {
        DatabaseConnection<Order> conn( database_password, id );
        orders = conn.executeQuery( std::format( "SELECT * FROM orders o "
                                                 "WHERE o.user_id = {}", id ) );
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

void Customer::makePayment( const std::int64_t &order_id,
                            const PaymentStategy &payment_strategy )
{
    std::cout << "Id: " << order_id << '\n';
    payment_strategy.pay();
}

void Customer::showOrdersHistory()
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
