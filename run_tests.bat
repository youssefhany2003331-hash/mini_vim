@echo off
cd /d "%~dp0"
for /d %%t in (tests\*) do (
    copy /y "%%t\start.txt" t.txt >nul
    minivim.exe t.txt < "%%t\keys" >nul
    fc t.txt "%%t\expected.txt" >nul && echo PASS %%t || echo FAIL %%t
)
del t.txt
pause
