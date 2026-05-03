// Управління кошиком

class Cart {
    constructor() {
        this.items = this.loadFromLocalStorage();
    }

    // Додати товар до кошика
    addItem(item) {
        const existingItem = this.items.find(i => i.id === item.id);
        if (existingItem) {
            existingItem.quantity += 1;
        } else {
            this.items.push({ ...item, quantity: 1 });
        }
        this.save();
        this.updateUI();
    }

    // Видалити товар з кошика
    removeItem(itemId) {
        this.items = this.items.filter(item => item.id !== itemId);
        this.save();
        this.updateUI();
    }

    // Змінити кількість товару
    updateQuantity(itemId, quantity) {
        const item = this.items.find(i => i.id === itemId);
        if (item) {
            if (quantity <= 0) {
                this.removeItem(itemId);
            } else {
                item.quantity = quantity;
                this.save();
                this.updateUI();
            }
        }
    }

    // Отримати загальну ціну
    getTotal() {
        return this.items.reduce((sum, item) => sum + (item.price * item.quantity), 0);
    }

    // Очистити кошик
    clear() {
        this.items = [];
        this.save();
        this.updateUI();
    }

    // Зберегти в localStorage
    save() {
        localStorage.setItem('pizza_cart', JSON.stringify(this.items));
    }

    // Завантажити з localStorage
    loadFromLocalStorage() {
        const data = localStorage.getItem('pizza_cart');
        return data ? JSON.parse(data) : [];
    }

    // Оновити UI
    updateUI() {
        this.updateCartCount();
        this.renderCartItems();
        this.updateCartTotal();
    }

    // Оновити лічильник кошика в навігації
    updateCartCount() {
        const cartCount = document.getElementById('cartCount');
        const count = this.items.reduce((sum, item) => sum + item.quantity, 0);
        cartCount.textContent = count;
    }

    // Відобразити товари в кошику
    renderCartItems() {
        const cartItems = document.getElementById('cartItems');
        
        if (this.items.length === 0) {
            cartItems.innerHTML = '<p class="empty-cart">Кошик порожній 😢</p>';
            return;
        }

        cartItems.innerHTML = this.items.map(item => `
            <div class="cart-item">
                <div class="cart-item-info">
                    <div class="cart-item-name">${item.emoji} ${item.name}</div>
                    <div class="cart-item-price">${item.price} грн × ${item.quantity}</div>
                </div>
                <div class="cart-item-controls">
                    <button class="quantity-btn" onclick="window.cart.updateQuantity(${item.id}, ${item.quantity - 1})">−</button>
                    <span class="quantity">${item.quantity}</span>
                    <button class="quantity-btn" onclick="window.cart.updateQuantity(${item.id}, ${item.quantity + 1})">+</button>
                    <button class="remove-btn" onclick="window.cart.removeItem(${item.id})">Видалити</button>
                </div>
            </div>
        `).join('');
    }

    // Оновити загальну ціну
    updateCartTotal() {
        const cartTotal = document.getElementById('cartTotal');
        cartTotal.textContent = `${this.getTotal()} грн`;
        
        const summaryTotal = document.getElementById('summaryTotal');
        if (summaryTotal) {
            summaryTotal.textContent = `${this.getTotal()} грн`;
        }
    }
}

// Глобальний об'єкт кошика
window.cart = new Cart();
