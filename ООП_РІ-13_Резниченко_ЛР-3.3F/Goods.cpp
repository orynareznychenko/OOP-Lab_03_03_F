#include "Goods.h"

using namespace std;

Goods::Goods() : Date(), name("Empty"), price(0), amount(0), invoice("0") {}
Goods::Goods(string n, double p, int a, string inv, unsigned int y, unsigned int m, unsigned int d)
    : Date(y, m, d), name(n), price(p), amount(a), invoice(inv) {
}
Goods::Goods(const Goods& other)
    : Date(other), name(other.name), price(other.price), amount(other.amount), invoice(other.invoice) {
}

bool Goods::Init(string n, double p, int a, string inv, unsigned int y, unsigned int m, unsigned int d) {
    if (!Date::Init(y, m, d)) return false;
    name = n; setPrice(p); setAmount(a); invoice = inv;
    return true;
}

void Goods::Read() {
    string n, inv; double p; int a;
    cout << "Product Name: "; cin >> n;
    cout << "Price: "; cin >> p;
    cout << "Amount: "; cin >> a;
    cout << "Invoice No: "; cin >> inv;
    Date::Read();
    Init(n, p, a, inv, getYear(), getMonth(), getDay());
}

void Goods::Display() const {
    cout << "Product: " << name << " | Price: " << price << " | Qty: " << amount
        << " | Inv: " << invoice << " | Date: " << Date::toString() << endl;
}

string Goods::toString() const { return to_string(calculateTotal()); }
double Goods::calculateTotal() const { return price * amount; }
long Goods::storageDuration(const Date& current) const { return current - (Date)(*this); }

Goods& Goods::operator=(const Goods& other) {
    if (this != &other) {
        Date::operator=(other);
        name = other.name; price = other.price;
        amount = other.amount; invoice = other.invoice;
    }
    return *this;
}

Goods& Goods::operator++() { price++; return *this; }
Goods Goods::operator++(int) { Goods t = *this; price++; return t; }
Goods& Goods::operator--() { if (amount > 0) amount--; return *this; }
Goods Goods::operator--(int) { Goods t = *this; if (amount > 0) amount--; return t; }

Goods::operator string() const { return "Total value of " + name + ": " + toString(); }

ostream& operator<<(ostream& out, const Goods& g) {
    out << g.name << " [" << g.invoice << "] " << g.price << "x" << g.amount << " Date: " << (Date)g;
    return out;
}
istream& operator>>(istream& in, Goods& g) { g.Read(); return in; }