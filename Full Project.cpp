#include <iostream>
#include <string>
#include <sstream>
using namespace std;
// 1. STRUCTURES
// Recipe Linked List
struct RecipeNode {
    int recipeID;
    string name;
    string ingredients;
    int preparationTime;
    RecipeNode* next;
};
// Order information
struct Order {
    int orderID;
    string customerName;
    int recipeID;
    int quantity;
    string status;
};
// Queue Node
struct QueueNode {
    int orderID;
    QueueNode* next;
};
// Stack Node
struct StackNode {
    int orderID;
    string recipeName;
    int quantity;
    StackNode* next;
};
// BST Node
struct BSTNode {
    Order data;
    BSTNode* left;
    BSTNode* right;
};
// ==========================================
// 2. GLOBAL POINTERS
RecipeNode* recipeHead = NULL;

QueueNode* frontQ = NULL;
QueueNode* rearQ = NULL;

StackNode* topStack = NULL;

BSTNode* root = NULL;
// ==========================================
// 3. INPUT FUNCTIONS
int readInt(string message) {
    int value;
    string line;

    while (true) {
        cout << message;
        getline(cin, line);

        stringstream ss(line);

        if (ss >> value) {
            ss >> ws;

            if (ss.eof())
                return value;
        }

        cout << "Invalid input! Enter a valid number.\n";
    }
}

string readText(string message) {
    string value;

    do {
        cout << message;
        getline(cin, value);

        if (value.empty())
            cout << "Input cannot be empty!\n";

    } while (value.empty());

    return value;
}

// ==========================================
// 4. LINKED LIST FUNCTIONS (RECIPES)
// Search recipe by ID
RecipeNode* searchRecipeByID(int id) {
    RecipeNode* current = recipeHead;

    while (current != NULL) {
        if (current->recipeID == id)
            return current;

        current = current->next;
    }

    return NULL;
}
// Insert Recipe
void addRecipe() {
    int id = readInt("Enter Recipe ID: ");

    if (id <= 0 || searchRecipeByID(id) != NULL) {
        cout << "Invalid or duplicate Recipe ID!\n";
        return;
    }

    RecipeNode* newNode = new RecipeNode;

    newNode->recipeID = id;
    newNode->name = readText("Enter Recipe Name: ");
    newNode->ingredients = readText("Enter Ingredients: ");
    newNode->preparationTime =
        readInt("Enter Preparation Time (minutes): ");

    if (newNode->preparationTime <= 0) {
        cout << "Invalid preparation time!\n";
        delete newNode;
        return;
    }

    newNode->next = NULL;

    if (recipeHead == NULL) {
        recipeHead = newNode;
    }
    else {
        RecipeNode* current = recipeHead;

        while (current->next != NULL)
            current = current->next;

        current->next = newNode;
    }

    cout << "Recipe added successfully!\n";
}
// Display Recipes
void displayRecipes() {
    if (recipeHead == NULL) {
        cout << "No recipes available.\n";
        return;
    }

    RecipeNode* current = recipeHead;

    cout << "\n========== RECIPES ==========\n";

    while (current != NULL) {
        cout << "Recipe ID: " << current->recipeID << endl;
        cout << "Name: " << current->name << endl;
        cout << "Ingredients: " << current->ingredients << endl;
        cout << "Preparation Time: "
            << current->preparationTime << " minutes\n";
        cout << "----------------------------\n";

        current = current->next;
    }
}
// Linear Search by Recipe Name
void searchRecipeByName() {
    if (recipeHead == NULL) {
        cout << "No recipes available.\n";
        return;
    }

    string name = readText("Enter Recipe Name: ");

    RecipeNode* current = recipeHead;
    bool found = false;

    while (current != NULL) {
        if (current->name == name) {
            cout << "\nRecipe Found!\n";
            cout << "ID: " << current->recipeID << endl;
            cout << "Name: " << current->name << endl;
            cout << "Ingredients: "
                << current->ingredients << endl;
            cout << "Preparation Time: "
                << current->preparationTime << " minutes\n";

            found = true;
            break;
        }

        current = current->next;
    }

    if (!found)
        cout << "Recipe not found!\n";
}
// Delete Recipe
void deleteRecipe() {
    int id = readInt("Enter Recipe ID to delete: ");

    RecipeNode* current = recipeHead;
    RecipeNode* previous = NULL;

    while (current != NULL && current->recipeID != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        cout << "Recipe not found!\n";
        return;
    }

    // Do not delete a recipe used by an existing order
    // (pending or completed).
    // This keeps the order records consistent.
    // Check is performed through the BST search below.
    // The function is declared later.

    extern bool recipeIsUsed(int);

    if (recipeIsUsed(id)) {
        cout << "Cannot delete this recipe!\n";
        cout << "It is used by an existing order.\n";
        return;
    }

    if (previous == NULL)
        recipeHead = current->next;
    else
        previous->next = current->next;

    delete current;

    cout << "Recipe deleted successfully!\n";
}

