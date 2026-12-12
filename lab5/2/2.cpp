/*
	rendezvous?????????

	e^x в ряд Маклорена х=0

	f(x) = 1 + x/1 + x^2/2 + x^n/n!

	вызывающая задача - ф-я суммы элементов ряда
	обслуживающая - ф-я нахождения x^n/n!

	x^(n+1)/(n+1)! = x^n/n! * x/(n + 1)
	cho delat

	2 обслуживающих: под x^n и n!
*/

#include <Windows.h>
#include <iostream>
#include <tchar.h>
#include <locale>
#include <cmath>


HANDLE hRequestPow;
HANDLE hRequestFac;
HANDLE hReplyPow;
HANDLE hReplyFac;
HANDLE hEndProgram;

double x_pow;
double n_fac, n_cur;
double result;


int steps = 15;
int x_arg = 2;

DWORD WINAPI sum(LPVOID param) {
	
	result = 1;
	x_pow = 1;
	n_fac = 1;

	for (n_cur = 1; n_cur < steps; ++n_cur) {
		SetEvent(hRequestPow);
		WaitForSingleObject(hReplyPow, INFINITE);
		
		SetEvent(hRequestFac);
		WaitForSingleObject(hReplyFac, INFINITE);

		result += x_pow / n_fac;
	}

	SetEvent(hEndProgram);

	return 0;
}

DWORD WINAPI pow_service(LPVOID param) {
	HANDLE ev[2] = { hRequestPow, hEndProgram };
	while (true) {
		// если дождались ev[1] - break
		if (WaitForMultipleObjects(2, ev, false, INFINITE) == WAIT_OBJECT_0 + 1) {
			break;
		}
		x_pow = x_pow * x_arg;
		SetEvent(hReplyPow);
	}

	return 0;
}

DWORD WINAPI fac_service(LPVOID param) {
	HANDLE ev[2] = { hRequestFac, hEndProgram };
	while (true) {
		if (WaitForMultipleObjects(2, ev, false, INFINITE) == WAIT_OBJECT_0 + 1) {
			break;
		}
		n_fac = n_fac * n_cur;
		SetEvent(hReplyFac);
	}
	return 0;
}

int _tmain(int argc, _TCHAR* argv[]) {
	//std::setlocale(LC_ALL, "rus");

	hRequestPow = CreateEvent(NULL, false, false, NULL);
	hRequestFac = CreateEvent(NULL, false, false, NULL);
	hReplyPow   = CreateEvent(NULL, false, false, NULL);
	hReplyFac   = CreateEvent(NULL, false, false, NULL);
	hEndProgram = CreateEvent(NULL, true, false, NULL);

	HANDLE hThreads[3];
	hThreads[0] = CreateThread(NULL, 0, sum,		 NULL, 0, NULL);
	hThreads[1] = CreateThread(NULL, 0, pow_service, NULL, 0, NULL);
	hThreads[2] = CreateThread(NULL, 0, fac_service, NULL, 0, NULL);

	WaitForMultipleObjects(3, hThreads, true, INFINITE);

	for (int i = 0; i < 3; ++i) {
		CloseHandle(hThreads[i]);
	}
	CloseHandle(hRequestPow);
	CloseHandle(hRequestFac);
	CloseHandle(hReplyPow);
	CloseHandle(hReplyFac);
	CloseHandle(hEndProgram);

	std::cout.precision(15);
	std::cout << "sum:\t\te^x = " << result << '\n';
	std::cout << "cmath.exp:\te^x = " << std::exp(x_arg) << std::endl;
	
	return 0;
}