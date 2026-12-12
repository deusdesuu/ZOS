/*
	n файлов с упорядоченными последовательностями чисел
	3 потока:
		2 - читают файлы
		1 - формирует и пишет результат


*/

#include <Windows.h>
#include <iostream>
#include <tchar.h>
#include <locale>
#include <string>
#include <fstream>
#include <sstream>


const int readerscount = 2;
const int filecount = 5;

const char* files[filecount] = {"data1.txt", "data2.txt", "data3.txt", "data4.txt", "data5.txt"};
const char* output = "output.txt";

struct FileReader {
	std::ifstream stream;
	std::string line;
	std::istringstream iss;
	~FileReader() {
		stream.close();
		line.clear();
		iss.clear();
	}
};

FileReader readers[filecount];
HANDLE hRequest[readerscount];
HANDLE hReply[readerscount];
HANDLE hEndProgram;

int values[filecount];
int file_index;


int owner(int f) { return f % readerscount; }
void next_value(int index) {
	if (readers[index].iss >> values[index]) {
		return;
	}
	values[index] = -1;
	return;
}
void next_string() {
	for (int i = 0; i < filecount; ++i) {
		std::getline(readers[i].stream, readers[i].line);
		readers[i].iss.clear();
		readers[i].iss.str(readers[i].line);
	}
	return;
}
DWORD WINAPI reader_service(LPVOID param) {
	int index = *(int*)param;
	HANDLE ev[2] = { hRequest[index], hEndProgram };

	while (true) {
		if (WaitForMultipleObjects(2, ev, false, INFINITE) == WAIT_OBJECT_0 + 1) {
			break;
		}
		next_value(file_index);
		SetEvent(hReply[index]);
	}

	return 0;
}
int min_elem() {
	int result = -1;
	for (int i = 0; i < filecount; ++i) {
		if (result == -1) {
			if (values[i] != -1) {
				result = i;
			}
		}
		else {
			if (values[i] != -1 && values[i] < values[result]) {
				result = i;
			}
		}
	}
	return result;
}
DWORD WINAPI writer_service(LPVOID param) {
	std::ofstream stream(output);
	int index;

	while (true) {
		// reading new string
		next_string();
		for (int i = 0; i < filecount; ++i) {
			file_index = i;
			SetEvent(hRequest[owner(i)]);
			WaitForSingleObject(hReply[owner(i)], INFINITE);
		}
		// all files ended
		if (min_elem() == -1) {
			SetEvent(hEndProgram);
			break;
		}
		while (true) {
			index = min_elem();
			// all strings empty?
			if (index == -1) { 
				stream << '\n';
				break; 
			}
			file_index = index;
			stream << values[index] << ' ';
			SetEvent(hRequest[owner(index)]);
			WaitForSingleObject(hReply[owner(index)], INFINITE);
		}
	}
	return 0;
}

int _tmain(int argc, _TCHAR* argv[]) {
	//std::setlocale(LC_ALL, "rus");

	for (int i = 0; i < readerscount; ++i) {
		hRequest[i] = CreateEvent(NULL, false, false, NULL);
		hReply[i] = CreateEvent(NULL, false, false, NULL);
	}
	hEndProgram = CreateEvent(NULL, true, false, NULL);
	
	for (int i = 0; i < filecount; ++i) {
		readers[i].stream.open(files[i]);
		values[i] = -1;
	}

	int ids[readerscount];
	HANDLE hThreads[readerscount];
	for (int i = 0; i < readerscount; ++i) {
		ids[i] = i;
		hThreads[i] = CreateThread(NULL, 0, reader_service, &ids[i], 0, NULL);
	}
	HANDLE hWriter = CreateThread(NULL, 0, writer_service, NULL, 0, NULL);
	
	WaitForMultipleObjects(2, hThreads, true, INFINITE);
	WaitForSingleObject(hWriter, INFINITE);

	for (int i = 0; i < readerscount; ++i) {
		CloseHandle(hRequest[i]);
		CloseHandle(hReply[i]);
	}
	CloseHandle(hEndProgram);
	for (int i = 0; i < readerscount; ++i) {
		CloseHandle(hThreads[i]);
	}
	CloseHandle(hWriter);
	return 0;
}