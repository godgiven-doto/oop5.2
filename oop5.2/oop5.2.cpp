#include <iostream>
#include <exception>
#include <string>
#include <cstdlib>

using namespace std;

// 4. Порожній клас для винятків
class EmptyException {};

// 5. Незалежний клас з полями-параметрами (знаменник)
class DenominatorException {
    int denominator;
public:
    DenominatorException(int d) : denominator(d) {}
    int getDenominator() const { return denominator; }
};

// 6. Нащадок від std::exception з полями
class DerivedDenominatorException : public exception {
    int denominator;
public:
    DerivedDenominatorException(int d) : denominator(d) {}
    const char* what() const noexcept override {
        return "Denominator is zero!";
    }
    int getDenominator() const { return denominator; }
};

// --- Функції з 6 варіантами ---

// 1. Без специфікації
int IntegerPart1(int num, int den) {
    if (den == 0) throw 1;
    return num / den;
}

// 2. З throw()
int IntegerPart2(int num, int den) throw(double) {
    if (den == 0) throw 0.0;
    return num / den;
}

// 3. Стандартна виняткова ситуація (std::invalid_argument)
int IntegerPart3(int num, int den) throw(invalid_argument) {
    if (den == 0) throw invalid_argument("Den cannot be zero");
    return num / den;
}

// 4. Власний порожній клас
int IntegerPart4(int num, int den) throw(EmptyException) {
    if (den == 0) throw EmptyException();
    return num / den;
}

// 5. Незалежний клас з полями
int IntegerPart5(int num, int den) throw(DenominatorException) {
    if (den == 0) throw DenominatorException(den);
    return num / den;
}

// 6. Нащадок від exception
int IntegerPart6(int num, int den) throw(DerivedDenominatorException) {
    if (den == 0) throw DerivedDenominatorException(den);
    return num / den;
}

// --- Підміна terminate та unexpected ---
void MyUnexpected() {
    cerr << "Unexpected exception detected! Terminating." << endl;
    exit(1);
}

void MyTerminate() {
    cerr << "Terminate called! Handler missing." << endl;
    abort();
}

int main() {
    set_unexpected(MyUnexpected);
    set_terminate(MyTerminate);

    int n, d;
    cout << "Enter numerator and denominator: ";
    cin >> n >> d;

    try {
        cout << "Result: " << IntegerPart6(n, d) << endl;
    }
    catch (int) { cout << "Caught int exception" << endl; }
    catch (double) { cout << "Caught double exception" << endl; }
    catch (const invalid_argument& e) { cout << e.what() << endl; }
    catch (EmptyException) { cout << "Caught EmptyException" << endl; }
    catch (DenominatorException e) {
        cout << "Caught DenominatorException with val: " << e.getDenominator() << endl;
    }
    catch (const DerivedDenominatorException& e) {
        cout << e.what() << " (val: " << e.getDenominator() << ")" << endl;
    }

    return 0;
}