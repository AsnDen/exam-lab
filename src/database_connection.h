#ifndef SRC_DATABASE_CONNECTION_H
#define SRC_DATABASE_CONNECTION_H

#include <map>
#include <string>
#include <cstdint>
#include <memory>

#include <pqxx/pqxx>

/**
 * Handles database connection and queries
 */

enum class TransactionStatus {
    Idle,
    Active
};

template<typename T>
class DatabaseConnection
{
    private:
        pqxx::connection conn;
        std::unique_ptr<pqxx::work> tx;
        std::shared_ptr<T> fromRow( const pqxx::row& row );

    public:
        DatabaseConnection( const std::string &password,
                            const std::int64_t &id );
        ~DatabaseConnection();

        std::map<std::int64_t, std::shared_ptr<T>>
        executeQuery( const std::string &query );
        void executeNonQuery( const std::string &query );

        void beginTransaction();
        void commitTransaction();
        void rollbackTransaction();
        TransactionStatus getTransactionStatus();

        void createFunction( const std::string &query );
        void createTrigger( const std::string &query );
};

#endif // SRC_DATABASE_CONNECTION_H
