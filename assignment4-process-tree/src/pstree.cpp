#include <iostream>
#include <vector>         // 자식 프로세스를 저장할 용도로 사용할 vector를 사용하기 위한 헤더  
#include <windows.h>      // DWORD, HANDLE 등 Windows API 관련 헤더
#include <TlHelp32.h>     // 프로세스 스냅샷을 사용하기 위한 헤더
#include <tchar.h>        // TCHAR 사용을 위한 헤더
#include <iomanip>        // setw와 setfill을 사용하기 위한 헤더
using namespace std;

// Process 클래스는 개별 프로세스를 나타내며, 프로세스 이름, ID, 부모 ID, 자식 프로세스를 저장함
class Process {
    TCHAR* name;                 // 프로세스 이름
    DWORD pid, parent_pid;             // 프로세스 ID 및 부모 프로세스 ID
    DWORD newParent_pid;               // 부모 프로세스가 종료될 경우 지정할 새로운 부모 프로세스 ID
    vector<Process> children_process;    // 자식 프로세스를 저장하는 벡터

public:
    // 생성자: 프로세스 이름, ID 및 부모 ID를 사용해 Process 객체를 초기화함
    Process(TCHAR name[], DWORD pid, DWORD parent_pid) {
        size_t nameLength = _tcslen(name); // TCHAR 문자열의 길이를 _tcslen을 통해 길이 계산, 길이를 size_t 자료형으로 사용(int 사용하니 오류가 발생하여 대체)
        this->name = new TCHAR[nameLength + 1]; // 문자열을 저장할 메모리 공간 할당
        wcscpy_s(this->name, nameLength + 1, name);  // 안전한 문자열 복사 함수 wcscpy_s 사용
        this->pid = pid;
        this->parent_pid = parent_pid;
        newParent_pid = parent_pid;
    }

    // 자식 프로세스의 포인터 반환
    Process* getChildProcess(size_t i) { return &children_process[i]; }

    // 자식 프로세스의 수 반환
    size_t getSizeOfChildrenProcess() { return children_process.size(); }

    // 프로세스 ID 반환
    DWORD getPID() { return pid; }

    // 부모 프로세스 ID 반환
    DWORD getParentPID() { return parent_pid; }

    // 새로운 부모 프로세스 ID 설정
    void setNewParent_PID(DWORD newParent_pid) { this->newParent_pid = newParent_pid; }

    // 자식 프로세스를 추가
    void addChildProcess(Process process) { children_process.push_back(process); } // 벡터의 마지막 부분에 process를 추가, children_process의 마지막 원소로 추가

    // 자식 프로세스가 있는지 여부 확인
    bool hasChildProcess() { return !children_process.empty(); } // empty는 벡터에 원소가 하나도 없을 경우 true반환

    // 프로세스 정보를 출력
    void printProcessInfo() { wcout << L"+-" << name << L"<" << pid << L"><" << parent_pid << L":" << newParent_pid << L">\n"; }
};

// PSTree 클래스는 프로세스 트리를 생성 및 관리하며, 루트 프로세스를 포함
class PSTree {
    Process* root; // 루트 프로세스 (초기 프로세스)

public:
    // 생성자: 루트 프로세스를 초기화함
    PSTree(TCHAR nameOfRoot[], DWORD pidOfRoot, DWORD parent_pidOfRoot) {
        root = new Process(nameOfRoot, pidOfRoot, parent_pidOfRoot);
    }

    // 재귀적으로 부모 프로세스를 찾음
    Process* findParentProcess(Process* currentProcess, DWORD parent_pid) {
        if (currentProcess->getPID() == parent_pid) return currentProcess;

        if (currentProcess->hasChildProcess()) {
            for (size_t i = 0; i < currentProcess->getSizeOfChildrenProcess(); ++i) {
                Process* parent = findParentProcess(currentProcess->getChildProcess(i), parent_pid);
                if (parent) return parent;
            }
        }
        return nullptr;
    }

    // 새로운 프로세스를 트리에 추가
    void addProcess(TCHAR name[], DWORD pid, DWORD parent_pid) {
        Process newProcess(name, pid, parent_pid);
        Process* parent = findParentProcess(root, newProcess.getParentPID());

        if (!parent) {
            newProcess.setNewParent_PID(0);          // 부모를 찾을 수 없는 경우 루트가 부모가 됨
            root->addChildProcess(newProcess);
        }
        else {
            newProcess.setNewParent_PID(parent->getPID());
            parent->addChildProcess(newProcess);
        }
    }

    // 트리 내의 모든 프로세스를 출력
    void printProcess(Process* currentProcess, int indent, int& processIndex) {
        // 현재 프로세스의 자식 프로세스 출력
        for (size_t i = 0; i < currentProcess->getSizeOfChildrenProcess(); ++i) {
            cout << setw(3) << setfill('0') << processIndex++ << " ";  // 프로세스 인덱스 출력
            for (int j = 0; j <= indent; ++j) {
                cout << "|\t";                  // 들여쓰기 출력
            }
            Process* child = currentProcess->getChildProcess(i);
            child->printProcessInfo();             // 자식 프로세스 정보 출력

            // 자식 프로세스가 자식을 가질 경우 재귀적으로 출력
            if (child->hasChildProcess()) {
                printProcess(child, indent + 1, processIndex);
            }
        }
    }

    // 루트부터 모든 프로세스를 트리 형태로 출력
    void printPSTree() {
        int processIndex = 1;                     // 출력되는 프로세스 인덱스 초기화
        cout << setw(3) << setfill('0') << processIndex++ << " ";           // 루트 프로세스 정보 출력
        root->printProcessInfo();
        printProcess(root, 0, processIndex);       // 루트의 자식부터 트리 출력 시작
    }
};

int main() {
    HANDLE handleProcessSnap;       // 프로세스 스냅샷 핸들
    PROCESSENTRY32 pe32;       // 프로세스 정보 구조체
    int numOfProcess = 0;         // 총 프로세스 개수

    // 프로세스 스냅샷 생성
    handleProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (handleProcessSnap == INVALID_HANDLE_VALUE) {
        cerr << "CreateToolhelp32Snapshot error" << endl;
        return EXIT_FAILURE;
    }

    // 첫 번째 프로세스(루트 프로세스) 정보 가져오기
    pe32.dwSize = sizeof(PROCESSENTRY32);
    if (!Process32First(handleProcessSnap, &pe32)) {
        cerr << "Process32First error!" << endl;
        CloseHandle(handleProcessSnap);
        return EXIT_FAILURE;
    }
    numOfProcess++;

    // 루트 프로세스 설정
    PSTree pstree(pe32.szExeFile, pe32.th32ProcessID, pe32.th32ParentProcessID);

    // 모든 프로세스를 순회하며 트리에 추가
    while (Process32Next(handleProcessSnap, &pe32)) {
        pstree.addProcess(pe32.szExeFile, pe32.th32ProcessID, pe32.th32ParentProcessID);
        numOfProcess++;
    }

    // 프로세스 트리 출력
    cout << "########### Process Tree ###########" << endl;
    cout << "Number of Running Processes = " << numOfProcess << endl;
    pstree.printPSTree();

    CloseHandle(handleProcessSnap); // 스냅샷 핸들 닫기
    return 0;
}
