#include "product.h"

#include <string>

Product::Product() : name{}, price{}, quantity{}
{
}

Product::Product( const std::string &name,
                  const double &price,
                  const int &quantity )
    : name{name}, price{price}, quantity{quantity}
{
}

std::string Product::getName() const
{
    return name;
}

double Product::getPrice() const
{
    return price;
}

int Product::getQuantity() const
{
    return quantity;
}

bool Product::operator==( const Product& other ) const
{
    return name == other.name
           && price == other.price
           && quantity == other.quantity;
}
