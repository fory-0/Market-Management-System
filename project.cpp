#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <cstdlib>
using namespace std;

// ==========================================
// Constants & Global State (Parallel Arrays)
// ==========================================
const int MAX_PRODUCTS = 100;
const int MAX_CART = 100;
const int MAX_RECEIPTS = 500;

string cartName[MAX_CART];
string cartDesc[MAX_CART];
double cartPrice[MAX_CART];
int cartQty[MAX_CART];
string cartSeller[MAX_CART];
int cartProdId[MAX_CART];
int cartCount = 0;

string g_foundName = "";
bool g_foundType = false;

// ==========================================
// Display & Utility Functions
// ==========================================

/**
 * Clears the console screen on Windows.
 */
void ClearScreen() {
    system("cls");
}

/**
 * Clears the screen and prints the main marketplace header.
 */
void DisplayHeader() {
    ClearScreen();
    cout << "========= Project Market Place =========\n";
}

/**
 * Checks whether 'pattern' appears anywhere inside 'text' using character loops.
 * @param text The full string to search within.
 * @param pattern The substring to look for.
 * @return true if 'pattern' is found in 'text', false otherwise.
 */
bool ContainsSubstring(string text, string pattern) {
    if (pattern.length() > text.length()) return false;
    for (int i = 0; i <= (int)text.length() - (int)pattern.length(); i++) {
        bool match = true;
        for (int j = 0; j < (int)pattern.length(); j++) {
            if (text[i + j] != pattern[j]) {
                match = false;
                break;
            }
        }
        if (match) return true;
    }
    return false;
}

/**
 * Pauses execution until the user presses Enter after a cin >> operation.
 */
void PauseAfterCin() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ==========================================
// Database File Initialization & User Auth
// ==========================================

/**
 * Ensures Userdb.txt, Productdb.txt, and Receiptsdb.txt exist on disk.
 */
void CheckDatabase() {
    string files[3] = {"Userdb.txt", "Productdb.txt", "Receiptsdb.txt"};
    for (int i = 0; i < 3; i++) {
        ifstream check(files[i].c_str());
        if (!check.is_open()) {
            ofstream create(files[i].c_str());
            create.close();
        }
        check.close();
    }
}

/**
 * Validates that a phone number is exactly 10 numeric digits (after +92).
 * @param phone The entered phone string.
 * @return true if valid 10-digit number, false otherwise.
 */
bool IsValidPhone(string phone) {
    if (phone.length() != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (phone[i] < '0' || phone[i] > '9') return false;
    }
    return true;
}

/**
 * Checks if a 10-digit phone number is already registered in Userdb.txt.
 * @param phone Phone number to check.
 * @return true if phone already exists in Userdb.txt, false otherwise.
 */
bool IsPhoneRegistered(string phone) {
    ifstream db("Userdb.txt");
    if (!db.is_open()) return false;

    string dbPhone, dbName, dbPass, dbType;
    while (getline(db, dbPhone)) {
        if (!getline(db, dbName)) break;
        if (!getline(db, dbPass)) break;
        if (!getline(db, dbType)) break;
        if (dbPhone == phone) {
            db.close();
            return true;
        }
    }
    db.close();
    return false;
}

/**
 * Appends a new user record (4 lines: phone, name, password, accType) to Userdb.txt.
 * @param phone 10-digit phone number.
 * @param name User display name.
 * @param password Single-word user password.
 * @param accType true for Seller, false for Buyer.
 */
void WriteToDatabase(string phone, string name, string password, bool accType) {
    ofstream db("Userdb.txt", ios::app);
    if (db.is_open()) {
        db << phone << "\n"
           << name << "\n"
           << password << "\n"
           << (accType ? 1 : 0) << "\n";
        db.close();
        cout << "User registered successfully!\n";
    } else {
        cout << "Error opening database file!\n";
    }
}

/**
 * Searches Userdb.txt for matching phone and password.
 * Stores matched name and account type in g_foundName and g_foundType.
 * @param phone Entered 10-digit phone number.
 * @param password Entered password.
 * @return true if credentials match a stored user, false otherwise.
 */
bool CheckDatabaseForUser(string phone, string password) {
    ifstream db("Userdb.txt");
    if (!db.is_open()) return false;

    string dbPhone, dbName, dbPass, dbType;
    while (getline(db, dbPhone)) {
        if (!getline(db, dbName)) break;
        if (!getline(db, dbPass)) break;
        if (!getline(db, dbType)) break;

        if (dbPhone == phone && dbPass == password) {
            g_foundName = dbName;
            g_foundType = (dbType == "1");
            db.close();
            return true;
        }
    }
    db.close();
    return false;
}

