#include <iostream>
#include <cstdlib> // atoi 함수 사용을 위해 필요
using namespace std;

int main(int argc, char* argv[]) {
    // 명령행 인자가 2개여야 숫자를 받을 수 있음
    if (argc != 2) {
        cerr << "사용법: " << argv[0] << " <숫자>" << endl;
        return 1;
    }

    // argv[1]은 문자열이므로 이를 정수로 변환. 명령행 인자로 받은 수를 number로 저장
    int number = atoi(argv[1]);

    // 유효한 숫자인지 확인 (0 이상의 값만 처리)
    if (number <= 0) {
        cerr << "유효한 숫자를 입력하세요!" << endl;
        return 1;
    }

    int idx1 = 1, idx2 = 1; // idx1은 곱셈에서의 첫 번째 인자, idx2는 두 번째 인자
    int count = 0; // 곱셈을 5단씩 출력하기에 5단씩 출력 후 첫 번째 인자에 추가하여 출력을 간편하게 하기 위한 count
    cout << endl;

    // 곱셈 테이블 출력
    while(1)
    {
        for (idx1 = 1 + count; idx1 <= number; idx1++) // 명령행 인자로 받은 number까지 곱셈 테이블 출력
        {
            if (idx1 < idx2) // 두 번째 인자보다 첫 번째 인자가 더 작은 경우에는 출력하지 않기에 그 부분을 공백으로 채움
            {
                cout.width(20); // width() 함수를 통해 오른쪽부터 채울 수 있도록 함
                cout << " ";
            }
            else
            {
                cout.width(2);
                cout << idx1;
                cout.width(2);
                cout << "x";
                cout.width(4);
                cout << idx2;
                cout.width(2);
                cout << "=";
                cout.width(4);
                cout << idx1 * idx2;
                cout.width(6);
                cout << " ";
                if (!(idx1 % 5)) // 곱셈 테이블을 5단씩 출력하고자 곱셈에서의 첫 번째 인자를 5의 배수로 끊어 줄 수 있게 해줌
                {
                    break;
                }
            }
        }
        if (idx2 == number) // 두 번째 인자가 number와 같은 경우 모든 곱셈을 출력하였기에 반복문 탈출
        {
            cout << endl;
            break;
        }
        else if (idx2 < number)
        {
            // 곱셈을 5단씩 끊어서 출력하기에 첫 번째 인자와 두 번째 인자가 같을 때까지 출력했다면 
            // 그 해당 곱셈 줄이 모두 출력되었기에 그 다음 줄로 갈 수 있도록 만들어줌
            if (idx1 == idx2) 
            {
                count += 5;
                idx2 = 1;
                cout << "\n" << endl;
            }
            else
            {
                cout << endl;
                idx2++;
            }
        }
    }
    return 0;
}