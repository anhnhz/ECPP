// ModularArithmetic.cpp
#include "ModularArithmetic.h"
#include <stdexcept>

BigInteger ModularArithmetic::modPow(const BigInteger& base, 
                                     const BigInteger& exp, 
                                     const BigInteger& mod) {
    return base.modPow(exp, mod);
}

BigInteger ModularArithmetic::modInverse(const BigInteger& a, 
                                         const BigInteger& mod) {
    return a.modInverse(mod);
}

BigInteger ModularArithmetic::extendedGCD(const BigInteger& a, 
                                          const BigInteger& b,
                                          BigInteger& x, 
                                          BigInteger& y) {
    if (b.isZero()) {
        x = BigInteger(1);
        y = BigInteger(0);
        return a;
    }
    
    BigInteger x1, y1;
    BigInteger gcd = extendedGCD(b, a % b, x1, y1);
    
    x = y1;
    y = x1 - (a / b) * y1;
    
    return gcd;
}

// Jacobi symbol computation
int ModularArithmetic::jacobiSymbol(const BigInteger& a, const BigInteger& n) {
    if (n.isZero() || n.isOne() || (n.getDigit(0) & 1) == 0) {
        throw std::invalid_argument("Jacobi symbol: n must be odd and > 1");
    }
    
    BigInteger aa = a % n;
    BigInteger nn = n;
    int result = 1;
    
    while (!aa.isZero()) {
        // Remove factors of 2
        while ((aa.getDigit(0) & 1) == 0) {
            aa = aa >> 1;
            unsigned int n_mod_8 = nn.getDigit(0) & 7;
            if (n_mod_8 == 3 || n_mod_8 == 5) {
                result = -result;
            }
        }
        
        // Quadratic reciprocity
        if ((aa.getDigit(0) & 3) == 3 && (nn.getDigit(0) & 3) == 3) {
            result = -result;
        }
        
        BigInteger temp = aa;
        aa = nn % aa;
        nn = temp;
    }
    
    return nn.isOne() ? result : 0;
}

// Tonelli-Shanks algorithm for square root modulo prime
BigInteger ModularArithmetic::sqrtModPrime(const BigInteger& a, 
                                           const BigInteger& p) {
    if (jacobiSymbol(a, p) != 1) {
        throw std::domain_error("No square root exists");
    }
    
    // Special case: p ≡ 3 (mod 4)
    if ((p.getDigit(0) & 3) == 3) {
        return modPow(a, (p + BigInteger(1)) / BigInteger(4), p);
    }
    
    // Tonelli-Shanks for general case
    BigInteger Q = p - BigInteger(1);
    int S = 0;
    while ((Q.getDigit(0) & 1) == 0) {
        Q = Q >> 1;
        S++;
    }
    
    // Find a quadratic non-residue z
    BigInteger z(2);
    while (jacobiSymbol(z, p) != -1) {
        z = z + BigInteger(1);
    }
    
    BigInteger M(S);
    BigInteger c = modPow(z, Q, p);
    BigInteger t = modPow(a, Q, p);
    BigInteger R = modPow(a, (Q + BigInteger(1)) / BigInteger(2), p);
    
    while (!t.isOne()) {
        // Find least i such that t^(2^i) = 1
        BigInteger temp = t;
        int i = 0;
        while (!temp.isOne()) {
            temp = (temp * temp) % p;
            i++;
        }
        
        BigInteger b = c;
        for (int j = 0; j < M.getDigit(0) - i - 1; j++) {
            b = (b * b) % p;
        }
        
        M = BigInteger(i);
        c = (b * b) % p;
        t = (t * c) % p;
        R = (R * b) % p;
    }
    
    return R;
}