/**
 * Displays the welcome screen for a logged-in or newly registered user.
 * @param userName Name of the active user.
 */
void Welcome(string userName) {
    DisplayHeader();
    cout << "Welcome to the Market Place, " << userName << "!\n";
}

// ==========================================
// Product Loading, Saving & Creation
// ==========================================

/**
 * Loads products from Productdb.txt (5 lines per item) into parallel arrays.
 * @param prodId Output array of product indices.
 * @param prodName Output array of product names.
 * @param prodDesc Output array of product descriptions.
 * @param prodPrice Output array of product prices in PKR.
 * @param prodQty Output array of available quantities.
 * @param prodSeller Output array of seller phone numbers.
 * @return Total number of products loaded.
 */
int LoadProducts(int prodId[], string prodName[], string prodDesc[], double prodPrice[], int prodQty[], string prodSeller[]) {
    ifstream db("Productdb.txt");
    int count = 0;
    if (!db.is_open()) return 0;

    string name;
    while (getline(db, name) && count < MAX_PRODUCTS) {
        if (name.empty()) continue;
        string desc, tempPrice, tempQty, seller;
        if (!getline(db, desc)) break;
        if (!getline(db, tempPrice)) break;
        if (!getline(db, tempQty)) break;
        if (!getline(db, seller)) break;

        prodId[count] = count;
        prodName[count] = name;
        prodDesc[count] = desc;
        prodPrice[count] = atof(tempPrice.c_str());
        prodQty[count] = atoi(tempQty.c_str());
        prodSeller[count] = seller;
        count++;
    }
    db.close();
    return count;
}

/**
 * Overwrites Productdb.txt with the current contents of the product parallel arrays.
 * @param prodName Array of product names.
 * @param prodDesc Array of product descriptions.
 * @param prodPrice Array of product prices in PKR.
 * @param prodQty Array of updated quantities.
 * @param prodSeller Array of seller phone numbers.
 * @param count Number of products to write.
 */
void UpdateProducts(string prodName[], string prodDesc[], double prodPrice[], int prodQty[], string prodSeller[], int count) {
    ofstream db("Productdb.txt");
    if (db.is_open()) {
        for (int i = 0; i < count; i++) {
            db << prodName[i] << "\n"
               << prodDesc[i] << "\n"
               << fixed << setprecision(2) << prodPrice[i] << "\n"
               << prodQty[i] << "\n"
               << prodSeller[i] << "\n";
        }
        db.close();
    }
}

/**
 * Prompts a seller for product details and appends the new product to Productdb.txt.
 * @param sellerPhone 10-digit phone number of the logged-in seller.
 */
void CreateProduct(string sellerPhone) {
    int existingId[MAX_PRODUCTS];
    string existingName[MAX_PRODUCTS], existingDesc[MAX_PRODUCTS], existingSeller[MAX_PRODUCTS];
    double existingPrice[MAX_PRODUCTS];
    int existingQty[MAX_PRODUCTS];
    int existingCount = LoadProducts(existingId, existingName, existingDesc, existingPrice, existingQty, existingSeller);
    if (existingCount >= MAX_PRODUCTS) {
        cout << "Product catalog limit (" << MAX_PRODUCTS << ") reached!\n";
        return;
    }

    string name, description;
    double price;
    int quantity;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter product name: ";
    getline(cin, name);
    while (name.empty()) {
        cout << "Enter a name for the Product!: ";
        getline(cin, name);
    }

    cout << "Enter product description: ";
    getline(cin, description);
    if (description.empty()) description = "No Description!";

    cout << "Enter product price without commas: PKR ";
    cin >> price;
    while (cin.fail() || price < 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid price. Enter a valid positive number: ";
        cin >> price;
    }

    cout << "Enter product quantity: ";
    cin >> quantity;
    while (cin.fail() || quantity <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid quantity. Enter a valid positive integer: ";
        cin >> quantity;
    }

    ofstream db("Productdb.txt", ios::app);
    if (db.is_open()) {
        db << name << "\n"
           << description << "\n"
           << fixed << setprecision(2) << price << "\n"
           << quantity << "\n"
           << sellerPhone << "\n";
        db.close();
        cout << "Product created successfully!\n";
    } else {
        cout << "Error opening product database!\n";
    }
}

