#include "order_history.h"

OrderHistory::OrderHistory( const std::int64_t &order_id,
                            const std::string &old_status,
                            const std::string &new_status,
                            const std::string &date,
                            const std::int64_t &user_id )
    :  order_id{order_id},
       old_status{old_status},
       new_status{new_status},
       date{date},
       user_id{user_id}
{
}

std::int64_t OrderHistory::getOrderId()
{
    return order_id;
}

std::string OrderHistory::getOldStatus()
{
    return old_status;
}

std::string OrderHistory::getNewStatus()
{
    return new_status;
}

std::string OrderHistory::getDate()
{
    return date;
}

std::int64_t OrderHistory::getUserId()
{
    return user_id;
}
