#ifndef SRC_MENU_MANAGER_H
#define SRC_MENU_MANAGER_H

#include "menu_base.h"

#include "manager.h"

class ManagerMenu : public BaseMenu<Manager>
{
    private:
        void processOption( const int &option ) override;
    public:
        using BaseMenu::BaseMenu;
        void showMenu() override;
};

#endif // SRC_MENU_MANAGER_H
