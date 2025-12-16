// BigInteger.h
#ifndef BIGINTEGER_H
#define BIGINTEGER_H

#include <vector>
#include <string>
#include <iostream>

class BigInteger {
private:
    std::vector<unsigned int> digits;  // base 2^32
    bool negative;
    
    void removeLeadingZeros();
    
public:
    BigInteger();
    BigInteger(long long n);
    BigInteger(const std::string& s);
    BigInteger(const BigInteger& other);
    
    // Arithmetic operations
    BigInteger operator+(const BigInteger& other) const;
    BigInteger operator-() const;  // Unary minus
    BigInteger operator-(const BigInteger& other) const;
    BigInteger operator*(const BigInteger& other) const;
    BigInteger operator/(const BigInteger& other) const;
    BigInteger operator%(const BigInteger& other) const;
    
    BigInteger& operator+=(const BigInteger& other);
    BigInteger& operator-=(const BigInteger& other);
    BigInteger& operator*=(const BigInteger& other);
    BigInteger& operator/=(const BigInteger& other);
    BigInteger& operator%=(const BigInteger& other);
    
    // Comparison operators
    bool operator==(const BigInteger& other) const;
    bool operator!=(const BigInteger& other) const;
    bool operator<(const BigInteger& other) const;
    bool operator<=(const BigInteger& other) const;
    bool operator>(const BigInteger& other) const;
    bool operator>=(const BigInteger& other) const;
    
    // Bitwise operations
    BigInteger operator<<(int shift) const;
    BigInteger operator>>(int shift) const;
    BigInteger operator&(const BigInteger& other) const;
    BigInteger operator|(const BigInteger& other) const;
    BigInteger operator^(const BigInteger& other) const;
    
    // Assignment
    BigInteger& operator=(const BigInteger& other);
    
    // Utility functions
    bool isZero() const;
    bool isOne() const;
    bool isNegative() const;
    int sign() const;
    size_t numBits() const;
    
    // Modular arithmetic
    BigInteger modPow(const BigInteger& exp, const BigInteger& mod) const;
    BigInteger modInverse(const BigInteger& mod) const;
    
    // Number theory functions
    static BigInteger gcd(const BigInteger& a, const BigInteger& b);
    static BigInteger lcm(const BigInteger& a, const BigInteger& b);
    
    // String conversion
    std::string toString() const;
    std::string toHex() const;
    
    // I/O
    friend std::ostream& operator<<(std::ostream& os, const BigInteger& bi);
    friend std::istream& operator>>(std::istream& is, BigInteger& bi);
    
    // Helper for internal use
    unsigned int getDigit(size_t index) const;
    size_t numDigits() const;
};

#endif // BIGINTEGER_H
