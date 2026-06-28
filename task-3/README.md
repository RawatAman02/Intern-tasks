# Task 3: System Programming — Producer-Consumer (Windows native)

## Goal
Demonstrate file handling, process creation, and inter-process communication.

## How it works
This program relaunches itself as a child process using `CreateProcess`.
- The **child** (run with `--producer`) writes 5 items to its stdout.
- The **parent** (consumer) redirects the child's stdout into an anonymous pipe
  via `CreatePipe`, reads from that pipe, prints each item, and logs it to
  `received_log.txt`.
- When the child exits, its end of the pipe closes, causing `ReadFile` to
  return `ERROR_BROKEN_PIPE` — the consumer treats this as a clean EOF.

## Edge Cases Handled
- `CreatePipe` failure → error code printed, program exits safely.
- `SetHandleInformation` failure → error code printed, exits safely.
- `CreateProcess` failure (bad path/permissions) → error code printed, handles cleaned up.
- Pipe closing (`ERROR_BROKEN_PIPE`) is distinguished from an actual read failure.
- Log file failing to open → warning printed, program continues without crashing.
- Child exit code is checked and reported after `WaitForSingleObject`.

## Build & Run
g++ task3.cpp -o task3.exe
.\task3.exe

## Environment
- OS: Windows
- Compiler: g++ (MinGW)

## Output
[Consumer] waiting for items...
[Consumer] received: item-1
[Consumer] received: item-2
[Consumer] received: item-3
[Consumer] received: item-4
[Consumer] received: item-5
[Consumer] pipe closed by producer, no more data (EOF).
[Consumer] producer exited with code 0
Log written to received_log.txt