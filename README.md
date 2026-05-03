# 🍕 Pizza Delivery Service

Сучасний веб-сайт для замовлення піци з C++ бекендом та HTML/CSS/JavaScript фронтендом.

## 📋 Особливості

- 🎨 **Сучасний адаптивний дизайн** - працює на всіх пристроях
- 🍕 **Каталог піц** - з цінами та описами
- 🛒 **Кошик** - управління замовленнями
- 📝 **Форма замовлення** - ім'я, адреса, телефон
- 👨‍💼 **Адмін-панель** - перегляд та управління замовленнями
- 💾 **SQLite база даних** - простое зберігання даних
- 🔐 **Авторизація адміна** - захист від несанкціонованого доступу

## 🚀 Структура проекту

```
pizza-delivery-service/
├── frontend/
│   ├── index.html       # Головна сторінка
│   ├── css/
│   │   └── style.css    # Стилі
│   └── js/
│       ├── api.js       # API комунікація
│       ├── cart.js      # Управління кошиком
│       ├── admin.js     # Адмін-панель
│       └── app.js       # Основна логіка
├── backend/
│   ├── src/
│   │   ├── main.cpp     # Основний сервер
│   │   ├── database.cpp # Робота з БД
│   │   ├── database.h
│   │   ├── routes.cpp   # API endpoints
│   │   └── routes.h
│   └── CMakeLists.txt   # Конфіг збирання
└── .gitignore
```

## 🔧 Встановлення та запуск

### Фронтенд

1. Відкрий `frontend/index.html` в браузері

### Бекенд

**Вимоги:**
- C++ 17+
- CMake
- Crow або cpp-httplib
- SQLite3

**Установка (Ubuntu/Debian):**
```bash
sudo apt-get install cmake sqlite3 libsqlite3-dev
```

**Збирання:**
```bash
cd backend
mkdir build
cd build
cmake ..
make
```

**Запуск:**
```bash
./pizza_server
```

Сервер запуститься на `http://localhost:8080`

## 📡 REST API Endpoints

### Публічні

- `GET /api/menu` - Отримати каталог піц
- `POST /api/orders` - Створити замовлення

### Адміністраторські (потребують авторизації)

- `POST /api/admin/login` - Вхід адміністратора
- `GET /api/admin/orders` - Список всіх замовлень
- `PUT /api/admin/orders/:id` - Оновити статус замовлення
- `DELETE /api/admin/orders/:id` - Видалити замовлення

## 🔐 Адміністраторський доступ

**За замовчуванням:**
- Пароль: `admin123`

⚠️ **Змінити пароль в `backend/src/routes.cpp` перед публікацією!**

## 📦 Залежності

### Backend
- **Crow** або **cpp-httplib** - для HTTP сервера
- **SQLite3** - для бази даних
- **nlohmann/json** - для парсування JSON

### Frontend
- Чистий JavaScript (без фреймворків)
- HTML5
- CSS3

## 🎨 Дизайн

Сайт використовує:
- **Основні кольори:** Помаранчевий (#FF6B35), Жовтий (#FFD60A), Сірий (#E5E5E5)
- **Шрифти:** -apple-system, BlinkMacSystemFont, Segoe UI
- **Чутливість:** Мобільна-перша адаптація

## 📝 Приклад замовлення

```json
{
  "items": [
    {"id": 1, "name": "Маргарита", "price": 150, "quantity": 1}
  ],
  "customer": {
    "name": "Іван Петренко",
    "address": "вул. Петра Első, 42",
    "phone": "+380991234567"
  }
}
```

## 🤝 Розробка

1. Форк репозиторія
2. Створи гілку для своєї функції (`git checkout -b feature/amazing-feature`)
3. Коміт змін (`git commit -m 'Add amazing feature'`)
4. Пуш гілки (`git push origin feature/amazing-feature`)
5. Відкрий Pull Request

## 📄 Ліцензія

MIT License - див. LICENSE файл

## 👨‍💻 Автор

**@restxxanazar-wq**

---

🚀 **Гарного кодування!**
