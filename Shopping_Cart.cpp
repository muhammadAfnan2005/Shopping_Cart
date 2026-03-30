#include <iostream>  
#include <string>     
using namespace std; 


  // INPUT VALIDATION
void clearInput() {       // Function to clear wrong input from buffer
    cin.clear();          // Reset error flag on cin
    cin.ignore(1000, '\n'); // Remove up to 1000 chars from buffer until newline
}

bool validateInput() {    // Function to check if input is valid
    if (cin.fail()) {     // If last input failed (wrong type)
        clearInput();     // Clear the input buffer
        cout << "Invalid input. Please enter a valid number.\n"; // Inform user
        return false;     // Return false because input was invalid
    }
    return true;          // Return true if input is valid
}

/* =======================
   BST : PRODUCT ATTRIBUTES
   =======================*/
class ProductNode {       // Class representing a product in the store
public:
    int id;               // Unique product ID
    string name;          // Product name
    float price;          // Product price
    int stock;            // Number of items available
    ProductNode* left;    // Pointer to left child in BST
    ProductNode* right;   // Pointer to right child in BST

    ProductNode(int i, string n, float p, int s) { // Constructor to create product
        id = i;           // Set product ID
        name = n;         // Set product name
        price = p;        // Set product price
        stock = s;        // Set product stock
        left = right = NULL; // Initialize left and right pointers to NULL
    }
};


  // BST : PRODUCT METHODS

class ProductTree {       // Class for managing all products
private:
    ProductNode* root;    // Root of the BST

    ProductNode* insert(ProductNode* node, int id, string name, float price, int stock) { 
        // Recursively insert a new product into the BST
        if (node == NULL) // If current position is empty
            return new ProductNode(id, name, price, stock); // Create a new node

        if (id < node->id) // If new ID is smaller, go left
            node->left = insert(node->left, id, name, price, stock);
        else if (id > node->id) // If new ID is bigger, go right
            node->right = insert(node->right, id, name, price, stock);

        return node;       // Return current node pointer
    }

    ProductNode* search(ProductNode* node, int id) { // Recursively search by ID
        if (node == NULL || node->id == id) // If not found or found
            return node;       // Return node or NULL
        if (id < node->id)     // If ID smaller, search left
            return search(node->left, id);
        return search(node->right, id); // Else search right
    }

    void inorder(ProductNode* node) { // Recursive inorder traversal
        if (node != NULL) {           // If node exists
            inorder(node->left);      // Traverse left subtree
            cout << "ID: " << node->id          // Print product ID
                 << " | Name: " << node->name  // Print product name
                 << " | Price: " << node->price // Print price
                 << " | Stock: " << node->stock << endl; // Print stock
            inorder(node->right);     // Traverse right subtree
        }
    }

public:
    ProductTree() { root = NULL; } // Constructor: empty tree

    void addProduct(int id, string name, float price, int stock) { 
        root = insert(root, id, name, price, stock); // Insert new product
    }

    ProductNode* findProduct(int id) { return search(root, id); } // Search product

    void displayProducts() {          // Show all products
        if (root == NULL)             // If tree empty
            cout << "No products available.\n"; // Inform user
        else
            inorder(root);            // Print products in order
    }
};

/* =======================
   LINKED LIST : CART ATTRIBUTES
   =======================*/
class CartNode {       // Class for a single cart item
public:
    int id;            // Product ID
    string name;       // Product name
    float price;       // Price
    int quantity;      // Quantity in cart
    CartNode* next;    // Pointer to next cart item

    CartNode(int i, string n, float p) { // Constructor to create cart item
        id = i;        // Set product ID
        name = n;      // Set product name
        price = p;     // Set price
        quantity = 1;  // Default quantity = 1
        next = NULL;   // Next pointer is NULL
    }
};

/* =======================
   LINKED LIST : CART METHODS
   =======================*/
class CartList {       // Class to manage all cart items
private:
    CartNode* head;    // Head pointer to linked list

public:
    CartList() { head = NULL; } // Constructor: empty cart

    void addItem(int id, string name, float price) { // Add product to cart
        CartNode* node = new CartNode(id, name, price); // Create node
        node->next = head;  // Insert at beginning
        head = node;        // Update head
    }

    bool isEmpty() { return head == NULL; } // Check if cart is empty

    float getTotal() {         // Calculate total cost
        float total = 0;       // Initialize total
        CartNode* temp = head; // Start from head
        while (temp != NULL) { // Traverse list
            total += temp->price * temp->quantity; // Add item price
            temp = temp->next;                     // Move next
        }
        return total; // Return total amount
    }

    void displayCart() {       // Show all items in cart
        if (isEmpty()) {       // If cart empty
            cout << "Cart is empty.\n";
            return;
        }
        CartNode* temp = head; // Start from head
        while (temp != NULL) { // Traverse cart
            cout << temp->name
                 << " | Price: " << temp->price
                 << " | Qty: " << temp->quantity << endl; // Show item details
            temp = temp->next;  // Move to next
        }
        cout << "Total Bill: " << getTotal() << endl; // Show total amount
    }

