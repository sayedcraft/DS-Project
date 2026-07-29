CXX = g++
CXXFLAGS = -O3 -std=c++11

.PHONY: all clean run analysis zip

all: run analysis

Sorting_Experiments.exe: Sorting_Experiments.cpp sorting_algorithms.hpp
	$(CXX) $(CXXFLAGS) Sorting_Experiments.cpp -o Sorting_Experiments.exe

adversarial_bonus.exe: adversarial_bonus.cpp sorting_algorithms.hpp
	$(CXX) $(CXXFLAGS) adversarial_bonus.cpp -o adversarial_bonus.exe

run: Sorting_Experiments.exe adversarial_bonus.exe
	./Sorting_Experiments.exe
	./adversarial_bonus.exe

analysis:
	python analysis.py

zip: all
	powershell Compress-Archive -Path *.cpp, *.hpp, *.py, *.csv, Executive_Summary.pdf, README.md, run.bat, Makefile -DestinationPath ecommerce_sorting_pipeline.zip -Force

clean:
	@if exist *.exe del /f /q *.exe
	@if exist *.csv del /f /q *.csv
	@if exist Executive_Summary.pdf del /f /q Executive_Summary.pdf
	@if exist ecommerce_sorting_pipeline.zip del /f /q ecommerce_sorting_pipeline.zip
