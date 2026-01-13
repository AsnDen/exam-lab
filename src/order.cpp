#include "order.h"

#include "product.h"

#include <vector>
#include <string>
#include <map>
#include <memory>

Order::Order( const std::string &v_status,
              const double &total_price,
              const std::string &date,
              const std::map<std::int64_t, std::shared_ptr<OrderItem>> &items )
    : status{}, total_price{total_price}, date{date}, items{items}
{
    if( v_status == "pending" ) {
        status = OrderStatus::Pending;
    } else if( v_status == "completed" ) {
        status = OrderStatus::Completed;
    } else if( v_status == "canceled" ) {
        status = OrderStatus::Canceled;
    } else if( v_status == "returned" ) {
        status = OrderStatus::Returned;
    }
}

std::string Order::getStatus()
{
    if( status == OrderStatus::Pending ) {
        return "pending";
    } else if( status == OrderStatus::Completed ) {
        return "completed";
    } else if( status == OrderStatus::Canceled ) {
        return "canceled";
    } else if( status == OrderStatus::Returned ) {
        return "returned";
    }
    return "none";
}


double Order::getTotalPrice()
{
    return total_price;
}

std::string Order::getDate()
{
    return date;
}

std::map<std::int64_t, std::shared_ptr<Order::OrderItem>> Order::getItems()
{
    return items;
}

Order::OrderItem::OrderItem( const Product &product,
                             const int &quantity,
                             const double &price )
    : product{product}, quantity{quantity}, price{price}
{
}

Product Order::OrderItem::getProduct()
{
    return product;
}

double Order::OrderItem::getPrice()
{
    return price;
}

int Order::OrderItem::getQuantity()
{
    return quantity;
}
