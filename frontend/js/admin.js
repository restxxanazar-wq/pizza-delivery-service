// Адміністраторська панель

let adminToken = null;

// Переключити видимість адмін-панелі
function toggleAdminPanel() {
    const adminContent = document.getElementById('adminContent');
    adminContent.classList.toggle('active');
}

// Вхід адміністратора
async function adminLogin() {
    const passwordInput = document.getElementById('adminPassword');
    const password = passwordInput.value;

    if (!password) {
        showNotification('Введіть пароль');
        return;
    }

    try {
        const response = await PizzaAPI.adminLogin(password);
        adminToken = response.token;
        showNotification('✅ Успішний вхід');
        showAdminDashboard();
        loadOrders();
    } catch (error) {
        showNotification('❌ Невірний пароль');
    }
}

// Вихід адміністратора
function adminLogout() {
    adminToken = null;
    document.getElementById('adminPassword').value = '';
    document.getElementById('adminLogin').style.display = 'block';
    document.getElementById('adminDashboard').style.display = 'none';
}

// Показати адмін-дашборд
function showAdminDashboard() {
    document.getElementById('adminLogin').style.display = 'none';
    document.getElementById('adminDashboard').style.display = 'block';
}

// Завантажити замовлення
async function loadOrders() {
    if (!adminToken) return;

    try {
        const orders = await PizzaAPI.getOrders(adminToken);
        renderOrders(orders);
    } catch (error) {
        console.error('Помилка завантаження замовлень:', error);
    }
}

// Відобразити замовлення
function renderOrders(orders) {
    const ordersList = document.getElementById('ordersList');
    
    if (!orders || orders.length === 0) {
        ordersList.innerHTML = '<p>Замовлень немає</p>';
        return;
    }

    ordersList.innerHTML = orders.map(order => `
        <div class="order-item">
            <strong>Замовлення #${order.id}</strong><br>
            <small>${new Date(order.createdAt).toLocaleString('uk-UA')}</small><br>
            <strong>Клієнт:</strong> ${order.customerName}<br>
            <strong>Телефон:</strong> ${order.customerPhone}<br>
            <strong>Адреса:</strong> ${order.address}<br>
            <strong>Сума:</strong> ${order.total} грн<br>
            <strong>Товари:</strong>
            <ul>
                ${order.items.map(item => `<li>${item.name} × ${item.quantity}</li>`).join('')}
            </ul>
            <select class="order-status" onchange="updateOrderStatus(${order.id}, this.value)">
                <option value="pending" ${order.status === 'pending' ? 'selected' : ''}>⏳ Очікує</option>
                <option value="in_progress" ${order.status === 'in_progress' ? 'selected' : ''}>👨‍🍳 Готується</option>
                <option value="ready" ${order.status === 'ready' ? 'selected' : ''}>📦 Готово</option>
                <option value="completed" ${order.status === 'completed' ? 'selected' : ''}>✅ Завершено</option>
            </select>
        </div>
    `).join('');
}

// Оновити статус замовлення
async function updateOrderStatus(orderId, status) {
    try {
        await PizzaAPI.updateOrderStatus(orderId, status, adminToken);
        showNotification('✅ Статус оновлено');
        loadOrders();
    } catch (error) {
        showNotification('❌ Помилка оновлення');
    }
}
