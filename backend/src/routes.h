#ifndef ROUTES_H
#define ROUTES_H

#include "database.h"
#include <string>
#include <map>

class Routes {
public:
    Routes(Database* db);

    // REST API endpoints
    void setupRoutes();

    // Public endpoints
    std::string getMenu();
    std::string createOrder(const std::string& jsonData);

    // Admin endpoints
    std::string adminLogin(const std::string& jsonData);
    std::string getOrders(const std::string& token);
    std::string updateOrderStatus(int orderId, const std::string& jsonData, const std::string& token);

private:
    Database* database;
    std::string adminPassword;
    std::string generateToken();
    bool validateToken(const std::string& token);
    std::string toJSON(const std::vector<MenuItem>& items);
    std::string toJSON(const std::vector<Order>& orders);
};

#endif // ROUTES_H
