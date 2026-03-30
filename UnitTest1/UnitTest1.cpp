#include "pch.h"
#include "CppUnitTest.h"
#include "../ООП_РІ-13_Резниченко_ЛР-3.3F/Date.h"
#include "../ООП_РІ-13_Резниченко_ЛР-3.3F/Goods.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			Date d;
			bool result = d.Init(2024, 2, 30);

			Assert::IsFalse(result, L"Date 2024.02.30 should be invalid");
			Assert::AreEqual(2000u, d.getYear());
		}
	};
}
