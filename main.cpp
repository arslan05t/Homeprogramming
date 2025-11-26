#include <iostream>
#include "rational_int.h"

void assert_check(bool cond, const std::string& msg) {
    if (cond) std::cout << "[OK] " << msg << std::endl;
    else std::cerr << "[FAIL] " << msg << std::endl;
}

int main() {
    Rational r1(2, 4);
    assert_check(r1.str() == "1/2", "Reduction 2/4 -> 1/2");
    
    Rational r2(2, -4);
    assert_check(r2.str() == "-1/2", "Sign handling 2/-4 -> -1/2");

    Rational r3(5);
    assert_check(r3.str() == "5", "Integer constructor");

    Rational r0;
    assert_check(r0.str() == "0", "Default constructor");

    Rational a(1, 3);
    Rational b(1, 6);
    
    Rational sum = a + b;
    assert_check(sum == Rational(1, 2), "Addition: 1/3 + 1/6 = 1/2");

    Rational sub = sum - b;
    assert_check(sub == a, "Subtraction: 1/2 - 1/6 = 1/3");

    Rational mul = Rational(3, 4) * Rational(2, 3);
    assert_check(mul == Rational(1, 2), "Multiplication: 3/4 * 2/3 = 1/2");

    Rational div = mul / Rational(3, 4);
    assert_check(div == Rational(2, 3), "Division: (1/2) / (3/4) = 2/3");

    Rational small(1, 3);
    Rational big(1, 2);
    assert_check(small < big, "1/3 < 1/2");
    assert_check(big > small, "1/2 > 1/3");
    assert_check(Rational(2, 4) == Rational(1, 2), "Equality 2/4 == 1/2");

    double d = (double)Rational(1, 2);
    assert_check(d == 0.5, "Cast to double");

    int64_t large_prime = 1000000007;
    Rational r_large1(large_prime, 1); 
    Rational r_large2(large_prime + 1, 1);
    assert_check(r_large1 < r_large2, "Large number comparison");

    std::cout << "\nExample output:\n";
    std::cout << "r1: " << r1 << "\n";
    std::cout << "sum: " << sum << "\n";
    std::cout << "double(sum): " << (double)sum << "\n";

    return 0;
}
