#ifndef FUZZY_NUMBER_H
#define FUZZY_NUMBER_H

#include <iostream>
#include <string>
#include <exception>

// Структура нечіткого числа
struct FuzzyNumber {
    double x, l, r;
};

class EmptyException {}; // 4. Порожній клас

class FuzzyError { // 5. Клас із полями
    std::string msg;
    double val;
public:
    FuzzyError(std::string m, double v) : msg(m), val(v) {}
    std::string what() const { return msg + " (Value: " + std::to_string(val) + ")"; }
};

bool checkFuzzy(FuzzyNumber A);

class FuzzyInheritedException : public std::exception { // 6. Нащадок std::exception
    std::string full_msg;
public:
    FuzzyInheritedException(std::string m, double x, double l, double r);
    virtual const char* what() const noexcept override;
};

// Прототипи функцій (6 варіантів)
FuzzyNumber Inverse1(FuzzyNumber A);
FuzzyNumber Inverse2(FuzzyNumber A) throw();
FuzzyNumber Inverse3(FuzzyNumber A) throw(std::invalid_argument);
FuzzyNumber Inverse4(FuzzyNumber A) throw(EmptyException);
FuzzyNumber Inverse5(FuzzyNumber A) throw(FuzzyError);
FuzzyNumber Inverse6(FuzzyNumber A) throw(FuzzyInheritedException);

#endif