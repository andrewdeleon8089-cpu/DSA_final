#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <limits>
#include <algorithm>

using namespace std;

const int LOW_STOCK_THRESHOLD = 5;

struct Product {
    string name;
    double price;
    int    quantity;
    string unit;
    int    min_stock;
};

struct Transaction {
    string timestamp;
    string product_id;
    string action;
    int    quantity;
    string reason;
};

map<string, Product> inventory;

vector<Transaction> transaction_history;

string get_timestamp() {
    time_t now = time(0);
    tm* ltm    = localtime(&now);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", ltm);
    return string(buf);
}

void divider(char c = '-', int width = 55) {
    cout << string(width, c) << endl;
}

void press_enter() {
    cout << "\nPress ENTER to return to menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

string to_upper(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

double compute_inventory_value(vector<Product>& products, int index) {
    if (index >= (int)products.size()) {
        return 0.0;
    }
    double current_value = products[index].quantity * products[index].price;
 
    return current_value + compute_inventory_value(products, index + 1);
}


void display_menu() {
    cout << "\n";
    divider('=');
    cout << "  INVENTORY MANAGEMENT SYSTEM\n";
    divider('=');
    cout << "  [1] Add New Product\n";
    cout << "  [2] Update Stock (Add/Remove)\n";
    cout << "  [3] View Inventory\n";
    cout << "  [4] Check Low-Stock Items\n";
    cout << "  [5] Generate Report\n";
    cout << "  [6] View Transaction History\n";
    cout << "  [0] Exit\n";
    divider('-');
}

void add_product() {
    divider('=');
    cout << "  ADD NEW PRODUCT" << endl;
    divider('-');
 
    string product_id;
    cout << "  Enter Product ID       : ";
    cin  >> product_id;
    product_id = to_upper(product_id);
    cin.ignore();
 
    if (inventory.count(product_id)) {
        cout << "\n  Product ID '" << product_id << "' already exists. Use Update Stock instead." << endl;
        press_enter();
        return;
    }
 
    string name, unit, min_in;
    double price;
    int    quantity, min_stock;
 
    cout << "  Enter Product Name     : ";
    getline(cin, name);
 
    cout << "  Enter Price (per unit) : ";
    cin  >> price;
 
    cout << "  Enter Initial Quantity : ";
    cin  >> quantity;
    cin.ignore();
 
    cout << "  Enter Unit of Measure  : ";
    getline(cin, unit);
 
    cout << "  Min Stock Level [" << LOW_STOCK_THRESHOLD << "]  : ";
    getline(cin, min_in);
 
    if (price < 0 || quantity < 0) {
        cout << "\n  Invalid input. Price/Quantity must be non-negative numbers." << endl;
        press_enter();
        return;
    }
 
    if (min_in.empty()) {
        min_stock = LOW_STOCK_THRESHOLD;
    } else {
        min_stock = stoi(min_in);
        if (min_stock < 0) {
            cout << "\n  Invalid input. Minimum stock must be non-negative." << endl;
            press_enter();
            return;
        }
    }
 
    Product p;
    p.name      = name;
    p.price     = price;
    p.quantity  = quantity;
    p.unit      = unit;
    p.min_stock = min_stock;
    inventory[product_id] = p;
 
    Transaction t;
    t.timestamp  = get_timestamp();
    t.product_id = product_id;
    t.action     = "ADD (initial)";
    t.quantity   = quantity;
    t.reason     = "New product added";
    transaction_history.push_back(t);
 
    cout << "\n  Product '" << name << "' (ID: " << product_id << ") added successfully!" << endl;
    press_enter();
}

void check_low_stock(string product_id = "", bool silent = true);

void update_stock() {
    divider('=');
    cout << "  UPDATE STOCK" << endl;
    divider('-');
 
    string product_id;
    cout << "  Enter Product ID : ";
    cin  >> product_id;
    product_id = to_upper(product_id);
    cin.ignore();
 
    if (!inventory.count(product_id)) {
        cout << "\n  Product ID '" << product_id << "' not found." << endl;
        press_enter();
        return;
    }
 
    Product& product = inventory[product_id];
    cout << "\n  Product       : " << product.name     << endl;
    cout << "  Current Stock : " << product.quantity << " " << product.unit << endl;
    divider('-');
    cout << "  [1] Add Stock"    << endl;
    cout << "  [2] Remove Stock" << endl;
 
    int action_choice;
    cout << "  Choose action : ";
    cin  >> action_choice;
    cin.ignore();
 
    if (action_choice == 1) {
        int qty;
        cout << "  Quantity to Add   : ";
        cin  >> qty;
        cin.ignore();
 
        if (qty <= 0) {
            cout << "\n  Please enter a valid positive integer." << endl;
            press_enter();
            return;
        }
 
        string reason;
        cout << "  Reason (optional) : ";
        getline(cin, reason);
        if (reason.empty()) reason = "Stock replenishment";
 
        product.quantity += qty;
 
        Transaction t;
        t.timestamp  = get_timestamp();
        t.product_id = product_id;
        t.action     = "STOCK IN";
        t.quantity   = qty;
        t.reason     = reason;
        transaction_history.push_back(t);
 
        cout << "\n  Added " << qty << " " << product.unit
             << ". New stock: " << product.quantity << endl;
 
    } else if (action_choice == 2) {
        int qty;
        cout << "  Quantity to Remove : ";
        cin  >> qty;
        cin.ignore();
 
        if (qty <= 0) {
            cout << "\n  Please enter a valid positive integer." << endl;
            press_enter();
            return;
        }
 
        if (qty > product.quantity) {
            cout << "\n  Insufficient stock! Available: "
                 << product.quantity << " " << product.unit << endl;
            press_enter();
            return;
        }
 
        string reason;
        cout << "  Reason (optional) : ";
        getline(cin, reason);
        if (reason.empty()) reason = "Stock removal";
 
        product.quantity -= qty;
 
        Transaction t;
        t.timestamp  = get_timestamp();
        t.product_id = product_id;
        t.action     = "STOCK OUT";
        t.quantity   = qty;
        t.reason     = reason;
        transaction_history.push_back(t);
 
        cout << "\n  Removed " << qty << " " << product.unit
             << ". Remaining stock: " << product.quantity << endl;
 
        check_low_stock(product_id, false);
    } else {
        cout << "\n  Invalid choice." << endl;
    }
 
    press_enter();
}

void check_low_stock(string product_id, bool silent) {
    if (!silent) {
        if (inventory.count(product_id)) {
            Product& p = inventory[product_id];
            if (p.quantity <= p.min_stock) {
                cout << "\n  WARNING: '" << p.name << "' has only "
                     << p.quantity << " " << p.unit
                     << " left (minimum: " << p.min_stock << ")." << endl;
            }
        }
        return;
    }
 
    divider('=');
    cout << "  LOW-STOCK ITEMS" << endl;
    divider('-');
 
    if (inventory.empty()) {
        cout << "  No products in inventory." << endl;
        press_enter();
        return;
    }
 
    bool found = false;
 
    cout << left
         << setw(12) << "ID"
         << setw(22) << "Product"
         << setw(8)  << "Stock"
         << setw(6)  << "Min"
         << setw(10) << "Unit"
         << "Status" << endl;
    divider('-');
 
    for (auto& pair : inventory) {
        string pid  = pair.first;
        Product& p  = pair.second;
 
        if (p.quantity <= p.min_stock) {
            string status = (p.quantity == 0) ? "CRITICAL" : "LOW";
            cout << left
                 << setw(12) << pid
                 << setw(22) << p.name
                 << setw(8)  << p.quantity
                 << setw(6)  << p.min_stock
                 << setw(10) << p.unit
                 << status   << endl;
            found = true;
        }
    }
 
    if (!found) {
        cout << "  All products are sufficiently stocked." << endl;
    }
 
    press_enter();
}

void view_inventory() {
    vector<Product> products;

    divider('=');
    cout << "CURRENT INVENTORY\n";
    divider('-');

    if (inventory.empty()){
        cout << "No products found. Add products first.\n";
        press_enter();
        return;
    }
    
    cout << left
         << setw(12) << "ID"
         << setw(22) << "Product"
         << setw(8)  << "Qty"
         << setw(10) << "Unit"
         << setw(12) << "Price"
         << setw(12) << "Value"
         << "Status" << endl;
    divider('-');

    for (auto& pair : inventory) {
        string   pid = pair.first;
        Product& p   = pair.second;
        double   val = p.quantity * p.price;
        string   flag = (p.quantity <= p.min_stock) ? " !!!" : "";
 
        products.push_back(p);
 
        cout << left
             << setw(12) << pid
             << setw(22) << p.name
             << setw(8)  << p.quantity
             << setw(10) << p.unit
             << setw(12) << fixed << setprecision(2) << p.price
             << setw(12) << fixed << setprecision(2) << val
             << flag     << endl;
    }

    divider('-');

    double total_value = compute_inventory_value(products, 0);
    cout << "Total Inventory Value: " << fixed << setprecision(2) << total_value << endl;

    press_enter();
}

void generate_report() {
    vector<Product> products;

    divider('=');
    cout << "  INVENTORY REPORT" << endl;
    divider('-');
 
    if (inventory.empty()) {
        cout << "  No products found. Add products first." << endl;
        press_enter();
        return;
    }
 
    int    total_products     = inventory.size();
    int    total_qty          = 0;
    int    low_stock_count    = 0;
    int    out_of_stock_count = 0;
    int    total_transactions = transaction_history.size();
 
    for (auto& pair : inventory) {
        Product& p = pair.second;
        products.push_back(p);
        total_qty += p.quantity;
        if (p.quantity <= p.min_stock) low_stock_count++;
        if (p.quantity == 0)           out_of_stock_count++;
    }
 
    double total_value = compute_inventory_value(products, 0);
 
    cout << "  Report Generated : " << get_timestamp() << endl;
    divider('-');
    cout << left << setw(25) << "  Total Products"       << ": " << total_products     << endl;
    cout << left << setw(25) << "  Total Units in Stock" << ": " << total_qty          << endl;
    cout << left << setw(25) << "  Total Inventory Value"<< ": " << fixed << setprecision(2) << total_value << endl;
    cout << left << setw(25) << "  Low-Stock Items"      << ": " << low_stock_count    << endl;
    cout << left << setw(25) << "  Out-of-Stock Items"   << ": " << out_of_stock_count << endl;
    cout << left << setw(25) << "  Total Transactions"   << ": " << total_transactions << endl;
    divider('-');
 
    if (low_stock_count > 0) {
        cout << "\n  Products Needing Attention:" << endl;
        for (auto& pair : inventory) {
            string   pid = pair.first;
            Product& p   = pair.second;
            if (p.quantity <= p.min_stock) {
                string label = (p.quantity == 0) ? "OUT OF STOCK" : "LOW STOCK";
                cout << "    [" << label << "] " << p.name
                     << " (ID: " << pid << ") - "
                     << p.quantity << " " << p.unit << " remaining." << endl;
            }
        }
    }
 
    press_enter();
}

vector<Transaction>& stock_history() {
    return transaction_history;
}

void retrieve_stock_history() {
    divider('=');
    cout << "  STOCK TRANSACTION HISTORY" << endl;
    divider('-');
 
    vector<Transaction>& records = stock_history();
 
    if (records.empty()) {
        cout << "  No transactions recorded yet." << endl;
        press_enter();
        return;
    }
 
    string filter_id;
    cout << "  Filter by Product ID (leave blank for all): ";
    getline(cin, filter_id);
    filter_id = to_upper(filter_id);
 
    vector<Transaction> filtered;
    for (Transaction& t : records) {
        if (filter_id.empty() || t.product_id == filter_id) {
            filtered.push_back(t);
        }
    }
 
    if (filtered.empty()) {
        cout << "\n  No transactions found for Product ID '" << filter_id << "'." << endl;
        press_enter();
        return;
    }
 
    divider('-');
    cout << left
         << setw(4)  << "#"
         << setw(22) << "Timestamp"
         << setw(12) << "Product ID"
         << setw(14) << "Action"
         << setw(6)  << "Qty"
         << "Reason" << endl;
    divider('-');
 
    int i = 1;
    for (Transaction& t : filtered) {
        cout << left
             << setw(4)  << i
             << setw(22) << t.timestamp
             << setw(12) << t.product_id
             << setw(14) << t.action
             << setw(6)  << t.quantity
             << t.reason << endl;
        i++;
    }
 
    divider('-');
    cout << "  Total Records Shown: " << filtered.size() << endl;
    press_enter();
}

int main() {
    cout << "Welcome to the Inventory Management System!\n";

 
    int choice;
 
    while (true) {
        display_menu();
        cout << "  Enter choice: ";
        cin  >> choice;
        cin.ignore();
 
        if      (choice == 1) add_product();
        else if (choice == 2) update_stock();
        else if (choice == 3) view_inventory();
        else if (choice == 4) check_low_stock();
        else if (choice == 5) generate_report();
        else if (choice == 6) retrieve_stock_history();
        else if (choice == 0) {
            divider('=');
            cout << "  Exiting Inventory Management System. Goodbye!" << endl;
            divider('=');
            break;
        } else {
            cout << "\n  Invalid choice. Please enter a number from 0 to 6." << endl;
        }
    }
 
    return 0;
}