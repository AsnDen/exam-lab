#ifndef SRC_LOGIN_MENU_H
#define SRC_LOGIN_MENU_H

#include "menu_base.h"

#include "user.h"

#include <string>

class LoginMenu : public BaseMenu<User>
{
    private:
        void processOption( const int &option ) override;
        bool checkEmailValid( const std::string &email );
        size_t hashPassword( const std::string &password );
    public:
        using BaseMenu::BaseMenu;
        void showMenu() override;
};

#endif
