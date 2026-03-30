#pragma once
#include "Date.h"

class Goods : public Date {
    string name;
    double price;
    int amount;
    string invoice;
public:
    Goods();
    Goods(string n, double p, int a, string inv, unsigned int y, unsigned int m, unsigned int d);
    Goods(const Goods& other);

    void setPrice(double p) { if (p >= 0) price = p; }
    void setAmount(int a) { if (a >= 0) amount = a; }
    double getPrice() const { return price; }
    int getAmount() const { return amount; }

    bool Init(string n, double p, int a, string inv, unsigned int y, unsigned int m, unsigned int d);
    void Read();
    void Display() const;
    string toString() const override;

    double calculateTotal() const;
    long storageDuration(const Date& current) const;

    Goods& operator=(const Goods& other);
    Goods& operator++();
    Goods operator++(int);
    Goods& operator--();
    Goods operator--(int);

    operator string() const;

    friend ostream& operator<<(ostream& out, const Goods& g);
    friend istream& operator>>(istream& in, Goods& g);
};

class PrivateGoods : private Date {
public:
    PrivateGoods() : Date() {}
    using Date::toString;
    using Date::Read;
};