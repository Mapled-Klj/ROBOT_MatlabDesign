@echo off

set MATLAB=C:\MATLAB_2018A

cd .

if "%1"=="" ("C:\MATLAB~2\bin\win64\gmake"  -f JointLinearPlanner_rtw.mk all) else ("C:\MATLAB~2\bin\win64\gmake"  -f JointLinearPlanner_rtw.mk %1)
@if errorlevel 1 goto error_exit

exit /B 0

:error_exit
echo The make command returned an error of %errorlevel%
An_error_occurred_during_the_call_to_make
