
#include <bits/stdc++.h>
using namespace std;

struct Product {
    int id;
    string name;
    string description;
    int quantity;
    double price;
};

class ProductStore {
    vector<Product> items;
    int nextId = 1;
    string dataFile;

    int findIndex(int id) const {
        for (size_t i = 0; i < items.size(); ++i)
            if (items[i].id == id) return (int)i;
        return -1;
    }

public:
    ProductStore(string filename = "products.csv") : dataFile(filename) {
        loadFromFile();
        int maxId = 0;
        for (auto &p : items)
            if (p.id > maxId) maxId = p.id;
        nextId = maxId + 1;
    }

    ~ProductStore() {
        saveToFile();
    }

    Product create(string name, string desc, int qty, double price) {
        Product p{nextId++, name, desc, qty, price};
        items.push_back(p);
        return p;
    }

    vector<Product> listAll() const { return items; }

    Product* get(int id) {
        int idx = findIndex(id);
        if (idx == -1) return nullptr;
        return &items[idx];
    }

    bool update(int id,
                const string& name, bool updateName,
                const string& desc, bool updateDesc,
                int qty, bool updateQty,
                double price, bool updatePrice) {
        int idx = findIndex(id);
        if (idx == -1) return false;

        if (updateName) items[idx].name = name;
        if (updateDesc) items[idx].description = desc;
        if (updateQty) items[idx].quantity = qty;
        if (updatePrice) items[idx].price = price;

        return true;
    }

    bool remove(int id) {
        int idx = findIndex(id);
        if (idx == -1) return false;
        items.erase(items.begin() + idx);
        return true;
    }

    vector<Product> searchByName(const string &q) const {
        vector<Product> res;
        string ql = q;
        transform(ql.begin(), ql.end(), ql.begin(), ::tolower);
        for (auto &p : items) {
            string nm = p.name;
            transform(nm.begin(), nm.end(), nm.begin(), ::tolower);
            if (nm.find(ql) != string::npos) res.push_back(p);
        }
        return res;
    }

    bool purchase(int id, int amount) {
        int idx = findIndex(id);
        if (idx == -1) return false;
        if (items[idx].quantity < amount) return false;
        items[idx].quantity -= amount;
        return true;
    }

    void saveToFile() const {
        ofstream out(dataFile);
        if (!out) return;
        out << "id,name,description,quantity,price\n";
        for (auto &p : items) {
            string name = p.name;
            for (auto &c : name) if (c == ',') c = ';';
            string desc = p.description;
            for (auto &c : desc) if (c == ',') c = ';';
            out << p.id << "," << name << "," << desc << "," << p.quantity << "," << p.price << "\n";
        }
    }

    void loadFromFile() {
        ifstream in(dataFile);
        if (!in) return;
        string line;
        getline(in, line); // skip header
        while (getline(in, line)) {
            stringstream ss(line);
            string idS, name, desc, qtyS, priceS;
            if (!getline(ss, idS, ',')) continue;
            if (!getline(ss, name, ',')) continue;
            if (!getline(ss, desc, ',')) continue;
            if (!getline(ss, qtyS, ',')) continue;
            if (!getline(ss, priceS, ',')) continue;
            try {
                Product p;
                p.id = stoi(idS);
                p.name = name;
                p.description = desc;
                p.quantity = stoi(qtyS);
                p.price = stod(priceS);
                items.push_back(p);
            } catch (...) {
                // skip malformed lines
            }
        }
    }
};

void printProduct(const Product &p) {
    cout << "ID: " << p.id << "\n";
    cout << "Name: " << p.name << "\n";
    cout << "Description: " << p.description << "\n";
    cout << "Quantity: " << p.quantity << "\n";
    cout << "Price: " << p.price << "\n";
    cout << "--------------------------\n";
}

int readInt(const string &prompt) {
    while (true) {
        cout << prompt;
        string s; if (!getline(cin, s)) return 0;
        try { return stoi(s); } catch (...) { cout << "Invalid number, try again.\n"; }
    }
}

double readDouble(const string &prompt) {
    while (true) {
        cout << prompt;
        string s; if (!getline(cin, s)) return 0.0;
        try { return stod(s); } catch (...) { cout << "Invalid number, try again.\n"; }
    }
}

string readLine(const string &prompt) {
    cout << prompt;
    string s; getline(cin, s);
    return s;
}

void showMenu() {
    cout << "\n==== Product Store (CRUD) ====\n";
    cout << "1. Create product\n";
    cout << "2. List all products\n";
    cout << "3. View product by ID\n";
    cout << "4. Update product\n";
    cout << "5. Delete product\n";
    cout << "6. Search by name\n";
    cout << "7. Purchase (reduce stock)\n";
    cout << "8. Save now\n";
    cout << "0. Exit\n";
    cout << "Choose option: ";
}

int main() {
    ProductStore store;

    while (true) {
        showMenu();
        string choiceS;
        if (!getline(cin, choiceS)) break;
        int choice = 0;
        try { choice = stoi(choiceS); } catch (...) { choice = -1; }

        if (choice == 1) {
            string name = readLine("Name: ");
            string desc = readLine("Description: ");
            int qty = readInt("Quantity: ");
            double price = readDouble("Price: ");
            Product p = store.create(name, desc, qty, price);
            cout << "Created product with ID " << p.id << "\n";

        } else if (choice == 2) {
            auto all = store.listAll();
            if (all.empty()) cout << "No products.\n";
            for (auto &p : all) printProduct(p);

        } else if (choice == 3) {
            int id = readInt("Enter product ID: ");
            Product* p = store.get(id);
            if (!p) cout << "Product not found.\n";
            else printProduct(*p);

        } else if (choice == 4) {
            int id = readInt("Enter product ID to update: ");
            Product* p = store.get(id);
            if (!p) { cout << "Product not found.\n"; continue; }

            cout << "Leave blank to keep existing value.\n";
            string name = readLine("New name: ");
            string desc = readLine("New description: ");
            string qtyS = readLine("New quantity: ");
            string priceS = readLine("New price: ");

            bool updateName = !name.empty();
            bool updateDesc = !desc.empty();
            bool updateQty = !qtyS.empty();
            bool updatePrice = !priceS.empty();

            int qty = updateQty ? stoi(qtyS) : 0;
            double price = updatePrice ? stod(priceS) : 0.0;

            bool ok = store.update(id, name, updateName, desc, updateDesc, qty, updateQty, price, updatePrice);
            cout << (ok ? "Updated.\n" : "Update failed.\n");

        } else if (choice == 5) {
            int id = readInt("Enter product ID to delete: ");
            bool ok = store.remove(id);
            cout << (ok ? "Deleted.\n" : "Product not found.\n");

        } else if (choice == 6) {
            string q = readLine("Search term: ");
            auto res = store.searchByName(q);
            if (res.empty()) cout << "No matches.\n";
            for (auto &p : res) printProduct(p);

        } else if (choice == 7) {
            int id = readInt("Product ID: ");
            int amount = readInt("Amount to purchase: ");
            bool ok = store.purchase(id, amount);
            if (ok) cout << "Purchase successful.\n";
            else cout << "Purchase failed (insufficient stock or product not found).\n";

        } else if (choice == 8) {
            store.saveToFile();
            cout << "Saved to file.\n";

        } else if (choice == 0) {
            cout << "Exiting — saving data...\n";
            break;

        } else {
            cout << "Invalid option.\n";
        }
    }

    return 0;
}
