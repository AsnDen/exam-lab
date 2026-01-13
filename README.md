## **Описание задачи**

### Цель работы

Разработка консольной системы управления интернет-магазином с поддержкой многопользовательского доступа, управлением заказами, товарами и автоматическим аудитом действий пользователей. 

### Краткое описание реализованной системы

Система представляет собой консольное приложение на C++ с архитектурой клиент-сервер, где серверная часть реализована на PostgreSQL. Система поддерживает три типа пользователей: покупатели, менеджеры и администраторы, каждый со своими правами доступа и функционалом. 

### Используемые технологии

Язык программирования: C++

База данных: PostgreSQL

Библиотека для работы с базоый данных: libpqxx

Система сборки: CMake

Операционная система: Windows/Linux/macOS

## **Архитектура проекта**

### Описание классов и их взаимосвязей

User (абстрактный)

├── Customer (покупатель)

├── Manager (менеджер)

└── Admin (администратор)

BaseMenu<T> (меню)

├── CustomerMenu (покупатель)

├── ManagerMenu (менеджер)

├── AdminMenu (администратор)

└── LoginMenu (меню входа)

Product (товар)

Order (заказ)

└── OrderItem (позиция заказа)

Payment (платёж)

└── PaymentStrategy (стратегия оплаты)

    ├── BankCardPayment

    ├── DigitalWalletPayment

    └── SBPPayment

AuditLog (логи аудита)

OrderHistory (история изменения заказов)

DatabaseConnection<T> (шаблонный класс для работы с базой данных)

globals.h - файл с глобальными переменными (пароль базы данных)

env_load.h - файл для чтения `.env` 

### Техническая реализация
Совпадает с требуемой в файле задания

## **Сборка и запуск проекта**

### Требования

1. C++26
1. gcc 15.2.0
2. PostgreSQL
3. libpqxx
4. CMake: версия 3.10 (пример cmakelists в проекте)
5. vcpkg


## **Вид программы**

### Меню входа
```
=========
Login menu
1. Login as customer
2. Login as manager
3. Login as admin
4. Register
0. Exit
Choose option:
```

### Меню администратора
```
=========
Admin menu
1. Add product
2. Update info about product
3. Delete product
4. Show all products
5. Show all orders
6. Show all order details
7. Change order status
8. Show history of order status
9. Show all users
10. Change user status
11. Show logs
12. Make csv report
0. Exit
Choose option:
```

### Меню менеджера
```
=========
Manager menu
1. Show pending orders
2. Approve order
3. Cansel order
4. Update product quantity
5. Show order details
6. Show history of approved orders
7. Show orders change history
0. Exit
Choose option:
```

### Меню покупателя
```
=========
Customer menu
1. Make new order
2. Add item to order
3. Delete item from order
4. Show my orders
5. Show order status
6. Make payment
7. Return order
8. Show orders history
9. Show order items
10. Show all products
0. Exit
Choose option:
```

## **Пример логов**
```
log_id,entity_type,entity_id,operation,performed_by,performed_at
1,product,1,insert,1,2026-01-11 22:29:28.19082+03
2,order,2,insert,4,2026-01-12 22:23:15.178938+03
3,order,3,insert,4,2026-01-12 22:25:22.900431+03
4,product,1,update,0,2026-01-12 23:04:29.719437+03
```
