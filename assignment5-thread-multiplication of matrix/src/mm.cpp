#include <iostream>    // 표준 입출력 사용
#include <fstream>     // 파일 입출력 사용
#include <sstream>     // 문자열 스트림 사용
#include <string>      // 문자열 처리
#include <regex>       // 정규 표현식 사용
#include <vector>      // 벡터 자료구조 사용
#include <thread>      // 스레드 사용
#include <chrono>      // 시간 측정을 위한 라이브러리
#include <windows.h>   // Windows API 사용 (Sleep 함수)
#include <iomanip>     // 출력 형식을 위해 setw 함수 사용
using namespace std;

#define MAX_MATRIX 10        // 최대 행렬 개수
#define MAX_ROW 100          // 행렬의 최대 행 크기
#define MAX_COL 100          // 행렬의 최대 열 크기

int A[MAX_ROW][MAX_COL];    // 행렬 A
int B[MAX_ROW][MAX_COL];    // 행렬 B
int C[MAX_ROW][MAX_COL];    // 행렬 C
int R[MAX_ROW][MAX_COL];    // 결과 행렬 R
int R_temp[MAX_ROW][MAX_COL]; // 임시 결과 행렬 R_temp

int Ar, Ac;                 // 행렬 A의 행과 열 크기
int Br, Bc;                 // 행렬 B의 행과 열 크기
int Cr, Cc;                 // 행렬 C의 행과 열 크기
int Rr, Rc;                 // 결과 행렬 R의 행과 열 크기
int R_temp_r, R_temp_c;     // 임시 결과 행렬 R_temp의 행과 열 크기
int same_part;              // 두 행렬 곱셈에서 같은 차원의 크기

//#########################################################################################
#define DELIM		" \r\t"  // 토큰 분리를 위한 구분자
#define MAX_LINE	1000     // 최대 라인 길이

// 행렬을 파일에서 읽어와 2차원 배열에 저장하는 함수
void read_matrix(int M[MAX_ROW][MAX_COL], int& Mr, int& Mc, const string& filename)
{
    ifstream file(filename);  // 파일을 엽니다.
    if (!file.is_open()) {    // 파일이 열리지 않으면 에러 메시지를 출력하고 종료합니다.
        cerr << "ERROR: file open\n";
        exit(1);
    }

    string line;
    Mr = 0;                   // 행의 초기값 설정
    while (getline(file, line) && Mr < MAX_ROW) {  // 파일에서 한 줄씩 읽어서
        istringstream lineStream(line);  // 문자열 스트림으로 변환
        string token;
        Mc = 0;               // 열의 초기값 설정

        while (lineStream >> token && Mc < MAX_COL) { // 각 토큰을 읽어 숫자로 변환
            try {
                M[Mr][Mc++] = stoi(token);  // 문자열을 정수로 변환하여 행렬에 저장
            }
            catch (const invalid_argument&) { // 숫자가 아닌 값이 들어오면 에러 메시지 출력
                cerr << "숫자가 아닌 값을 발견했습니다: " << token << endl;
                M[Mr][Mc++] = 0;  // 기본값으로 설정
            }
        }
        Mr++;                  // 다음 행으로 이동
    }

    file.close();              // 파일을 닫음
}

// 두 행렬을 곱하여 특정 위치(row, col)의 값을 계산하는 함수
void multiply_matrix(int M1[MAX_ROW][MAX_COL], int M2[MAX_ROW][MAX_COL], int same_part, int row, int col)
{
    Sleep(1000);               // 스레드의 지연 시간을 줌 (1초 대기)

    int sum = 0;
    for (int k = 0; k < same_part; ++k) {  // 행렬 곱셈을 수행
        sum += (M1[row][k] * M2[k][col]);
    }
    R[row][col] = sum;         // 결과 행렬의 해당 위치에 값 저장
}

// 멀티스레드를 사용해 두 행렬을 곱하는 함수
void multiply_matrix_multithread(int M1[MAX_ROW][MAX_COL], int M2[MAX_ROW][MAX_COL], int M1_r, int same_part, int M2_c)
{
    vector<thread> threads;            // 스레드를 저장할 벡터

    // 각 스레드는 행렬의 특정 위치를 계산합니다.
    for (int i = 0; i < M1_r; ++i) {
        for (int j = 0; j < M2_c; ++j) {
            threads.emplace_back(multiply_matrix, M1, M2, same_part, i, j); // 스레드 생성
        }
    }

    // 모든 스레드가 완료될 때까지 기다림
    for (auto& thread : threads) {
        thread.join();
    }

    // 계산된 행렬 곱셈의 크기를 출력
    cout << "( " << setw(5) << M1_r << "x" << same_part << "     " << ") X ( ";
    cout << setw(5) << same_part << "x" << M2_c << "     " << ") = ( ";
    cout << setw(5) << M1_r << "x" << M2_c << setw(5) << " )" << endl;
}

