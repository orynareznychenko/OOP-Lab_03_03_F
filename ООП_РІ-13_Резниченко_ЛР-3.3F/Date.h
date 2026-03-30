#pragma once
#include <iostream>
#include <string>

using namespace std;

class Date {
    unsigned int year, month, day;
public:
    Date();
    Date(unsigned int y, unsigned int m, unsigned int d);
    Date(string s);
    Date(const Date& other);

    unsigned int getYear() const { return year; }
    unsigned int getMonth() const { return month; }
    unsigned int getDay() const { return day; }

    void setYear(unsigned int y);
    void setMonth(unsigned int m);
    void setDay(unsigned int d);

    bool Init(unsigned int y, unsigned int m, unsigned int d);
    void Read();
    void Display() const;
    virtual string toString() const;

    bool isLeap() const;
    static unsigned int daysInMonth(unsigned int y, unsigned int m);
    long toDays() const;
    static Date fromDays(long totalDays);

    Date& operator=(const Date& other);
    Date& operator++();
    Date operator++(int);
    Date& operator--();
    Date operator--(int);

    friend Date operator+(const Date& d, int days);
    friend Date operator-(const Date& d, int days);
    friend long operator-(const Date& d1, const Date& d2);
    friend bool operator==(const Date& d1, const Date& d2);
    friend bool operator<(const Date& d1, const Date& d2);
    friend bool operator>(const Date& d1, const Date& d2);
    friend ostream& operator<<(ostream& out, const Date& d);
    friend istream& operator>>(istream& in, Date& d);
};