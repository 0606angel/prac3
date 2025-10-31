@echo off

REM Clean previous builds
del *.o 2>nul
del *.ppm 2>nul
del app.exe 2>nul

echo Compiling ...
g++ -std=c++20 -fmodules-ts -c UJImage.cpp -o UJImage.o


g++ -std=c++20 -fmodules-ts -c FlagIllustrator.cpp -o FlagIllustrator.o


echo Compiling main...
g++ -std=c++20 -fmodules-ts -c main.cpp -o main.o


echo Linking...
g++ -std=c++20 UJImage.o FlagIllustrator.o main.o -o app.exe


echo Running program...
app.exe


echo Success! PPM files created.
pause
exit /b 0

:error
echo Build failed
pause
exit /b 1