#include "menu_login.h"

#include "globals.h"
#include "user.h"
#include "admin.h"
#include "manager.h"
#include "customer.h"
#include "database_connection.h"
#include "menu_admin.h"
#include "menu_manager.h"
#include "menu_customer.h"

#include <iostream>
#include <format>
#include <functional>
#include <regex>
#include <map>
#include <memory>
#include <cstdint>

void LoginMenu::showMenu()
{
    std::cout << "=========\n"
              << "Login menu\n"
              << "1. Login as customer\n"
              << "2. Login as manager\n"
              << "3. Login as admin\n"
              << "4. Register\n"
              << "0. Exit\n"
              << "Choose option: ";

    processOption( chooseOption() );
}

void LoginMenu::processOption( const int &option )
{
    switch( option ) {
        case 1: {
            std::cout << "Email: ";
            std::string email;
            std::cin >> email;

            std::cout << "Password: ";
            std::string password;
            std::cin >> password;
            size_t password_hash = hashPassword( password );

            try {
                DatabaseConnection<User> conn{database_password, 0};
                std::map<std::int64_t, std::shared_ptr<User>> users {
                    conn.executeQuery(
                        std::format(
                            "SELECT * FROM users u "
                            "WHERE '{}' = u.email AND 'customer' = u.role",
                            email
                        )
                    )
                };
                if( users.empty() ) {
                    std::cout << "There is no customer with such email\n";
                    break;
                }

                auto it {users.begin()};
                std::shared_ptr<Customer> user
                {std::static_pointer_cast<Customer>( it->second )};

                if( user->getPasswordHash() != password_hash ) {
                    std::cout << "Incorrect password\n";
                    break;
                }
                CustomerMenu menu{user};
                while( menu.isActive() ) {
                    menu.showMenu();
                }


            } catch( std::exception &e ) {
                std::cout << e.what() << '\n';
            }

            break;
        }
        case 2: {
            std::cout << "Email: ";
            std::string email;
            std::cin >> email;

            std::cout << "Password: ";
            std::string password;
            std::cin >> password;
            size_t password_hash = hashPassword( password );

            try {
                DatabaseConnection<User> conn{database_password, 0};
                std::map<std::int64_t, std::shared_ptr<User>> users {
                    conn.executeQuery(
                        std::format(
                            "SELECT * FROM users u "
                            "WHERE '{}' = u.email AND 'manager' = u.role",
                            email
                        )
                    )
                };
                if( users.empty() ) {
                    std::cout << "There is no manager with such email\n";
                    break;
                }

                auto it {users.begin()};
                std::shared_ptr<Manager> user
                {std::static_pointer_cast<Manager>( it->second )};
                if( user->getPasswordHash() != password_hash ) {
                    std::cout << "Incorrect password\n";
                    break;
                }
                ManagerMenu menu{user};
                while( menu.isActive() ) {
                    menu.showMenu();
                }


            } catch( std::exception &e ) {
                std::cout << e.what() << '\n';
            }
            break;
        }
        case 3: {
            std::cout << "Email: ";
            std::string email;
            std::cin >> email;

            std::cout << "Password: ";
            std::string password;
            std::cin >> password;
            size_t password_hash = hashPassword( password );

            try {
                DatabaseConnection<User> conn{database_password, 0};
                std::map<std::int64_t, std::shared_ptr<User>> users {
                    conn.executeQuery(
                        std::format(
                            "SELECT * FROM users u "
                            "WHERE '{}' = u.email AND 'admin' = u.role",
                            email
                        )
                    )
                };
                if( users.empty() ) {
                    std::cout << "There is no admin with such email\n";
                    break;
                }

                auto it {users.begin()};
                std::shared_ptr<Admin> user
                {std::static_pointer_cast<Admin>( it->second )};
                if( user->getPasswordHash() != password_hash ) {
                    std::cout << "Incorrect password\n";
                    break;
                }
                AdminMenu menu{user};
                while( menu.isActive() ) {
                    menu.showMenu();
                }


            } catch( std::exception &e ) {
                std::cout << e.what() << '\n';
            }

            break;
        }
        case 4: {
            std::cout << "Name: ";
            std::string name;
            std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n' );
            std::getline( std::cin, name );
            std::cout << "Email: ";
            std::string email;
            std::getline( std::cin, email );

            if( !checkEmailValid( email ) ) {
                std::cout << "Email is invalid\n";
                break;
            }

            std::cout << "Password: ";
            std::string password;
            std::getline( std::cin, password );

            size_t password_hash = hashPassword( password );

            try {
                DatabaseConnection<User> conn{database_password, 0};
                conn.executeQuery(
                    std::format(
                        "INSERT INTO users (name, email, role, password_hash, loyalty_level) "
                        "VALUES ('{}', '{}', 'customer', '{}', 0);",
                        name, email, password_hash )
                );
            } catch( std::exception &e ) {
                std::cout << "User with such email already exists\n";
            }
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


bool LoginMenu::checkEmailValid( const std::string &email )
{
    const std::regex pattern(
        R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)" );
    return std::regex_match( email, pattern );
}


size_t LoginMenu::hashPassword( const std::string &password )
{
    std::hash<std::string> string_hasher;
    return string_hasher( password );
}
