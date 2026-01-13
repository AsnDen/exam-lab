#include "menu_login.h"
#include "menu_admin.h"
#include "menu_manager.h"
#include "menu_customer.h"

#include "admin.h"

#include <string>
#include <iostream>
#include <vector>

int main()
{
    LoginMenu mainMenu{};
    while( mainMenu.isActive() ) {
        mainMenu.showMenu();
    }
    return 0;
}
