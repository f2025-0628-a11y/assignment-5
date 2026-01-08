#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

struct Order
{
    int orderId;
    string customerName;
    int items;
    double price;
};

double calculateTotal(int items, double price)
{
    return items * price;
}

int main()
{
    vector<Order> orders;
    int n;

    cout << "Enter number of orders: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        Order o;

        cout << "Enter order ID: ";
        cin >> o.orderId;

        cout << "Enter customer name: ";
        cin >> o.customerName;

        cout << "Enter number of items: ";
        cin >> o.items;

        cout << "Enter price per item: ";
        cin >> o.price;

        if (o.items <= 0 || o.price <= 0)
        {
            cout << "Invalid input. Items and price must be positive.\n";
            i--;
            continue;
        }

        orders.push_back(o);
    }

    ofstream outFile("priority_orders.txt");

    if (!outFile)
    {
        cout << "Could not open file for writing\n";
        return 0;
    }

    for (int i = 0; i < orders.size(); i++)
    {
        double total = calculateTotal(orders[i].items, orders[i].price);

        if (total > 5000)
        {
            outFile << orders[i].orderId << " "
                    << orders[i].customerName << " "
                    << orders[i].items << " "
                    << orders[i].price << " "
                    << total << endl;
        }
    }

    outFile.close();

    ifstream inFile("priority_orders.txt");

    if (!inFile)
    {
        cout << "Could not open file for reading\n";
        return 0;
    }

    int id, items;
    string name;
    double price, total;

    cout << "\nPriority Orders:\n";
    while (inFile >> id >> name >> items >> price >> total)
    {
        cout << "Order ID: " << id << endl;
        cout << "Customer: " << name << endl;
        cout << "Items: " << items << endl;
        cout << "Price per item: " << price << endl;
        cout << "Total amount: " << total << endl;
        cout << "-----------------------\n";
    }

    inFile.close();

    return 0;
}