    void clearCart() {         // Clear cart after checkout
        CartNode* temp;        // Temporary pointer
        while (head != NULL) { // While items exist
            temp = head;       // Store current
            head = head->next; // Move head
            delete temp;       // Delete node
        }
        cout << "Cart cleared.\n"; // Inform user
    }
};

/* =======================
   QUEUE : ORDER ATTRIBUTES
   =======================*/
class OrderNode {      // Represents an order in queue
public:
    int orderId;       // Unique order ID
    float amount;      // Total amount of order
    OrderNode* next;   // Pointer to next order

    OrderNode(int id, float amt) { // Constructor
        orderId = id;  // Set order ID
        amount = amt;  // Set total amount
        next = NULL;   // Next pointer NULL
    }
};

/* =======================
   QUEUE : ORDER METHODS
   =======================*/
class OrderQueue {     // Class to manage order queue
private:
    OrderNode* front;  // Front of queue
    OrderNode* rear;   // Rear of queue
    int counter;       // Counter for generating order IDs

public:
    OrderQueue() { front = rear = NULL; counter = 1; } // Constructor: empty queue

    void enqueue(float amount) { // Place new order
        OrderNode* node = new OrderNode(counter++, amount); // Create order node

        if (rear == NULL)       // If queue empty
            front = rear = node; // Set both front and rear
        else {                  // Else add at rear
            rear->next = node;
            rear = node;
        }
        cout << "Order placed successfully.\n"; // Inform user
    }

    void dequeue() {           // Process (deliver) first order
        if (front == NULL) {   // If no orders
            cout << "No orders to process.\n";
            return;
        }

        OrderNode* temp = front; // Store front order
        cout << "Processing Order ID: " << temp->orderId
             << " | Amount: " << temp->amount << endl; // Show order

        front = front->next;    // Move front pointer
        if (front == NULL)      // If queue becomes empty
            rear = NULL;        // Update rear

        delete temp;            // Delete processed order
    }
};

/* =======================
   MENU FUNCTION
   =======================*/
void menu() {              // Main menu for user interaction
    ProductTree products;   // BST for products
    CartList cart;          // Linked list for cart
    OrderQueue orders;      // Queue for orders

    // Add some sample products
    products.addProduct(101, "Laptop", 120000, 5);
    products.addProduct(102, "Mouse", 1500, 10);
    products.addProduct(103, "Keyboard", 3000, 8);

    int choice;            // User choice in menu
    do {
        cout << "\n=== ONLINE SHOPPING CART ===\n";
        cout << "1. Display Products\n";
        cout << "2. Search Product\n";
        cout << "3. Add to Cart\n";
        cout << "4. View Cart\n";
        cout << "5. Checkout\n";
        cout << "6. Process Order\n";
        cout << "0. Exit\n";

        do { // Validate menu input
            cout << "Enter choice: ";
            cin >> choice;
        } while (!validateInput() || choice < 0 || choice > 6);

        if (choice == 1) {       // Display all products
            products.displayProducts();
        }
        else if (choice == 2) {  // Search for a product by ID
            int id;
            do {
                cout << "Enter Product ID: ";
                cin >> id;
            } while (!validateInput() || id <= 0);

            ProductNode* p = products.findProduct(id); // Find product
            if (p)
                cout << "Found: " << p->name << " | Price: " << p->price << endl;
            else
                cout << "Product not found.\n";
        }
        else if (choice == 3) {  // Add product to cart
            int id;
            do {
                cout << "Enter Product ID to add to cart: ";
                cin >> id;
            } while (!validateInput() || id <= 0);

            ProductNode* p = products.findProduct(id); // Check if product exists
            if (p && p->stock > 0) {                    // If in stock
                cart.addItem(p->id, p->name, p->price); // Add to cart
                p->stock--;                             // Reduce stock
                cout << "Added to cart.\n";
            } else {
                cout << "Product unavailable or out of stock.\n";
            }
        }
        else if (choice == 4) {  // View cart items
            cart.displayCart();
        }
        else if (choice == 5) {  // Checkout: place order
            if (!cart.isEmpty()) {
                float total = cart.getTotal(); // Calculate total
                orders.enqueue(total);         // Add order to queue
                cart.clearCart();              // Clear cart after checkout
            } else {
                cout << "Cart is empty. Cannot checkout.\n";
            }
        }
        else if (choice == 6) {  // Process first pending order
            orders.dequeue();
        }

    } while (choice != 0); // Repeat until user exits
}

/* =======================
   MAIN FUNCTION
   =======================*/
int main() {   // Program starts here
    menu();    // Call menu function
    return 0;  // End program
}
