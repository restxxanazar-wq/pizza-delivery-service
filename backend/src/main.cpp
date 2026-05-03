#include <iostream>
#include <memory>
#include "database.h"
#include "routes.h"

// Залежить від обраної бібліотеки (Crow або cpp-httplib)
// Це шаблон для Crow

/*
#include "crow_all.h"

int main() {
    // Ініціалізація БД
    Database db("pizza_delivery.db");
    db.initialize();
    
    Routes routes(&db);
    routes.setupRoutes();

    crow::SimpleApp app;

    // GET /api/menu
    CROW_ROUTE(app, "/api/menu")
    ([&routes]() {
        return crow::response(routes.getMenu());
    });

    // POST /api/orders
    CROW_ROUTE(app, "/api/orders")
        .methods(crow::HTTPMethod::Post)
    ([&routes](const crow::request& req) {
        return crow::response(routes.createOrder(req.body));
    });

    // POST /api/admin/login
    CROW_ROUTE(app, "/api/admin/login")
        .methods(crow::HTTPMethod::Post)
    ([&routes](const crow::request& req) {
        return crow::response(routes.adminLogin(req.body));
    });

    // GET /api/admin/orders
    CROW_ROUTE(app, "/api/admin/orders")
    ([&routes](const crow::request& req) {
        auto token = req.get_header_value("Authorization");
        return crow::response(routes.getOrders(token));
    });

    // PUT /api/admin/orders/:id
    CROW_ROUTE(app, "/api/admin/orders/<int>")
        .methods(crow::HTTPMethod::Put)
    ([&routes](const crow::request& req, int orderId) {
        auto token = req.get_header_value("Authorization");
        return crow::response(routes.updateOrderStatus(orderId, req.body, token));
    });

    app.port(8080).multithreaded().run();

    return 0;
}
*/

// Шаблон для cpp-httplib
/*
#include "cpp-httplib/httplib.h"

int main() {
    // Ініціалізація БД
    Database db("pizza_delivery.db");
    db.initialize();
    
    Routes routes(&db);
    routes.setupRoutes();

    httplib::Server svr;

    // Налаштування CORS
    svr.set_post_routing_handler([](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE");
        res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization");
    });

    // GET /api/menu
    svr.Get("/api/menu", [&routes](const httplib::Request&, httplib::Response& res) {
        res.set_content(routes.getMenu(), "application/json");
    });

    // POST /api/orders
    svr.Post("/api/orders", [&routes](const httplib::Request& req, httplib::Response& res) {
        res.set_content(routes.createOrder(req.body), "application/json");
    });

    // POST /api/admin/login
    svr.Post("/api/admin/login", [&routes](const httplib::Request& req, httplib::Response& res) {
        res.set_content(routes.adminLogin(req.body), "application/json");
    });

    // GET /api/admin/orders
    svr.Get("/api/admin/orders", [&routes](const httplib::Request& req, httplib::Response& res) {
        auto token = req.get_header_value("Authorization");
        res.set_content(routes.getOrders(token), "application/json");
    });

    // PUT /api/admin/orders/:id
    svr.Put("/api/admin/orders/(\\d+)", [&routes](const httplib::Request& req, httplib::Response& res, const httplib::Matches& m) {
        int orderId = std::stoi(m[1]);
        auto token = req.get_header_value("Authorization");
        res.set_content(routes.updateOrderStatus(orderId, req.body, token), "application/json");
    });

    std::cout << "🍕 Pizza Delivery Server запущен на http://localhost:8080" << std::endl;
    svr.listen("localhost", 8080);

    return 0;
}
*/

// Тимчасовий main для компіляції
int main() {
    std::cout << "🍕 Pizza Delivery Server" << std::endl;
    std::cout << "\nШаблон main.cpp готовий до реалізації!" << std::endl;
    std::cout << "\nВирази коментовані блоки для Crow або cpp-httplib." << std::endl;
    std::cout << "\nІнструкції:" << std::endl;
    std::cout << "1. Встанови Crow або cpp-httplib" << std::endl;
    std::cout << "2. Розкоментуй відповідний блок в main.cpp" << std::endl;
    std::cout << "3. Онови CMakeLists.txt для лінкування бібліотеки" << std::endl;
    std::cout << "4. Скомпілюй: cmake . && make" << std::endl;
    return 0;
}