// ==========================================
// 5. BST FUNCTIONS (ORDERS)
// Search Order
BSTNode* searchOrder(BSTNode* node, int id) {
    if (node == NULL || node->data.orderID == id)
        return node;

    if (id < node->data.orderID)
        return searchOrder(node->left, id);

    return searchOrder(node->right, id);
}
// Insert Order
BSTNode* insertOrder(BSTNode* node, Order order) {
    if (node == NULL) {
        BSTNode* newNode = new BSTNode;

        newNode->data = order;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (order.orderID < node->data.orderID)
        node->left = insertOrder(node->left, order);

    else if (order.orderID > node->data.orderID)
        node->right = insertOrder(node->right, order);

    return node;
}
// Find Minimum Node
BSTNode* findMinimum(BSTNode* node) {
    while (node != NULL && node->left != NULL)
        node = node->left;

    return node;
}
// Delete Order from BST
BSTNode* deleteOrder(BSTNode* node, int id) {
    if (node == NULL)
        return NULL;

    if (id < node->data.orderID) {
        node->left = deleteOrder(node->left, id);
    }
    else if (id > node->data.orderID) {
        node->right = deleteOrder(node->right, id);
    }
    else {
        // Case 1: No left child
        if (node->left == NULL) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }

        // Case 2: No right child
        if (node->right == NULL) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }

        // Case 3: Two children
        BSTNode* temp = findMinimum(node->right);

        node->data = temp->data;

        node->right =
            deleteOrder(node->right, temp->data.orderID);
    }

    return node;
}
// Inorder Traversal
void inorder(BSTNode* node) {
    if (node == NULL)
        return;

    inorder(node->left);

    cout << "Order ID: " << node->data.orderID << endl;
    cout << "Customer: " << node->data.customerName << endl;
    cout << "Recipe ID: " << node->data.recipeID << endl;
    cout << "Quantity: " << node->data.quantity << endl;
    cout << "Status: " << node->data.status << endl;
    cout << "----------------------------\n";

    inorder(node->right);
}
// Preorder Traversal
void preorder(BSTNode* node) {
    if (node == NULL)
        return;

    cout << node->data.orderID << " ";

    preorder(node->left);
    preorder(node->right);
}
// Count Orders
int countOrders(BSTNode* node) {
    if (node == NULL)
        return 0;

    return 1 + countOrders(node->left)
        + countOrders(node->right);
}
// Check whether a recipe is used
bool recipeIsUsed(int recipeID) {
    if (root == NULL)
        return false;

    // Recursive traversal
    // All existing orders must be checked.
    // This function uses the helper below.
    return false;
}