// ==========================================
// Browsing, Cart & Checkout
// ==========================================

/**
 * Displays in-stock products (quantity > 0) with numbered choices and formatted prices.
 * Stores each shown product's real index in shownIndices[] and returns how many are shown.
 * @param prodName Array of product names.
 * @param prodPrice Array of product prices in PKR.
 * @param prodQty Array of available quantities.
 * @param count Total number of loaded products.
 * @param shownIndices Output array mapping display number (0..shownCount-1) to real product index.
 * @return Number of in-stock products displayed (0 if none available).
 */
int ViewList(string prodName[], double prodPrice[], int prodQty[], int count, int shownIndices[]) {
    DisplayHeader();
    cout << "Available Products:\n";
    int shownCount = 0;
    for (int i = 0; i < count; i++) {
        if (prodQty[i] > 0) {
            shownIndices[shownCount] = i;
            cout << shownCount + 1 << ". " << prodName[i]
                 << " - PKR " << fixed << setprecision(2) << prodPrice[i]
                 << " - Quantity: " << prodQty[i] << "\n";
            shownCount++;
        }
    }
    if (shownCount == 0) {
        cout << "No products in stock at the moment.\n";
    }
    return shownCount;
}

/**
 * Calculates how many units of a given product ID are already in the active cart.
 * @param prodId Product index/ID to check.
 * @return Total quantity of that product currently in the cart.
 */
int GetCartQtyForProduct(int prodId) {
    int totalInCart = 0;
    for (int i = 0; i < cartCount; i++) {
        if (cartProdId[i] == prodId) {
            totalInCart += cartQty[i];
        }
    }
    return totalInCart;
}

/**
 * Adds a product to the cart parallel arrays or increases its quantity if already present.
 * @param id Product ID.
 * @param name Product name.
 * @param desc Product description.
 * @param price Unit price in PKR.
 * @param qty Quantity to add.
 * @param seller Seller phone number.
 */
void AddToCart(int id, string name, string desc, double price, int qty, string seller) {
    for (int i = 0; i < cartCount; i++) {
        if (cartProdId[i] == id) {
            cartQty[i] += qty;
            cout << qty << " units of " << name << " added to cart.\n";
            return;
        }
    }

    if (cartCount >= MAX_CART) {
        cout << "Error! Max cart reached!\n";
        return;
    }

    cartProdId[cartCount] = id;
    cartName[cartCount] = name;
    cartDesc[cartCount] = desc;
    cartPrice[cartCount] = price;
    cartQty[cartCount] = qty;
    cartSeller[cartCount] = seller;
    cartCount++;
    cout << qty << " units of " << name << " added to cart.\n";
}

/**
 * Lets a guest or buyer view an in-stock product's details and optionally add to cart.
 * Supports entering 0 to go back without selecting a product.
 * @param prodId Array of product IDs.
 * @param prodName Array of product names.
 * @param prodDesc Array of product descriptions.
 * @param prodPrice Array of product prices.
 * @param prodQty Array of product quantities.
 * @param prodSeller Array of seller phones.
 * @param totalCount Total number of loaded products.
 * @param shownIndices Array mapping display numbers to real product indices.
 * @param shownCount Number of in-stock products currently listed.
 * @param isViewOnly true for guest mode (no cart additions), false for logged-in buyer.
 */
