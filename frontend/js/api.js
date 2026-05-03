// API клієнт для комунікації з сервером

const API_URL = 'http://localhost:8080/api';

class PizzaAPI {
    // Отримати меню
    static async getMenu() {
        try {
            const response = await fetch(`${API_URL}/menu`);
            if (!response.ok) throw new Error('Помилка завантаження меню');
            return await response.json();
        } catch (error) {
            console.error('Помилка API:', error);
            // Використовуємо тестові дані якщо сервер недоступний
            return this.getMockMenu();
        }
    }

    // Створити замовлення
    static async createOrder(orderData) {
        try {
            const response = await fetch(`${API_URL}/orders`, {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json'
                },
                body: JSON.stringify(orderData)
            });
            if (!response.ok) throw new Error('Помилка при створенні замовлення');
            return await response.json();
        } catch (error) {
            console.error('Помилка API:', error);
            // Тестова відповідь
            return { success: true, orderId: Math.random().toString(36).substr(2, 9) };
        }
    }

    // Адміністраторський вхід
    static async adminLogin(password) {
        try {
            const response = await fetch(`${API_URL}/admin/login`, {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json'
                },
                body: JSON.stringify({ password })
            });
            if (!response.ok) throw new Error('Невірний пароль');
            return await response.json();
        } catch (error) {
            console.error('Помилка вхіду:', error);
            throw error;
        }
    }

    // Отримати замовлення (адмін)
    static async getOrders(token) {
        try {
            const response = await fetch(`${API_URL}/admin/orders`, {
                headers: {
                    'Authorization': `Bearer ${token}`
                }
            });
            if (!response.ok) throw new Error('Помилка завантаження замовлень');
            return await response.json();
        } catch (error) {
            console.error('Помилка API:', error);
            return [];
        }
    }

    // Оновити статус замовлення (адмін)
    static async updateOrderStatus(orderId, status, token) {
        try {
            const response = await fetch(`${API_URL}/admin/orders/${orderId}`, {
                method: 'PUT',
                headers: {
                    'Content-Type': 'application/json',
                    'Authorization': `Bearer ${token}`
                },
                body: JSON.stringify({ status })
            });
            if (!response.ok) throw new Error('Помилка оновлення замовлення');
            return await response.json();
        } catch (error) {
            console.error('Помилка API:', error);
            throw error;
        }
    }

    // Тестові дані меню
    static getMockMenu() {
        return [
            {
                id: 1,
                name: 'Маргарита',
                description: 'Класична піца з помідорами, сиром моцарелла та базиліком',
                price: 150,
                emoji: '🍕'
            },
            {
                id: 2,
                name: 'Пепероні',
                description: 'Гарячо й гострий смак з пепероні та сиром',
                price: 180,
                emoji: '🔥'
            },
            {
                id: 3,
                name: 'Карбонара',
                description: 'Піца з беконом, сиром, яйцем та соусом',
                price: 190,
                emoji: '🥓'
            },
            {
                id: 4,
                name: 'Овощна',
                description: 'Помідори, цибуля, болгарський перець та гриби',
                price: 160,
                emoji: '🥒'
            },
            {
                id: 5,
                name: 'Морська',
                description: 'Креветки, мідії, кальмар та лимонний соус',
                price: 220,
                emoji: '🦐'
            },
            {
                id: 6,
                name: '4 Сири',
                description: 'Мікс з 4 видів сиру для справжніх гурманів',
                price: 200,
                emoji: '🧀'
            }
        ];
    }
}
