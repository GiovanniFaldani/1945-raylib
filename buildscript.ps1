New-Item -Path "." -Name "build" -ItemType "Directory"
Copy-Item -Path ".\assets" -Destination ".\build\assets" -Recurse
Copy-Item ".\lib\raylib.dll" -Destination ".\build"
# TODO Remember to update with additional source files
clang -I .\include\ -o .\build\1945.exe -L .\lib -l raylibdll .\src\*.c