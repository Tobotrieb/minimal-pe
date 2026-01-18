zig cc -std=c23 -Wno-pointer-sign -o pegen.exe .\pegen.c && .\pegen.exe && &{ .\test.exe; Write-Host "[COMPILE]: PEgen success; test.exe returns $LastExitCode" }
