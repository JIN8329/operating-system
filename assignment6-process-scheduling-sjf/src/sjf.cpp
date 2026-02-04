#include <iostream> // 표준 입출력 스트림 사용을 위한 헤더
#include <fstream> // 파일 입출력을 위한 헤더
#include <sstream> // 문자열 스트림 처리에 사용되는 헤더
#include <string>  // 문자열 처리 기능을 제공하는 헤더
#include <cstdlib> // 일반적인 유틸리티 함수 및 상수를 제공하는 헤더
#include <iomanip> // 입출력 형식 조정을 위한 헤더

using namespace std;

#define MAX 100 // 임의로 설정한 최대값

// Global variables
int ProcessFT[10] = { 0 };  // 각 프로세스의 완료 시간
int ProcessID[10] = { 0 };  // 각 프로세스의 ID
int arrivalT[10] = { 0 };   // 각 프로세스의 도착 시간 (처음 도착한 시간)
int allprocesstime[10] = { 0 }; // 각 프로세스의 총 CPU burst 시간과 I/O 시간을 합친 시간
int a[MAX][MAX] = { 0 };    // 입력 데이터를 저장하는 배열

int Ar = 0;  // 행 개수
int Ac = 0;  // 열 개수
int maxc = 0; // 열의 최대값

// Token에서 프로세스 ID 추출
int extract_process_id(const string& token)
{
    if (token.size() > 1 && token[0] == 'P')
    {
        return stoi(token.substr(1));
    }
    return -1;
}

// Token에서 도착 시간 추출
int extract_arrival_time(const string& token)
{
    if (token.size() > 1 && token[0] == 'A')
    {
        return stoi(token.substr(8));
    }
    return -1;
}

// Token에서 CPU burst 시간 추출
int extract_cpu_time(const string& token)
{
    if (token.size() > 1 && token[0] == 'C')
    {
        return stoi(token.substr(4));
    }
    return -1;
}

// Token에서 IO burst 시간 추출
int extract_io_time(const string& token)
{
    if (token.size() > 1 && token[0] == 'I')
    {
        return stoi(token.substr(4));
    }
    return -1;
}

// 입력 파일 읽기
void read_file(const string& filename, int& Fr, int& Fc, int& maxFc)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "ERROR: file open" << endl;
        exit(1);
    }

    string line;
    Fr = 0;

    // 파일 한 줄씩 읽기
    while (getline(file, line))
    {
        if (Fr > 0)
        {
            if (Fc > maxFc)
            {
                maxFc = Fc;
            }
        }
        cout << line << endl; // 파일 내용을 콘솔에 출력

        istringstream stream(line);
        string token;
        Fc = 0;

        // Token 처리
        while (stream >> token)
        {
            if (token.front() == 'P') // 프로세스 ID 추출
            {
                a[Fr][Fc++] = extract_process_id(token);
            }
            else if (token.front() == 'A') // 처음 도착하는 시간 추출
            {
                a[Fr][Fc++] = extract_arrival_time(token);
            }
            else if (token.front() == 'C') // CPU burst time 추출
            {
                a[Fr][Fc++] = extract_cpu_time(token);
            }
            else if (token.front() == 'I') // I/O time 추출
            {
                a[Fr][Fc++] = extract_io_time(token);
            }

        }
        Fr++;
    }

    file.close();
}

// 모든 요소가 1인지 확인 (이 전체 코드에서는 모든 프로세스가 종료되었는지 확인하는 용도로 사용)
bool allOnes(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] != 1)
            return false;
    }
    return true;
}


