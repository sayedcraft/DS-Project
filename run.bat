@echo off
echo =======================================================
echo Building and Running E-Commerce Sorting Pipeline
echo =======================================================

echo [1/4] Compiling C++ benchmark experiments...
g++ -O3 -std=c++11 Sorting_Experiments.cpp -o Sorting_Experiments.exe
g++ -O3 -std=c++11 adversarial_bonus.cpp -o adversarial_bonus.exe
if %ERRORLEVEL% NEQ 0 (
    echo Compilation failed!
    exit /b %ERRORLEVEL%
)

echo [2/4] Executing C++ benchmarks and exporting CSV files...
Sorting_Experiments.exe
adversarial_bonus.exe

echo [3/4] Running Python analysis and generating visual charts...
python analysis.py

echo =======================================================
echo Benchmark pipeline completed successfully!
echo Executive_Summary.pdf and charts generated.
echo =======================================================
