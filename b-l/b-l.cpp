#include <iostream>
#include <string>
using namespace std;
struct ProductNode {
    string name;
    float price;
    int quantity;
    ProductNode* next;
};
struct CategoryNode {
    string category;
    ProductNode* products;
    CategoryNode* left;
    CategoryNode* right;
};
CategoryNode* root = NULL;
// Insert Category in BST
CategoryNode* insertCategory(CategoryNode* r, string name) {
    if (r == NULL) {
        CategoryNode* newNode = new CategoryNode;
        newNode->category = name;
        newNode->products = NULL;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }
    if (name < r->category)
        r->left = insertCategory(r->left, name);
    else if (name > r->category)
        r->right = insertCategory(r->right, name);
    return r;
}
// Search for Category in BST
CategoryNode* findCategory(CategoryNode* r, string name) {
    if (r == NULL) return NULL;
    if (r->category == name) return r;
    if (name < r->category)
        return findCategory(r->left, name);
    return findCategory(r->right, name);
}
// Add Product to Linked List
ProductNode* addProductToList(ProductNode* head, string n, float p, int q) {
    ProductNode* newNode = new ProductNode;
    newNode->name = n;
    newNode->price = p;
    newNode->quantity = q;
    newNode->next = NULL;
    if (head == NULL)
        return newNode;
    ProductNode* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}
// Add New Category
void addNewCategory() {
    string cat;
    cout << "Enter category name: ";
    getline(cin, cat);
    if (cat.empty()) {
        cout << "Invalid category name!\n";
        return;
    }
    if (findCategory(root, cat) != NULL) {
        cout << "Category already exists!\n";
        return;
    }
    root = insertCategory(root, cat);

    cout << "Category added successfully!\n";
}
// Add Product
void addProduct() {
    string cat, name;
    float price;
    int qty;
    cout << "Enter category: ";
    getline(cin, cat);
    if (cat.empty()) {
        cout << "Invalid category name!\n";
        return;
    }
    CategoryNode* c = findCategory(root, cat);

    if (c == NULL) {
        cout << "Category does not exist.\n";
        cout << "Creating new category...\n";

        root = insertCategory(root, cat);
        c = findCategory(root, cat);
    }
    cout << "Enter product name: ";
    getline(cin, name);

    if (name.empty()) {
        cout << "Invalid product name!\n";
        return;
    }
    cout << "Enter price: ";
    if (!(cin >> price) || price < 0) {
        cout << "Invalid price!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    cout << "Enter quantity: ";
    if (!(cin >> qty) || qty < 0) {
        cout << "Invalid quantity!\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    cin.ignore(10000, '\n');
    c->products = addProductToList(c->products, name, price, qty);
    cout << "Product added successfully!\n";
}
// Display All Categories and Products
void display(CategoryNode* r) {
    if (r == NULL) return;
    display(r->left);
    cout << "\nCategory: " << r->category << endl;
    ProductNode* p = r->products;
    if (p == NULL) {
        cout << "  No products in this category.\n";
    }
    while (p != NULL) {
        cout << "  Product: " << p->name
            << " | Price: " << p->price
            << " | Quantity: " << p->quantity << endl;
        p = p->next;
    }
    display(r->right);
}
// Search for Product
void searchProduct() {
    string cat, name;
    cout << "Enter category: ";
    getline(cin, cat);
    cout << "Enter product name: ";
    getline(cin, name);
    CategoryNode* c = findCategory(root, cat);
    if (c == NULL) {
        cout << "Category not found!\n";
        return;
    }
    ProductNode* p = c->products;
    while (p != NULL) {
        if (p->name == name) {
            cout << "\nProduct found!\n";
            cout << "Name: " << p->name << endl;
            cout << "Price: " << p->price << endl;
            cout << "Quantity: " << p->quantity << endl;
            return;
        }
        p = p->next;
    }
    cout << "Product not found!\n";
}
// Delete Product
void deleteProduct() {
    string cat, name;
    cout << "Enter category: ";
    getline(cin, cat);
    cout << "Enter product name to delete: ";
    getline(cin, name);
    CategoryNode* c = findCategory(root, cat);
    if (c == NULL) {
        cout << "Category not found!\n";
        return;
    }
    ProductNode* cur = c->products;
    ProductNode* prev = NULL;
    while (cur != NULL && cur->name != name) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        cout << "Product not found!\n";
        return;
    }
    if (prev == NULL) {
        c->products = cur->next;
    }
    else {
        prev->next = cur->next;
    }
    delete cur;
    cout << "Product deleted successfully!\n";
}
// Free All Memory
void freeAll(CategoryNode* r) {
    if (r == NULL) return;
    freeAll(r->left);
    freeAll(r->right);
    ProductNode* p = r->products;
    while (p != NULL) {
        ProductNode* temp = p;
        p = p->next;
        delete temp;
    }
    delete r;
}
// Main Function
int main() {
    int choice;
    do {
        cout << "\n========== PRODUCT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add New Category\n";
        cout << "2. Add Product\n";
        cout << "3. Display All Products\n";
        cout << "4. Search Product\n";
        cout << "5. Delete Product\n";
        cout << "6. Exit\n";
        cout << "===============================================\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        cin.ignore(10000, '\n');
        switch (choice) {
        case 1:
            addNewCategory();
            break;
        case 2:
            addProduct();
            break;
        case 3:
            if (root == NULL)
                cout << "No categories available!\n";
            else
                display(root);
            break;
        case 4:
            searchProduct();
            break;
        case 5:
            deleteProduct();
            break;
        case 6:
            cout << "Exiting program...\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 6);
    freeAll(root);
    root = NULL;
    cout << "Memory released successfully.\n";
    return 0;
}
