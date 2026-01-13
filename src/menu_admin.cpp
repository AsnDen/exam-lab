#include "menu_admin.h"

#include <iostream>
#include <string>

void AdminMenu::showMenu()
{
    std::cout << "=========\n"
              << "Admin menu\n"
              << "1. Add product\n"
              << "2. Update info about product\n"
              << "3. Delete product\n"
              << "4. Show all products\n"
              << "5. Show all orders\n"
              << "6. Show all order details\n"
              << "7. Change order status\n"
              << "8. Show history of order status\n"
              << "9. Show all users\n"
              << "10. Change user status\n"
              << "11. Show logs\n"
              << "12. Make csv report\n"
              << "0. Exit\n"
              << "Choose option: ";

    processOption( chooseOption() );
}

void AdminMenu::processOption( const int &option )
{
    switch( option ) {
        case 1: {
            std::cout << "Name: ";
            std::string name;
            std::cin.ignore();
            std::getline( std::cin, name );

            std::cout << "Price: ";
            double price;
            std::cin >> price;

            std::cout << "Quantity: ";
            int quantity;
            std::cin >> quantity;

            user->addProduct( name, price, quantity );
            break;
        }
        case 2: {
            std::cout << "Id: ";
            std::int64_t id;
            std::cin >> id;

            std::cout << "Name: ";
            std::string name;
            std::cin.ignore();
            std::getline( std::cin, name );

            std::cout << "Price: ";
            double price;
            std::cin >> price;

            std::cout << "Quantity: ";
            int quantity;
            std::cin >> quantity;

            user->updateProduct( id, name, price, quantity );
            break;
        }
        case 3: {
            std::cout << "Id: ";
            std::int64_t id;
            std::cin >> id;

            user->deleteProduct( id );
            break;
        }
        case 4: {
            user->viewAllProducts();
            break;
        }
        case 5: {
            user->viewAllOrders();
            break;
        }
        case 6: {
            std::cout << "Id: ";
            std::int64_t id;
            std::cin >> id;

            user->showOrderDetails( id );
            break;
        }
        case 7: {
            std::cout << "Id: ";
            std::int64_t id;
            std::cin >> id;

            std::cout << "New status: ";
            std::string status;
            std::cin >> status;

            user->updateOrderStatus( id, status );
            break;
        }
        case 8: {
            user->showOrdersHistory();
            break;
        }
        case 9: {
            user->viewAllUsers();
            break;
        }
        case 10: {
            std::cout << "Id: ";
            std::int64_t id;
            std::cin >> id;

            std::cout << "New status: ";
            std::string status;
            std::cin >> status;

            user->changeUserStatus( id, status );
            break;
        }
        case 11: {
            user->showAuditLog();
            break;
        }
        case 12: {
            user->makeReport();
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

