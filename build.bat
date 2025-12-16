@echo off
echo ================================
echo Building ECPP...
echo ================================

if exist ecpp.exe del ecpp.exe

g++ -std=c++17 -O3 -Wall -Wextra ^
    BigInteger.cpp ^
    ModularArithmetic.cpp ^
    EllipticCurve.cpp ^
    PrimalityTest.cpp ^
    HilbertPolynomials.cpp ^
    Cornacchia.cpp ^
    ECPP.cpp ^
    main.cpp ^
    -o ecpp.exe

if exist ecpp.exe (
    echo.
    echo ================================
    echo Build successful!
    echo ================================
    echo.
    echo Run with: ecpp.exe 512
) else (
    echo.
    echo ================================
    echo Build failed!
    echo ================================
)
