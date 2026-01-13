#ifndef SRC_BASE_MENU_H
#define SRC_BASE_MENU_H


#include <memory>

template<typename T>
class BaseMenu
{
    protected:
        std::shared_ptr<T> user;
        bool active;
        virtual int chooseOption();
        virtual void processOption( const int &option ) = 0;
    public:
        BaseMenu();
        BaseMenu( const std::shared_ptr<T> &user );
        virtual void showMenu() = 0;

        virtual void changeActive();
        virtual bool isActive();

        virtual ~BaseMenu() = default;
};

#endif // SRC_BASE_MENU_H
