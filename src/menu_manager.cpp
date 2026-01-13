#include "menu_manager.h"

#include <iostream>

void ManagerMenu::showMenu()
{
    std::cout << "=========\n"
              << "Manager menu\n"
              << "1. Show pending orders\n"
              << "2. Approve order\n"
              << "3. Cansel order\n"
              << "4. Update product quantity\n"
              << "5. Show order details\n"
              << "6. Show history of approved orders\n"
              << "7. Show orders change history\n"
              << "0. Exit\n"
              << "Choose option: ";

    processOption( chooseOption() );
}

void ManagerMenu::processOption( const int &option )
{
    switch( option ) {
        case 1: {
            user->showPendingOrders();
            break;
        }
        case 2: {
            int64_t id;
            std::cout << "Id: ";
            std::cin >> id;

            user->approveOrder( id );
            break;
        }
        case 3: {
            int64_t id;
            std::cout << "Id: ";
            std::cin >> id;

            user->cancelOrder( id );
            break;
        }
        case 4: {
            int64_t id;
            std::cout << "Id: ";
            std::cin >> id;

            int quantity;
            std::cout << "New quantity: ";
            std::cin >> quantity;

            user->updateStock( id, quantity );
            break;
        }
        case 5: {
            int64_t id;
            std::cout << "Id: ";
            std::cin >> id;

            user->showOrderDetails( id );
            break;
        }
        case 6: {
            user->showOrdersHistory();
            break;
        }
        case 7: {
            user->showAuditLog();
            break;
        }
        case 0: {
            changeActive();
            break;
        }
        default: {
            std::cout << "Unknown command. Try again\n";
            break;
        }
    }
}
