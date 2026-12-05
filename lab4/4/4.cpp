/*
	Пул печати объемом n байт
	Поток управления пулом
	m потоков печати



	m потоков с m текстовыми файлами пишут свои файлы в пул (queue)
	поток управления пулом пишет текст из пула в результирующий файл
*/

#include <Windows.h>
#include <iostream>
#include <tchar.h>
#include <locale>
#include <fstream>
#include <queue>


const int n = 20;
const int m = 2;

const char* data = "data.txt";
const char* data2 = "data2.txt";
const char* output = "output.txt";

HANDLE hSemFull;
HANDLE hSemEmpty;
HANDLE hMutexFile;
HANDLE hMutexBuffer;

std::queue<char> qbuffer;


DWORD WINAPI dwPrinter(LPVOID param) {
	const char* filename = *(const char**)param;
	std::ifstream stream(filename);
	char c;
	// Entering the critical section until the file is fully printed
	WaitForSingleObject(hMutexFile, INFINITE);
	while (stream.get(c)) {
		WaitForSingleObject(hSemEmpty, INFINITE);
		WaitForSingleObject(hMutexBuffer, INFINITE);

		qbuffer.push(c);

		ReleaseMutex(hMutexBuffer);
		ReleaseSemaphore(hSemFull, 1, NULL);
	}

	WaitForSingleObject(hSemEmpty, INFINITE);
	WaitForSingleObject(hMutexBuffer, INFINITE);
	qbuffer.push(0);
	ReleaseMutex(hMutexBuffer);
	ReleaseSemaphore(hSemFull, 1, NULL);

	ReleaseMutex(hMutexFile);
	return 0;
}

DWORD WINAPI dwController(LPVOID param) {
	std::ofstream stream(output);
	int filecount = m;
	char c;

	while (filecount) {
		WaitForSingleObject(hSemFull, INFINITE);
		WaitForSingleObject(hMutexBuffer, INFINITE);

		c = qbuffer.front();
		qbuffer.pop();

		ReleaseMutex(hMutexBuffer);
		ReleaseSemaphore(hSemEmpty, 1, NULL);

		if (c == 0) {
			--filecount;
			stream.put('\n');
		}
		else {
			stream.put(c);
		}
	}
	return 0;
}

int _tmain(int argc, _TCHAR* argv[]) {
	//std::setlocale(LC_ALL, "rus");
	HANDLE hWriters[m];
	HANDLE hController;
	DWORD dwWriters[m];

	hMutexFile = CreateMutex(NULL, false, NULL);
	hMutexBuffer = CreateMutex(NULL, false, NULL);
	hSemFull = CreateSemaphore(NULL, 0, n, NULL);
	hSemEmpty = CreateSemaphore(NULL, n, n, NULL);

	const char* files[m];
	files[0] = data;
	files[1] = data2;

	for (int i = 0; i < m; ++i) {
		hWriters[i] = CreateThread(NULL, 0, dwPrinter, &files[i], 0, &dwWriters[i]);
	}
	hController = CreateThread(NULL, 0, dwController, NULL, 0, NULL);

	WaitForMultipleObjects(m, hWriters, true, INFINITE);
	WaitForSingleObject(hController, INFINITE);

	for (int i = 0; i < m; ++i) {
		CloseHandle(hWriters[i]);
	}
	CloseHandle(hController);
	CloseHandle(hMutexFile);
	CloseHandle(hMutexBuffer);
	CloseHandle(hSemFull);
	CloseHandle(hSemEmpty);

	return 0;
}