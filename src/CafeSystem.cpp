#include "CafeSystem.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <limits>
#include <stdexcept>
using namespace std;

CafeSystem::CafeSystem() : nextOrderID(1), nextUserID(10) { dataDir = "data/"; }

CafeSystem::~CafeSystem()
{
    try
    {
        saveAllData();
    }
    catch (...)
    {
    }
}

void CafeSystem::clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int CafeSystem::getValidInt(const string &msg)
{
    int value;
    while (true)
    {
        cout << msg;
        cin >> value;
        if (cin.fail())
        {
            clearInput();
            cout << "  [!] Enter a number.\n";
        }
        else
        {
            clearInput();
            return value;
        }
    }
}

string CafeSystem::getValidString(const string &msg)
{
    string value;
    while (true)
    {
        cout << msg;
        getline(cin, value);
        if (!value.empty())
            return value;
        cout << "  [!] Cannot be empty.\n";
    }
}

double CafeSystem::getValidDouble(const string &msg)
{
    double value;
    while (true)
    {
        cout << msg;
        cin >> value;
        if (cin.fail() || value < 0)
        {
            clearInput();
            cout << "  [!] Enter a valid number.\n";
        }
        else
        {
            clearInput();
            return value;
        }
    }
}

void CafeSystem::pauseScreen()
{
    cout << "\n  Press Enter...";
    cin.get();
}

void CafeSystem::showBanner() const
{
    cout << "\n  +=============================================+\n";
    cout << "  |       CAFE ORDERING SYSTEM                   |\n";
    cout << "  |       Powered by Runtime Terror              |\n";
    cout << "  +=============================================+\n";
}
void CafeSystem::showMainMenu() const
{
    cout << "\n  +-------------------------------+\n";
    cout << "  |      SELECT YOUR ROLE          |\n";
    cout << "  +-------------------------------+\n";
    cout << "  |  1. Admin                      |\n";
    cout << "  |  2. Staff                      |\n";
    cout << "  |  3. Registered Customer        |\n";
    cout << "  |  4. Guest (Walk-in)            |\n";
    cout << "  |  5. Exit                       |\n";
    cout << "  +-------------------------------+\n";
}

Order *CafeSystem::findOrder(int id)
{
    for (int i = 0; i < orders.getSize(); i++)
        if (orders[i].getOrderID() == id)
            return &orders[i];
    return 0;
}

void CafeSystem::run()
{
    try
    {
        loadAllData();
    }
    catch (const exception &e)
    {
        cout << "  [!] " << e.what() << "\n  Starting with defaults...\n";
    }

    showBanner();

    bool running = true;
    while (running)
    {
        showMainMenu();

        int choice = getValidInt("  Enter choice: ");

        switch (choice)
        {
        case 1:
        {
            string username = getValidString("  Name: "),
                   password = getValidString("  Password: ");
            bool found = false;
            for (int i = 0; i < admins.getSize(); i++)
            {
                if (admins[i].login(username, password))
                {
                    cout << "\n  Welcome, " 
                         << admins[i].getName() << "!\n";
                         
                    adminPanel(admins[i]);
                    found = true;
                    break;
                }
            }

            if (!found)
                cout << "  [!] Invalid credentials.\n";
            break;
        }

        case 2:
        {
            string username = getValidString("  Name: "), password = getValidString("  Password: ");
            bool found = false;

            for (int i = 0; i < staffMembers.getSize(); i++)
            {
                if (staffMembers[i].login(username, password))
                {
                    cout << "\n  Welcome, " << staffMembers[i].getName() << "!\n";
                    staffPanel(staffMembers[i]);
                    found = true;
                    break;
                }
            }

            if (!found)
                cout << "  [!] Invalid credentials.\n";
            break;
        }

        case 3:
        {
            string username = getValidString("  Name: "), password = getValidString("  Password: ");
            bool found = false;
            for (int i = 0; i < customers.getSize(); i++)
            {
                if (customers[i].login(username, password))
                {
                    cout << "\n  Welcome, " << customers[i].getName() 
                         << "!\n  Loyalty Points: " 
                         << customers[i].getLoyaltyPoints() << endl;

                    customerPanel(customers[i]);
                    found = true;
                    break;
                }
            }

            if (!found)
                cout << "  [!] Invalid credentials.\n";
            break;
        }

        case 4:
            guestPanel();
            break;

        case 5:
            saveAllData();
            cout << "\n  Thank you! Goodbye!\n";
            running = false;
            break;

        default:
            cout << "  [!] Invalid choice.\n";
        }
    }
}

