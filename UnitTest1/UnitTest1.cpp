#include "pch.h"
#include "CppUnitTest.h"
#include "../OOP_LR-5.2/FuzzyNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			FuzzyNumber A = { 0, 1, 1 }; // x=0, l=1, r=1 - викликає виняток
			try {
				FuzzyNumber result = Inverse6(A);
				Assert::Fail(L"Expected exception was not thrown.");
			}
			catch (const FuzzyInheritedException& ex) {
				std::string expectedMsg = "Custom Inherited Error [x=0.000000, l=1.000000, r=1.000000]";
				Assert::AreEqual(expectedMsg.c_str(), ex.what());
			}
			catch (...) {
				Assert::Fail(L"Unexpected exception type was thrown.");
			}
		}
	};
}
