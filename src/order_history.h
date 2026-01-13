#ifndef SRC_ORDER_HISTORY_H
#define SRC_ORDER_HISTORY_H

#include <cstdint>
#include <string>

class OrderHistory
{
    private:
        std::int64_t order_id;
        std::string old_status;
        std::string new_status;
        std::string date;
        std::int64_t user_id;
    public:
        OrderHistory( const std::int64_t &order_id,
                      const std::string &old_status,
                      const std::string &new_status,
                      const std::string &date,
                      const std::int64_t &user_id );
        std::int64_t getOrderId();
        std::string getOldStatus();
        std::string getNewStatus();
        std::string getDate();
        std::int64_t getUserId();
};

#endif // SRC_ORDER_HISTORY_H
