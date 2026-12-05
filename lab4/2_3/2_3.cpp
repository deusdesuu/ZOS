/*
	В файле дан английский текст

	Первый поток считывает файл в queue длины m

	n потоков шифровщиков выполняют шифрование:
	- все буквы в заглавные
	- буква заменяется на следующую по алфавиту

	Третий поток выводит символы из буфера в файл вывода

	алгоритм:
	- 2 очереди
	- первый поток считывает до m элементов в очередь
	- шифровщики попают элемент, обрабатывают, кладут во вторую очередь
	- третий поток попает элементы из очереди в результирующий файл

	по сути писатель -> читатель + писатель -> читатель
*/

#include <Windows.h>
#include <iostream>
#include <tchar.h>
#include <locale>
#include <fstream>
#include <queue>


const char* filename1 = "data.txt";
const char* filename2 = "encrypted.txt";
const char* filename3 = "decrypted.txt";
const char* ifilename;
const char* ofilename;
const int m = 10;
const int n = 8;
std::queue<char> qinput;
std::queue<char> qoutput;


HANDLE hSemFullIn;
HANDLE hSemFullOut;
HANDLE hSemEmptyIn;
HANDLE hSemEmptyOut;
HANDLE hMutexIn;
HANDLE hMutexOut;


DWORD WINAPI dwInputFile(LPVOID param) {
	std::ifstream stream(ifilename);
	char c;
	while (stream.get(c)) {
		WaitForSingleObject(hSemEmptyIn, INFINITE);
		WaitForSingleObject(hMutexIn, INFINITE);
		
		qinput.push(c);

		ReleaseMutex(hMutexIn);
		ReleaseSemaphore(hSemFullIn, 1, NULL);
	}

	WaitForSingleObject(hSemEmptyIn, INFINITE);
	WaitForSingleObject(hMutexIn, INFINITE);

	qinput.push(0);

	ReleaseMutex(hMutexIn);
	ReleaseSemaphore(hSemFullIn, 1, NULL);

	stream.close();

	return 0;
}

DWORD WINAPI dwEncryptor(LPVOID param) {
	char c;
	while (true) {
		WaitForSingleObject(hSemFullIn, INFINITE);
		WaitForSingleObject(hMutexIn, INFINITE);

		c = qinput.front();
		if (c == 0) {
			ReleaseMutex(hMutexIn);
			ReleaseSemaphore(hSemFullIn, 1, NULL);

			break;
		}
		qinput.pop();

		ReleaseMutex(hMutexIn);
		ReleaseSemaphore(hSemEmptyIn, 1, NULL);

		if (c >= 'a' && c <= 'z') {
			c -= 32;
		}
		if (c == 'Z') {
			c = 65;
		}
		if (c >= 'A' && c < 'Z') {
			++c;
		}
		

		WaitForSingleObject(hSemEmptyOut, INFINITE);
		WaitForSingleObject(hMutexOut, INFINITE);

		qoutput.push(c);

		ReleaseMutex(hMutexOut);
		ReleaseSemaphore(hSemFullOut, 1, NULL);
	}
	return 0;
}

DWORD WINAPI dwOutputFile(LPVOID param) {
	std::ofstream stream(ofilename);
	char c;
	while (true) {
		WaitForSingleObject(hSemFullOut, INFINITE);
		WaitForSingleObject(hMutexOut, INFINITE);

		c = qoutput.front();
		qoutput.pop();

		ReleaseMutex(hMutexOut);
		ReleaseSemaphore(hSemEmptyOut, 1, NULL);

		if (c == 0) {
			break;
		}
		stream.put(c);
	}
	stream.close();
	return 0;
}

DWORD WINAPI dwDecryptor(LPVOID param) {
	char c;
	while (true) {
		WaitForSingleObject(hSemFullIn, INFINITE);
		WaitForSingleObject(hMutexIn, INFINITE);

		c = qinput.front();
		if (c == 0) {
			ReleaseMutex(hMutexIn);
			ReleaseSemaphore(hSemFullIn, 1, NULL);

			break;
		}
		qinput.pop();

		ReleaseMutex(hMutexIn);
		ReleaseSemaphore(hSemEmptyIn, 1, NULL);

		if (c == 'A') {
			c = 'Z';
		}
		if (c > 'A' && c <= 'Z') {
			--c;
		}


		WaitForSingleObject(hSemEmptyOut, INFINITE);
		WaitForSingleObject(hMutexOut, INFINITE);

		qoutput.push(c);

		ReleaseMutex(hMutexOut);
		ReleaseSemaphore(hSemFullOut, 1, NULL);
	}
	return 0;
}

