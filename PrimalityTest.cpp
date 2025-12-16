// PrimalityTest.cpp
#include "PrimalityTest.h"
#include "ModularArithmetic.h"
#include <random>
#include <ctime>

std::vector<int> PrimalityTest::smallPrimes;

void PrimalityTest::initSmallPrimes() {
    if (!smallPrimes.empty()) return;
    
    const int limit = 10000;
    std::vector<bool> isPrime(limit + 1, true);
    isPrime[0] = isPrime[1] = false;
    
    for (int i = 2; i * i <= limit; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                isPrime[j] = false;
            }
        }
    }
    
    for (int i = 2; i <= limit; i++) {
        if (isPrime[i]) {
            smallPrimes.push_back(i);
        }
    }
}

bool PrimalityTest::trialDivision(const BigInteger& n, int limit) {
    initSmallPrimes();
    
    if (n < BigInteger(2)) return false;
    if (n == BigInteger(2) || n == BigInteger(3)) return true;
    if ((n.getDigit(0) & 1) == 0) return false;
    
    for (int p : smallPrimes) {
        if (p > limit) break;
        if (n == BigInteger(p)) return true;
        if ((n % BigInteger(p)).isZero()) return false;
    }
    
    return true;
}

bool PrimalityTest::millerRabin(const BigInteger& n, int rounds) {
    if (n < BigInteger(2)) return false;
    if (n == BigInteger(2) || n == BigInteger(3)) return true;
    if ((n.getDigit(0) & 1) == 0) return false;
    
    BigInteger d = n - BigInteger(1);
    int r = 0;
    while ((d.getDigit(0) & 1) == 0) {
        d = d >> 1;
        r++;
    }
    
    static std::mt19937_64 rng(static_cast<unsigned int>(std::time(nullptr)));
    
    for (int i = 0; i < rounds; i++) {
        BigInteger a(2);
        for (size_t j = 0; j < (n.numBits() + 31) / 32; j++) {
            a = (a << 32) | BigInteger(static_cast<long long>(rng()));
        }
        a = a % (n - BigInteger(3)) + BigInteger(2);
        
        BigInteger x = a.modPow(d, n);
        
        if (x.isOne() || x == n - BigInteger(1)) {
            continue;
        }
        
        bool composite = true;
        for (int j = 0; j < r - 1; j++) {
            x = (x * x) % n;
            if (x == n - BigInteger(1)) {
                composite = false;
                break;
            }
        }
        
        if (composite) return false;
    }
    
    return true;
}

bool PrimalityTest::isProbablePrime(const BigInteger& n) {
    return trialDivision(n, 10000) && millerRabin(n, 20);
}

BigInteger PrimalityTest::randomPrime(int bits) {
    static std::mt19937_64 rng(static_cast<unsigned int>(std::time(nullptr)));
    
    while (true) {
        BigInteger candidate(0);
        
        for (int i = 0; i < (bits + 31) / 32; i++) {
            candidate = (candidate << 32) | BigInteger(static_cast<long long>(rng()));
        }
        
        candidate = candidate % (BigInteger(1) << bits);
        candidate = candidate | (BigInteger(1) << (bits - 1));
        candidate = candidate | BigInteger(1);
        
        if (isProbablePrime(candidate)) {
            return candidate;
        }
    }
}
