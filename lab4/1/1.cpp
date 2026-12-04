/*
	n цехов формируют по k заявок каждый
	обработать все (собрать в единый массив записей)

	сделаем n потоков, которые будут отправлять заявки в общий буфер (1..k заявок)
	и n потоков-читателей буфера, для обработки заявок
	сам буфер пусть будет размера buf_size

	по аналогии с задачей из примера два считающих семафора hSemFull, hSemEmpty

*/

#include <Windows.h>
#include <iostream>
#include <tchar.h>
#include <locale>


const int n = 10;
const int k = 7;
const int buf_size = 5;

std::pair<int, int> buffer[buf_size];

HANDLE hSemFull;
HANDLE hSemEmpty;
HANDLE hMutex;

int results[n];
int cur_pos = 0;

bool finished = false;

DWORD WINAPI manufactory(LPVOID param) {
	int manufactory_id = *(int*)param;
	
	std::srand((unsigned)(std::time(NULL) + 1000 * manufactory_id));
	int request_amount = (rand() % k + 1);

	for (int i = 0; i < request_amount; ++i) {
		WaitForSingleObject(hSemEmpty, INFINITE);
		WaitForSingleObject(hMutex, INFINITE);

		// оставляем заявку в буфере
		buffer[cur_pos] = std::pair<int, int>(manufactory_id, rand() % 100);
		++cur_pos;

		ReleaseMutex(hMutex);
		ReleaseSemaphore(hSemFull, 1, NULL);
	}
	return 0;
}
DWORD WINAPI request_handler(LPVOID param) {
	while (true) {
		WaitForSingleObject(hSemFull, INFINITE);
		WaitForSingleObject(hMutex, INFINITE);

		if (finished) {
			break;
		}

		// переносим заявку в обработанные
		--cur_pos;
		results[buffer[cur_pos].first] += buffer[cur_pos].second;

		ReleaseMutex(hMutex);
		ReleaseSemaphore(hSemEmpty, 1, NULL);
	}
	return 0;
}


int _tmain(int argc, _TCHAR* argv[]) {
	//std::setlocale(LC_ALL, "rus");

	HANDLE hReaders[buf_size];
	HANDLE hWriters[n];
	DWORD dwWriters[n];

	int* writers_id = new int[n];
	for (int i = 0; i < n; ++i) {
		writers_id[i] = i;
	}

	hSemFull = CreateSemaphore(NULL, 0, buf_size, NULL);
	hSemEmpty = CreateSemaphore(NULL, buf_size, buf_size, NULL);
	hMutex = CreateMutex(NULL, false, NULL);

	for (int i = 0; i < n; ++i) {
		hWriters[i] = CreateThread(NULL, 0, manufactory, &writers_id[i], 0, &dwWriters[i]);
	}
	for (int i = 0; i < buf_size; ++i) {
		hReaders[i] = CreateThread(NULL, 0, request_handler, NULL, 0, NULL);
	}
	WaitForMultipleObjects(n, hWriters, true, INFINITE);
	
	bool empty;

	// дожидаемся конца обработки данных в буфере
	while(true) {
		WaitForSingleObject(hMutex, INFINITE);
		if (cur_pos == 0) {
			empty = true;
		}
		if (empty) {
			finished = true;
		}
		ReleaseMutex(hMutex);
		if (empty) {
			break;
		}
	}
	// будим обработчиков, чтобы они завершились
	ReleaseSemaphore(hSemFull, buf_size, NULL);
	WaitForMultipleObjects(buf_size, hReaders, TRUE, INFINITE);
	
	for (int i = 0; i < n; ++i) {
		CloseHandle(hWriters[i]);
	}
	for (int i = 0; i < buf_size; ++i) {
		CloseHandle(hReaders[i]);
	}
	CloseHandle(hSemFull);
	CloseHandle(hSemEmpty);
	CloseHandle(hMutex);

	delete[] writers_id;

	std::cout << "Единая заявка:\n";
	for (int i = 0; i < n; ++i) {
		std::cout << "Цех " << i + 1 << ".\tТребуется материалов: " << results[i] << '\n';
	}
	std::cout << std::endl;

	return 0;
}