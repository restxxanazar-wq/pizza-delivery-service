// Основна логіка додатку

// Ініціалізація при завантаженні сторінки
document.addEventListener('DOMContentLoaded', async () => {
    // Завантажити меню
    await loadMenu();
    
    // Оновити UI кошика
    window.cart.updateUI();
    
    // Налаштування обробників подій
    setupEventListeners();
});

// Завантажити меню з API
async function loadMenu() {
    const menuGrid = document.getElementById('menuGrid');
    try {
        const menu = await PizzaAPI.getMenu();
        renderMenu(menu);
    } catch (error) {
        console.error('Помилка завантаження меню:', error);
        menuGrid.innerHTML = '<p>Помилка завантаження меню</p>';
    }
}

// Відобразити меню
function renderMenu(menu) {
    const menuGrid = document.getElementById('menuGrid');
    menuGrid.innerHTML = menu.map(item => `
        <div class="menu-item">
            <div class="menu-item-image">${item.emoji}</div>
            <div class="menu-item-content">
                <div class="menu-item-name">${item.name}</div>
                <div class="menu-item-description">${item.description}</div>
                <div class="menu-item-footer">
                    <span class="menu-item-price">${item.price} грн</span>
                    <button class="menu-item-add" onclick="addToCart(${item.id})">Додати</button>
                </div>
            </div>
        </div>
    `).join('');
}

// Додати товар до кошика
function addToCart(itemId) {
    // Отримати товар з меню
    const menuItems = document.querySelectorAll('.menu-item');
    let selectedItem = null;
    
    // Простой пошук товару (можна покращити)
    const menuData = PizzaAPI.getMockMenu();
    selectedItem = menuData.find(item => item.id === itemId);
    
    if (selectedItem) {
        window.cart.addItem(selectedItem);
        showNotification(`✅ ${selectedItem.name} додано до кошика!`);
    }
}

// Показати сповіщення
function showNotification(message) {
    const notification = document.getElementById('notification');
    notification.textContent = message;
    notification.classList.add('show');
    
    setTimeout(() => {
        notification.classList.remove('show');
    }, 3000);
}

// Переключити видимість кошика
function toggleCart() {
    const cartSidebar = document.getElementById('cartSidebar');
    cartSidebar.classList.toggle('active');
}

// Відкрити модальне вікно оформлення замовлення
function openCheckoutModal() {
    if (window.cart.items.length === 0) {
        showNotification('⚠️ Кошик порожній');
        return;
    }
    
    // Відобразити товари в модалі
    const orderItems = document.getElementById('orderItems');
    orderItems.innerHTML = window.cart.items.map(item => `
        <div class="summary-item">
            <span>${item.name} × ${item.quantity}</span>
            <span>${item.price * item.quantity} грн</span>
        </div>
    `).join('');
    
    // Показати модаль
    document.getElementById('checkoutModal').classList.add('active');
}

// Закрити модальне вікно оформлення
function closeCheckoutModal() {
    document.getElementById('checkoutModal').classList.remove('active');
}

// Обробити отправку форми замовлення
function setupEventListeners() {
    // Кошик
    const cartToggle = document.getElementById('cartToggle');
    if (cartToggle) {
        cartToggle.addEventListener('click', toggleCart);
    }
    
    const closeCart = document.getElementById('closeCart');
    if (closeCart) {
        closeCart.addEventListener('click', () => {
            document.getElementById('cartSidebar').classList.remove('active');
        });
    }
    
    // Форма замовлення
    const checkoutForm = document.getElementById('checkoutForm');
    if (checkoutForm) {
        checkoutForm.addEventListener('submit', handleCheckoutSubmit);
    }
}

// Обробити відправку форми
async function handleCheckoutSubmit(e) {
    e.preventDefault();
    
    const name = document.getElementById('name').value;
    const address = document.getElementById('address').value;
    const phone = document.getElementById('phone').value;
    
    const orderData = {
        items: window.cart.items,
        customer: {
            name,
            address,
            phone
        }
    };
    
    try {
        const response = await PizzaAPI.createOrder(orderData);
        
        if (response.success) {
            showNotification(`✅ Замовлення #${response.orderId} прийнято!`);
            
            // Очистити форму
            document.getElementById('checkoutForm').reset();
            
            // Закрити модаль
            closeCheckoutModal();
            
            // Очистити кошик
            window.cart.clear();
            
            // Закрити кошик
            document.getElementById('cartSidebar').classList.remove('active');
        }
    } catch (error) {
        showNotification('❌ Помилка при оформленні замовлення');
    }
}

// Прокрутити до меню
function scrollToMenu() {
    document.getElementById('menuSection').scrollIntoView({ behavior: 'smooth' });
}

// Закрити модаль при кліку на напівпрозорий фон
document.addEventListener('click', (e) => {
    const modal = document.getElementById('checkoutModal');
    if (e.target === modal) {
        closeCheckoutModal();
    }
});
