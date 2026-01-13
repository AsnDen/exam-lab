#ifndef SRC_MENU_ADMIN_H
#define SRC_MENU_ADMIN_H

#include "menu_base.h"

#include "admin.h"

class AdminMenu : public BaseMenu<Admin>
{
    private:
        void processOption( const int &option ) override;
    public:
        using BaseMenu::BaseMenu;
        void showMenu() override;
};

#endif // SRC_MENU_ADMIN_H
