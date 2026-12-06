
let cart = [];

const API_URL = "http://localhost:8080/api/products";

// IMAGE PATH
function getImagePath(filename) {
    if (!filename) return "";

    if (filename.startsWith("http://") ||
        filename.startsWith("https://")) {
        return filename;
    }

    return "images/" + filename;
}

// LOAD PRODUCTS
async function loadProducts() {
    const productGrid = document.getElementById("product-grid");
    const productCount = document.getElementById("product-count");

    if (!productGrid || !productCount) return;

    try {
        const response = await fetch(API_URL);

        if (!response.ok) {
            throw new Error("Failed to load products");
        }

        const products = await response.json();

        productGrid.innerHTML = "";
        productCount.innerText = products.length + " PRODUCTS";

        products.forEach(product => {
            const card = document.createElement("div");
            card.className = "product-card";

            const imageContainer = document.createElement("div");
            imageContainer.className = "product-image";

            const brandTag = document.createElement("span");
            brandTag.className = "brand-tag";
            brandTag.textContent = product.brand || "KIXSTORE";

            const image = document.createElement("img");
            image.src = getImagePath(product.image);
            image.alt = product.name || "Sneaker";

            image.onerror = () => {
                image.remove();
                imageContainer.classList.add("image-missing");
            };

            imageContainer.append(brandTag, image);

            const info = document.createElement("div");
            info.className = "product-info";

            const brand = document.createElement("p");
            brand.textContent = product.brand || "KIXSTORE";

            const name = document.createElement("h3");
            name.textContent = product.name || "Unnamed Sneaker";

            const bottom = document.createElement("div");
            bottom.className = "product-bottom";

            const price = document.createElement("span");
            price.className = "price";
            price.textContent =
                "₹" + Number(product.price).toLocaleString("en-IN");

            const button = document.createElement("button");
            button.textContent = "ADD +";
            button.type = "button";

            button.addEventListener("click", () => {
                addToCart(
                    product.id,
                    product.name,
                    product.price,
                    product.image,
                    product.brand
                );
            });

            bottom.append(price, button);
            info.append(brand, name, bottom);
            card.append(imageContainer, info);

            productGrid.appendChild(card);
        });

    } catch (error) {
        console.error("Product loading error:", error);

        productGrid.innerHTML =
            "<p>Unable to load products.</p>";

        productCount.innerText = "0 PRODUCTS";
    }
}

// ADD TO CART
function addToCart(id, name, price, image, brand) {
    const numericPrice = Number(price);

    if (!Number.isFinite(numericPrice)) {
        alert("Invalid product price.");
        return;
    }

    const existingItem = cart.find(item => item.id === id);

    if (existingItem) {
        existingItem.quantity++;
    } else {
        cart.push({
            id,
            name,
            price: numericPrice,
            image,
            brand,
            quantity: 1
        });
    }

    updateCart();
    openCart();
}

// OPEN CART
function openCart() {
    document.getElementById("cart-drawer").classList.add("active");
    document.getElementById("cart-overlay").classList.add("active");
}

// CLOSE CART
function closeCart() {
    document.getElementById("cart-drawer").classList.remove("active");
    document.getElementById("cart-overlay").classList.remove("active");
}

// UPDATE CART
function updateCart() {
    const cartButton = document.querySelector(".cart-btn");
    const cartItems = document.getElementById("cart-items");
    const subtotalElement = document.getElementById("cart-subtotal");

    if (!cartItems || !subtotalElement) return;

    const totalQuantity = cart.reduce(
        (total, item) => total + item.quantity, 0
    );

    if (cartButton) {
        cartButton.innerText = "CART (" + totalQuantity + ")";
    }

    cartItems.innerHTML = "";

    if (cart.length === 0) {
        cartItems.innerHTML = `
            <div class="empty-cart">
                <h3>NOTHING HERE YET.</h3>
                <p>Your next favourite pair is waiting.</p>
            </div>
        `;
    }

    let subtotal = 0;

    cart.forEach(item => {
        subtotal += item.price * item.quantity;

        const row = document.createElement("div");
        row.className = "cart-item";

        const image = document.createElement("img");
        image.className = "cart-item-image";
        image.alt = item.name;
        image.src = getImagePath(item.image);

        image.onerror = () => image.remove();

        const details = document.createElement("div");
        details.className = "cart-item-details";

        const name = document.createElement("h3");
        name.textContent = item.name;

        const brand = document.createElement("p");
        brand.textContent = item.brand || "KIXSTORE";

        const price = document.createElement("div");
        price.className = "cart-item-price";
        price.textContent =
            "₹" + (item.price * item.quantity).toLocaleString("en-IN");

        const actions = document.createElement("div");
        actions.className = "cart-item-actions";

        const minus = document.createElement("button");
        minus.className = "quantity-btn";
        minus.textContent = "−";
        minus.onclick = () => changeQuantity(item.id, -1);

        const quantity = document.createElement("span");
        quantity.className = "quantity-number";
        quantity.textContent = item.quantity;

        const plus = document.createElement("button");
        plus.className = "quantity-btn";
        plus.textContent = "+";
        plus.onclick = () => changeQuantity(item.id, 1);

        const remove = document.createElement("button");
        remove.className = "remove-item";
        remove.textContent = "REMOVE";
        remove.onclick = () => removeFromCart(item.id);

        actions.append(minus, quantity, plus, remove);
        details.append(name, brand, price, actions);
        row.append(image, details);

        cartItems.appendChild(row);
    });

    subtotalElement.textContent =
        "₹" + subtotal.toLocaleString("en-IN");
}

// CHANGE QUANTITY
function changeQuantity(id, change) {
    const item = cart.find(item => item.id === id);

    if (!item) return;

    item.quantity += change;

    if (item.quantity <= 0) {
        removeFromCart(id);
        return;
    }

    updateCart();
}

// REMOVE ITEM
function removeFromCart(id) {
    cart = cart.filter(item => item.id !== id);
    updateCart();
}

// ESCAPE KEY
document.addEventListener("keydown", event => {
    if (event.key === "Escape") {
        closeCart();
    }
});

// INITIALIZE
loadProducts();
updateCart();
