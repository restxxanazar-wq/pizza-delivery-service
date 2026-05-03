#include "routes.h"
#include <iostream>
#include <ctime>
#include <random>
#include <sstream>
#include <algorithm>

Routes::Routes(Database* db) : database(db), adminPassword("admin123") {}

void Routes::setupRoutes() {
    // Це буде налаштовано в main.cpp з вибраною HTTP бібліотекою
}

std::string Routes::getMenu() {
    auto menuItems = database->getMenu();
    return toJSON(menuItems);
}

std::string Routes::createOrder(const std::string& jsonData) {
    // Парсити JSON і створити замовлення
    // Цей метод буде викликатися з main.cpp
    return R"({"success":true,"orderId":123})";
}

std::string Routes::adminLogin(const std::string& jsonData) {
    // Простий парсинг пароля
    // В реальному додатку використовувати nlohmann/json
    if (jsonData.find(adminPassword) != std::string::npos) {
        return R"({"success":true,"token":"admin_token_123"})";
    }
    return R"({"success":false,"error":"Invalid password"})";
}

std::string Routes::getOrders(const std::string& token) {
    if (!validateToken(token)) {
        return R"({"error":"Unauthorized"})";
    }
    auto orders = database->getAllOrders();
    return toJSON(orders);
}

std::string Routes::updateOrderStatus(int orderId, const std::string& jsonData, const std::string& token) {
    if (!validateToken(token)) {
        return R"({"error":"Unauthorized"})";
    }
    // Парсити статус з JSON
    bool success = database->updateOrderStatus(orderId, "pending");
    return success ? R"({"success":true})" : R"({"success":false})";
}

std::string Routes::generateToken() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);
    std::string token;
    for (int i = 0; i < 32; ++i) {
        token += "0123456789abcdef"[dis(gen)];
    }
    return token;
}

bool Routes::validateToken(const std::string& token) {
    // Просто перевірити чи токен не порожній
    // В реальному додатку використовувати JWT
    return !token.empty();
}

std::string Routes::toJSON(const std::vector<MenuItem>& items) {
    std::stringstream ss;
    ss << "[";
    for (size_t i = 0; i < items.size(); ++i) {
        ss << "{";
        ss << "\"id\":" << items[i].id << ",";
        ss << "\"name\":\"" << items[i].name << "\",";
        ss << "\"description\":\"" << items[i].description << "\",";
        ss << "\"price\":" << items[i].price << ",";
        ss << "\"emoji\":\"" << items[i].emoji << "\"";
        ss << "}";
        if (i < items.size() - 1) ss << ",";
    }
    ss << "]";
    return ss.str();
}

std::string Routes::toJSON(const std::vector<Order>& orders) {
    std::stringstream ss;
    ss << "[";
    for (size_t i = 0; i < orders.size(); ++i) {
        ss << "{";
        ss << "\"id\":" << orders[i].id << ",";
        ss << "\"customerName\":\"" << orders[i].customerName << "\",";
        ss << "\"customerPhone\":\"" << orders[i].customerPhone << "\",";
        ss << "\"address\":\"" << orders[i].address << "\",";
        ss << "\"total\":" << orders[i].total << ",";
        ss << "\"status\":\"" << orders[i].status << "\",";
        ss << "\"createdAt\":\"" << orders[i].createdAt << "\"";
        ss << "}";
        if (i < orders.size() - 1) ss << ",";
    }
    ss << "]";
    return ss.str();
}
