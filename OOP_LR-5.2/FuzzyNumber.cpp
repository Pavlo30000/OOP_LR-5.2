#include "FuzzyNumber.h"
#include <stdexcept>

// Реалізація методів FuzzyInheritedException
FuzzyInheritedException::FuzzyInheritedException(std::string m, double x, double l, double r) {
    full_msg = m + " [x=" + std::to_string(x) + ", l=" + std::to_string(l) + ", r=" + std::to_string(r) + "]";
}
const char* FuzzyInheritedException::what() const noexcept {
    return full_msg.c_str();
}

// функція перевірки
bool checkFuzzy(FuzzyNumber A) {
    return (A.x == 0 || A.x == A.l || A.x == -A.r);
}

// виняток з параметром
FuzzyNumber Inverse1(FuzzyNumber A) {
    if (checkFuzzy(A))
        throw 1;
    return { 1.0 / (A.x + A.r), 1.0 / A.x, 1.0 / (A.x - A.l) };
}

// виняток без параметрів
FuzzyNumber Inverse2(FuzzyNumber A) throw() {
    if (checkFuzzy(A))
        throw 2.0; // спровокує unexpected
    return { 1.0 / (A.x + A.r), 1.0 / A.x, 1.0 / (A.x - A.l) };
}

// стандартний виняток
FuzzyNumber Inverse3(FuzzyNumber A) throw(std::invalid_argument) {
    if (checkFuzzy(A)) {
        throw std::invalid_argument("Standard Exception: Division by zero or limit reached");
    }
    return { 1.0 / (A.x + A.r), 1.0 / A.x, 1.0 / (A.x - A.l) };
}

// виняток з порожнім класом
FuzzyNumber Inverse4(FuzzyNumber A) throw(EmptyException) {
    if (checkFuzzy(A)) {
        throw EmptyException();
    }
    return { 1.0 / (A.x + A.r), 1.0 / A.x, 1.0 / (A.x - A.l) };
}

// виняток з власним класом
FuzzyNumber Inverse5(FuzzyNumber A) throw(FuzzyError) {
    if (A.x == 0) throw FuzzyError("Zero denominator", A.x);
    if (A.x == A.l || A.x == -A.r) throw FuzzyError("Fuzzy limit reached", A.x);
    return { 1.0 / (A.x + A.r), 1.0 / A.x, 1.0 / (A.x - A.l) };
}

// виняток з класом-нащадком std::exception
FuzzyNumber Inverse6(FuzzyNumber A) throw(FuzzyInheritedException) {
    if (checkFuzzy(A)) {
        throw FuzzyInheritedException("Custom Inherited Error", A.x, A.l, A.r);
    }
    return { 1.0 / (A.x + A.r), 1.0 / A.x, 1.0 / (A.x - A.l) };
}