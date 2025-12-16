// ModularArithmetic.h
#ifndef MODULAR_ARITHMETIC_H
#define MODULAR_ARITHMETIC_H

#include "BigInteger.h"

class ModularArithmetic {
public:
    // Modular exponentiation: (base^exp) mod m
    static BigInteger modPow(const BigInteger& base, const BigInteger& exp, 
                            const BigInteger& mod);
    
    // Modular inverse: find x such that (a*x) mod m = 1
    static BigInteger modInverse(const BigInteger& a, const BigInteger& mod);
    
    // Extended Euclidean algorithm
    static BigInteger extendedGCD(const BigInteger& a, const BigInteger& b,
                                 BigInteger& x, BigInteger& y);
    
    // Jacobi symbol
    static int jacobiSymbol(const BigInteger& a, const BigInteger& n);
    
    // Square root modulo prime
    static BigInteger sqrtModPrime(const BigInteger& a, const BigInteger& p);
};

#endif
