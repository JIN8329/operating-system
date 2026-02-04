#include <iostream>
#include <windows.h> 
using namespace std;

void printNumofCPU()
{
	SYSTEM_INFO stSysinfo; //  GetSystemInfo 함수 매개변수
	GetSystemInfo(&stSysinfo); // GetSystemInfo 함수 사용하여 각 시스템 정보를 가져옴
	cout << "Number of CPUs : " << stSysinfo.dwNumberOfProcessors << endl; // 머신에 설치된 CPU의 개수 출력
}

void printCurrentTime() // 현재 날짜 및 시각 출력
{
	SYSTEMTIME st;
	GetLocalTime(&st);
	if (st.wSecond < 10) // 현재 초가 1자리 수일 경우
	{
		cout << st.wYear << "." << st.wMonth << "." << st.wDay << " " << st.wHour << ":" << st.wMinute << ":0" << st.wSecond;
	}
	else // 현재 초가 두자리 수일 경우
	{
		cout << st.wYear << "." << st.wMonth << "." << st.wDay << " " << st.wHour << ":" << st.wMinute << ":" << st.wSecond;
	}

}
	
double CalCPULOAD() // CPU 사용률 계산
{
	FILETIME idle, kernel, user; // GetSystemTimes 함수의 매개변수들

	GetSystemTimes(&idle, &kernel, &user); // 1초전의 kernel, user, idle의 각 high와 low datatime
	DWORD Kernel_high1 = kernel.dwHighDateTime;
	DWORD Kernel_low1 = kernel.dwLowDateTime;
	DWORD user_high1 = user.dwHighDateTime;
	DWORD user_low1 = user.dwLowDateTime;
	DWORD idle_high1 = idle.dwHighDateTime;
	DWORD idle_low1 = idle.dwLowDateTime;

	Sleep(1000); // 1초 지연

	GetSystemTimes(&idle, &kernel, &user); // 현재 kernel, user, idle의 각 high와 low datatime
	DWORD Kernel_high2 = kernel.dwHighDateTime;
	DWORD Kernel_low2 = kernel.dwLowDateTime;
	DWORD user_high2 = user.dwHighDateTime;
	DWORD user_low2 = user.dwLowDateTime;
	DWORD idle_high2 = idle.dwHighDateTime;
	DWORD idle_low2 = idle.dwLowDateTime;

	double kernel_total = (Kernel_high2 + Kernel_low2) - (Kernel_high1 + Kernel_low1); // kernel의 총 시간
	double user_total = (user_high2 + user_low2) - (user_high1 + user_low1); // user의 총 시간
	double idle_total = (idle_high2 + idle_low2) - (idle_high1 + idle_low1); // idle의 총 시간
	double CpuLoad = (user_total + kernel_total - idle_total) * 100 / (user_total + kernel_total); // CPU Load 공식
	return CpuLoad; // 구한 CPU 사용률을 리턴
}

double Average(int i, int k, double avg[]) // 평균 계산
{
	double add = 0; // 합계
	double result = 0; // 평균 결과

	for (int j = 0; j < k; j++)
	{
		add += avg[i - j];
	}
	result = add / double(k);
	return result;
}

void printCPULoad(double r) // CPU 사용률 출력
{
	cout << "[CPU Load:";
	cout.width(7);
	cout << fixed;
	cout.precision(2); // 소수점 두자리 수까지
	cout << r;
	cout << "%] ";
}

void print5AVGCPU(int i, double avg[]) // CPU 사용률 평균 출력
{
	cout << "[5sec avg:";
	cout.width(8);
	cout << fixed;
	cout.precision(2); // 소수점 두자리 수까지
	cout << Average(i, 5, avg) << "%] ";
}

void print10AVGCPU(int i, double avg[]) // CPU 사용률 10초마다의 평균 출력
{
	cout << "[10sec avg:";
	cout.width(8);
	cout << fixed;
	cout.precision(2); // 소수점 두자리 수까지
	cout << Average(i, 10, avg) << "%] ";
}

void print15AVGCPU(int i, double avg[]) // CPU 사용률 15초마다의 평균 출력
{
	cout << "[15sec avg:";
	cout.width(8);
	cout << fixed;
	cout.precision(2); // 소수점 두자리 수까지
	cout << Average(i, 15, avg) << "%] ";
}

int main()
{
	double avg[1000]; // CPU 사용률을 저장할 배열
	printNumofCPU(); // 현재 머신에 설치된 CPU 개수 출력

	for (int i = 0; i <= 100; i++) // 임의로 반복 횟수 지정 (총 100초)
	{
		double r = CalCPULOAD(); // CPU 사용률 계산하여 r에 저장
		avg[i] = r; // avg의 i번째 인덱스에 저장

		if (i == 0) // 처음은 아직 계산된 CPU 사용률이 없음
		{
			cout.width(4);
			cout << i << " ";
			printCurrentTime();
			cout << " : ";
		}

		if (i >= 1) // 계산된 CPU 사용률 출력
		{
			cout.width(4);
			cout << i << " ";
			printCurrentTime();
			cout << " : ";
			printCPULoad(r);
		}

		if (i < 5) // 5초가 아직 지나지 않았다면 5초마다의 평균을 구하지 못함
			cout << endl;

		else if (i >= 5 && i < 10) // 5초가 지났고 10초를 지나지 않았다면 5초마다의 평균만 출력
		{
			print5AVGCPU(i, avg);
			cout << endl;
		}

		else if (i >= 10 && i < 15) // 10초가 지났고 15초가 지나지 않았다면 10초마다의 평균 출력
		{
			print5AVGCPU(i, avg);
			print10AVGCPU(i, avg);
			cout << endl;
		}

		else if (i >= 15) // 15초가 넘어갔다면 15초마다의 평균 출력
		{
			print5AVGCPU(i, avg);
			print10AVGCPU(i, avg);
			print15AVGCPU(i, avg);
			cout << endl;
		}
	}
}