void SelectProduct(int prodId[], string prodName[], string prodDesc[], double prodPrice[], int prodQty[], string prodSeller[], int totalCount, int shownIndices[], int shownCount, bool isViewOnly) {
    int choice;
    cout << "Enter product number (or 0 to go back): ";
    cin >> choice;
    while (cin.fail() || choice < 0 || choice > shownCount) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        shownCount = ViewList(prodName, prodPrice, prodQty, totalCount, shownIndices);
        cout << "Invalid! Enter product number (or 0 to go back): ";
        cin >> choice;
    }

    if (choice == 0) {
        return;
    }

    int idx = shownIndices[choice - 1];
    int *pQty = &prodQty[idx];
    double *pPrice = &prodPrice[idx];

    cout << "\nProduct Details:\n";
    cout << "Name: " << prodName[idx] << "\n";
    cout << "Description: " << prodDesc[idx] << "\n";
    cout << "Price: PKR " << fixed << setprecision(2) << *pPrice << "\n";
    cout << "Quantity: " << *pQty << "\n";
    cout << "Seller Phone: +92 " << prodSeller[idx] << "\n";

    if (isViewOnly) return;

    int alreadyInCart = GetCartQtyForProduct(prodId[idx]);
    int remainingStock = *pQty - alreadyInCart;
    if (remainingStock <= 0) {
        cout << "You already have all available stock of this product in your cart.\n";
        return;
    }

    cout << "Do you want to add this product to your cart? (yes/no): ";
    string ans;
    cin >> ans;
    while (ans != "yes" && ans != "no") {
        cout << "Enter 'yes' or 'no': ";
        cin >> ans;
    }

    if (ans == "yes") {
        int qty;
        cout << "Enter quantity: ";
        cin >> qty;
        while (cin.fail() || qty < 1 || qty > remainingStock) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter quantity between 1 and " << remainingStock << ": ";
            cin >> qty;
        }
        AddToCart(prodId[idx], prodName[idx], prodDesc[idx], *pPrice, qty, prodSeller[idx]);
    }
}

/**
 * Appends order receipt lines and delivery address to Receiptsdb.txt.
 * @param address Buyer's delivery address.
 */
void AddReceipts(string address) {
    ofstream receipt("Receiptsdb.txt", ios::app);
    if (receipt.is_open()) {
        receipt << "New Receipt:\n";
        for (int i = 0; i < cartCount; i++) {
            double itemTotal = cartPrice[i] * cartQty[i];
            receipt << cartSeller[i] << " "
                    << cartName[i] << " - PKR "
                    << fixed << setprecision(2) << cartPrice[i]
                    << " x " << cartQty[i]
                    << " = PKR " << itemTotal
                    << " Address: " << address << "\n";
        }
        receipt << "-----------------------\n";
        receipt.close();
    }
}

/**
 * Displays cart summary, deducts purchased stock via pointer, saves receipt, and clears cart.
 * Returns true if a checkout was completed, false if cart was empty.
 * @param prodName Array of product names.
 * @param prodDesc Array of product descriptions.
 * @param prodPrice Array of product prices.
 * @param prodQty Array of product quantities updated on checkout.
 * @param prodSeller Array of seller phones.
 * @param count Total product count.
 * @return true if checkout completed, false otherwise.
 */
bool Checkout(string prodName[], string prodDesc[], double prodPrice[], int prodQty[], string prodSeller[], int count) {
    if (cartCount == 0) {
        cout << "Your cart is empty!\n";
        return false;
    }

    double total = 0.0;
    cout << "\nCheckout:\n";
    for (int i = 0; i < cartCount; i++) {
        double itemTotal = cartPrice[i] * cartQty[i];
        cout << i + 1 << ". " << cartName[i]
             << " - PKR " << fixed << setprecision(2) << cartPrice[i]
             << " x " << cartQty[i]
             << " = PKR " << itemTotal << "\n";

        int targetIdx = cartProdId[i];
        if (targetIdx >= 0 && targetIdx < count) {
            int *stockPtr = &prodQty[targetIdx];
            *stockPtr = *stockPtr - cartQty[i];
            if (*stockPtr < 0) *stockPtr = 0;
        }
        total += itemTotal;
    }

    cout << "Total Amount: PKR " << fixed << setprecision(2) << total << "\n";
    cout << "Please enter your address to proceed.\n";
    string address;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, address);
    while (address.empty()) {
        cout << "Address cannot be empty. Please enter your address:\n";
        getline(cin, address);
    }

    cout << "Proceeding to payment...\n";
    cout << "Thank you for your purchase!\n";

    UpdateProducts(prodName, prodDesc, prodPrice, prodQty, prodSeller, count);
    AddReceipts(address);
    cartCount = 0;
    return true;
}

// ==========================================
// Account Flow & Role Menus
// ==========================================

/**
 * Handles user login or registration with a cancel/back option ('0') so users are never stuck.
 * Prevents duplicate phone numbers on registration and writes session details via pointers.
 * @param outPhone Pointer to store the authenticated user's phone number.
 * @param outName Pointer to store the authenticated user's name.
 * @param outType Pointer to store account type (true = Seller, false = Buyer).
 * @return true if login/registration succeeded, false if cancelled back to main menu.
 */
