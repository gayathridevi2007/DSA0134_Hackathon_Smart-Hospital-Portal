@echo off
cd /d %~dp0
if exist hospital_web.exe del /q hospital_web.exe

g++ -std=c++17 -O2 src/web_backend.cpp src/impl/Patient.cpp src/impl/Doctor.cpp src/impl/Appointment.cpp src/impl/Bill.cpp src/impl/HospitalSystem.cpp -I src -I src/include -I src/impl -lws2_32 -o hospital_web.exe
if %errorlevel% neq 0 (
    echo Build failed.
    exit /b %errorlevel%
)

echo Build complete: hospital_web.exe
echo Run ^"%~dp0hospital_web.exe^" and open http://localhost:8080