// ====== ADMIN PANEL ======
void CafeSystem::adminPanel(Admin &admin)
{
    bool running = true;
    while (running)
    {
        cout << "\n  +-------------------------------+\n";
        cout << "  |     ADMIN DASHBOARD            |\n";
        cout << "  +-------------------------------+\n";
        cout << "  |  1. View Menu                  |\n  |  2. Add Menu Item              |\n  |  3. Remove Menu Item           |\n";
        cout << "  |  4. Toggle Availability        |\n  |  5. View All Customers         |\n  |  6. Add Customer               |\n";
        cout << "  |  7. Remove Customer            |\n  |  8. View All Orders            |\n  |  9. Sales Report               |\n";
        cout << "  | 10. View Ratings               |\n  |  0. Logout                     |\n";
        cout << "  +-------------------------------+\n";
        int choice = getValidInt("  Choice: ");
        switch (choice)
        {
        case 1:
            menu.displayMenu();
            break;
        case 2:
            adminAddMenuItem();
            break;
        case 3:
            adminRemoveMenuItem();
            break;
        case 4:
            adminToggleAvailability();
            break;
        case 5:
            adminViewAllCustomers();
            break;
        case 6:
            adminAddCustomer();
            break;
        case 7:
            adminRemoveCustomer();
            break;
        case 8:
            adminViewAllOrders();
            break;
        case 9:
            adminViewSalesReport();
            break;
        case 10:
        {
            cout << "\n  === Ratings ===\n";
            if (ratings.isEmpty())
                cout << "  None yet.\n";
            else
                for (int i = 0; i < ratings.getSize(); i++)
                    ratings[i].displayRating();
            break;
        }
        case 0:
            saveAllData();
            cout << "  Logged out.\n";
            running = false;
            break;
        default:
            cout << "  [!] Invalid.\n";
        }
    }
}
void CafeSystem::adminAddMenuItem()
{
    cout << "\n  --- Add Menu Item ---\n";
    string name = getValidString("  Name: ");
    cout << "  Categories: 1.Appetizer 2.Main Course 3.Dessert 4.Beverage 5.Special\n";
    int categoryChoice = getValidInt("  Category (1-5): ");
    string category;
    switch (categoryChoice)
    {
    case 1:
        category = "Appetizer";
        break;
    case 2:
        category = "Main Course";
        break;
    case 3:
        category = "Dessert";
        break;
    case 4:
        category = "Beverage";
        break;
    default:
        category = "Special";
    }
    string description = getValidString("  Description: ");
    double price = getValidDouble("  Price ($): ");
    int id = menu.getnextid();
    MenuItem item(id, name, category, description, price, true);
    menu.addItem(item);
    menu.savetoFile(dataDir + "menu.txt");
    cout << "  [+] '" << name << "' added! (ID: " << id << ")\n";
}
void CafeSystem::adminRemoveMenuItem()
{
    menu.displayMenu();
    int id = getValidInt("  Item ID to remove: ");
    try
    {
        menu.removeItem(id);
        menu.savetoFile(dataDir + "menu.txt");
        cout << "  [-] Removed.\n";
    }
    catch (const exception &e)
    {
        cout << "  [!] " << e.what() << endl;
    }
}
void CafeSystem::adminToggleAvailability()
{
    menu.displayMenu();
    int id = getValidInt("  Item ID: ");
    MenuItem *item = menu.searchbynum(id);
    if (item)
    {
        item->setavailability(!item->isavailability());
        menu.savetoFile(dataDir + "menu.txt");
        cout << "  [~] " << item->getNameItem() << " is now " << (item->isavailability() ? "Available" : "Unavailable") << endl;
    }
    else
        cout << "  [!] Not found.\n";
}
void CafeSystem::adminAddCustomer()
{
    cout << "\n  --- Register Customer ---\n";
    string name = getValidString("  Name: "), password = getValidString("  Password: ");
    string contact = getValidString("  Contact: "), email = getValidString("  Email: ");
    int id = nextUserID++;
    RegisteredCustomer cust(id, name, password, contact, email, 0);
    customers.push_back(cust);
    saveUsers(dataDir + "users.txt");
    cout << "  [+] '" << name << "' registered! (ID: " << id << ")\n";
}
void CafeSystem::adminRemoveCustomer()
{
    adminViewAllCustomers();
    int id = getValidInt("  Customer ID to remove: ");
    for (int i = 0; i < customers.getSize(); i++)
        if (customers[i].getUserID() == id)
        {
            cout << "  [-] '" << customers[i].getName() << "' removed.\n";
            customers.erase(i);
            saveUsers(dataDir + "users.txt");
            return;
        }
    cout << "  [!] Not found.\n";
}
void CafeSystem::adminViewAllOrders() const
{
    cout << "\n  === All Orders (" << orders.getSize() << ") ===\n";
    if (orders.isEmpty())
    {
        cout << "  None.\n";
        return;
    }
    for (int i = 0; i < orders.getSize(); i++)
        orders[i].displayOrder();
}
void CafeSystem::adminViewAllCustomers() const
{
    cout << "\n  === Customers (" << customers.getSize() << ") ===\n";
    if (customers.isEmpty())
    {
        cout << "  None registered.\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(20) << "Name" << setw(15) << "Contact" << setw(25) << "Email" << "Points" << endl;
    cout << string(75, '-') << endl;
    for (int i = 0; i < customers.getSize(); i++)
        cout << left << setw(6) << customers[i].getUserID()
             << setw(20) << customers[i].getName() << setw(15) << customers[i].getContactNumber()
             << setw(25) << customers[i].getEmail() << customers[i].getLoyaltyPoints() << endl;
}
void CafeSystem::adminViewSalesReport() const
{
    cout << "\n  ============= SALES REPORT =============\n";
    if (orders.isEmpty())
    {
        cout << "  No orders.\n";
        return;
    }
    double totalRevenue = 0;
    int servedCount = 0, pendingCount = 0;
    for (int i = 0; i < orders.getSize(); i++)
    {
        totalRevenue += orders[i].getTotalPrice();
        if (orders[i].getStatus() == "Served")
            servedCount++;
        if (orders[i].getStatus() == "Pending")
            pendingCount++;
    }
    cout << "  Total Orders:   " << orders.getSize() << "\n  Served:         " << servedCount << "\n  Pending:        " << pendingCount << endl;
    cout << "  Total Revenue:  $" << fixed << setprecision(2) << totalRevenue << endl;
    if (!ratings.isEmpty())
    {
        double avgRating = 0;
        for (int i = 0; i < ratings.getSize(); i++)
            avgRating += ratings[i].getRating();
        avgRating /= ratings.getSize();
        cout << "  Avg Rating:     " << fixed << setprecision(1) << avgRating << "/5.0\n";
    }
}

// ====== STAFF PANEL ======
void CafeSystem::staffPanel(Staff &staff)
{
    bool running = true;
    while (running)
    {
        cout << "\n  +-------------------------------+\n  |     STAFF DASHBOARD            |\n  +-------------------------------+\n";
        cout << "  |  1. View Active Orders         |\n  |  2. View All Orders            |\n  |  3. Update Order Status        |\n";
        cout << "  |  4. Process Payment            |\n  |  5. View Menu                  |\n  |  0. Logout                     |\n";
        cout << "  +-------------------------------+\n";
        int choice = getValidInt("  Choice: ");
        switch (choice)
        {
        case 1:
            staffViewActiveOrders();
            break;
        case 2:
            adminViewAllOrders();
            break;
        case 3:
            staffUpdateOrderStatus();
            break;
        case 4:
            staffProcessPayment();
            break;
        case 5:
            menu.displayMenu();
            break;
        case 0:
            cout << "  Logged out.\n";
            running = false;
            break;
        default:
            cout << "  [!] Invalid.\n";
        }
    }
}
void CafeSystem::staffViewActiveOrders() const
{
    cout << "\n  === Active Orders ===\n";
    bool hasActiveOrders = false;
    for (int i = 0; i < orders.getSize(); i++)
        if (orders[i].getStatus() != "Served")
        {
            orders[i].displayOrder();
            hasActiveOrders = true;
        }
    if (!hasActiveOrders)
        cout << "  None.\n";
}
void CafeSystem::staffUpdateOrderStatus()
{
    staffViewActiveOrders();
    int id = getValidInt("  Order ID: ");
    Order *order = findOrder(id);
    if (!order)
    {
        cout << "  [!] Not found.\n";
        return;
    }
    cout << "  Current: " << order->getStatus() << "\n  1.Pending 2.In Preparation 3.Ready 4.Served\n";
    int statusChoice = getValidInt("  New status: ");
    string newStatus;
    switch (statusChoice)
    {
    case 1:
        newStatus = "Pending";
        break;
    case 2:
        newStatus = "In Preparation";
        break;
    case 3:
        newStatus = "Ready";
        break;
    case 4:
        newStatus = "Served";
        break;
    default:
        cout << "  [!] Invalid.\n";
        return;
    }
    try
    {
        order->updateStatus(newStatus);
        saveOrders(dataDir + "orders.txt");
        cout << "  [~] Order #" << id << " -> " << newStatus << endl;
    }
    catch (const exception &e)
    {
        cout << "  [!] " << e.what() << endl;
    }
}
void CafeSystem::staffProcessPayment()
{
    int id = getValidInt("  Order ID: ");
    Order *order = findOrder(id);
    if (!order)
    {
        cout << "  [!] Not found.\n";
        return;
    }
    if (order->getStatus() == "Served")
    {
        cout << "  [!] Already served.\n";
        return;
    }
    order->displayOrder();
    cout << "\n  Total: $" << fixed << setprecision(2) << order->getTotalPrice() << "\n  1.Cash 2.Card\n";
    int paymentMethod = getValidInt("  Method: ");
    if (paymentMethod == 1)
    {
        double cashAmount = getValidDouble("  Cash: $");
        if (cashAmount < order->getTotalPrice())
        {
            cout << "  [!] Insufficient.\n";
            return;
        }
        cout << "  Change: $" << fixed << setprecision(2) << cashAmount - order->getTotalPrice() << endl;
    }
    else
        cout << "  Card accepted.\n";
    order->updateStatus("Served");
    saveOrders(dataDir + "orders.txt");
    cout << "  [+] Payment done! Order #" << id << " served.\n";
}

// ====== CUSTOMER PANEL ======
void CafeSystem::customerPanel(RegisteredCustomer &cust)
{
    bool running = true;
    while (running)
    {
        cout << "\n  +-------------------------------+\n  |   CUSTOMER DASHBOARD           |\n  +-------------------------------+\n";
        cout << "  |  1. Browse Menu                |\n  |  2. Place Order                |\n  |  3. Order History              |\n";
        cout << "  |  4. My Details                 |\n  |  5. Update Details             |\n  |  6. Rate Order                 |\n";
        cout << "  |  7. Loyalty Points             |\n  |  0. Logout                     |\n";
        cout << "  +-------------------------------+\n";
        int choice = getValidInt("  Choice: ");
        switch (choice)
        {
        case 1:
            menu.displayMenu();
            break;
        case 2:
        {
            Order newOrder = createOrder(cust.getName(), "Online");
            if (newOrder.getItemCount() > 0)
            {
                orders.push_back(newOrder);
                cust.placeOrder(newOrder.getOrderID());
                saveOrders(dataDir + "orders.txt");
                saveUsers(dataDir + "users.txt");
            }
            break;
        }
        case 3:
        {
            cust.viewOrderHistory();
            for (int i = 0; i < cust.getOrderHistory().getSize(); i++)
            {
                Order *order = findOrder(cust.getOrderHistory()[i]);
                if (order)
                    order->displayOrder();
            }
            break;
        }
        case 4:
            cust.getDetails();
            break;
        case 5:
        {
            cout << "\n  --- Update Details ---\n";
            string newName, newContact, newEmail;
            cout << "  New name (Enter to skip): ";
            getline(cin, newName);
            cout << "  New contact (Enter to skip): ";
            getline(cin, newContact);
            cout << "  New email (Enter to skip): ";
            getline(cin, newEmail);
            cust.updateDetails(newName, newContact, newEmail);
            saveUsers(dataDir + "users.txt");
            break;
        }
        case 6:
            submitRating(cust.getName());
            break;
        case 7:
            cout << "\n  Loyalty Points: " << cust.getLoyaltyPoints() << endl;
            if (cust.getLoyaltyPoints() >= 100)
                cout << "  Free beverage available! (100pts)\n";
            break;
        case 0:
            saveAllData();
            cout << "  Logged out.\n";
            running = false;
            break;
        default:
            cout << "  [!] Invalid.\n";
        }
    }
}

// ====== GUEST PANEL ======
void CafeSystem::guestPanel()
{
    cout << "\n  === Welcome, Guest! ===\n";
    int tableNumber = getValidInt("  Table number: ");
    Guest guest(tableNumber);
    cout << "  Guest #" << guest.getGuestID() << " | Table " << tableNumber << endl;
    bool running = true;
    while (running)
    {
        cout << "\n  +-------------------------------+\n  |       GUEST MENU               |\n  +-------------------------------+\n";
        cout << "  |  1. Browse Menu                |\n  |  2. Place Order                |\n  |  3. View My Order              |\n";
        cout << "  |  4. Request Bill               |\n  |  5. Rate Order                 |\n  |  0. Leave                      |\n";
        cout << "  +-------------------------------+\n";
        int choice = getValidInt("  Choice: ");
        switch (choice)
        {
        case 1:
            menu.displayMenu();
            break;
        case 2:
        {
            string guestName = "Guest-" + to_string(guest.getGuestID());
            Order newOrder = createOrder(guestName, "Dine-in");
            if (newOrder.getItemCount() > 0)
            {
                orders.push_back(newOrder);
                guest.setCurrentOrderID(newOrder.getOrderID());
                saveOrders(dataDir + "orders.txt");
                cout << "  [+] Order #" << newOrder.getOrderID() << " placed!\n";
            }
            break;
        }
        case 3:
        {
            int orderID = guest.getCurrentOrderID();
            if (orderID == -1)
            {
                cout << "  [!] No order yet.\n";
            }
            else
            {
                Order *order = findOrder(orderID);
                if (order)
                    order->displayOrder();
                else
                    cout << "  [!] Not found.\n";
            }
            break;
        }
        case 4:
        {
            int orderID = guest.getCurrentOrderID();
            if (orderID == -1)
            {
                cout << "  [!] No order.\n";
            }
            else
            {
                Order *order = findOrder(orderID);
                if (order)
                {
                    cout << "\n  ======== YOUR BILL ========\n";
                    order->displayOrder();
                    double tax = order->getTotalPrice() * 0.15, total = order->getTotalPrice() + tax;
                    cout << "  Subtotal: $" << fixed << setprecision(2) << order->getTotalPrice() << "\n  Tax(15%): $" << tax << "\n  TOTAL:    $" << total << "\n  Thank you!\n";
                }
            }
            break;
        }
        case 5:
        {
            string guestName = "Guest-" + to_string(guest.getGuestID());
            submitRating(guestName);
            break;
        }
        case 0:
            cout << "  Goodbye!\n";
            running = false;
            break;
        default:
            cout << "  [!] Invalid.\n";
        }
    }
}

// ====== ORDER & RATING ======
Order CafeSystem::createOrder(const string &name, const string &type)
{
    Order newOrder(nextOrderID, name, type);
    menu.displayMenu();
    cout << "\n  --- Add items (0 to finish) ---\n";
    addItemsToOrder(newOrder);
    if (newOrder.getItemCount() > 0)
    {
        newOrder.displayOrder();
        nextOrderID++;
    }
    else
        cout << "  [!] No items. Cancelled.\n";
    return newOrder;
}
void CafeSystem::addItemsToOrder(Order &order)
{
    while (true)
    {
        int id = getValidInt("\n  Item ID (0=done): ");
        if (id == 0)
            break;
        MenuItem *item = menu.searchbynum(id);
        if (!item)
        {
            cout << "  [!] Not found.\n";
            continue;
        }
        try
        {
            order.addItem(*item);
            cout << "  [+] " << item->getNameItem() << " ($" << fixed << setprecision(2) << item->getPrice() << ")\n";
            cout << "  Total: $" << order.getTotalPrice() << endl;
        }
        catch (const exception &e)
        {
            cout << "  [!] " << e.what() << endl;
        }
    }
}
void CafeSystem::submitRating(const string &name)
{
    int orderID = getValidInt("  Order ID to rate: ");
    Order *order = findOrder(orderID);
    if (!order)
    {
        cout << "  [!] Not found.\n";
        return;
    }
    int ratingValue;
    while (true)
    {
        ratingValue = getValidInt("  Rating (1-5): ");
        if (ratingValue >= 1 && ratingValue <= 5)
            break;
        cout << "  [!] 1-5 only.\n";
    }
    string feedback = getValidString("  Feedback: ");
    try
    {
        Rating newRating(orderID, name, ratingValue, feedback);
        ratings.push_back(newRating);
        saveRatings(dataDir + "ratings.txt");
        cout << "  [+] Thanks!\n";
        newRating.displayRating();
    }
    catch (const exception &e)
    {
        cout << "  [!] " << e.what() << endl;
    }
}

// ====== FILE I/O ======
void CafeSystem::loadAllData()
{
    menu.loadFromFile(dataDir + "menu.txt");
    loadUsers(dataDir + "users.txt");
    loadOrders(dataDir + "orders.txt");
    loadRatings(dataDir + "ratings.txt");
}
void CafeSystem::saveAllData()
{
    try
    {
        menu.savetoFile(dataDir + "menu.txt");
        saveUsers(dataDir + "users.txt");
        saveOrders(dataDir + "orders.txt");
        saveRatings(dataDir + "ratings.txt");
    }
    catch (const exception &e)
    {
        cout << "  [!] Save error: " << e.what() << endl;
    }
}
void CafeSystem::loadUsers(const string &filename)
{
    ifstream file(filename.c_str());
    if (!file.is_open())
        return;
    string line;
    while (getline(file, line))
    {
        if (line.empty())
            continue;
        stringstream lineStream(line);
        string role, idStr, name, password, contact, email, pointsStr, historyStr;
        getline(lineStream, role, '|');
        getline(lineStream, idStr, '|');
        getline(lineStream, name, '|');
        getline(lineStream, password, '|');
        getline(lineStream, contact, '|');
        getline(lineStream, email, '|');
        getline(lineStream, pointsStr, '|');
        getline(lineStream, historyStr);
        try
        {
            int id = stoi(idStr);
            if (id >= nextUserID)
                nextUserID = id + 1;
            if (role == "admin")
            {
                Admin adminUser(id, name, password);
                admins.push_back(adminUser);
            }
            else if (role == "staff")
            {
                Staff staffUser(id, name, password);
                staffMembers.push_back(staffUser);
            }
            else if (role == "customer")
            {
                int points = pointsStr.empty() ? 0 : stoi(pointsStr);
                RegisteredCustomer customer(id, name, password, contact, email, points);
                if (!historyStr.empty())
                {
                    stringstream historyStream(historyStr);
                    string orderIdStr;
                    DynamicArray<int> history;
                    while (getline(historyStream, orderIdStr, ','))
                    {
                        if (!orderIdStr.empty())
                            history.push_back(stoi(orderIdStr));
                    }
                    customer.setOrderHistory(history);
                }
                customers.push_back(customer);
            }
        }
        catch (...)
        {
            continue;
        }
    }
    file.close();
}
void CafeSystem::saveUsers(const string &filename) const
{
    ofstream file(filename.c_str());
    if (!file.is_open())
        return;
    for (int i = 0; i < admins.getSize(); i++)
        file << "admin|" << admins[i].getUserID() << "|" << admins[i].getName() << "|" << admins[i].getPassword() << "|0|none|0|" << endl;
    for (int i = 0; i < staffMembers.getSize(); i++)
        file << "staff|" << staffMembers[i].getUserID() << "|" << staffMembers[i].getName() << "|" << staffMembers[i].getPassword() << "|0|none|0|" << endl;
    for (int i = 0; i < customers.getSize(); i++)
    {
        file << "customer|" << customers[i].getUserID() << "|" << customers[i].getName() << "|" << customers[i].getPassword() << "|" << customers[i].getContactNumber() << "|" << customers[i].getEmail() << "|" << customers[i].getLoyaltyPoints() << "|";
        const DynamicArray<int> &history = customers[i].getOrderHistory();
        for (int j = 0; j < history.getSize(); j++)
        {
            file << history[j];
            if (j < history.getSize() - 1)
                file << ",";
        }
        file << endl;
    }
    file.close();
}
void CafeSystem::loadOrders(const string &filename)
{
    ifstream file(filename.c_str());
    if (!file.is_open())
        return;
    string line;
    while (getline(file, line))
    {
        if (line.empty())
            continue;
        stringstream lineStream(line);
        string idStr, customerName, orderType, status, totalStr, itemsStr;
        getline(lineStream, idStr, '|');
        getline(lineStream, customerName, '|');
        getline(lineStream, orderType, '|');
        getline(lineStream, status, '|');
        getline(lineStream, totalStr, '|');
        getline(lineStream, itemsStr);
        try
        {
            int id = stoi(idStr);
            if (id >= nextOrderID)
                nextOrderID = id + 1;
            Order order;
            order.setOrderID(id);
            order.setCustomerName(customerName);
            order.setOrderType(orderType);
            order.setStatus(status);
            if (!itemsStr.empty())
            {
                stringstream itemsStream(itemsStr);
                string token;
                while (getline(itemsStream, token, ','))
                {
                    stringstream tokenStream(token);
                    string itemId, itemName, itemPrice;
                    getline(tokenStream, itemId, ':');
                    getline(tokenStream, itemName, ':');
                    getline(tokenStream, itemPrice, ':');
                    if (!itemId.empty() && !itemName.empty() && !itemPrice.empty())
                    {
                        MenuItem menuItem(stoi(itemId), itemName, "", "", stod(itemPrice), true);
                        order.addItem(menuItem);
                    }
                }
            }
            orders.push_back(order);
        }
        catch (...)
        {
            continue;
        }
    }
    file.close();
}
void CafeSystem::saveOrders(const string &filename) const
{
    ofstream file(filename.c_str());
    if (!file.is_open())
        return;
    for (int i = 0; i < orders.getSize(); i++)
    {
        file << orders[i].getOrderID() << "|" 
             << orders[i].getCustomerName() << "|" 
             << orders[i].getOrderType() << "|" 
             << orders[i].getStatus() << "|" 
             << fixed << setprecision(2) << orders[i].getTotalPrice() << "|";
        const DynamicArray<MenuItem> &items = orders[i].getItems(); 
        for (int j = 0; j < items.getSize(); j++)
        {
            file << items[j].getId() << ":" 
                 << items[j].getNameItem() << ":" 
                 << fixed << setprecision(2) << items[j].getPrice();

            if (j < items.getSize() - 1)
                file << ",";
        }
        file << endl;
    }
    file.close();
}
void CafeSystem::loadRatings(const string &filename)
{
    ifstream file(filename.c_str());
    if (!file.is_open())
        return;
    string line;
    while (getline(file, line))
    {
        if (line.empty())
            continue;
        stringstream lineStream(line);
        string orderIdStr, customerName, ratingStr, feedback;
        getline(lineStream, orderIdStr, '|');
        getline(lineStream, customerName, '|');
        getline(lineStream, ratingStr, '|');
        getline(lineStream, feedback);
        try
        {
            Rating newRating(stoi(orderIdStr), customerName, stoi(ratingStr), feedback);
            ratings.push_back(newRating);
        }
        catch (...)
        {
            continue;
        }
    }
    file.close();
}
void CafeSystem::saveRatings(const string &filename) const
{
    ofstream file(filename.c_str());
    if (!file.is_open())
        return;
    for (int i = 0; i < ratings.getSize(); i++)
        file << ratings[i].getOrderID() << "|" << ratings[i].getCustomerName() << "|" << ratings[i].getRating() << "|" << ratings[i].getFeedback() << endl;
    file.close();
}
