#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <string>
#include <vector>
#include <map>

struct MenuItem {
    int id;
    std::string name;
    std::string description;
    float price;
    std::string emoji;
};

struct OrderItem {
    int id;
    int quantity;
    std::string name;
    float price;
};

struct Order {
    int id;
    std::string customerName;
    std::string customerPhone;
    std::string address;
    float total;
    std::string status;  // pending, in_progress, ready, completed
    std::string createdAt;
    std::vector<OrderItem> items;
};

class Database {
public:
    Database(const std::string& dbPath);
    ~Database();

    // Ініціалізація БД
    void initialize();

    // Меню
    std::vector<MenuItem> getMenu();
    MenuItem getMenuItem(int id);

    // Замовлення
    int createOrder(const std::string& customerName, 
                   const std::string& customerPhone,
                   const std::string& address,
                   float total,
                   const std::vector<OrderItem>& items);
    std::vector<Order> getAllOrders();
    Order getOrder(int id);
    bool updateOrderStatus(int id, const std::string& status);
    bool deleteOrder(int id);

private:
    sqlite3* db;
    void createTables();
    void seedMenu();
};

#endif // DATABASE_H
