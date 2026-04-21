#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include <iomanip>

using namespace std;

// --- Restaurant Order Record ---
class Order {
public:
    string itemSummary;
    float totalBill;
    string tableNum;
    string serverName;
    bool isCleared;

    Order(string i = "", float b = 0.0, string t = "", string s = "", bool c = false) 
        : itemSummary(i), totalBill(b), tableNum(t), serverName(s), isCleared(c) {}

    void displayOrder() const {
        cout << left << setw(20) << itemSummary 
             << " | " << setw(10) << fixed << setprecision(2) << totalBill 
             << " | " << setw(10) << tableNum 
             << " | " << setw(15) << serverName 
             << " | " << (isCleared ? "SETTLED" : "OPEN") << endl;
    }
};

// --- Order Node Structure ---
struct OrderNode {
    Order data;
    OrderNode* next;
    OrderNode(const Order& o) : data(o), next(nullptr) {}
};

// --- Restaurant Management Logic ---
class RestaurantManager {
private:
    OrderNode* head;
    stack<OrderNode*> actionLog;

public:
    RestaurantManager() : head(nullptr) {}

    ~RestaurantManager() {
        while (head) {
            OrderNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Process a new customer order
    void takeOrder() {
        string summary, table, server, input;
        float bill;

        cout << "\n--- New Order Entry ---\n";
        cout << "Items Ordered : "; getline(cin, summary);
        cout << "Total Amount  : "; getline(cin, input);
        try { bill = stof(input); } catch (...) { bill = 0.0f; }

        cout << "Table Number  : "; getline(cin, table);
        cout << "Server Name   : "; getline(cin, server);

        OrderNode* newNode = new OrderNode(Order(summary, bill, table, server, false));
        newNode->next = head;
        head = newNode;

        actionLog.push(newNode);
        cout << "Order added to queue.\n";
    }

    // View all current orders
    void viewAllOrders() {
        if (!head) {
            cout << "\nNo active orders found.\n";
            return;
        }

        cout << "\n" << string(80, '-') << endl;
        cout << left << setw(20) << "Items" << " | " << setw(10) << "Amount" << " | " 
             << setw(10) << "Table #" << " | " << setw(15) << "Server" << " | Status" << endl;
        cout << string(80, '-') << endl;

        OrderNode* curr = head;
        while (curr) {
            curr->data.displayOrder();
            curr = curr->next;
        }
        cout << string(80, '-') << endl;
    }

    // Settle bill for a specific table
    void settleTable() {
        string table;
        cout << "\nEnter Table Number to settle bill: ";
        getline(cin, table);

        OrderNode* curr = head;
        while (curr) {
            if (curr->data.tableNum == table && !curr->data.isCleared) {
                curr->data.isCleared = true;
                actionLog.push(curr);
                cout << "Table " << table << " bill cleared successfully.\n";
                return;
            }
            curr = curr->next;
        }
        cout << "No open bill found for Table " << table << ".\n";
    }

    // Revert last action
    void undoLast() {
        if (actionLog.empty()) {
            cout << "\nNo recent actions to undo.\n";
            return;
        }

        OrderNode* last = actionLog.top();
        actionLog.pop();
        last->data.isCleared = false;
        cout << "Last action reverted.\n";
    }

    // Data Management
    void syncStorage() {
        ofstream file("restaurant_logs.dat");
        OrderNode* curr = head;
        while (curr) {
            file << curr->data.itemSummary << "|" << curr->data.totalBill << "|" 
                 << curr->data.tableNum << "|" << curr->data.serverName << "|" 
                 << curr->data.isCleared << "\n";
            curr = curr->next;
        }
        file.close();
    }

    void loadStorage() {
        ifstream file("restaurant_logs.dat");
        if (!file) return;

        string line;
        while (getline(file, line)) {
            string p[5];
            size_t start = 0, end, i = 0;
            while ((end = line.find('|', start)) != string::npos && i < 4) {
                p[i++] = line.substr(start, end - start);
                start = end + 1;
            }
            p[i] = line.substr(start);

            Order o(p[0], stof(p[1]), p[2], p[3], p[4] == "1");
            OrderNode* newNode = new OrderNode(o);
            newNode->next = head;
            head = newNode;
        }
        file.close();
    }
};

// --- Management Interface ---
int main() {
    RestaurantManager rm;
    rm.loadStorage();

    string choice;
    while (true) {
        cout << "\n===== RESTAURANT POS SYSTEM =====\n";
        cout << "1. Create Order\n2. Active Orders List\n3. Settle Table Bill\n4. Undo Last Action\n5. Save & Logout\n";
        cout << "Enter Choice: ";
        getline(cin, choice);

        if (choice == "1") rm.takeOrder();
        else if (choice == "2") rm.viewAllOrders();
        else if (choice == "3") rm.settleTable();
        else if (choice == "4") rm.undoLast();
        else if (choice == "5") {
            rm.syncStorage();
            cout << "Data saved. System shutting down...\n";
            break;
        }
        else cout << "Invalid option chosen.\n";
    }

    return 0;
}