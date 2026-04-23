#include "pch.h"
#include "CppUnitTest.h"
#include "../oop5.2/oop5.2.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ExceptionTests
{
    TEST_CLASS(ExceptionTests)
    {
    public:

        // Тест для 4-го варіанту (порожній клас)
        TEST_METHOD(TestIntegerPart4_Exception)
        {
            Assert::ExpectException<EmptyException>([]() {
                IntegerPart4(10, 0);
                });
        }

        // Тест для 5-го варіанту (клас з полем)
        TEST_METHOD(TestIntegerPart5_Exception)
        {
            try {
                IntegerPart5(10, 0);
            }
            catch (DenominatorException& e) {
                Assert::AreEqual(0, e.getDenominator());
                return; // Успішно спіймали
            }
            Assert::Fail(L"Exception was not thrown");
        }

        // Тест на коректне ділення
        TEST_METHOD(TestIntegerPart_Success)
        {
            int result = IntegerPart1(10, 2);
            Assert::AreEqual(5, result);
        }
    };
}