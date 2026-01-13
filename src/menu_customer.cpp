#include "menu_customer.h"

#include "payment_bank_account.h"
#include "payment_electronic_wallet.h"
#include "payment_ips.h"

#include <iostream>

void CustomerMenu::showMenu()
{
    std::cout << "=========\n"
              << "Customer menu\n"
              << "1. Make new order\n"
              << "2. Add item to order\n"
              << "3. Delete item from order\n"
              << "4. Show my orders\n"
              << "5. Show order status\n"
              << "6. Make payment\n"
              << "7. Return order\n"
              << "8. Show orders history\n"
              << "9. Show order items\n"
              << "10. Show all products\n"
              << "0. Exit\n"
              << "Choose option: ";

    processOption( chooseOption() );
}

void CustomerMenu::processOption( const int &option )
{
    switch( option ) {
        case 1: {
            user->createOrder();
            break;
        }
        case 2: {
            std::cout << "Order id: ";
            std::int64_t order_id;
            std::cin >> order_id;

            std::cout << "Product id: ";
            std::int64_t product_id;
            std::cin >> product_id;

            std::cout << "Quantity: ";
            int quantity;
            std::cin >> quantity;

            user->addToOrder( order_id, product_id, quantity );
            break;
        }
        case 3: {
            std::cout << "Order id: ";
            std::int64_t order_id;
            std::cin >> order_id;

            std::cout << "Item id: ";
            std::int64_t item_id;
            std::cin >> item_id;

            user->removeFromOrder( order_id, item_id );
            break;
        }
        case 4: {
            user->showCustomerOrders();
            break;
        }
        case 5: {
            int64_t id;
            std::cout << "Id: ";
            std::cin >> id;

            user->viewOrderStatus( id );
            break;
        }
        case 6: {
            int64_t id;
            std::cout << "Id: ";
            std::cin >> id;

            std::cout << "Payment strategy (ips, bank, e-wallet): ";
            std::string payment;
            std::cin >> payment;

            if( payment == "ips" ) {
                user->makePayment( id, PaymentIPS() );
            } else if( payment == "bank" ) {
                user->makePayment( id, PaymentBankAccount() );
            } else if( payment == "e-wallet" ) {
                user->makePayment( id, PaymentElectronicWallet() );
            }
            break;
        }
        case 7: {
            int64_t id;
            std::cout << "Id: ";
            std::cin >> id;

            user->returnOrder( id );
            break;
        }
        case 8: {
            user->showOrdersHistory();
            break;
        }
        case 9: {
            int64_t id;
            std::cout << "Id: ";
            std::cin >> id;

            user->viewOrderItems( id );
            break;
        }
        case 10: {
            user->viewAllProducts();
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
