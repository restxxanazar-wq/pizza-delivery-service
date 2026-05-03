#include "database.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

Database::Database(const std::string& dbPath) : db(nullptr) {
    int rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc != SQLITE_OK) {
        std::cerr << "Не можливо відкрити БД: " << sqlite3_errmsg(db) << std::endl;
    }
}

Database::~Database() {
    if (db) {
        sqlite3_close(db);
    }
}

void Database::initialize() {
    createTables();
    seedMenu();
}

void Database::createTables() {
    const char* menuSQL = R"(
        CREATE TABLE IF NOT EXISTS menu (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            description TEXT,
            price REAL NOT NULL,
            emoji TEXT
        );
    )";

    const char* ordersSQL = R"(
        CREATE TABLE IF NOT EXISTS orders (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            customer_name TEXT NOT NULL,
            customer_phone TEXT NOT NULL,
            address TEXT NOT NULL,
            total REAL NOT NULL,
            status TEXT DEFAULT 'pending',
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )";

    const char* orderItemsSQL = R"(
        CREATE TABLE IF NOT EXISTS order_items (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            order_id INTEGER NOT NULL,
            menu_item_id INTEGER NOT NULL,
            quantity INTEGER NOT NULL,
            price REAL NOT NULL,
            FOREIGN KEY(order_id) REFERENCES orders(id),
            FOREIGN KEY(menu_item_id) REFERENCES menu(id)
        );
    )";

    char* errMsg = nullptr;

    if (sqlite3_exec(db, menuSQL, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::cerr << "Помилка SQL: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

    if (sqlite3_exec(db, ordersSQL, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::cerr << "Помилка SQL: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

    if (sqlite3_exec(db, orderItemsSQL, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::cerr << "Помилка SQL: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }
}

void Database::seedMenu() {
    // Перевірити чи вже є дані
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM menu", -1, &stmt, nullptr);
    sqlite3_step(stmt);
    int count = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);

    if (count > 0) return; // Дані вже присутні

    const char* insertSQL = R"(
        INSERT INTO menu (id, name, description, price, emoji) VALUES
        (1, 'Маргарита', 'Класична піца з помідорами, сиром моцарелла та базиліком', 150, '🍕'),
        (2, 'Пепероні', 'Гарячо й гострий смак з пепероні та сиром', 180, '🔥'),
        (3, 'Карбонара', 'Піца з беконом, сиром, яйцем та соусом', 190, '🥓'),
        (4, 'Овощна', 'Помідори, цибуля, болгарський перець та гриби', 160, '🥒'),
        (5, 'Морська', 'Креветки, мідії, кальмар та лимонний соус', 220, '🦐'),
        (6, '4 Сири', 'Мікс з 4 видів сиру для справжніх гурманів', 200, '🧀');
    )";

    char* errMsg = nullptr;
    if (sqlite3_exec(db, insertSQL, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::cerr << "Помилка при вставленні: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }
}

std::vector<MenuItem> Database::getMenu() {
    std::vector<MenuItem> menu;
    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, name, description, price, emoji FROM menu";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            MenuItem item;
            item.id = sqlite3_column_int(stmt, 0);
            item.name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            item.description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            item.price = sqlite3_column_double(stmt, 3);
            item.emoji = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            menu.push_back(item);
        }
    }
    sqlite3_finalize(stmt);
    return menu;
}

MenuItem Database::getMenuItem(int id) {
    MenuItem item = {-1, "", "", 0, ""};
    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, name, description, price, emoji FROM menu WHERE id = ?";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, id);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            item.id = sqlite3_column_int(stmt, 0);
            item.name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            item.description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            item.price = sqlite3_column_double(stmt, 3);
            item.emoji = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        }
    }
    sqlite3_finalize(stmt);
    return item;
}

int Database::createOrder(const std::string& customerName, 
                         const std::string& customerPhone,
                         const std::string& address,
                         float total,
                         const std::vector<OrderItem>& items) {
    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO orders (customer_name, customer_phone, address, total) VALUES (?, ?, ?, ?)";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return -1;
    }

    sqlite3_bind_text(stmt, 1, customerName.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, customerPhone.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, address.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 4, total);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        return -1;
    }

    int orderId = sqlite3_last_insert_rowid(db);
    sqlite3_finalize(stmt);

    // Додати товари замовлення
    for (const auto& item : items) {
        const char* itemSQL = "INSERT INTO order_items (order_id, menu_item_id, quantity, price) VALUES (?, ?, ?, ?)";
        if (sqlite3_prepare_v2(db, itemSQL, -1, &stmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_int(stmt, 1, orderId);
            sqlite3_bind_int(stmt, 2, item.id);
            sqlite3_bind_int(stmt, 3, item.quantity);
            sqlite3_bind_double(stmt, 4, item.price);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }

    return orderId;
}

std::vector<Order> Database::getAllOrders() {
    std::vector<Order> orders;
    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, customer_name, customer_phone, address, total, status, created_at FROM orders ORDER BY id DESC";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Order order;
            order.id = sqlite3_column_int(stmt, 0);
            order.customerName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            order.customerPhone = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            order.address = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            order.total = sqlite3_column_double(stmt, 4);
            order.status = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
            order.createdAt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
            orders.push_back(order);
        }
    }
    sqlite3_finalize(stmt);
    return orders;
}

Order Database::getOrder(int id) {
    Order order = {-1, "", "", "", 0, "", ""};
    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, customer_name, customer_phone, address, total, status, created_at FROM orders WHERE id = ?";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, id);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            order.id = sqlite3_column_int(stmt, 0);
            order.customerName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            order.customerPhone = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            order.address = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            order.total = sqlite3_column_double(stmt, 4);
            order.status = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
            order.createdAt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
        }
    }
    sqlite3_finalize(stmt);
    return order;
}

bool Database::updateOrderStatus(int id, const std::string& status) {
    sqlite3_stmt* stmt;
    const char* sql = "UPDATE orders SET status = ? WHERE id = ?";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, status.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, id);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    return success;
}

bool Database::deleteOrder(int id) {
    sqlite3_stmt* stmt;
    const char* sql = "DELETE FROM orders WHERE id = ?";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);
    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    return success;
}
