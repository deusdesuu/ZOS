/*
	asd
*/

#include <Windows.h>
#include <iostream>
#include <tchar.h>


void program_abort() {
	return;
}

int _tmain(int argc, _TCHAR* argv[]) {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	const _TCHAR* exe = _T("app.exe");

	// главный процесс запоминает все дочерние, и с его завершением завершаются и дочерние
	HANDLE hJob = CreateJobObject(NULL, NULL);
	if (hJob == NULL) {
		std::cout << "CreateJobObject: " << GetLastError() << std::endl;
		return 1;
	}
	JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli = { 0 };
	jeli.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
	if (!SetInformationJobObject(hJob, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli))) {
		std::cout << "SetInformationJobObject: " << GetLastError() << std::endl;
	}

	int choice;
	while (true) {
		std::cout << "\n=== МЕНЮ ===\n"
			<< " 1. A * B\n"
			<< " 2. Удалить дубликаты\n"
			<< " 3. Самое частое слово\n"
			<< " 4. Элементы матрицы\n"
			<< " 5. Решето Эратосфена\n"
			<< " 0. Выход\n"
			<< "Выбор: ";
		std::cin >> choice;

		if (!std::cin) {
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			std::cout << "Неверный вариант выбора!\n";
			continue;
		}
		std::system("cls");
		if (choice == 0) {
			program_abort();
			break;
		}

		_TCHAR cmd[512];
		_stprintf_s(cmd, _T("\"%s\" %d"), exe, choice); // "app.exe" <choice>

		STARTUPINFO			si = { sizeof(si) }; // параметры процесса
		PROCESS_INFORMATION	pi = { 0 }; // дескриптор процесса

		_TCHAR buffer[100];
		_stprintf_s(buffer, _T("Задача %d"), choice);
		si.lpTitle = buffer;

		/*
			lpApplicationName
			lpCommandLine
			lpProcessAttributes
			lpThreadAttributes
			bInheritHandles
			dwCreationFlags
			lpEnvironment
			lpCurrentDirectory
			lpStartupInfo
			lpProcessInformation
			
		*/
		if (!CreateProcess(NULL, cmd, NULL, NULL, false, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi)) {
			std::cout << "не удалось запустить: " << GetLastError() << std::endl;
			continue;
		}

		if (!AssignProcessToJobObject(hJob, pi.hProcess)) {
			std::cout << "AssignProcessToJobObject: " << GetLastError() << std::endl;
		}

		// Закрываем дескрипторы app.exe
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);
	}

	CloseHandle(hJob);

	return 0;
}