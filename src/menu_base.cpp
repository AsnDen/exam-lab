#include "menu_base.h"

#include "user.h"
#include "customer.h"
#include "manager.h"
#include "admin.h"

#include <iostream>
#include <memory>

template<typename T>
BaseMenu<T>::BaseMenu() : user{}, active{true}
{
}

template<typename T>
BaseMenu<T>::BaseMenu( const std::shared_ptr<T> &user )
    : user{ user },
      active{true}
{
}

template<typename T>
bool BaseMenu<T>::isActive()
{
    return active;
}

template<typename T>
void BaseMenu<T>::changeActive()
{
    active = !active;
}

template<typename T>
int BaseMenu<T>::chooseOption()
{
    int option;
    std::cin >> option;
    return option;
}

template class BaseMenu<User>;
template class BaseMenu<Customer>;
template class BaseMenu<Manager>;
template class BaseMenu<Admin>;
