// Task 3: System Programming / File I/O & Processes (Windows version)
// Demonstrates: process creation (CreateProcess), inter-process communication
// (anonymous pipe), file handling, and graceful error handling.
#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int NUM_ITEMS = 5;

int runProducer() {
    for (int i = 1; i <= NUM_ITEMS; i++) {
        string message = "item-" + to_string(i) + "\n";
        cout << message;
        cout.flush(); 
        Sleep(200);   
    }
    return 0;
}

int runConsumer() {
    SECURITY_ATTRIBUTES saAttr;
    saAttr.nLength = sizeof(SECURITY_ATTRIBUTES);
    saAttr.bInheritHandle = TRUE;
    saAttr.lpSecurityDescriptor = NULL;

    HANDLE hReadPipe, hWritePipe;

    if (!CreatePipe(&hReadPipe, &hWritePipe, &saAttr, 0)) {
        cerr << "Error: failed to create pipe. Code: " << GetLastError() << "\n";
        return 1;
    }

 
    if (!SetHandleInformation(hReadPipe, HANDLE_FLAG_INHERIT, 0)) {
        cerr << "Error: failed to set handle info. Code: " << GetLastError() << "\n";
        return 1;
    }

    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(STARTUPINFO));
    si.cb = sizeof(STARTUPINFO);
    si.hStdOutput = hWritePipe;       
    si.hStdError = hWritePipe;
    si.dwFlags |= STARTF_USESTDHANDLES;
    ZeroMemory(&pi, sizeof(PROCESS_INFORMATION));

    
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    string cmd = string("\"") + exePath + "\" --producer";

    
    BOOL success = CreateProcessA(
        NULL,
        const_cast<char*>(cmd.c_str()),
        NULL, NULL,
        TRUE,           
        0,
        NULL, NULL,
        &si, &pi
    );

    if (!success) {
       
        cerr << "Error: CreateProcess failed. Code: " << GetLastError() << "\n";
        CloseHandle(hReadPipe);
        CloseHandle(hWritePipe);
        return 1;
    }

   
    CloseHandle(hWritePipe);

  
    ofstream logFile("received_log.txt");
    if (!logFile.is_open()) {
        cerr << "Warning: could not open log file for writing\n";
    }

    cout << "[Consumer] waiting for items...\n";

    char buffer[128];
    DWORD bytesRead;
    BOOL readResult;

    
    while (true) {
        readResult = ReadFile(hReadPipe, buffer, sizeof(buffer) - 1, &bytesRead, NULL);
        if (!readResult || bytesRead == 0) {
            DWORD err = GetLastError();
            if (err == ERROR_BROKEN_PIPE) {
                cout << "[Consumer] pipe closed by producer, no more data (EOF).\n";
            } else if (!readResult) {
                cerr << "Consumer error: ReadFile failed. Code: " << err << "\n";
            }
            break;
        }
        buffer[bytesRead] = '\0';
        cout << "[Consumer] received: " << buffer;
        if (logFile.is_open()) logFile << buffer;
    }

    if (logFile.is_open()) logFile.close();
    CloseHandle(hReadPipe);

    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD exitCode;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    cout << "[Consumer] producer exited with code " << exitCode << "\n";

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    cout << "Log written to received_log.txt\n";
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--producer") {
        return runProducer();
    } else {
        return runConsumer();
    }
}