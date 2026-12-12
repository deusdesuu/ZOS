/*
	n - 1 ивентов-флагов обработки половины массива, для начала следующей итерации

	т.к. потоки могут в теории заходить друг на друга, то допом еще n-1 ивентов-флагов
	полной обработки массива, чтобы следующая итерация доходила одновременно с предыдущей только до середины массива,
	для последующей обработки ждем полной обработки предыдущей итерации
*/

#include <Windows.h>
#include <iostream>
#include <tchar.h>
#include <locale>


const int n = 50;
float* m = new float[n];
int* indexes = new int[n - 1];

HANDLE* hHalf;
HANDLE* hDone;
HANDLE hMutex;

void arraygen(float* m, int n) {
	std::srand((unsigned int)(std::time(NULL)));

	for (int i = 0; i < n; ++i) {
		m[i] = (std::rand() % 2001 - 1000) / 100.0f;
		if (std::rand() % 2) {
			m[i] *= (-1);
		}
	}

	return;
}

void arrayprint(float* m, int n) {
	for (int i = 0; i < n; ++i) {
		std::cout << m[i] << ' ';
	}
	std::cout << std::endl;
	return;
}

DWORD WINAPI bubblesort(LPVOID param) {
	int index = *(int*)param;
	int middle = (n - index) / 2;
	int total = n - index - 1;
	int split;

	if (index == 0) {
		split = total;
	}
	else {
		split = (n - index + 1) / 2 - 1;
	}
	if (split > total) {
		split = total;
	}

	WaitForSingleObject(hHalf[index], INFINITE);

	for (int i = 0; i < split; ++i) {
		if (i == middle && index + 1 < n - 1) {
			SetEvent(hHalf[index + 1]);
		}
		WaitForSingleObject(hMutex, INFINITE);
		if (m[i + 1] < m[i]) {
			std::swap(m[i + 1], m[i]);
		}
		ReleaseMutex(hMutex);
	}

	if (index > 0) {
		WaitForSingleObject(hDone[index - 1], INFINITE);
	}

	for (int i = split; i < total; ++i) {
		if (i == middle && index + 1 < n - 1) {
			SetEvent(hHalf[index + 1]);
		}
		WaitForSingleObject(hMutex, INFINITE);
		if (m[i + 1] < m[i]) {
			std::swap(m[i + 1], m[i]);
		}
		ReleaseMutex(hMutex);
	}

	SetEvent(hDone[index]);

	return 0;
}

int _tmain(int argc, _TCHAR* argv[]) {
	//std::setlocale(LC_ALL, "rus");

	arraygen(m, n);
	std::cout << "Исходный массив:\n";
	arrayprint(m, n);
	std::cout << '\n';

	for (int i = 0; i < n - 1; ++i) {
		indexes[i] = i;
	}

	hHalf = new HANDLE[n - 1];
	hDone = new HANDLE[n - 1];
	hMutex = CreateMutex(NULL, false, NULL);

	HANDLE hThreads[n - 1];
	DWORD dwThreads[n - 1];

	for (int i = 1; i < n - 1; ++i) {
		hHalf[i] = CreateEvent(NULL, true, false, NULL);
		hDone[i] = CreateEvent(NULL, true, false, NULL);
	}
	hHalf[0] = CreateEvent(NULL, true, true, NULL);
	hDone[0] = CreateEvent(NULL, true, false, NULL);

	for (int i = 0; i < n - 1; ++i) {
		hThreads[i] = CreateThread(NULL, 0, bubblesort, &indexes[i], NULL, &dwThreads[i]);
	}
	WaitForMultipleObjects(n - 1, hThreads, true, INFINITE);

	std::cout << "\nРезультирующий массив:\n";
	arrayprint(m, n);

	for (int i = 1; i < n; ++i) {
		if (m[i] < m[i - 1]) {
			std::cout << i << " !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << std::endl;
		}
	}

	for (int i = 0; i < n - 1; ++i) {
		CloseHandle(hHalf[i]);
		CloseHandle(hDone[i]);
		CloseHandle(hThreads[i]);
	}
	CloseHandle(hMutex);

	delete[] m;
	delete[] indexes;
	delete[] hHalf;
	delete[] hDone;

	return 0;
}