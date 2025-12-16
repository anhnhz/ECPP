// Cornacchia.h
#ifndef CORNACCHIA_H
#define CORNACCHIA_H

#include "BigInteger.h"

class Cornacchia {
public:
    // Modified Cornacchia algorithm
    // Find x, y such that x^2 + |D|*y^2 = 4*p
    // Returns true if solution exists
    static bool solve(BigInteger& x, BigInteger& y, 
                     const BigInteger& D, const BigInteger& p);
    
    // Helper: compute square root
    static BigInteger sqrt(const BigInteger& n);
};

#endif
