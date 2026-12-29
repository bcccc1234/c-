@echo off
setlocal

echo [1/2] Building car_test.exe ...
g++ -std=c++17 -Wall -Wextra car_test.cpp car.cpp PoseHandler.cpp Command.cpp CmderFactory.cpp -lgtest -lgtest_main -o car_test.exe
if errorlevel 1 (
    echo.
    echo Build FAILED.
    exit /b 1
)

echo [2/2] Running tests ...
car_test.exe %*
if errorlevel 1 (
    echo.
    echo Tests FAILED.
    exit /b 1
)

echo.
echo All done.
