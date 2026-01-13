#ifndef SRC_PRODUCT_H
#define SRC_PRODUCT_H

#include <string>

class Product
{
    private:
        std::string name;
        double price;
        int quantity;
    public:
        Product();
        Product( const std::string &name,
                 const double &price,
                 const int &quantity );
        std::string getName() const;
        double getPrice() const;
        int getQuantity() const;
        bool operator==(const Product& other) const;
};

#endif //SRC_PRODUCT_H
