#include "database_connection.h"

#include "globals.h"
#include "product.h"
#include "order.h"
#include "user.h"
#include "customer.h"
#include "manager.h"
#include "admin.h"
#include "order_history.h"
#include "audit_log.h"

#include <map>
#include <string>
#include <cstdint>
#include <format>
#include <vector>
#include <iostream>

#include <pqxx/pqxx>

template<typename T>
DatabaseConnection<T>::DatabaseConnection(
    const std::string &password, const int64_t &id )
    : conn{"host=localhost "
           "port=5432 "
           "dbname = online_shop_db "
           "user = postgres "
           "password = " + password},
      tx{}
{
    executeNonQuery( std::format( "SET myapp.current_user_id = {};", id ) );

    pqxx::work txn( conn );
    txn.exec( "SET lc_messages TO 'C';" );
    txn.commit();
}

template<typename T>
DatabaseConnection<T>::~DatabaseConnection()
{
    conn.close();
}

template<>
std::shared_ptr<std::string> DatabaseConnection<std::string>::fromRow(
    const pqxx::row& row )
{
    return std::make_shared<std::string>(
               row[0].as<std::string>()
           );
}

template<>
std::shared_ptr<bool> DatabaseConnection<bool>::fromRow(
    const pqxx::row& row )
{
    return std::make_shared<bool>(
               row[0].as<bool>()
           );
}

template<>
std::shared_ptr<Product> DatabaseConnection<Product>::fromRow(
    const pqxx::row& row )
{
    return std::make_shared<Product>(
               row["name"].as<std::string>(),
               row["price"].as<double>(),
               row["stock_quantity"].as<int>()
           );
}

template<>
std::shared_ptr<OrderHistory> DatabaseConnection<OrderHistory>::fromRow(
    const pqxx::row& row )
{
    return std::make_shared<OrderHistory>(
               row["order_id"].as<std::int64_t>(),
               row["old_status"].as<std::string>(),
               row["new_status"].as<std::string>(),
               row["changed_at"].as<std::string>(),
               row["changed_by"].as<std::int64_t>()
           );
}

template<>
std::shared_ptr<AuditLog> DatabaseConnection<AuditLog>::fromRow(
    const pqxx::row& row )
{
    return std::make_shared<AuditLog>(
               row["entity_type"].as<std::string>(),
               row["entity_id"].as<std::int64_t>(),
               row["operation"].as<std::string>(),
               row["performed_by"].as<std::int64_t>(),
               row["performed_at"].as<std::string>()
           );
}

template<>
std::shared_ptr<User> DatabaseConnection<User>::fromRow(
    const pqxx::row& row )
{
    std::string role = row["role"].as<std::string>();

    std::int64_t id {row["user_id"].as<std::int64_t>()};
    std::string name {row["name"].as<std::string>()};
    std::string email {row["email"].as<std::string>()};
    size_t password_hash {row["password_hash"].as<size_t>()};
    loyaltyLevel loyalty_level {row["loyalty_level"].as<int>()};

    try {
        DatabaseConnection<Order> conn( database_password, 0 );
        std::map<std::int64_t, std::shared_ptr<Order>> orders {
            conn.executeQuery( std::format( "SELECT * FROM orders o "
                                            "WHERE o.user_id = {}", id ) )
        };
        if( role == "admin" ) {
            return std::make_shared<Admin>(
                       id, name, email, password_hash, loyalty_level, orders
                   );
        }
        if( role == "manager" ) {
            return std::make_shared<Manager>(
                       id, name, email, password_hash, loyalty_level, orders
                   );
        }
        if( role == "customer" ) {
            return std::make_shared<Customer>(
                       id, name, email, password_hash, loyalty_level, orders
                   );
        }
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
    return nullptr;
}

template<>
std::shared_ptr<Order> DatabaseConnection<Order>::fromRow(
    const pqxx::row& row )
{
    std::int64_t id = row["order_id"].as<std::int64_t>();
    try {
        DatabaseConnection<Order::OrderItem> conn( database_password, 0 );
        std::map<std::int64_t, std::shared_ptr<Order::OrderItem>> order_items {
            conn.executeQuery( std::format( "SELECT * FROM order_items o "
                                            "WHERE o.order_id = {}", id ) )
        };
        return std::make_shared<Order>(
                   row["status"].as<std::string>(),
                   row["total_price"].as<double>(),
                   row["order_date"].as<std::string>(),
                   order_items
               );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }
    return nullptr;
}

template<>
std::shared_ptr<Order::OrderItem> DatabaseConnection<Order::OrderItem>::fromRow(
    const pqxx::row& row )
{
    std::int64_t id = row["product_id"].as<std::int64_t>();
    std::shared_ptr<Product> product;
    try {
        DatabaseConnection<Product> conn( database_password, 0 );
        std::map<std::int64_t, std::shared_ptr<Product>> products {
            conn.executeQuery( "SELECT * FROM products" )
        };
        product = products[id];
        return std::make_shared<Order::OrderItem>(
                   *product,
                   row["quantity"].as<int>(),
                   row["price"].as<double>()
               );
    } catch( std::exception &e ) {
        std::cout << e.what() << '\n';
    }

    return nullptr;
}

template<typename T>
std::map<std::int64_t, std::shared_ptr<T>> DatabaseConnection<T>::executeQuery(
    const std::string &query )
{
    beginTransaction();
    std::map<std::int64_t, std::shared_ptr<T>> data{};
    pqxx::result res {tx->exec( query )};
    for( const auto &row : res ) {
        std::int64_t id;
        try {
            id = row[0].as<std::int64_t>();
        } catch( std::exception &e ) {
            id = 0;
        }
        std::shared_ptr<T> value = fromRow( row );
        data[id] = value;
    }
    commitTransaction();
    return data;
}

template<typename T>
void DatabaseConnection<T>::executeNonQuery( const std::string &query )
{
    // If there is active transaction, we query here
    if( tx ) {
        tx->exec( query );
    } else {
        pqxx::work tempTx( conn );
        tempTx.exec( query );
        tempTx.commit();
    }
}


template<typename T>
void DatabaseConnection<T>::beginTransaction()
{
    if( tx ) {
        throw std::logic_error( "Transaction is already active" );
    }
    tx = std::make_unique<pqxx::work> ( conn );
}

template<typename T>
void DatabaseConnection<T>::commitTransaction()
{
    if( !tx ) {
        throw std::logic_error( "There is no active transaction" );
    }
    tx->commit();
    tx.reset();
}

template<typename T>
void DatabaseConnection<T>::rollbackTransaction()
{
    if( !tx ) {
        throw std::logic_error( "There is no active transaction" );
    }
    tx.reset();
}

template<typename T>
TransactionStatus DatabaseConnection<T>::getTransactionStatus()
{
    return tx ? TransactionStatus::Active : TransactionStatus::Idle;
}

template<typename T>
void DatabaseConnection<T>::createFunction( const std::string &query )
{
    executeNonQuery( query );
}

template<typename T>
void DatabaseConnection<T>::createTrigger( const std::string &query )
{
    executeNonQuery( query );
}

template class DatabaseConnection<Product>;
template class DatabaseConnection<User>;
template class DatabaseConnection<Order>;
template class DatabaseConnection<Order::OrderItem>;
template class DatabaseConnection<std::string>;
template class DatabaseConnection<bool>;
template class DatabaseConnection<OrderHistory>;
template class DatabaseConnection<AuditLog>;
