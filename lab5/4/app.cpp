#include <Windows.h>
#include <iostream>
#include <tchar.h>
#include <conio.h>
#include <fstream>
#include <set>
#include <map>
#include <string>
#include <vector>


// A * B (Карацуба)
class BigNum {
private:
	std::vector<char> digits;
	bool sign; //false - positive, sign xor sign = sign

	static void normalize(std::vector<char>&);
	static int cmpAbs(const std::vector<char>&, const std::vector<char>&);
	static std::vector<char> addAbs(const std::vector<char>&, const std::vector<char>&);
	static std::vector<char> subAbs(const std::vector<char>&, const std::vector<char>&);
	static std::vector<char> mulSchool(const std::vector<char>& a, const std::vector<char>& b);
	static std::vector<char> shiftUp(const std::vector<char>& a, size_t k);
	static std::vector<char> karatsuba(const std::vector<char>& a, const std::vector<char>& b);
public:
	BigNum() : digits(1, 0), sign(false) {}
	BigNum(const std::string&);
	~BigNum();
	static bool isBigNum(const std::string&);
	std::string toString();

	BigNum operator+(const BigNum&) const;
	BigNum operator-(const BigNum&) const;
	BigNum operator*(const BigNum&) const;
	bool operator==(const BigNum&) const;
	bool operator<(const BigNum&) const;
	bool operator>(const BigNum&) const;
	bool operator<=(const BigNum&) const;
	bool operator>=(const BigNum&) const;

};
BigNum::BigNum(const std::string& str) {
	if (!isBigNum(str)) {
		digits.push_back(0);
		sign = false;
		return;
	}
	if (str[0] == '-') {
		sign = true;
	}
	else {
		sign = false;
	}
	for (int i = str.size() - 1; i >= sign; --i) {
		digits.push_back(str[i] - '0');
	}
	normalize(digits);
	if (digits.size() == 1 && digits[0] == 0) {
		sign = false;
	}
}
std::string BigNum::toString() {
	std::string s = "";
	if (sign) {
		s.push_back('-');
	}
	for (int i = digits.size() - 1; i >= 0; --i) {
		s.push_back(digits[i] + '0');
	}
	return s;
}
BigNum::~BigNum() {
	digits.clear();
}
bool BigNum::isBigNum(const std::string& s) {
	if (s.empty()) {
		return false;
	}
	bool start = s[0] == '-';
	if (start == s.size()) {
		return false;
	}
	for (int i = start; i < s.size(); ++i)
		if (s[i] < '0' || s[i] > '9') return false;
	return true;
}
void BigNum::normalize(std::vector<char> &digits) {
	while (digits.size() > 1 && digits.back() == 0) {
		digits.pop_back();
	}
	if (digits.empty()) {
		digits.push_back(0);
	}
	return;
}
int BigNum::cmpAbs(const std::vector<char>& a, const std::vector<char>& b) {
	if (a.size() != b.size()) {
		if (a.size() < b.size()) {
			return -1;
		}
		return 1;
	}
	for (int i = a.size() - 1; i >= 0; --i) {
		if (a[i] != b[i]) {
			if (a[i] < b[i]) {
				return -1;
			}
			return 1;
		}
	}
	return 0;
}
std::vector<char> BigNum::addAbs(const std::vector<char>& a, const std::vector<char>& b) {
	std::vector<char> res;
	int carry = 0;
	int value;
	for (int i = 0; i < a.size() || i < b.size() || carry; ++i) {
		value = carry;
		if (i < a.size()) {
			value += a[i];
		}
		if (i < b.size()) {
			value += b[i];
		}
		res.push_back(value % 10);
		carry = value / 10;
	}
	normalize(res);
	return res;
}
std::vector<char> BigNum::subAbs(const std::vector<char>& a, const std::vector<char>& b) {
	std::vector<char> res;
	int borrow = 0;
	int value;
	for (int i = 0; i < a.size(); ++i) {
		value = a[i] - borrow;
		if (i < b.size()) {
			value -= b[i];
		}
		if (value < 0) { 
			value += 10; 
			borrow = 1; 
		}
		else {
			borrow = 0;
		}
		res.push_back(value);
	}
	normalize(res);
	return res;
}
bool BigNum::operator==(const BigNum& other) const {
	return sign == other.sign && cmpAbs(digits, other.digits) == 0;
}
bool BigNum::operator<(const BigNum& other) const {
	if (sign != other.sign) {
		return sign;
	}
	int v = cmpAbs(digits, other.digits);
	return (sign && (v == 1)) || (!sign && (v == -1));
}
bool BigNum::operator>(const BigNum& other) const {
	return other < *this;
}
bool BigNum::operator<=(const BigNum& other) const {
	return !(*this > other);
}
bool BigNum::operator>=(const BigNum& other) const {
	return !(*this < other);
}

