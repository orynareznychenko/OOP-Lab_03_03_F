#define _CRT_SECURE_NO_WARNINGS
#include "Date.h"
#include <cstdio>
#include <sstream>
#include <iomanip>

using namespace std;

Date::Date() : year(2000), month(1), day(1) {}
Date::Date(unsigned int y, unsigned int m, unsigned int d) { if (!Init(y, m, d)) Init(2000, 1, 1); }
Date::Date(string s) {
    unsigned int y, m, d;
    if (sscanf(s.c_str(), "%u.%u.%u", &y, &m, &d) == 3) { if (!Init(y, m, d)) Init(2000, 1, 1); }
    else Init(2000, 1, 1);
}
Date::Date(const Date& other) : year(other.year), month(other.month), day(other.day) {}

bool Date::isLeap() const { return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0); }
unsigned int Date::daysInMonth(unsigned int y, unsigned int m) {
    unsigned int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))) return 29;
    return (m >= 1 && m <= 12) ? days[m - 1] : 0;
}

bool Date::Init(unsigned int y, unsigned int m, unsigned int d) {
    if (m >= 1 && m <= 12 && d >= 1 && d <= daysInMonth(y, m)) {
        year = y; month = m; day = d; return true;
    }
    return false;
}

void Date::setYear(unsigned int y) { Init(y, month, day); }
void Date::setMonth(unsigned int m) { Init(year, m, day); }
void Date::setDay(unsigned int d) { Init(year, month, d); }

void Date::Read() {
    unsigned int y, m, d; char dot;
    cout << "Enter date (yyyy.mm.dd): ";
    cin >> y >> dot >> m >> dot >> d;
    if (!Init(y, m, d)) Init(2000, 1, 1);
}
void Date::Display() const { cout << toString() << endl; }
string Date::toString() const {
    stringstream ss;
    ss << setfill('0') << setw(4) << year << "." << setw(2) << month << "." << setw(2) << day;
    return ss.str();
}

long Date::toDays() const {
    long total = day;
    for (unsigned int y = 1; y < year; ++y)
        total += ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0) ? 366 : 365);
    for (unsigned int m = 1; m < month; ++m)
        total += daysInMonth(year, m);
    return total;
}
Date Date::fromDays(long totalDays) {
    unsigned int y = 1, m = 1;
    while (totalDays > (long)((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0) ? 366 : 365)) {
        totalDays -= ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0) ? 366 : 365); y++;
    }
    while (totalDays > (long)daysInMonth(y, m)) { totalDays -= daysInMonth(y, m); m++; }
    return Date(y, m, (unsigned int)totalDays);
}

Date& Date::operator=(const Date& other) { year = other.year; month = other.month; day = other.day; return *this; }
Date& Date::operator++() { *this = fromDays(toDays() + 1); return *this; }
Date Date::operator++(int) { Date t = *this; ++(*this); return t; }
Date& Date::operator--() { *this = fromDays(toDays() - 1); return *this; }
Date Date::operator--(int) { Date t = *this; --(*this); return t; }

Date operator+(const Date& d, int days) { return Date::fromDays(d.toDays() + (long)days); }
Date operator-(const Date& d, int days) { return Date::fromDays(d.toDays() - (long)days); }
long operator-(const Date& d1, const Date& d2) { return d1.toDays() - d2.toDays(); }
bool operator==(const Date& d1, const Date& d2) { return d1.toDays() == d2.toDays(); }
bool operator<(const Date& d1, const Date& d2) { return d1.toDays() < d2.toDays(); }
bool operator>(const Date& d1, const Date& d2) { return d1.toDays() > d2.toDays(); }
ostream& operator<<(ostream& out, const Date& d) { out << d.toString(); return out; }
istream& operator>>(istream& in, Date& d) { d.Read(); return in; }