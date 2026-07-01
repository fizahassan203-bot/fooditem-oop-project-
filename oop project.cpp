#include <iostream>
using namespace std;

//===================== BASE CLASS =====================
class User {
protected:
    string name;

public:
    virtual void showRole() {
        cout << "User Name: " << name << endl;
    }

    virtual ~User() {
        cout << "\nUser destroyed" << endl;
    }
};

//===================== INHERITANCE =====================
class Customer : public User {
public:
    void input() {
        cout << "Enter Customer Name: ";
        cin >> name;
    }

    void showRole() override {
        cout << "\nWelcome " << name << "!" << endl;
    }
};

//===================== FOOD ITEM =====================
class FoodItem {
public:
    string foodName;
    int price;
};

//===================== AGGREGATION =====================
class Restaurant {
public:
    FoodItem* menu;
    int menuSize;

    Restaurant(FoodItem* m, int size) {
        menu = m;
        menuSize = size;
    }

    void showMenu() {
        cout << "\n========== RESTAURANT MENU ==========\n";
        for (int i = 0; i < menuSize; i++) {
            cout << i + 1 << ". "
                 << menu[i].foodName
                 << " (" << menu[i].price << " Rs)"
                 << endl;
        }
    }
};

//===================== ABSTRACT CLASS =====================
class Payment {
public:
    virtual void pay() = 0;
    virtual ~Payment() {}
};

//===================== POLYMORPHISM =====================
class CashPayment : public Payment {
public:
    void pay() override {
        cout << "Payment Method : CASH" << endl;
        cout << "Payment Successful!" << endl;
    }
};

class OnlinePayment : public Payment {
public:
    void pay() override {
        cout << "Payment Method : ONLINE" << endl;
        cout << "Payment Successful!" << endl;
    }
};

//===================== OPERATOR OVERLOADING =====================
class Bill {
public:
    int total;

    Bill(int t = 0) {
        total = t;
    }

    Bill operator+(Bill b) {
        return Bill(total + b.total);
    }

    friend void showBill(Bill b);
};

void showBill(Bill b) {
    cout << "\n========== BILL ==========" << endl;
    cout << "Total Bill = " << b.total << " Rs" << endl;
}

//===================== COMPOSITION =====================
class Order {
public:
    FoodItem item;
    Payment* payment;

    Order(FoodItem f, Payment* p) {
        item = f;
        payment = p;
    }

    void processOrder() {
        cout << "\n========== ORDER DETAILS ==========" << endl;
        cout << "Food  : " << item.foodName << endl;
        cout << "Price : " << item.price << " Rs" << endl;
        payment->pay();
    }
};

//===================== FRIEND CLASS =====================
class Admin {
public:
    void accessBill(Bill b) {
        cout << "Admin Accessed Bill = " << b.total << " Rs" << endl;
    }
};

//===================== CLASS TEMPLATE =====================
template <class T>
class Data {
public:
    T value;

    Data(T v) {
        value = v;
    }

    void show() {
        cout << "\nTemplate Data : " << value << endl;
    }
};

//===================== FUNCTION TEMPLATE =====================
template <typename T>
T add(T a, T b) {
    return a + b;
}

//===================== MAIN =====================
int main() {

    try {

        Customer c;
        c.input();
        c.showRole();

        // Menu
        FoodItem menu[5] = {
            {"Burger",150},
            {"Pizza",500},
            {"Pasta",350},
            {"Fries",100},
            {"Coke",50}
        };

        Restaurant r(menu,5);
        r.showMenu();

        int choice;

        cout << "\nSelect Your Food (1-5): ";
        cin >> choice;

        while(choice < 1 || choice > 5)
        {
            cout << "Invalid Choice! Enter Again: ";
            cin >> choice;
        }

        FoodItem selectedFood = menu[choice-1];

        cout << "\n========== SELECTED ITEM ==========" << endl;
        cout << "Food  : " << selectedFood.foodName << endl;
        cout << "Price : " << selectedFood.price << " Rs" << endl;

        int payChoice;

        cout << "\nSelect Payment Method" << endl;
        cout << "1. Cash" << endl;
        cout << "2. Online" << endl;
        cout << "Enter Choice: ";
        cin >> payChoice;

        Payment* p;

        if(payChoice == 1)
            p = new CashPayment();
        else
            p = new OnlinePayment();

        Order o(selectedFood,p);
        o.processOrder();

        Bill b(selectedFood.price);

        showBill(b);

        Admin a;
        a.accessBill(b);

        Data<string> d("Order Saved Successfully");
        d.show();

        cout << "\nFunction Template Example (10 + 20) = "
             << add(10,20) << endl;

        delete p;
    }

    catch(const char* msg)
    {
        cout << "Exception : " << msg << endl;
    }

    return 0;
}