bool LoginOrRegister(string *outPhone, string *outName, bool *outType) {
    *outType = false;
    DisplayHeader();
    cout << "1. Login\n2. Register\n0. Back\nChoice: ";
    char choice;
    cin >> choice;
    while (choice != '1' && choice != '2' && choice != '0') {
        cout << "Invalid! Enter 1, 2, or 0: ";
        cin >> choice;
    }

    if (choice == '0') {
        return false;
    }

    if (choice == '2') {
        cout << "Are you a Seller (S) or Buyer (B) or (0 to go back)? ";
        char accType;
        cin >> accType;
        while (accType != 's' && accType != 'S' && accType != 'b' && accType != 'B' && accType != '0') {
            cout << "Enter 'S' for seller, 'B' for buyer, or '0' to go back: ";
            cin >> accType;
        }
        if (accType == '0') return false;

        *outType = (accType == 'S' || accType == 's');

        while (true) {
            cout << "Enter Phone Number (10 digits, or type 0 to cancel): +92 ";
            cin >> *outPhone;
            if (*outPhone == "0") return false;
            if (!IsValidPhone(*outPhone)) {
                cout << "Invalid Phone! Must be 10 digits.\n";
                continue;
            }
            if (IsPhoneRegistered(*outPhone)) {
                cout << "This phone number is already registered! Enter another or 0 to cancel.\n";
                continue;
            }
            break;
        }

        cout << "Enter Username: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, *outName);
        while ((*outName).empty()) {
            cout << "Username cannot be empty. Enter Username: ";
            getline(cin, *outName);
        }

        string password;
        cout << "Enter password (no spaces): ";
        cin >> password;

        WriteToDatabase(*outPhone, *outName, password, *outType);
        cout << "Registration Successful! You are now logged in.\n";
        Welcome(*outName);
        return true;
    } else {
        string phoneInput, passwordInput;
        while (true) {
            cout << "Enter User Phone Number (or type 0 to cancel): +92 ";
            cin >> phoneInput;
            if (phoneInput == "0") return false;

            cout << "Enter Password: ";
            cin >> passwordInput;

            if (CheckDatabaseForUser(phoneInput, passwordInput)) {
                *outPhone = phoneInput;
                *outName = g_foundName;
                *outType = g_foundType;
                cout << "Login successful!\n";
                Welcome(*outName);
                return true;
            } else {
                cout << "Invalid Phone or Password! Try again (or enter 0 for phone to go back).\n";
            }
        }
    }
}

/**
 * Lists all products belonging to a seller (including 0 stock) and lets them update
 * price, quantity, or both via pointers.
 * @param sellerPhone 10-digit phone number of the logged-in seller.
 */
void SellerItems(string sellerPhone) {
    int prodId[MAX_PRODUCTS];
    string prodName[MAX_PRODUCTS];
    string prodDesc[MAX_PRODUCTS];
    double prodPrice[MAX_PRODUCTS];
    int prodQty[MAX_PRODUCTS];
    string prodSeller[MAX_PRODUCTS];
    int count = LoadProducts(prodId, prodName, prodDesc, prodPrice, prodQty, prodSeller);

    int sellerIndices[MAX_PRODUCTS];
    int localCount = 0;

    cout << "Your Products:\n";
    for (int i = 0; i < count; i++) {
        if (prodSeller[i] == sellerPhone) {
            sellerIndices[localCount] = i;
            localCount++;
            cout << localCount << ". " << prodName[i]
                 << " - PKR " << fixed << setprecision(2) << prodPrice[i]
                 << " - Quantity: " << prodQty[i] << "\n";
        }
    }

    if (localCount == 0) {
        cout << "You have no products.\n";
        return;
    }

    cout << "\nUpdate a product? (Y/N): ";
    char ch;
    cin >> ch;
    while (ch != 'Y' && ch != 'y' && ch != 'N' && ch != 'n') {
        cout << "Enter Y or N: ";
        cin >> ch;
    }

    if (ch == 'Y' || ch == 'y') {
        int pick;
        cout << "Enter product number to update (or 0 to cancel): ";
        cin >> pick;
        while (cin.fail() || pick < 0 || pick > localCount) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid! Enter 0-" << localCount << ": ";
            cin >> pick;
        }
        if (pick == 0) return;

        int realIdx = sellerIndices[pick - 1];
        double *pricePtr = &prodPrice[realIdx];
        int *qtyPtr = &prodQty[realIdx];

        cout << "\nWhat do you want to update?\n";
        cout << "1. Price\n2. Quantity\n3. Both Price and Quantity\n0. Cancel\nChoice: ";
        char mode;
        cin >> mode;
        while (mode < '0' || mode > '3') {
            cout << "Invalid! Enter 0-3: ";
            cin >> mode;
        }
        if (mode == '0') return;

        if (mode == '1' || mode == '3') {
            double newPrice;
            cout << "Enter new price without commas: PKR ";
            cin >> newPrice;
            while (cin.fail() || newPrice < 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid price. Enter 0 or greater: ";
                cin >> newPrice;
            }
            *pricePtr = newPrice;
        }

        if (mode == '2' || mode == '3') {
            int newQty;
            cout << "Enter new quantity: ";
            cin >> newQty;
            while (cin.fail() || newQty < 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid quantity. Enter 0 or greater: ";
                cin >> newQty;
            }
            *qtyPtr = newQty;
        }

        UpdateProducts(prodName, prodDesc, prodPrice, prodQty, prodSeller, count);
        cout << "Product updated successfully!\n";
    }
}