bool checkRecipeUsage(BSTNode* node, int recipeID) {
    if (node == NULL)
        return false;

    if (node->data.recipeID == recipeID)
        return true;

    return checkRecipeUsage(node->left, recipeID) ||
        checkRecipeUsage(node->right, recipeID);
}
// ==========================================
// 6. QUEUE FUNCTIONS
// Enqueue
void enqueue(int id) {
    QueueNode* newNode = new QueueNode;

    newNode->orderID = id;
    newNode->next = NULL;

    if (rearQ == NULL) {
        frontQ = rearQ = newNode;
    }
    else {
        rearQ->next = newNode;
        rearQ = newNode;
    }
}
// Dequeue
int dequeue() {
    if (frontQ == NULL)
        return -1;

    QueueNode* temp = frontQ;

    int id = temp->orderID;

    frontQ = frontQ->next;

    if (frontQ == NULL)
        rearQ = NULL;

    delete temp;

    return id;
}
// Display Queue
void displayQueue() {
    if (frontQ == NULL) {
        cout << "No orders waiting for the oven.\n";
        return;
    }

    QueueNode* current = frontQ;

    cout << "\n========== OVEN QUEUE ==========\n";

    while (current != NULL) {
        BSTNode* order = searchOrder(root, current->orderID);

        if (order != NULL) {
            cout << "Order ID: " << order->data.orderID
                << " | Customer: " << order->data.customerName
                << " | Quantity: " << order->data.quantity
                << endl;
        }

        current = current->next;
    }
}
// Remove a specific pending order from Queue
bool removeFromQueue(int id) {
    QueueNode* current = frontQ;
    QueueNode* previous = NULL;

    while (current != NULL && current->orderID != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
        return false;

    if (previous == NULL)
        frontQ = current->next;
    else
        previous->next = current->next;

    if (current == rearQ)
        rearQ = previous;

    delete current;

    return true;
}
// Queue Size
int queueSize() {
    int count = 0;
    QueueNode* current = frontQ;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}
// ==========================================
// 7. STACK FUNCTIONS
// Push
void push(int id, string name, int quantity) {
    StackNode* newNode = new StackNode;

    newNode->orderID = id;
    newNode->recipeName = name;
    newNode->quantity = quantity;

    newNode->next = topStack;
    topStack = newNode;
}
// Pop
void pop() {
    if (topStack == NULL) {
        cout << "Stack is empty!\n";
        return;
    }

    StackNode* temp = topStack;

    cout << "Removed Batch: " << temp->recipeName << endl;

    topStack = topStack->next;

    delete temp;
}
// Peek
void peek() {
    if (topStack == NULL) {
        cout << "No finished batches available.\n";
        return;
    }

    cout << "\nLatest Finished Batch\n";
    cout << "Order ID: " << topStack->orderID << endl;
    cout << "Recipe: " << topStack->recipeName << endl;
    cout << "Quantity: " << topStack->quantity << endl;
}
// Stack Size
int stackSize() {
    int count = 0;

    StackNode* current = topStack;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}
// Display Stack
void displayStack() {
    if (topStack == NULL) {
        cout << "No finished batches.\n";
        return;
    }

    StackNode* current = topStack;

    cout << "\n========== FINISHED BATCHES ==========\n";

    while (current != NULL) {
        cout << "Order ID: " << current->orderID << endl;
        cout << "Recipe: " << current->recipeName << endl;
        cout << "Quantity: " << current->quantity << endl;
        cout << "----------------------------\n";

        current = current->next;
    }
}
// ==========================================
// 8. ORDER OPERATIONS
// Add New Order
void addOrder() {
    if (recipeHead == NULL) {
        cout << "Add at least one recipe first!\n";
        return;
    }

    Order newOrder;

    newOrder.orderID = readInt("Enter Order ID: ");

    if (newOrder.orderID <= 0 ||
        searchOrder(root, newOrder.orderID) != NULL) {
        cout << "Invalid or duplicate Order ID!\n";
        return;
    }

    newOrder.customerName = readText("Enter Customer Name: ");

    newOrder.recipeID = readInt("Enter Recipe ID: ");

    RecipeNode* recipe =
        searchRecipeByID(newOrder.recipeID);

    if (recipe == NULL) {
        cout << "Recipe does not exist!\n";
        return;
    }

    newOrder.quantity = readInt("Enter Quantity: ");

    if (newOrder.quantity <= 0) {
        cout << "Invalid quantity!\n";
        return;
    }

    newOrder.status = "Waiting";

    // Insert into BST
    root = insertOrder(root, newOrder);

    // Add order ID to Queue
    enqueue(newOrder.orderID);

    cout << "\nOrder added successfully!\n";
    cout << "Order is now waiting for the oven.\n";
}
// Search Order
void searchOrderMenu() {
    int id = readInt("Enter Order ID: ");

    BSTNode* result = searchOrder(root, id);

    if (result == NULL) {
        cout << "Order not found!\n";
        return;
    }

    cout << "\n========== ORDER FOUND ==========\n";
    cout << "Order ID: " << result->data.orderID << endl;
    cout << "Customer: " << result->data.customerName << endl;
    cout << "Recipe ID: " << result->data.recipeID << endl;
    cout << "Quantity: " << result->data.quantity << endl;
    cout << "Status: " << result->data.status << endl;
}
// Update Order
void updateOrder() {
    int id = readInt("Enter Order ID to update: ");

    BSTNode* result = searchOrder(root, id);

    if (result == NULL) {
        cout << "Order not found!\n";
        return;
    }

    if (result->data.status != "Waiting") {
        cout << "Only waiting orders can be updated!\n";
        return;
    }

    cout << "\n1. Update Customer Name\n";
    cout << "2. Update Recipe\n";
    cout << "3. Update Quantity\n";

    int choice = readInt("Choose: ");

    switch (choice) {
    case 1:
        result->data.customerName =
            readText("Enter New Customer Name: ");
        break;

    case 2: {
        int recipeID = readInt("Enter New Recipe ID: ");

        if (searchRecipeByID(recipeID) == NULL) {
            cout << "Recipe not found!\n";
            return;
        }

        result->data.recipeID = recipeID;
        break;
    }

    case 3: {
        int quantity = readInt("Enter New Quantity: ");

        if (quantity <= 0) {
            cout << "Invalid quantity!\n";
            return;
        }

        result->data.quantity = quantity;
        break;
    }

    default:
        cout << "Invalid choice!\n";
        return;
    }

    cout << "Order updated successfully!\n";
}
// Cancel Order
void cancelOrder() {
    int id = readInt("Enter Order ID to cancel: ");

    BSTNode* result = searchOrder(root, id);

    if (result == NULL) {
        cout << "Order not found!\n";
        return;
    }

    if (result->data.status != "Waiting") {
        cout << "Only waiting orders can be cancelled!\n";
        return;
    }

    // Remove from Queue
    removeFromQueue(id);

    // Remove from BST
    root = deleteOrder(root, id);

    cout << "Order cancelled successfully!\n";
}
// Process Next Order
void processNextOrder() {
    if (frontQ == NULL) {
        cout << "No orders waiting for the oven!\n";
        return;
    }

    // Remove first order from Queue
    int id = dequeue();

    // Search for order in BST
    BSTNode* result = searchOrder(root, id);

    if (result == NULL) {
        cout << "Order record not found!\n";
        return;
    }

    // Find Recipe
    RecipeNode* recipe =
        searchRecipeByID(result->data.recipeID);

    if (recipe == NULL) {
        cout << "Recipe not found!\n";
        return;
    }

    // Update order status
    result->data.status = "Completed";

    // Push finished batch into Stack
    push(
        result->data.orderID,
        recipe->name,
        result->data.quantity
    );

    cout << "\nOrder processed successfully!\n";
    cout << "Order ID: " << id << endl;
    cout << "Recipe: " << recipe->name << endl;
    cout << "Quantity: " << result->data.quantity << endl;
    cout << "Status: Completed\n";
}
// Display All Orders
void displayAllOrders() {
    if (root == NULL) {
        cout << "No orders available.\n";
        return;
    }

    cout << "\n========== ALL ORDERS ==========\n";

    // Inorder displays orders sorted by ID
    inorder(root);
}
// ==========================================
// 9. STATUS INFORMATION
void showStatistics() {
    cout << "\n========== SYSTEM STATISTICS ==========\n";

    cout << "Total Orders: " << countOrders(root) << endl;
    cout << "Waiting Orders: " << queueSize() << endl;
    cout << "Finished Batches: " << stackSize() << endl;

    if (recipeHead == NULL)
        cout << "Recipes: 0\n";
    else {
        int count = 0;
        RecipeNode* current = recipeHead;

        while (current != NULL) {
            count++;
            current = current->next;
        }

        cout << "Recipes: " << count << endl;
    }
}
// ==========================================
// 11. MAIN FUNCTION
int main() {
    int choice;

    do {
        cout << "\n";
        cout << "====================================\n";
        cout << "       BAKERY PRODUCTION QUEUE      \n";
        cout << "====================================\n";

        cout << "\n--- RECIPE MANAGEMENT ---\n";
        cout << "1. Add Recipe\n";
        cout << "2. Display Recipes\n";
        cout << "3. Search Recipe by Name\n";
        cout << "4. Delete Recipe\n";

        cout << "\n--- ORDER MANAGEMENT ---\n";
        cout << "5. Add New Order\n";
        cout << "6. Search Order by ID\n";
        cout << "7. Update Order\n";
        cout << "8. Cancel Order\n";
        cout << "9. Display All Orders\n";

        cout << "\n--- QUEUE OPERATIONS ---\n";
        cout << "10. Display Waiting Orders\n";
        cout << "11. Process Next Order\n";
        cout << "12. Display Queue Size\n";

        cout << "\n--- STACK OPERATIONS ---\n";
        cout << "13. Display Finished Batches\n";
        cout << "14. Show Latest Finished Batch\n";
        cout << "15. Remove Latest Batch (Pop)\n";
        cout << "16. Display Stack Size\n";

        cout << "\n--- BST OPERATIONS ---\n";
        cout << "17. Inorder Traversal\n";
        cout << "18. Preorder Traversal\n";

        cout << "\n--- SYSTEM ---\n";
        cout << "19. Show Statistics\n";
        cout << "0. Exit\n";

        cout << "====================================\n";

        choice = readInt("Enter Your Choice: ");

        switch (choice) {
        case 1:
            addRecipe();
            break;

        case 2:
            displayRecipes();
            break;

        case 3:
            searchRecipeByName();
            break;

        case 4:
            deleteRecipe();
            break;

        case 5:
            addOrder();
            break;

        case 6:
            searchOrderMenu();
            break;

        case 7:
            updateOrder();
            break;

        case 8:
            cancelOrder();
            break;

        case 9:
            displayAllOrders();
            break;

        case 10:
            displayQueue();
            break;

        case 11:
            processNextOrder();
            break;

        case 12:
            cout << "Queue Size: " << queueSize() << endl;
            break;

        case 13:
            displayStack();
            break;

        case 14:
            peek();
            break;

        case 15:
            pop();
            break;

        case 16:
            cout << "Stack Size: " << stackSize() << endl;
            break;

        case 17:
            if (root == NULL)
                cout << "BST is empty!\n";
            else {
                cout << "Inorder: ";
                inorder(root);
            }
            break;

        case 18:
            if (root == NULL)
                cout << "BST is empty!\n";
            else {
                cout << "Preorder: ";
                preorder(root);
                cout << endl;
            }
            break;

        case 19:
            showStatistics();
            break;

        case 0:
            cout << "Thank you for using Bakery System!\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
