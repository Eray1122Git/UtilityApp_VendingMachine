#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <cctype>
#include <algorithm>

using namespace std;

// Structure to represent an item in the vending machine
struct Item {
    string code;        // Unique code for the item (e.g., "D01")
    string name;        // Name of the item (e.g., "Espresso")
    string category;    // Category of the item (e.g., "Drinks")
    int pricePence;     // Price of the item in pence
    int stock;          // Number of items currently in stock
};

// Class representing the Vending Machine
class VendingMachine {
private:
    vector<Item> items; // Vector to store all the items

    // Function to format the money (without currency symbol)
    static string formatMoney(int pence) {
        ostringstream oss;
        oss << (pence / 100) << "." << setw(2) << setfill('0') << (pence % 100);
        return oss.str(); // Returns the formatted money string
    }

    // Function to convert a money string (e.g., "1.50") to pence
    int moneyStringToPence(const string &s) {
        // Accept formats like 1, 1.5, 0.25, 2.00
        string t;
        for (char c : s)
            if (!isspace((unsigned char)c)) t.push_back(c); // Remove whitespace
        if (t.empty()) return -1; // Return -1 if the string is empty

        size_t pos = t.find('.'); // Find the position of the decimal point
        try {
            if (pos == string::npos) { // If no decimal point is found
                int pounds = stoi(t);    // Convert the string to an integer (pounds)
                return pounds * 100;     // Return the value in pence
            } else {                     // If a decimal point is found
                string poundsStr = t.substr(0, pos);  // Extract the pounds part
                string penceStr = t.substr(pos + 1);   // Extract the pence part
                if (penceStr.size() > 2) return -1;    // Return -1 if more than 2 decimal places
                while (penceStr.size() < 2) penceStr.push_back('0'); // Pad with 0 if less than 2
                int pounds = 0;
                if (!poundsStr.empty()) pounds = stoi(poundsStr); // Convert pounds to integer
                int pence = stoi(penceStr);                      // Convert pence to integer
                return pounds * 100 + pence;                   // Return the total in pence
            }
        } catch (...) {
            return -1; // Return -1 if any error occurs during conversion
        }
    }

public:
    // Constructor to initialize the VendingMachine with some items
    VendingMachine() {
        items = {
            {"D01", "Espresso", "Drinks", 120, 10},
            {"D02", "Cappuccino", "Drinks", 150, 8},
            {"D03", "Tea", "Drinks", 90, 12},
            {"S01", "Chocolate Bar", "Snacks", 80, 15},
            {"S02", "Biscuits", "Snacks", 60, 10},
            {"S03", "Crisps", "Snacks", 70, 5}
        };
    }

    // Function to display the vending machine menu
    void displayMenu() {
        cout << "\n===== VENDING MACHINE =====\n";
        cout << "All prices are in pounds.\n"; // Added note about currency
        // Print the header
        cout << left << setw(6) << "Code" << setw(25) << "Item" << setw(10) << "Price"
             << setw(8) << "Stock"
             << "Category\n";
        cout << "----------------------------------------------------------\n";

        //Organize items by category
        vector<string> categories;
        for (const auto &item : items) {
            bool categoryFound = false;
            for (const auto &existingCategory : categories) {
                if (item.category == existingCategory) {
                    categoryFound = true;
                    break;
                }
            }
            if (!categoryFound) {
                categories.push_back(item.category);
            }
        }

        //Print items for each category
        for (const string &category : categories) {
            cout << "-- " << category << " --\n";
            for (const auto &item : items) {
                if (item.category == category) {
                    cout << left << setw(6) << item.code << setw(25) << item.name
                         << setw(10) << formatMoney(item.pricePence) << setw(8);

                    if (item.stock > 0) {
                        cout << item.stock;
                    } else {
                        cout << "SOLD OUT";
                    }
                    cout << item.category << "\n";
                }
            }
        }

        cout << "\nCommands: Q = Quit, M = Menu, R = Restock (dev)\n";
    }

    // Function to find the index of an item in the items vector by its code
    int findItemIndexByCode(const string &code) {
        for (size_t i = 0; i < items.size(); ++i)
            if (items[i].code == code) return (int)i; // Return the index if found
        return -1;                                      // Return -1 if not found
    }

    // Function to restock all items (developer function)
    void restockAll() {
        for (auto &it : items) it.stock = 10; // Set stock of all items to 10
        cout << "All items restocked to 10 (dev).\n";
    }

