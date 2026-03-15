#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10_2/Lab_10_2.cpp" 
#include <fstream>
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest102
{
	TEST_CLASS(UnitTest102)
	{
	private:
		// Допоміжна функція: створює файл і записує туди тестовий текст
		void CreateTestFile(const char* fileName, const string& content) {
			ofstream out(fileName);
			out << content;
			out.close();
		}

		// Допоміжна функція: зчитує весь вміст файлу у рядок (string)
		string ReadTestFile(const char* fileName) {
			ifstream in(fileName);
			string content = "";
			char ch;
			while (in.get(ch)) {
				content += ch;
			}
			in.close();
			return content;
		}

	public:

		// Тест 1: Звичайний випадок 
		TEST_METHOD(TestGeneralCase)
		{
			CreateTestFile("test_in_1.txt", "123abc456 привіт, як справи?");

			ProcessTextFile("test_in_1.txt", "test_out_1.txt");
			string actual = ReadTestFile("test_out_1.txt");

			// Очікуємо, що цифри зникнуть, а після пробілу все залишиться
			Assert::AreEqual("abc привіт, як справи?", actual.c_str());
		}

		// Тест 2: Рядок без пробілів взагалі
		TEST_METHOD(TestNoSpace)
		{
			CreateTestFile("test_in_2.txt", "1a2b3c4d!@#");

			ProcessTextFile("test_in_2.txt", "test_out_2.txt");
			string actual = ReadTestFile("test_out_2.txt");

			// Оскільки пробілу немає, фільтруватися має ВЕСЬ файл (залишаться лише букви)
			Assert::AreEqual("abcd", actual.c_str());
		}

		// Тест 3: Рядок починається з пробілу
		TEST_METHOD(TestStartsWithSpace)
		{
			CreateTestFile("test_in_3.txt", " 123abc456");

			ProcessTextFile("test_in_3.txt", "test_out_3.txt");
			string actual = ReadTestFile("test_out_3.txt");

			// Оскільки пробіл іде першим, функція має переписати все без змін
			Assert::AreEqual(" 123abc456", actual.c_str());
		}

		// Тест 4: До першого пробілу немає жодної літери (лише цифри і знаки)
		TEST_METHOD(TestEmptyBeforeSpace)
		{
			CreateTestFile("test_in_4.txt", "12345!@# text after space");

			ProcessTextFile("test_in_4.txt", "test_out_4.txt");
			string actual = ReadTestFile("test_out_4.txt");

			// Очікуємо, що все до пробілу зітреться, залишиться тільки пробіл і подальший текст
			Assert::AreEqual(" text after space", actual.c_str());
		}
	};
}