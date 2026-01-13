#ifndef SRC_MENU_CUSTOMER_H
#define SRC_MENU_CUSTOMER_H

#include "menu_base.h"

#include "customer.h"

class CustomerMenu : public BaseMenu<Customer>
{
    private:
        void processOption( const int &option ) override;
    public:
        using BaseMenu::BaseMenu;
        void showMenu() override;
};

#endif // SRC_MENU_CUSTOMER_H