// R 행렬의 결과를 R_temp에 복사하는 함수
void CopyResult(int R[MAX_ROW][MAX_COL], int R_temp[MAX_ROW][MAX_COL])
{
    for (int i = 0; i < Rr; i++)
        for (int j = 0; j < Rc; j++)
            R_temp[i][j] = R[i][j];    // 결과를 R_temp에 복사
    R_temp_r = Rr;                     // 행 크기 저장
    R_temp_c = Rc;                     // 열 크기 저장
}

int main(int argc, char* argv[])
{
    auto start = chrono::high_resolution_clock::now(); // 시작 시간 기록

    if (argc < 3) {   // 인자 수가 부족하면 에러 메시지를 출력
        cerr << "ERROR: Input sequence is incorrect!\n";
        cerr << "Usage: matrix_multiplication <matrixA_file> <matrixB_file> [<matrixC_file> ...]\n";
        return 1;
    }

    int matrix_count = argc - 1;  // 매트릭스 파일의 개수
    if (matrix_count > MAX_MATRIX) {  // 행렬 개수가 초과하면 에러 출력
        cerr << "ERROR: Exceeded maximum matrix count (10 allowed)\n";
        return 1;
    }

    memset(A, 0, sizeof(int) * MAX_ROW * MAX_COL);  // 행렬 A를 0으로 초기화
    Ar = Ac = 0;                                    // 행렬 A의 행과 열 크기 초기화

    memset(B, 0, sizeof(int) * MAX_ROW * MAX_COL);  // 행렬 B를 0으로 초기화
    Br = Bc = 0;                                    // 행렬 B의 행과 열 크기 초기화

    read_matrix(A, Ar, Ac, argv[1]);  // 첫 번째 파일로부터 행렬 A 읽기
    read_matrix(B, Br, Bc, argv[2]);  // 두 번째 파일로부터 행렬 B 읽기

    same_part = Ac;                   // 곱셈을 위한 동일 부분 설정

    multiply_matrix_multithread(A, B, Ar, same_part, Bc);  // A와 B의 곱셈 수행
    Rr = Ar;                          // 결과 행렬의 행 크기
    Rc = Bc;                          // 결과 행렬의 열 크기

    if (matrix_count > 2) {           // 추가적인 행렬 파일이 있는 경우
        for (int i = 3; i <= matrix_count; i++) {
            memset(C, 0, sizeof(int) * MAX_ROW * MAX_COL); // 행렬 C를 0으로 초기화
            Cr = Cc = 0;                                  // 행렬 C의 행과 열 크기 초기화
            CopyResult(R, R_temp);                        // R의 결과를 R_temp에 복사

            read_matrix(C, Cr, Cc, argv[i]);              // i번째 파일로부터 행렬 C 읽기
            same_part = R_temp_c;                         // 곱셈을 위한 동일 부분 설정

            multiply_matrix_multithread(R_temp, C, R_temp_r, same_part, Cc); // R_temp와 C의 곱셈 수행
            Rr = R_temp_r;                                // 결과 행렬의 행 크기
            Rc = Cc;                                      // 결과 행렬의 열 크기
        }
    }

    // 결과 출력
    ofstream result_file("result.txt");  // 결과를 저장할 파일 열기
    if (!result_file.is_open()) {        // 파일 열기에 실패한 경우 에러 메시지 출력
        cerr << "ERROR: Could not open result.txt for writing\n";
        return 1;
    }

    // 결과 행렬을 콘솔과 파일에 출력
    for (int i = 0; i < Rr; i++) {
        for (int j = 0; j < Rc; j++) {
            cout << setw(5) << R[i][j] << "\t";
            result_file << setw(5) << R[i][j] << " " << "\t";
        }
        cout << endl;
        result_file << endl;
    }
    result_file.close();               // 파일 닫기

    auto end = chrono::high_resolution_clock::now(); // 종료 시간 기록
    chrono::duration<double> elapsed = end - start;  // 경과 시간 계산
    cout << fixed << setprecision(3);  // 소수점 3자리까지 설정
    cout << "Processing Time: " << elapsed.count() << " sec" << endl; // 시간 출력

    return 0;
}
