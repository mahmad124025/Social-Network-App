#pragma once
#include <iostream>

// ============================================================
// Date.h
// Stores day/month/year and provides date comparison utilities
// ============================================================

class Date {
    int day;
    int month;
    int year;

public:
    // Default constructor
    Date() : day(0), month(0), year(0) {}

    // Parameterized constructor
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    // Setters
    void set(int d, int m, int y) { day = d; month = m; year = y; }

    // Getters
    int getDay()   const { return day; }
    int getMonth() const { return month; }
    int getYear()  const { return year; }

    // Returns true if this date is within 24 hours before current date
    // i.e. same day OR exactly one day before (same month & year)
    bool isWithin24Hours(const Date& current) const {
        if (year != current.year || month != current.month) return false;
        return (day == current.day || day == current.day - 1);
    }

    // Returns true if this date has the same day & month but a different year
    // (used for "On This Day" memories feature)
    bool isSameDayMonth(const Date& current) const {
        return (day == current.day &&
            month == current.month &&
            year != current.year);
    }

    // Returns how many years before current date this date is
    int yearDiff(const Date& current) const {
        return current.year - year;
    }

    // Returns true if this date is chronologically after other
    bool isAfter(const Date& other) const {
        if (year != other.year)  return year > other.year;
        if (month != other.month) return month > other.month;
        return day > other.day;
    }

    // Prints date in DD/MM/YYYY format
    void display() const {
        std::cout << day << "/" << month << "/" << year;
    }
};