/**
 * Displays pending orders for a seller from Receiptsdb.txt and marks selected orders delivered.
 * @param sellerPhone 10-digit phone number of the logged-in seller.
 */
void GetOrdersForSellers(string sellerPhone) {
    ifstream receipt("Receiptsdb.txt");
    if (!receipt.is_open()) {
        cout << "Error opening receipt file!\n";
        return;
    }

    string lines[MAX_RECEIPTS];
    int lineCount = 0;
    string line;

    cout << "Orders for your products:\n";
    while (getline(receipt, line) && lineCount < MAX_RECEIPTS) {
        if (line.empty()) continue;
        if (ContainsSubstring(line, sellerPhone) && !ContainsSubstring(line, "Delivered")) {
            lines[lineCount] = line;
            lineCount++;
            cout << lineCount << ". " << line << "\n";
        }
    }
    receipt.close();

    if (lineCount == 0) {
        cout << "No items ordered from your store.\n";
        return;
    }

    cout << "\nFulfill any orders? (Y/N): ";
    char ch;
    cin >> ch;
    while (ch != 'Y' && ch != 'y' && ch != 'N' && ch != 'n') {
        cout << "Enter Y or N: ";
        cin >> ch;
    }
    if (ch != 'Y' && ch != 'y') return;

    int pick;
    cout << "Enter order number to fulfill (or 0 to cancel): ";
    cin >> pick;
    while (cin.fail() || pick < 0 || pick > lineCount) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid! Enter 0-" << lineCount << ": ";
        cin >> pick;
    }
    if (pick == 0) return;

    ifstream in("Receiptsdb.txt");
    ofstream out("TempReceiptsdb.txt");
    string targetLine = lines[pick - 1];
    bool marked = false;

    while (getline(in, line)) {
        if (!marked && line == targetLine) {
            out << line << " -- Delivered!\n";
            marked = true;
            cout << "Order fulfilled: " << line << "\n";
        } else {
            out << line << "\n";
        }
    }
    in.close();
    out.close();

    remove("Receiptsdb.txt");
    rename("TempReceiptsdb.txt", "Receiptsdb.txt");
}

/**
 * Runs the interactive menu loop for a logged-in seller.
 * @param sellerPhone 10-digit phone number of the logged-in seller.
 */
void SellerMenu(string sellerPhone) {
    while (true) {
        DisplayHeader();
        cout << "======== Seller Menu =======\n";
        cout << "1. Add new item\n"
             << "2. View orders from your store\n"
             << "3. View & update your items\n"
             << "0. Logout\n"
             << "Choice: ";

        char choice;
        cin >> choice;
        while (choice < '0' || choice > '3') {
            cout << "Invalid! Enter 0-3: ";
            cin >> choice;
        }

        if (choice == '1') {
            CreateProduct(sellerPhone);
            PauseAfterCin();
        } else if (choice == '2') {
            GetOrdersForSellers(sellerPhone);
            PauseAfterCin();
        } else if (choice == '3') {
            SellerItems(sellerPhone);
            PauseAfterCin();
        } else if (choice == '0') {
            break;
        }
    }
}

/**
 * Runs the multi-item shopping and checkout flow for a logged-in buyer.
 */
