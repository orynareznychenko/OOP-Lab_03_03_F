#include <iostream>
#include "Goods.h"

using namespace std;

#pragma pack(push, 1)
class PackedGoods {
    char name[20];
    double price;
    int amount;
    unsigned int y, m, d;
};
#pragma pack(pop)

int main() {
    cout << "--- 1. Input Demo ---" << endl;
    Goods g1;
    cin >> g1;

    cout << "\n--- 2. Output & Methods Demo ---" << endl;
    g1.Display();
    cout << "Calculated Total Value: " << g1.calculateTotal() << endl;

    Date today(2026, 3, 30);
    cout << "Today: " << today << " | Storage duration: " << g1.storageDuration(today) << " days" << endl;

    cout << "\n--- 3. Unary Operators (Price & Amount) ---" << endl;
    ++g1;
    g1--;
    cout << "After changes: " << g1 << endl;

    cout << "\n--- 4. Conversion Demo ---" << endl;
    string info = (string)g1;
    cout << info << endl;

    cout << "\n--- 5. Memory Layout ---" << endl;
    cout << "Size of Goods class: " << sizeof(Goods) << " bytes" << endl;
    cout << "Size of Packed class: " << sizeof(PackedGoods) << " bytes" << endl;

    cout << "\n--- 6. Array Demo ---" << endl;
    Goods storage[2] = { g1, Goods("Mouse", 25, 10, "INV-99", 2026, 1, 1) };
    for (int i = 0; i < 2; i++) cout << "Item " << i << ": " << storage[i] << endl;

    return 0;
}