int _tmain(int argc, _TCHAR* argv[]) {
	//std::setlocale(LC_ALL, "rus");
	HANDLE hInput;
	HANDLE hEncryptors[n];
	HANDLE hDecryptors[n];
	HANDLE hOutput;

	hMutexIn = CreateMutex(NULL, false, NULL);
	hMutexOut = CreateMutex(NULL, false, NULL);
	hSemFullIn = CreateSemaphore(NULL, 0, m, NULL);
	hSemFullOut = CreateSemaphore(NULL, 0, m, NULL);
	hSemEmptyIn = CreateSemaphore(NULL, m, m, NULL);
	hSemEmptyOut = CreateSemaphore(NULL, m, m, NULL);

	ifilename = filename1;
	ofilename = filename2;

	hInput = CreateThread(NULL, 0, dwInputFile, NULL, 0, NULL);
	for (int i = 0; i < n; ++i) {
		hEncryptors[i] = CreateThread(NULL, 0, dwEncryptor, NULL, 0, NULL);
	}
	hOutput = CreateThread(NULL, 0, dwOutputFile, NULL, 0, NULL);

	WaitForSingleObject(hInput, INFINITE);
	WaitForMultipleObjects(n, hEncryptors, true, INFINITE);
	qinput.pop();
	// breaking output loop
	WaitForSingleObject(hSemEmptyOut, INFINITE);
	WaitForSingleObject(hMutexOut, INFINITE);

	qoutput.push(0);

	ReleaseMutex(hMutexOut);
	ReleaseSemaphore(hSemFullOut, 1, NULL);
	WaitForSingleObject(hOutput, INFINITE);

	CloseHandle(hInput);
	for (int i = 0; i < n; ++i) {
		CloseHandle(hEncryptors[i]);
	}
	CloseHandle(hOutput);
	CloseHandle(hMutexIn);
	CloseHandle(hMutexOut);
	CloseHandle(hSemFullIn);
	CloseHandle(hSemFullOut);
	CloseHandle(hSemEmptyIn);
	CloseHandle(hSemEmptyOut);

	//----------------------------------------------------------------------------

	hMutexIn = CreateMutex(NULL, false, NULL);
	hMutexOut = CreateMutex(NULL, false, NULL);
	hSemFullIn = CreateSemaphore(NULL, 0, m, NULL);
	hSemFullOut = CreateSemaphore(NULL, 0, m, NULL);
	hSemEmptyIn = CreateSemaphore(NULL, m, m, NULL);
	hSemEmptyOut = CreateSemaphore(NULL, m, m, NULL);

	ifilename = filename2;
	ofilename = filename3;

	hInput = CreateThread(NULL, 0, dwInputFile, NULL, 0, NULL);
	for (int i = 0; i < n; ++i) {
		hDecryptors[i] = CreateThread(NULL, 0, dwDecryptor, NULL, 0, NULL);
	}
	hOutput = CreateThread(NULL, 0, dwOutputFile, NULL, 0, NULL);

	WaitForSingleObject(hInput, INFINITE);
	WaitForMultipleObjects(n, hDecryptors, true, INFINITE);
	qinput.pop();
	// breaking output loop
	WaitForSingleObject(hSemEmptyOut, INFINITE);
	WaitForSingleObject(hMutexOut, INFINITE);

	qoutput.push(0);

	ReleaseMutex(hMutexOut);
	ReleaseSemaphore(hSemFullOut, 1, NULL);
	WaitForSingleObject(hOutput, INFINITE);

	CloseHandle(hInput);
	for (int i = 0; i < n; ++i) {
		CloseHandle(hDecryptors[i]);
	}
	CloseHandle(hOutput);
	CloseHandle(hMutexIn);
	CloseHandle(hMutexOut);
	CloseHandle(hSemFullIn);
	CloseHandle(hSemFullOut);
	CloseHandle(hSemEmptyIn);
	CloseHandle(hSemEmptyOut);

	return 0;
}