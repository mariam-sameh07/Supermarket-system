# Cafe Ordering System — Class Reference

A complete explanation of every class, variable, and function in the project.

---

## 1. DynamicArray\<T\> (Template Class)

**File:** `DynamicArray.h`
**Purpose:** Custom replacement for `std::vector`. Manages a dynamically allocated array that grows automatically.
**OOP Concepts:** Dynamic memory allocation, Rule of Three, Template class, Operator overloading.

### Private Variables

| Variable   | Type  | Description                                            |
| ---------- | ----- | ------------------------------------------------------ |
| `data`     | `T*`  | Pointer to the dynamically allocated array on the heap |
| `size`     | `int` | Number of elements currently stored                    |
| `capacity` | `int` | Total allocated space (always >= size)                 |

### Private Methods

| Method     | Description                                                                                                       |
| ---------- | ----------------------------------------------------------------------------------------------------------------- |
| `resize()` | Doubles the capacity when the array is full. Creates a new bigger array, copies all elements, deletes the old one |

### Public Methods

| Method                                    | Return          | Description                                                                            |
| ----------------------------------------- | --------------- | -------------------------------------------------------------------------------------- |
| `DynamicArray()`                          | —               | Default constructor. Sets data to nullptr, size and capacity to 0                      |
| `DynamicArray(const DynamicArray& other)` | —               | **Copy constructor** (Rule of Three). Creates a deep copy of another array             |
| `operator=(const DynamicArray& other)`    | `DynamicArray&` | **Assignment operator** (Rule of Three). Deep copies another array into this one       |
| `~DynamicArray()`                         | —               | **Destructor** (Rule of Three). Frees the dynamically allocated memory with `delete[]` |
| `push_back(const T& item)`                | `void`          | Adds an element to the end. Calls `resize()` if full                                   |
| `erase(int index)`                        | `void`          | Removes element at the given index by shifting elements left                           |
| `operator[](int index)`                   | `T&`            | Access element by index (read/write). Throws if out of range                           |
| `operator[](int index) const`             | `const T&`      | Access element by index (read only)                                                    |
| `getSize()`                               | `int`           | Returns the number of elements currently stored                                        |
| `isEmpty()`                               | `bool`          | Returns true if the array has no elements                                              |
| `clear()`                                 | `void`          | Deletes all memory, resets size and capacity to 0                                      |

---

## 2. User (Base Class)

**Files:** `User.h`, `User.cpp`
**Purpose:** Base class for all system users (Admin, Staff, RegisteredCustomer). Provides login and common user data.
**OOP Concepts:** Encapsulation, Abstraction, Polymorphism (virtual methods).

### Private Variables

| Variable   | Type     | Description                    |
| ---------- | -------- | ------------------------------ |
| `userID`   | `int`    | Unique identifier for the user |
| `name`     | `string` | User's name (used as login username and display name) |
| `password` | `string` | Login password                 |

### Public Methods

| Method                      | Return   | Description                                                                |
| --------------------------- | -------- | -------------------------------------------------------------------------- |
| `User()`                    | —        | Default constructor. Sets ID to 0, strings to empty                        |
| `User(int, string, string)` | —        | Parameterized constructor. Sets ID, name, password                         |
| `virtual ~User()`           | —        | Virtual destructor (needed for proper inheritance cleanup)                 |
| `getUserID()`               | `int`    | Returns the user ID                                                        |
| `getName()`                 | `string` | Returns the name                                                           |
| `getPassword()`             | `string` | Returns the password                                                       |
| `setUserID(int)`            | `void`   | Sets the user ID                                                           |
| `setName(string)`           | `void`   | Sets the name                                                              |
| `setPassword(string)`       | `void`   | Sets the password                                                          |
| `virtual getDetails()`      | `void`   | Prints user info. **Virtual** — overridden by child classes (polymorphism) |
| `virtual getRole()`         | `string` | Returns "User". **Virtual** — overridden by child classes                  |
| `login(string, string)`     | `bool`   | Checks if given name and password match stored values                      |

