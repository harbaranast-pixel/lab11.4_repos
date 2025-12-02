#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include <fstream>
#include <sstream>
#include <cstdio> 
#include <cstdlib>  
#include "../lab_11.4/lab_11_4.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;


namespace UnitTest114
{
	TEST_CLASS(ProcessingLogicTestsMinimal)
	{
	public:

		TEST_METHOD(TestCoreProcessingMinimal)
		{
			const char* IN_FILE = "min_test_in.txt";
			const char* OUT_FILE = "min_test_out.txt";

			const string inputContent =
				"Short first\n"          
				"LongWord Test\n"       
				"Third line\n"          
				"SecondMax Short\n"; 
			const string expectedOutput =
				"Short first\n"
				"LongWord Test\n"
				"Third line LongWord\n"
				"SecondMax Short\n";
			
			{
				ofstream fout(IN_FILE, ios::out | ios::trunc);
				fout << inputContent;
				fout.close();
			}

			ProcessAndCreateTXT(IN_FILE, OUT_FILE);

			
			string actualOutput;
			{
				ifstream fin(OUT_FILE);
				if (fin.is_open())
				{
					stringstream buffer;
					buffer << fin.rdbuf();
					actualOutput = buffer.str();
				}
			}

			Assert::AreEqual(expectedOutput, actualOutput,
				L"Output file content must match the processed result.");

			std::remove(IN_FILE);
			std::remove(OUT_FILE);
		}
	};
}