#include <iostream>
#include <windows.h>
#include <psapi.h>
#pragma comment(lib, "psapi.lib")
using namespace std;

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

void printCurrentProcess() // 현재 실행 중인 프로세스 수 출력
{
	DWORD Process[1024], CountByte; // 프로세스를 저장할 배열과 리턴할 바이트 값
	int NumProcess; // 프로세스 수 저장할 변수
	EnumProcesses(Process, sizeof(Process), &CountByte); // 컴퓨터 프로세스 ID 정보를 불러옴
	NumProcess = CountByte / sizeof(DWORD); //프로세스 수
	cout << NumProcess;
}

int main()
{
	for (int i = 0; i < 100; i++)
	{
		printCurrentTime();
		cout << " : ";
		printCurrentProcess();
		cout << endl;
		Sleep(1000); // 1초마다 출력될 수 있도록 1초 지연 시킴
	}

}