#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <Windows.h> 
using namespace std;

void CreateTXT(char* fname);
void PrintTXT(const char* fname); 
string FindLongestWord(const string& line);
void ProcessAndCreateTXT(const char* infname, const char* outfname);

void CreateTXT(char* fname)
{
	ofstream fout(fname);
	if (!fout.is_open()) {
		cerr << "Error: Could not open file " << fname << " for writing." << endl;
		return;
	}
	char ch;
	string s;
	cout << "enter line: ";
	if (!getline(cin, s)) return;
	fout << s << endl;

	do
	{
		cout << "continue? (y/n): ";
		if (!(cin >> ch)) break;

		cin.ignore(10000, '\n');
		if (ch == 'y' || ch == 'Y') {
			cout << "enter line: ";
			if (!getline(cin, s)) break;
			fout << s << endl;
		}
	} while (ch == 'y' || ch == 'Y');
	cout << "File created successfully." << endl;
}

void PrintTXT(const char* fname)
{
	ifstream fin(fname);
	if (!fin.is_open()) {
		cerr << "Error: Could not open file " << fname << " for reading." << endl;
		return;
	}
	string s;
	while (getline(fin, s))
	{
		cout << s << endl;
	}
}


string FindLongestWord(const string& line)
{
	size_t maxLength = 0;
	string longestWord = "";
	const string delimiters = " \t\n\r";
	size_t currentPos = 0;

	while (currentPos < line.length())
	{
		size_t wordStart = line.find_first_not_of(delimiters, currentPos);
		if (wordStart == string::npos) break;

		size_t wordEnd = line.find_first_of(delimiters, wordStart);

		if (wordEnd == string::npos)
			wordEnd = line.length();

		size_t wordLength = wordEnd - wordStart;
		if (wordLength > maxLength)
		{
			maxLength = wordLength;
			longestWord = line.substr(wordStart, wordLength);
		}
		currentPos = wordEnd;
	}
	return longestWord;
}

void ProcessAndCreateTXT(const char* infname, const char* outfname)
{
	ifstream fin(infname);
	ofstream fout(outfname, ios::out | ios::trunc);

	if (!fin.is_open() || !fout.is_open())
	{
		cerr << "Error: Cannot open source or destination file for processing." << endl;
		return;
	}

	string oddLine;
	string evenLine;
	string longestWord = "";
	int lineNum = 0;

	while (getline(fin, oddLine))
	{
		lineNum++;

		string lineToWrite = oddLine;

		if (lineNum > 1 && !longestWord.empty())
			lineToWrite += " " + longestWord;

		fout << lineToWrite << endl;

		if (getline(fin, evenLine))
		{
			lineNum++;

			longestWord = FindLongestWord(evenLine);

			fout << evenLine << endl;
		}
		else
			break;
	}
	fin.close();
	fout.close();

	cout << "\nProcessing completed. New file '" << outfname << "' created." << endl;
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	const size_t Name_size = 100;
	char infname[Name_size];
	char outfname[Name_size];
	int menuItem;

	do {
		cout << "Введіть ім'я ВХІДНОГО файлу: ";
		cin.getline(infname, Name_size);
		if (infname[0] != '\0') break;
		cerr << "Помилка: Ім'я файлу не може бути порожнім. Спробуйте ще раз." << endl;
	} while (true);

	do {
		cout << "Введіть ім'я ВИХІДНОГО файлу: ";
		cin.getline(outfname, Name_size);
		if (outfname[0] != '\0') break;
		cerr << "Помилка: Ім'я файлу не може бути порожнім. Спробуйте ще раз." << endl;
	} while (true);

	if (strcmp(infname, outfname) == 0) {
		cerr << "Помилка: Імена вхідного та вихідного файлів не можуть бути однаковими." << endl;
		return 1;
	}

	do
	{
		char printFname[Name_size];

		cout << "Виберіть дію:" << endl << endl;
		cout << " [1] - Введення даних з клавіатури та створення вхідного файлу(" << infname << ")" << endl;
		cout << " [2] - Вивід вмісту файлу на екран" << endl;
		cout << " [3] - Обробка файлу та створення ВИХІДНОГО файлу (" << outfname << ")" << endl;
		cout << " [0] - Вихід та завершення роботи програми" << endl << endl;
		cout << "Введіть значення: ";

		if (!(cin >> menuItem)) {
			cerr << "Помилка вводу: Слід ввести число - номер вибраного пункту меню." << endl;
			cin.clear();
			cin.ignore(10000, '\n');
			menuItem = -1;
		}
		cout << endl << endl << endl;

		cin.ignore(10000, '\n');

		switch (menuItem)
		{
		case 1:
			CreateTXT(infname);
			break;
		case 2:
			do {
				cout << "Введіть ім'я файлу для виводу (" << infname << " чи " << outfname << "): ";
				cin.getline(printFname, Name_size);
				if (printFname[0] != '\0') break;
				cerr << "Помилка: Ім'я файлу не може бути порожнім. Спробуйте ще раз." << endl;
			} while (true);
			PrintTXT(printFname);
			break;
		case 3:
			ProcessAndCreateTXT(infname, outfname);
			break;
		case 0:
			break;
		default:
				cout << "Ви ввели помилкове значення! "
				"Слід ввести число - номер вибраного пункту меню" << endl;
		}
	} while (menuItem != 0);
	return 0;
}