void BuyerMenu() {
    int prodId[MAX_PRODUCTS];
    string prodName[MAX_PRODUCTS];
    string prodDesc[MAX_PRODUCTS];
    double prodPrice[MAX_PRODUCTS];
    int prodQty[MAX_PRODUCTS];
    string prodSeller[MAX_PRODUCTS];
    int count = LoadProducts(prodId, prodName, prodDesc, prodPrice, prodQty, prodSeller);

    if (count == 0) {
        DisplayHeader();
        cout << "======== Buyer Menu =======\n";
        cout << "No products available at the moment!\n";
        PauseAfterCin();
        return;
    }

    while (true) {
        int shownIndices[MAX_PRODUCTS];
        int shownCount = ViewList(prodName, prodPrice, prodQty, count, shownIndices);

        if (shownCount == 0 && cartCount == 0) {
            PauseAfterCin();
            return;
        }

        if (shownCount > 0) {
            SelectProduct(prodId, prodName, prodDesc, prodPrice, prodQty, prodSeller, count, shownIndices, shownCount, false);
        }

        cout << "\nDo you want to browse/add another product before checkout? (Y/N): ";
        char more;
        cin >> more;
        while (more != 'Y' && more != 'y' && more != 'N' && more != 'n') {
            cout << "Enter Y or N: ";
            cin >> more;
        }
        if (more == 'Y' || more == 'y') {
            continue;
        }
        break;
    }

    bool checkedOut = Checkout(prodName, prodDesc, prodPrice, prodQty, prodSeller, count);
    if (!checkedOut) {
        PauseAfterCin();
    } else {
        cout << "\nPress Enter to return to main menu...";
        cin.get();
    }
}

/**
 * Allows an unauthenticated guest to browse in-stock products and inspect item details.
 */
void ViewerOnlyLogic() {
    int prodId[MAX_PRODUCTS];
    string prodName[MAX_PRODUCTS];
    string prodDesc[MAX_PRODUCTS];
    double prodPrice[MAX_PRODUCTS];
    int prodQty[MAX_PRODUCTS];
    string prodSeller[MAX_PRODUCTS];
    int count = LoadProducts(prodId, prodName, prodDesc, prodPrice, prodQty, prodSeller);

    while (true) {
        int shownIndices[MAX_PRODUCTS];
        int shownCount = ViewList(prodName, prodPrice, prodQty, count, shownIndices);

        if (shownCount > 0) {
            SelectProduct(prodId, prodName, prodDesc, prodPrice, prodQty, prodSeller, count, shownIndices, shownCount, true);

            cout << "Do you want to check another product? (Y/N): ";
            char ch;
            cin >> ch;
            while (ch != 'Y' && ch != 'y' && ch != 'N' && ch != 'n') {
                cout << "Enter Y or N: ";
                cin >> ch;
            }
            if (ch == 'Y' || ch == 'y') {
                continue;
            }
        }
        break;
    }
}

// ==========================================
// Program Entry Point
// ==========================================

/**
 * Initializes database files and runs the top-level marketplace menu loop.
 * @return 0 on normal program exit.
 */
int main() {
    CheckDatabase();

    while (true) {
        DisplayHeader();
        cout << "1. Login / Register\n"
             << "2. View products without login\n"
             << "0. Exit\n"
             << "Choice: ";

        char viewChoice;
        cin >> viewChoice;
        while (viewChoice < '0' || viewChoice > '2') {
            cout << "Invalid! Enter 0-2: ";
            cin >> viewChoice;
        }

        if (viewChoice == '1') {
            cartCount = 0;
            string userPhone, userName;
            bool isSeller;
            if (LoginOrRegister(&userPhone, &userName, &isSeller)) {
                if (isSeller) SellerMenu(userPhone);
                else BuyerMenu();
            }
        } else if (viewChoice == '2') {
            ViewerOnlyLogic();
            cout << "\nDo you want to login now? (Y/N): ";
            char c;
            cin >> c;
            while (c != 'Y' && c != 'y' && c != 'N' && c != 'n') {
                cout << "Enter Y or N: ";
                cin >> c;
            }
            if (c == 'Y' || c == 'y') {
                cartCount = 0;
                string userPhone, userName;
                bool isSeller;
                if (LoginOrRegister(&userPhone, &userName, &isSeller)) {
                    if (isSeller) SellerMenu(userPhone);
                    else BuyerMenu();
                }
            }
        } else {
            return 0;
        }
    }

    return 0;
}