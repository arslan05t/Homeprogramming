#pragma once
#include <cstdint>
#include <string>
#include <iostream>

class Rational {
private:
    int64_t num_;
    uint64_t den_;

    // Внутренний метод для сокращения дроби
    void normalize();

public:
    Rational();
    Rational(int64_t n);
    Rational(int64_t n, int64_t d);

    int64_t numerator() const;
    uint64_t denominator() const;

    explicit operator double() const;
    std::string str() const;

    Rational operator-() const;

    Rational& operator+=(const Rational& rhs);
    Rational& operator-=(const Rational& rhs);
    Rational& operator*=(const Rational& rhs);
    Rational& operator/=(const Rational& rhs);

    friend Rational operator+(Rational lhs, const Rational& rhs);
    friend Rational operator-(Rational lhs, const Rational& rhs);
    friend Rational operator*(Rational lhs, const Rational& rhs);
    friend Rational operator/(Rational lhs, const Rational& rhs);

    friend bool operator==(const Rational& lhs, const Rational& rhs);
    friend bool operator!=(const Rational& lhs, const Rational& rhs);
    friend bool operator<(const Rational& lhs, const Rational& rhs);
    friend bool operator>(const Rational& lhs, const Rational& rhs);
    friend bool operator<=(const Rational& lhs, const Rational& rhs);
    friend bool operator>=(const Rational& lhs, const Rational& rhs);

    friend std::ostream& operator<<(std::ostream& os, const Rational& r);
};