int main(int argc, char** argv)
{
    if (argc != 2)
    {
        cout << "파일을 하나만 입력하세요" << endl;
        return 0;
    }

    int minarr = 0;  // 최소 도착 시간
    int timeslice = 0;  // 1초씩 실행하기 위한 단위
    int average = 0;  // 평균 대기 시간 계산
    int i = 0, j = 0;  // 루프 변수
    int arrivalT2[10] = { 0 };  // 도착 시간 복사본 (그 다음 CPU burst가 도착하는 시간)
    int ready_state[10] = { 0 };  // 현재 실행 가능한 프로세스의 상태
    int totaltime = 0;  // 전체 실행 시간

    // 파일 읽기
    read_file(argv[1], Ar, Ac, maxc);

    // 초기화
    for (i = 0; i < Ar; i++)
    {
        ProcessID[i] = a[i][0];
        arrivalT[i] = a[i][1]; 
        arrivalT2[i] = a[i][1]; 
        for (int j = 2; j < maxc; j++)
        {
            allprocesstime[i] += a[i][j];
        }
    }

    // 모든 시간을 더해서 총 걸리는 시간의 최대치를 임의의로 설정
    for (i = 0; i < Ar; i++)
    {
        ready_state[i] = a[i][2];
        totaltime += allprocesstime[i];
    }

    int mincpu[500] = { 0 }; // 최소 CPU burst 시간 저장

    minarr = arrivalT[0]; // 최소 도착 시간 초기화
    for (i = 0; i < Ar; i++)
    {
        if (minarr > arrivalT[i])
        {
            minarr = arrivalT[i];
        }
    }

    int count_CPU_burst[10] = { 0 }; // 실행된 CPU burst 카운트

    int check_Process[10] = { 0 }; // 프로세스 완료 여부

    int remain_CPU_burst[10] = { 0 }; // 남은 CPU burst 수

    // 남은 CPU burst 수 초기화
    for (i = 0; i < 10; i++)
    {
        remain_CPU_burst[i] += 1;
    }
    for (i = 0; i < Ar; i++)
    {
        for (j = 3; j < maxc; j += 2)
        {
            if (a[i][j] != 0)
            {
                remain_CPU_burst[i]++;
            }
        }
    }

    timeslice = minarr; // 시작 시간 설정 (1초씩 시간이 증가하면서 실행)
    int mincpu_PID = 100; // 최소 프로세스 ID 저장

    // Preemptive SJF scheduling 실행
    while (timeslice <= totaltime)
    {
        if (allOnes(check_Process, Ar)) // 모든 프로세스의 CPU burst를 끝낸 경우
        {
            break;
        }

        mincpu[timeslice] = 100; // 초기 최소값 설정

        for (i = 0; i < Ar; i++) // ready state인 Process 중에서 최소인 CPU burst time 찾기
        {
            if (arrivalT2[i] <= timeslice && ready_state[i] > 0)
            {
                if (mincpu[timeslice] > ready_state[i]) // 이전에 찾았던 최소 CPU burst 시간보다 더 작은 CPU burst time을 찾은 경우
                {
                    mincpu[timeslice] = ready_state[i];
                    minarr = arrivalT2[i];
                    mincpu_PID = ProcessID[i];

                }
                else if (mincpu[timeslice] == ready_state[i]) // 이전에 찾았던 최소 CPU burst time과 같은 경우
                {
                    if (arrivalT2[i] == minarr) // 도착 시간이 같은 경우
                    {
                        if (mincpu_PID > ProcessID[i]) // 프로세스 ID가 더 작은 경우를 먼저 실행
                        {
                            mincpu[timeslice] = ready_state[i];
                            minarr = arrivalT2[i];
                            mincpu_PID = ProcessID[i];
                        }
                    }
                    else if (minarr > arrivalT2[i]) // 도착 시간이 더 빠른 것부터 실행
                    {
                        mincpu[timeslice] = ready_state[i];
                        minarr = arrivalT2[i];
                        mincpu_PID = ProcessID[i];
                    }
                }
            }
        }

        for (i = 0; i < Ar; i++) // 현재 타임에서 가장 작은 CPU burst time을 1초 실행하여 시간이 1초 감소
        {
            if (arrivalT2[i] <= timeslice && ready_state[i] == mincpu[timeslice] && arrivalT2[i] == minarr && ProcessID[i] == mincpu_PID)
            {
                ready_state[i] -= 1;
            }
        }

        for (i = 0; i < Ar; i++) // 프로세스의 CPU burst time이 0이 된 경우
        {
            if (check_Process[i] == 0 && ready_state[i] == 0) // 실행이 끝나지 않았으면서 CPU burst time이 0이 된 경우
            {
                remain_CPU_burst[i] -= 1; 
                if (remain_CPU_burst[i] > 0) // 아직 CPU burst가 남아 있는 경우
                {
                    arrivalT2[i] = (timeslice + 1) + a[i][3 + (2 * count_CPU_burst[i])]; // I/O 시간이 지나고 그 다음 CPU burst time이 들어오게 되는 arrival time 갱신
                    ready_state[i] = a[i][4 + (2 * count_CPU_burst[i])]; // 다음 CPU burst time으로 초기화
                    a[i][3 + (2 * count_CPU_burst[i])] = 0;
                }
                else // 남아 있지 않은 경우 종료된 것으로 판단
                {
                    check_Process[i] = 1;
                    ProcessFT[i] = timeslice + 1;
                }
                count_CPU_burst[i] += 1;
            }
        }

        timeslice++;

    }
    
    cout << endl;
    cout << "Process Waiting Time" << endl;
    cout << "---------------------------------" << endl;

    // 대기 시간 = 종료된 시간 - 처음 도착한 시간 - I/O와 CPU burst time을 다 더한 시간
    for (i = 0; i < Ar; i++)
    {
        cout << "P0" << ProcessID[i] << "\t: " << setw(4) << ProcessFT[i] - arrivalT[i] - allprocesstime[i] << endl;
        average += ProcessFT[i] - arrivalT[i] - allprocesstime[i];
    }

    cout << "---------------------------------" << endl;
    cout << fixed << setprecision(2);  // 소수점 2자리까지 설정
    cout << "Average Waiting Time  = " << average / (double)Ar;

    return 0;
}
