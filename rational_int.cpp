#include "rational_int.h"

static uint64_t manual_gcd(uint64_t a, uint64_t b) {
    while (b != 0) {
        uint64_t temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

static uint64_t manual_abs(int64_t val) {
    if (val < 0) {
        return static_cast<uint64_t>(-(val + 1)) + 1;
    }
    return static_cast<uint64_t>(val);
}


void Rational::normalize() {
    if (den_ == 0) {
        num_ = 0; den_ = 1;
        return;
    }
    if (num_ == 0) {
        den_ = 1;
        return;
    }

    uint64_t abs_num = manual_abs(num_);
    
    uint64_t common = manual_gcd(abs_num, den_);

    // Сокращаем
    if (common > 1) {
        num_ /= static_cast<int64_t>(common);
        den_ /= common;
    }
}

Rational::Rational() : num_(0), den_(1) {}

Rational::Rational(int64_t n) : num_(n), den_(1) {}

Rational::Rational(int64_t n, int64_t d) {
    if (d == 0) {
        num_ = 0; den_ = 1;
    } else {
        if (d < 0) {
            n = -n;
            d = -d;
        }
        num_ = n;
        den_ = static_cast<uint64_t>(d);
        normalize();
    }
}

int64_t Rational::numerator() const { return num_; }
uint64_t Rational::denominator() const { return den_; }

Rational::operator double() const {
    return static_cast<double>(num_) / static_cast<double>(den_);
}

std::string Rational::str() const {
    if (den_ == 1) return std::to_string(num_);
    return std::to_string(num_) + "/" + std::to_string(den_);
}

Rational Rational::operator-() const {
    return Rational(-num_, static_cast<int64_t>(den_));
}

Rational& Rational::operator+=(const Rational& rhs) {
    uint64_t g = manual_gcd(den_, rhs.den_);
    uint64_t b_prime = den_ / g;
    uint64_t d_prime = rhs.den_ / g;

    int64_t n1 = num_ * static_cast<int64_t>(d_prime);
    int64_t n2 = rhs.num_ * static_cast<int64_t>(b_prime);
    
    num_ = n1 + n2;
    den_ = den_ * d_prime;
    
    normalize();
    return *this;
}

Rational& Rational::operator-=(const Rational& rhs) {
    return *this += (-rhs);
}

Rational& Rational::operator*=(const Rational& rhs) {
    Rational r1(num_, static_cast<int64_t>(rhs.den_));
    Rational r2(rhs.num_, static_cast<int64_t>(den_));
    
    num_ = r1.num_ * r2.num_;
    den_ = r1.den_ * r2.den_;
    normalize();
    return *this;
}

Rational& Rational::operator/=(const Rational& rhs) {
    if (rhs.num_ == 0) return *this;
    int64_t n = rhs.num_;
    int64_t d = static_cast<int64_t>(rhs.den_);
    
    if (n < 0) { n = -n; d = -d; }
    
    Rational inverse(d, n);
    return *this *= inverse;
}


Rational operator+(Rational lhs, const Rational& rhs) { return lhs += rhs; }
Rational operator-(Rational lhs, const Rational& rhs) { return lhs -= rhs; }
Rational operator*(Rational lhs, const Rational& rhs) { return lhs *= rhs; }
Rational operator/(Rational lhs, const Rational& rhs) { return lhs /= rhs; }

bool operator==(const Rational& lhs, const Rational& rhs) {
    return lhs.num_ == rhs.num_ && lhs.den_ == rhs.den_;
}

bool operator!=(const Rational& lhs, const Rational& rhs) {
    return !(lhs == rhs);
}

bool operator<(const Rational& lhs, const Rational& rhs) {
    return lhs.num_ * static_cast<int64_t>(rhs.den_) < rhs.num_ * static_cast<int64_t>(lhs.den_);
}

bool operator>(const Rational& lhs, const Rational& rhs) { return rhs < lhs; }
bool operator<=(const Rational& lhs, const Rational& rhs) { return !(rhs < lhs); }
bool operator>=(const Rational& lhs, const Rational& rhs) { return !(lhs < rhs); }

std::ostream& operator<<(std::ostream& os, const Rational& r) {
    return os << r.str();
}