    // Function to process a purchase
    void processPurchase(int idx, int quantity) {
        if (idx < 0 || idx >= (int)items.size()) {
            cout << "Invalid item index.\n";
            return;
        }
        Item &it = items[idx]; // Get the item from the vector
        if (quantity <= 0) {
            cout << "Quantity must be at least 1.\n";
            return;
        }
        if (it.stock < quantity) {
            cout << "Insufficient stock. Available: " << it.stock << "\n";
            return;
        }

        int cost = it.pricePence * quantity; // Calculate the total cost
        cout << "Total cost: " << formatMoney(cost) << "\n"; // Display the total cost
        int paid = acceptMoney(cost);                       // Accept money from the user
        if (paid < 0) {
            cout << "Transaction cancelled. Refunding...\n";
            return; // Cancel the transaction if not enough money
        }

        // Dispense
        it.stock -= quantity; // Reduce the stock
        cout << "Dispensing " << quantity << " x " << it.name << ". Enjoy!\n";

        int change = paid - cost; // Calculate the change
        if (change > 0) cout << "Change returned: " << formatMoney(change) << "\n"; // Return the change
        else cout << "No change. Thank you!\n";                                     // Thank the user

        // Suggest a complement
        suggestComplement(it);
    }

    // Function to accept money from the user
    int acceptMoney(int requiredAmount) {
        int collected = 0; // Initialize the collected amount
        cout << "Insert money (type amount like 1 or 0.50). Type C to cancel.\n";
        while (collected < requiredAmount) { // Continue until enough money is collected
            cout << "Amount remaining: " << formatMoney(requiredAmount - collected) << " -> ";
            string input;
            getline(cin, input); // Get the input from the user
            if (input.empty()) {
                continue; // If the input is empty, continue to the next iteration
            }
            for (auto &c : input) c = toupper((unsigned char)c); // Convert the input to uppercase
            if (input == "C") return -1; // If the user types "C", cancel the transaction

            int pence = moneyStringToPence(input); // Convert the input to pence
            if (pence < 0) {
                cout << "Invalid money format. Try again.\n";
                continue; // If the format is invalid, ask again
            }
            if (pence <= 0) {
                cout << "Please insert a positive amount.\n";
                continue; // If the amount is not positive, ask again
            }
            collected += pence; // Add the amount to the collected amount
            cout << "Received " << formatMoney(pence) << ". Total paid: " << formatMoney(collected) << "\n";
        }
        return collected; // Return the total collected amount
    }

    // Function to suggest a complementary item
    void suggestComplement(const Item &bought) {
        // Simple suggestion rules
        if (bought.category == "Drinks") {
            // suggest biscuits if available
            int idx = findItemIndexByCode("S02"); // Find the index of biscuits
            if (idx != -1 && items[idx].stock > 0)
                cout << "Suggestion: buy Biscuits (S02) to go with your drink.\n"; // Suggest biscuits
        } else if (bought.category == "Snacks") {
            int idx = findItemIndexByCode("D03"); // Find the index of tea
            if (idx != -1 && items[idx].stock > 0)
                cout << "Suggestion: a Tea (D03) might pair well.\n"; // Suggest tea
        }
    }
};

int main() {
    VendingMachine vm; // Create a VendingMachine object
    cout << "Welcome to the Console Vending Machine!" << endl;

    while (true) {
        vm.displayMenu(); // Display the menu
        cout << "Enter code to buy (or command): ";
        string code;
        getline(cin, code); // Get the item code from the user
        if (code.empty()) continue; // If the code is empty, continue to the next iteration
        // uppercase and trim
        for (auto &c : code) c = toupper((unsigned char)c); // Convert the code to uppercase
        if (code == "Q") {
            cout << "Goodbye!\n";
            break; // If the code is "Q", quit the program
        }
        if (code == "M") continue; // If the code is "M", redisplay the menu
        if (code == "R") {
            vm.restockAll();
            continue; // If the code is "R", restock all items
        }

        int idx = vm.findItemIndexByCode(code); // Find the index of the item
        if (idx == -1) {
            cout << "Item code not found. Try again.\n";
            continue; // If the item code is not found, ask again
        }

        cout << "Enter quantity: ";
        string qtys;
        getline(cin, qtys); // Get the quantity from the user
        int qty = 0;
        try {
            qty = stoi(qtys); // Convert the quantity to an integer
        } catch (...) {
            cout << "Invalid quantity.\n";
            continue; // If the quantity is invalid, ask again
        }

        vm.processPurchase(idx, qty); // Process the purchase

        cout << "\nWould you like to make another purchase? (Y/N): ";
        string yn;
        getline(cin, yn); // Ask if the user wants to make another purchase
        if (!yn.empty() && (toupper((unsigned char)yn[0]) == 'Y')) continue;
        else break; // If the user types "Y", continue, otherwise break
    }

    return 0;
}