BigNum BigNum::operator+(const BigNum& other) const {
	BigNum r;
	if (sign == other.sign) {                             // оба "+" или оба "-"
		r.digits = addAbs(digits, other.digits);
		r.sign = sign;
	}
	else {                                                // знаки разные — вычитаем модули
		int c = cmpAbs(digits, other.digits);
		if (c == 0) {
			r.digits.assign(1, 0);
			r.sign = false;
		}
		else if (c > 0) {
			r.digits = subAbs(digits, other.digits);
			r.sign = sign;
		}
		else {
			r.digits = subAbs(other.digits, digits);
			r.sign = other.sign;
		}
	}
	if (r.digits.size() == 1 && r.digits[0] == 0) {
		r.sign = false;
	}
	return r;
}
BigNum BigNum::operator-(const BigNum& other) const {
	BigNum neg = other;
	neg.sign = !neg.sign;
	if (neg.digits.size() == 1 && neg.digits[0] == 0) {
		neg.sign = false;
	}
	return *this + neg;   
}
std::vector<char> BigNum::mulSchool(const std::vector<char>& a, const std::vector<char>& b)
{
	std::vector<int> tmp(a.size() + b.size(), 0);
	for (size_t i = 0; i < a.size(); ++i)
		for (size_t j = 0; j < b.size(); ++j)
			tmp[i + j] += a[i] * b[j];
	std::vector<char> res;
	res.reserve(tmp.size());
	int carry = 0;
	for (size_t i = 0; i < tmp.size(); ++i) {
		int t = tmp[i] + carry;
		res.push_back((char)(t % 10));
		carry = t / 10;
	}
	normalize(res);
	return res;
}
std::vector<char> BigNum::shiftUp(const std::vector<char>& a, size_t k)
{
	std::vector<char> res(k, 0);
	res.insert(res.end(), a.begin(), a.end());
	normalize(res);
	return res;
}
std::vector<char> BigNum::karatsuba(const std::vector<char>& a, const std::vector<char>& b)
{
	if (a.empty() || b.empty()) return std::vector<char>(1, 0);
	if (min(a.size(), b.size()) <= 16) return mulSchool(a, b);
	size_t h = (max(a.size(), b.size()) + 1) / 2;           
	size_t sa = min(h, a.size());
	size_t sb = min(h, b.size());
	std::vector<char> a0(a.begin(), a.begin() + sa), a1(a.begin() + sa, a.end());
	std::vector<char> b0(b.begin(), b.begin() + sb), b1(b.begin() + sb, b.end());
	
	std::vector<char> z0 = karatsuba(a0, b0);
	std::vector<char> z2 = karatsuba(a1, b1);
	std::vector<char> z1 = subAbs(subAbs(karatsuba(addAbs(a0, a1), addAbs(b0, b1)), z0), z2);
	
	std::vector<char> res = addAbs(z0, shiftUp(z1, h));
	res = addAbs(res, shiftUp(z2, 2 * h));
	normalize(res);
	return res;
}
BigNum BigNum::operator*(const BigNum& other) const
{
	BigNum r;
	r.digits = karatsuba(digits, other.digits);
	r.sign = (sign != other.sign);
	if (r.digits.size() == 1 && r.digits[0] == 0) r.sign = false;
	return r;
}
void task1() {
	std::cout << "\n Задача 1:"
		<< "\n1. Перемножить 2 больших числа\n";

	std::string input;
	BigNum a;
	BigNum b;

	while (true) {
		std::cout << "Введите число А: ";
		std::cin >> input;
		if (BigNum::isBigNum(input)) {
			break;
		}
		else {
			std::cout << "Неверный ввод!\n";
		}
	}

	a = BigNum(input);

	while (true) {
		std::cout << "Введите число B: ";
		std::cin >> input;
		if (BigNum::isBigNum(input)) {
			break;
		}
		else {
			std::cout << "Неверный ввод!\n";
		}
	}

	b = BigNum(input);

	a = a * b;

	std::cout << "Результат перемножения: " << a.toString() << '\n';

	return;
}
// удалить дубликаты вещественных чисел из файла, сохранить в другой файл
void task2() {
	std::cout << "\n Задача 2:"
		<< "\n1.Удалить дубликаты вещественных чисел из файла\n2.сохранить в другой файл\n";
	
	char filename[100];
	const char* output = "output.txt";

	std::ifstream istream;
	std::ofstream ostream;

	while (true) {
		std::cout << "\nВведите название файла с числами: ";
		std::cin >> filename;

		istream.open(filename);

		if (istream.is_open()) { break; }
		else {
			std::cout << "\nФайл с таким именем не найден.\n";
		}
	}

	ostream.open(output);

	std::set<double> unique;
	double value;

	while (istream >> value) {
		if (unique.insert(value).second) {
			ostream << value << '\n';
		}
	}

	istream.close();
	ostream.close();

	std::cout << "Результат был записан в output.txt" << std::endl;

	return;
}
// самое часто встречающееся слово в файле и кол-во вхождений
void task3() {
	std::cout << "\n Задача 3:"
		<< "\n1. Вывести самое часто встречающееся слово в файле и кол-во вхождений\n";

	std::string word;

	std::ifstream istream;

	while (true) {
		std::cout << "\nВведите название файла: ";
		std::cin >> word;

		istream.open(word);

		if (istream.is_open()) { break; }
		else {
			std::cout << "\nФайл с таким именем не найден.\n";
		}
	}

	std::map<std::string, int> dict;

	char c;
	while (istream.get(c)) {
		if ('a' <= c && c <= 'z') {
			word.push_back(c);
		}
		else if ('A' <= c && c <= 'Z') {
			word.push_back(c - 'A' + 'a');
		}
		else if (!word.empty()) {
			++dict[word];                       // разделитель — слово закончилось
			word.clear();
		}
	}
	if (!word.empty()) {
		++dict[word];                           // последнее слово, если файл без перевода строки
	}

	std::pair<std::string, int> max;
	max.second = 0;

	for (std::pair<std::string, int> elem : dict) {
		if (elem.second > max.second) {
			max = elem;
		}
	}

	if (max.second == 0) {
		std::cout << "Видимо файл был пуст." << std::endl;
	}
	else {
		std::cout << max.first << ' ' << max.second << std::endl;
	}

	istream.close();
}
// минимальный элемент матрицы ниже главной диагонали
// максимальный элемент выше побочной
// матрица nxn (ввод)
// элементы случайные
void mtx_print(int** mtx, int n) {
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			std::cout << mtx[i][j] << '\t';
		}
		std::cout << '\n';
	}
	std::cout << std::endl;
	return;
}
int mtx_min(int** mtx, int n) {
	int min = mtx[1][0];

	for (int i = 2; i < n; ++i) {
		for (int j = 0; j < i; ++j) {
			if (mtx[i][j] < min) {
				min = mtx[i][j];
			}
		}
	}

	return min;
}
int mtx_max(int** mtx, int n) {
	int max = mtx[0][0];
	
	for (int i = 0; i < n - 1; ++i) {
		for (int j = 0; j < n - 1 - i; ++j) {
			if (max < mtx[i][j]) {
				max = mtx[i][j];
			}
		}
	}
	return max;
}
void task4() {
	std::cout << "\n Задача 4:"
		<< "\n1.Вывести минимальный элемент матрицы ниже главной диагонали"
		<< "\n2.Вывести максимальный элемент выше побочной диагонали\n";
	std::srand((unsigned int)(std::time(NULL)));
	int n = 0;
	std::cout << "Введите натуральное число n: ";
	std::cin >> n;

	while(true) {
		if (!std::cin) {
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			std::cout << "Ошибка ввода!\n";
			std::cout << "Введите натуральное число n: ";
			std::cin >> n;
			continue; 
		}
		if (n < 1) {
			std::cout << "Ошибка ввода!\n";
			std::cout << "Введите натуральное число n: ";
			std::cin >> n;
		}
		else { break; }
	}

	int** mtx = new int* [n];
	for (int i = 0; i < n; ++i) {
		mtx[i] = new int[n];
	}

	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			mtx[i][j] = rand() % 201 - 100;
		}
	}
	std::cout << "\nИсходная матрица:\n";
	mtx_print(mtx, n);
	
	if (n == 1) {
		std::cout << "Единственный элемент матрицы: " << mtx[0][0] << '\n';
	}
	else {
		std::cout << "Минимальный элемент матрицы ниже главной диагонали: " << mtx_min(mtx, n) << '\n';
		std::cout << "Максимальный элемент выше побочной диагонали: " << mtx_max(mtx, n) << '\n';
	}

	for (int i = 0; i < n; ++i) {
		delete[] mtx[i];
	}
	delete[] mtx;
}
// все простые числа от 0..n через решето эратосфена
void task5()
{
	std::cout << "\nЗадача 5: \nВывести все простые числа от 0 до n (решето Эратосфена)\n";

	int n = 0;
	std::cout << "Введите натуральное число n: ";
	std::cin >> n;

	while (true) {
		if (!std::cin) {
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			std::cout << "Ошибка ввода!\n";
			std::cout << "Введите натуральное число n: ";
			std::cin >> n;
			continue;
		}
		if (n < 1) {
			std::cout << "Ошибка ввода!\n";
			std::cout << "Введите натуральное число n: ";
			std::cin >> n;
		}
		else { break; }
	}

	std::vector<bool> isPrime(n + 1, true);
	isPrime[0] = false;
	if (n >= 1) isPrime[1] = false;

	for (long long p = 2; p * p <= n; ++p) {
		if (!isPrime[p]) {
			continue;
		}
		for (long long m = p * p; m <= n; m += p) {
			isPrime[m] = false;
		}
	}

	int count = 0;
	for (int i = 2; i <= n; ++i) {
		if (isPrime[i]) {
			std::cout << i << ' ';
			++count;
		}
	}
	std::cout << "\nВсего простых: " << count << "\n";
}


int _tmain(int argc, _TCHAR* argv[])
{
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	if (argc < 2) {
		return 2;
	}

	int choice = _ttoi(argv[1]);

	switch (choice) {
	case 1: task1(); break;
	case 2: task2(); break;
	case 3: task3(); break;
	case 4: task4(); break;
	case 5: task5(); break;
	default:
		std::cout << "Неизвестный номер: " << choice << '\n';
		return 3;
	}
	std::cout << "\nНажмите Enter для закрытия окна...";
	_getch();
	return 0;
}