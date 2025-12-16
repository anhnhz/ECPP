// PrimalityTest.h
#ifndef PRIMALITY_TEST_H
#define PRIMALITY_TEST_H

#include "BigInteger.h"
#include <vector>

class PrimalityTest {
public:
    static bool millerRabin(const BigInteger& n, int rounds = 20);
    static bool trialDivision(const BigInteger& n, int limit = 10000);
    static BigInteger randomPrime(int bits);
    static bool isProbablePrime(const BigInteger& n);
    
private:
    static std::vector<int> smallPrimes;
    static void initSmallPrimes();
};

#endif