---

## 3. Admin (Inherits User)

**Files:** `Admin.h`, `Admin.cpp`
**Purpose:** Administrator who can manage the menu, customers, and view reports.
**OOP Concepts:** Inheritance, Polymorphism.

### Private Variables

*None — uses inherited variables from User (userID, name, password).*

### Public Methods

| Method                          | Return   | Description                                                        |
| ------------------------------- | -------- | ------------------------------------------------------------------ |
| `Admin()`                       | —        | Default constructor, calls User()                                  |
| `Admin(int, string, string)`    | —        | Sets ID, name, password via User constructor                       |
| `~Admin() override`             | —        | Destructor                                                         |
| `getDetails() override`         | `void`   | Prints admin details (overrides User's version — **polymorphism**) |
| `getRole() override`            | `string` | Returns "Admin" (overrides User's version)                         |

---

## 4. Staff (Inherits User)

**Files:** `Staff.h`, `Staff.cpp`
**Purpose:** Staff member who manages orders and processes payments.
**OOP Concepts:** Inheritance, Polymorphism.

### Private Variables

*None — uses inherited variables from User (userID, name, password).*

### Public Methods

| Method                          | Return   | Description                             |
| ------------------------------- | -------- | --------------------------------------- |
| `Staff()`                       | —        | Default constructor, calls User()       |
| `Staff(int, string, string)`    | —        | Sets ID, name, password via User constructor |
| `~Staff() override`             | —        | Destructor                              |
| `getDetails() override`         | `void`   | Prints staff details (**polymorphism**) |
| `getRole() override`            | `string` | Returns "Staff"                         |

---

## 5. RegisteredCustomer (Inherits User)

**Files:** `RegisteredCustomer.h`, `RegisteredCustomer.cpp`
**Purpose:** A registered customer who can login, place orders, earn loyalty points, and rate orders.
**OOP Concepts:** Inheritance, Polymorphism, Composition (uses DynamicArray).

### Private Variables

| Variable        | Type                | Description                                |
| --------------- | ------------------- | ------------------------------------------ |
| `contactNumber` | `string`            | Phone number                               |
| `email`         | `string`            | Email address                              |
| `loyaltyPoints` | `int`               | Accumulated loyalty points (10 per order)  |
| `orderHistory`  | `DynamicArray<int>` | List of order IDs this customer has placed |

*Also inherits from User: userID, name, password.*

### Public Methods

| Method                                                        | Return                     | Description                                           |
| ------------------------------------------------------------- | -------------------------- | ----------------------------------------------------- |
| `RegisteredCustomer()`                                        | —                          | Default constructor                                   |
| `RegisteredCustomer(int, string, string, string, string, int)`| —                          | Sets ID, name, password, contact, email, points       |
| `~RegisteredCustomer() override`                              | —                          | Destructor                                            |
| `placeOrder(int orderID)`                                     | `void`                     | Adds order ID to history and awards 10 loyalty points |
| `viewOrderHistory()`                                          | `void`                     | Prints all past order IDs                             |
| `getDetails() override`                                       | `void`                     | Prints full customer info (**polymorphism**)          |
| `updateDetails(string, string, string)`                       | `void`                     | Updates name, contact, email (skips empty strings)    |
| `getRole() override`                                          | `string`                   | Returns "Customer"                                    |
| `updateLoyaltyPoints(int)`                                    | `void`                     | Adds/subtracts points (cannot go below 0)             |
| `getLoyaltyPoints()`                                          | `int`                      | Returns current points                                |
| `getContactNumber()`                                          | `string`                   | Returns phone number                                  |
| `getEmail()`                                                  | `string`                   | Returns email                                         |
| `getOrderHistory()`                                           | `const DynamicArray<int>&` | Returns reference to order history array              |
| `setContactNumber(string)`                                    | `void`                     | Sets the contact number                               |
| `setEmail(string)`                                            | `void`                     | Sets the email address                                |
| `setOrderHistory(DynamicArray<int>&)`                         | `void`                     | Replaces order history (used when loading from file)  |

---

## 6. Guest

**Files:** `Guest.h`, `Guest.cpp`
**Purpose:** Walk-in customer who doesn't need to login. Gets a temporary ID and table number.
**OOP Concepts:** Encapsulation, Static members.

### Private Variables

| Variable         | Type         | Description                                                                 |
| ---------------- | ------------ | --------------------------------------------------------------------------- |
| `guestID`        | `int`        | Unique guest ID (auto-assigned)                                             |
| `tableNumber`    | `int`        | Table where the guest is seated                                             |
| `currentOrderID` | `int`        | ID of the guest's active order (-1 if none)                                 |
| `nextGuestID`    | `static int` | **Static** — shared counter starting at 1000, increments for each new guest |

### Public Methods

| Method                   | Return | Description                                                   |
| ------------------------ | ------ | ------------------------------------------------------------- |
| `Guest()`                | —      | Default constructor. Auto-assigns guestID from static counter |
| `Guest(int table)`       | —      | Constructor with table number                                 |
| `~Guest()`               | —      | Destructor                                                    |
| `getGuestID()`           | `int`  | Returns the guest ID                                          |
| `getTableNumber()`       | `int`  | Returns the table number                                      |
| `getCurrentOrderID()`    | `int`  | Returns active order ID (-1 if none)                          |
| `setTableNumber(int)`    | `void` | Sets the table number                                         |
| `setCurrentOrderID(int)` | `void` | Sets the current order ID                                     |
| `displayInfo()`          | `void` | Prints guest ID and table number                              |

---

## 7. MenuItem

**Files:** `MenuItem.h`, `MenuItem.cpp`
**Purpose:** Represents a single item on the menu (food or drink).
**OOP Concepts:** Encapsulation (private data, public interface).

### Private Variables

| Variable       | Type     | Description                                                |
| -------------- | -------- | ---------------------------------------------------------- |
| `itemID`       | `int`    | Unique menu item ID                                        |
| `name`         | `string` | Item name (e.g., "Beef Burger")                            |
| `category`     | `string` | One of: Appetizer, Main Course, Dessert, Beverage, Special |
| `description`  | `string` | Short description of the item                              |
| `price`        | `double` | Price in dollars                                           |
| `availability` | `bool`   | True if currently available for ordering                   |

### Public Methods

| Method                                                  | Return  | Description                                   |
| ------------------------------------------------------- | ------- | --------------------------------------------- |
| `MenuItem()`                                            | —       | Default constructor                           |
| `MenuItem(int, string, string, string, double, bool)`   | —       | Full parameterized constructor                |
| `~MenuItem()`                                           | —       | Destructor                                    |
| `getDetails()`                                          | `void`  | Prints detailed item info (multi-line)        |
| `displayItem()`                                         | `void`  | Prints item in table row format (single line) |
| `updateDetails(string, string, string, double)`         | `void`  | Updates name, category, description, price    |
| `setAvailability(bool)`                                 | `void`  | Marks item as available or sold out           |
| `getItemID/getName/getCategory/getDescription/getPrice` | various | Getter methods                                |
| `isAvailable()`                                         | `bool`  | Returns availability status                   |
| `setItemID/setName/setCategory/setDescription/setPrice` | `void`  | Setter methods                                |

---

## 8. Menu

**Files:** `Menu.h`, `Menu.cpp`
**Purpose:** Manages the collection of all menu items. Handles display, search, and file I/O.
**OOP Concepts:** Composition (owns a DynamicArray of MenuItems), File I/O.

### Private Variables

| Variable     | Type                     | Description                             |
| ------------ | ------------------------ | --------------------------------------- |
| `items`      | `DynamicArray<MenuItem>` | The collection of all menu items        |
| `nextItemID` | `int`                    | Auto-increment counter for new item IDs |

### Public Methods

| Method                     | Return                          | Description                                    |
| -------------------------- | ------------------------------- | ---------------------------------------------- |
| `Menu()`                   | —                               | Constructor. Sets nextItemID to 1              |
| `~Menu()`                  | —                               | Destructor                                     |
| `addItem(const MenuItem&)` | `void`                          | Adds an item to the menu                       |
| `removeItem(int itemID)`   | `void`                          | Removes item by ID. Throws if not found        |
| `displayMenu()`            | `void`                          | Prints the full menu grouped by category       |
| `findItem(int itemID)`     | `MenuItem*`                     | Returns pointer to item, or null if not found  |
| `findItem(int) const`      | `const MenuItem*`               | Const version for read-only access             |
| `loadFromFile(string)`     | `void`                          | Reads menu items from pipe-delimited text file |
| `saveToFile(string)`       | `void`                          | Writes menu items to pipe-delimited text file  |
| `getItems()`               | `const DynamicArray<MenuItem>&` | Returns reference to the items array           |
| `getNextItemID()`          | `int`                           | Returns and increments the ID counter          |
| `getItemCount()`           | `int`                           | Returns the number of items                    |

---

## 9. Order

**Files:** `Order.h`, `Order.cpp`
**Purpose:** Represents a customer order containing one or more menu items.
**OOP Concepts:** Encapsulation, Composition (contains a DynamicArray of MenuItems).

### Private Variables

| Variable       | Type                     | Description                                            |
| -------------- | ------------------------ | ------------------------------------------------------ |
| `orderID`      | `int`                    | Unique order number                                    |
| `customerName` | `string`                 | Name of the customer who placed the order              |
| `items`        | `DynamicArray<MenuItem>` | Items included in this order                           |
| `status`       | `string`                 | One of: "Pending", "In Preparation", "Ready", "Served" |
| `totalPrice`   | `double`                 | Sum of all item prices                                 |
| `orderType`    | `string`                 | "Dine-in" or "Online"                                  |

### Public Methods

| Method                           | Return                          | Description                                                         |
| -------------------------------- | ------------------------------- | ------------------------------------------------------------------- |
| `Order()`                        | —                               | Default constructor. Status="Pending", totalPrice=0, type="Dine-in" |
| `Order(int, string, string)`     | —                               | Creates order with ID, customer name, and type                      |
| `~Order()`                       | —                               | Destructor                                                          |
| `addItem(const MenuItem&)`       | `void`                          | Adds an item. Throws if item is unavailable. Recalculates total     |
| `removeItem(int itemID)`         | `void`                          | Removes item by ID. Throws if not found. Recalculates total        |
| `calculateTotal()`               | `double`                        | Sums up prices of all items. Returns total                          |
| `displayOrder()`                 | `void`                          | Prints a formatted order receipt with all details                   |
| `updateStatus(string)`           | `void`                          | Changes order status. Throws if status string is invalid            |
| `getOrderID()`                   | `int`                           | Returns the order ID                                                |
| `getCustomerName()`              | `string`                        | Returns the customer name                                           |
| `getStatus()`                    | `string`                        | Returns the order status                                            |
| `getTotalPrice()`                | `double`                        | Returns the total price                                             |
| `getOrderType()`                 | `string`                        | Returns the order type                                              |
| `getItems()`                     | `const DynamicArray<MenuItem>&` | Returns reference to items in the order                             |
| `getItemCount()`                 | `int`                           | Returns number of items                                             |
| `setOrderID(int)`                | `void`                          | Sets the order ID                                                   |
| `setCustomerName(string)`        | `void`                          | Sets the customer name                                              |
| `setTotalPrice(double)`          | `void`                          | Sets the total price                                                |
| `setStatus(string)`              | `void`                          | Sets the status                                                     |
| `setOrderType(string)`           | `void`                          | Sets the order type                                                 |

---

## 10. Rating

**Files:** `Rating.h`, `Rating.cpp`
**Purpose:** Stores a customer's rating and feedback for a specific order. **(Bonus feature)**
**OOP Concepts:** Encapsulation, Exception handling.

### Private Variables

| Variable       | Type     | Description                   |
| -------------- | -------- | ----------------------------- |
| `orderID`      | `int`    | The order being rated         |
| `customerName` | `string` | Who submitted the rating      |
| `rating`       | `int`    | Star rating from 1 to 5       |
| `feedback`     | `string` | Written feedback text         |

### Public Methods

| Method                                            | Return  | Description                                                   |
| ------------------------------------------------- | ------- | ------------------------------------------------------------- |
| `Rating()`                                        | —       | Default constructor                                           |
| `Rating(int, string, int, string)`                | —       | Full constructor. Throws if rating is not 1-5                 |
| `~Rating()`                                       | —       | Destructor                                                    |
| `displayRating()`                                 | `void`  | Prints rating with star visualization (e.g., `***..` for 3/5) |
| `getOrderID()`                                    | `int`   | Returns the order ID                                          |
| `getCustomerName()`                               | `string`| Returns the customer name                                     |
| `getRating()`                                     | `int`   | Returns the rating value                                      |
| `getFeedback()`                                   | `string`| Returns the feedback text                                     |
| `setRating(int)`                                  | `void`  | Sets rating. Throws if not 1-5                                |
| `setFeedback(string)`                             | `void`  | Sets the feedback text                                        |

---

## 11. CafeSystem (Main Controller)

**Files:** `CafeSystem.h`, `CafeSystem.cpp`
**Purpose:** The central controller that ties everything together. Handles all menus, panels, user interactions, and file I/O.
**OOP Concepts:** Composition (owns Menu, DynamicArrays of users/orders/ratings), Abstraction.

### Private Variables

| Variable       | Type                               | Description                          |
| -------------- | ---------------------------------- | ------------------------------------ |
| `menu`         | `Menu`                             | The restaurant menu                  |
| `orders`       | `DynamicArray<Order>`              | All orders in the system             |
| `admins`       | `DynamicArray<Admin>`              | All admin accounts                   |
| `staffMembers` | `DynamicArray<Staff>`              | All staff accounts                   |
| `customers`    | `DynamicArray<RegisteredCustomer>` | All registered customers             |
| `ratings`      | `DynamicArray<Rating>`             | All customer ratings                 |
| `nextOrderID`  | `int`                              | Counter for generating new order IDs |
| `nextUserID`   | `int`                              | Counter for generating new user IDs  |
| `dataDir`      | `string`                           | Path to the data folder ("data/")    |

### Input Validation (Private)

| Method                       | Return   | Description                                            |
| ---------------------------- | -------- | ------------------------------------------------------ |
| `getValidInt(string msg)`    | `int`    | Keeps asking until user enters a valid integer         |
| `getValidString(string msg)` | `string` | Keeps asking until user enters a non-empty string      |
| `getValidDouble(string msg)` | `double` | Keeps asking until user enters a valid positive number |
| `clearInput()`               | `void`   | Clears cin error flags and discards bad input          |
| `pauseScreen()`              | `void`   | Waits for user to press Enter                          |

### UI Methods (Private)

| Method           | Description                                                        |
| ---------------- | ------------------------------------------------------------------ |
| `showBanner()`   | Displays the welcome banner                                        |
| `showMainMenu()` | Displays the role selection menu (Admin/Staff/Customer/Guest/Exit) |

### Panel Methods (Private)

| Method                               | Description                                                                |
| ------------------------------------ | -------------------------------------------------------------------------- |
| `adminPanel(Admin&)`                 | Admin dashboard: menu management, customer management, reports, ratings    |
| `staffPanel(Staff&)`                 | Staff dashboard: view orders, update status, process payments              |
| `customerPanel(RegisteredCustomer&)` | Customer dashboard: browse menu, place orders, view history, rate, loyalty |
| `guestPanel()`                       | Guest dashboard: browse menu, order, view bill, rate                       |

### Admin Operations (Private)

| Method                      | Description                                                    |
| --------------------------- | -------------------------------------------------------------- |
| `adminAddMenuItem()`        | Prompts for item details and adds to menu                      |
| `adminRemoveMenuItem()`     | Displays menu, prompts for ID, removes item                    |
| `adminAddCustomer()`        | Registers a new customer account                               |
| `adminRemoveCustomer()`     | Removes a customer by ID                                       |
| `adminViewAllOrders()`      | Displays all orders in the system                              |
| `adminViewSalesReport()`    | Shows total orders, revenue, served/pending counts, avg rating |
| `adminViewAllCustomers()`   | Shows table of all registered customers                        |
| `adminToggleAvailability()` | Switches a menu item between Available and Unavailable         |

### Staff Operations (Private)

| Method                     | Description                                                                   |
| -------------------------- | ----------------------------------------------------------------------------- |
| `staffViewActiveOrders()`  | Shows only non-served orders                                                  |
| `staffUpdateOrderStatus()` | Changes an order's status (Pending → In Preparation → Ready → Served)         |
| `staffProcessPayment()`    | Handles cash (with change calculation) or card payment, marks order as Served |

### Order & Rating Operations (Private)

| Method                                  | Description                                                 |
| --------------------------------------- | ----------------------------------------------------------- |
| `createOrder(string name, string type)` | Creates a new order, lets user add items, returns the order |
| `addItemsToOrder(Order&)`               | Loop: user enters item IDs until they enter 0               |
| `submitRating(string name)`             | Prompts for order ID, star rating (1-5), and feedback text  |
| `findOrder(int orderID)`                | Searches orders array, returns pointer or null              |

### File I/O (Private)

| Method                         | Description                                                     |
| ------------------------------ | --------------------------------------------------------------- |
| `loadAllData()`                | Calls all load methods (menu, users, orders, ratings)           |
| `saveAllData()`                | Calls all save methods                                          |
| `loadUsers(string filename)`   | Reads users.txt, creates Admin/Staff/RegisteredCustomer objects |
| `saveUsers(string filename)`   | Writes all users to pipe-delimited file                         |
| `loadOrders(string filename)`  | Reads orders.txt, reconstructs Order objects with their items   |
| `saveOrders(string filename)`  | Writes all orders to pipe-delimited file                        |
| `loadRatings(string filename)` | Reads ratings.txt                                               |
| `saveRatings(string filename)` | Writes all ratings to pipe-delimited file                       |

### Public Methods

| Method          | Description                                                             |
| --------------- | ----------------------------------------------------------------------- |
| `CafeSystem()`  | Constructor. Sets nextOrderID=1, nextUserID=10, dataDir="data/"         |
| `~CafeSystem()` | Destructor. Automatically saves all data before program exits           |
| `run()`         | **Main entry point.** Loads data, shows banner, runs the main menu loop |

---

## OOP Concepts Summary

| Concept                  | Where It's Used                                                              |
| ------------------------ | ---------------------------------------------------------------------------- |
| **Encapsulation**        | Every class has private data with public getters/setters                     |
| **Inheritance**          | Admin, Staff, RegisteredCustomer all inherit from User                       |
| **Polymorphism**         | `getDetails()` and `getRole()` are virtual in User, overridden in each child |
| **Abstraction**          | CafeSystem hides all complexity behind `run()`                               |
| **Composition**          | Menu has MenuItems, Order has MenuItems, CafeSystem has everything           |
| **Dynamic Memory**       | DynamicArray uses `new[]`/`delete[]` with Rule of Three                      |
| **Exception Handling**   | try/catch in file I/O, order operations, rating validation                   |
| **Static Members**       | Guest::nextGuestID                                                           |
| **Operator Overloading** | DynamicArray::operator[] and operator=                                       |
| **File I/O**             | All data persisted to text files in data/ folder                             |
