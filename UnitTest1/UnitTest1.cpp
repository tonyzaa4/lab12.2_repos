#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_12.2/Lab_12.2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(Test_GetAverageGrade_Calculation)
		{
			Student s;
			s.specializacia = KN;
			s.physics = 5;
			s.math = 4;
			s.program = 3;

			double expected = 4.0;

			double actual = GetAverageGrade(s);

			Assert::AreEqual(expected, actual, 0.0001, L"Середній бал пораховано неправильно!");
		}
	};
}
