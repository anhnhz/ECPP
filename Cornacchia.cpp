// Cornacchia.cpp
#include "Cornacchia.h"
#include "ModularArithmetic.h"

BigInteger Cornacchia::sqrt(const BigInteger& n) {
    if (n.isZero()) return BigInteger(0);
    if (n.isOne()) return BigInteger(1);
    
    // Binary search for square root
    BigInteger low(0);
    BigInteger high = n;
    BigInteger result(0);
    
    while (low <= high) {
        BigInteger mid = (low + high) / BigInteger(2);
        BigInteger square = mid * mid;
        
        if (square == n) {
            return mid;
        } else if (square < n) {
            result = mid;
            low = mid + BigInteger(1);
        } else {
            high = mid - BigInteger(1);
        }
    }
    
    return result;
}

bool Cornacchia::solve(BigInteger& x, BigInteger& y, 
                       const BigInteger& D, const BigInteger& p) {
    // Step 1: Handle p = 2
    if (p == BigInteger(2)) {
        BigInteger target = D + BigInteger(8);
        x = sqrt(target);
        y = BigInteger(1);
        return x * x == target;
    }
    
    // Step 2: Check Jacobi symbol
    if (ModularArithmetic::jacobiSymbol(D, p) != 1) {
        return false;
    }
    
    // Step 3: Find square root of D mod p
    BigInteger Dmod = D % p;
    if (Dmod.isNegative()) Dmod = Dmod + p;
    
    BigInteger x0;
    try {
        x0 = ModularArithmetic::sqrtModPrime(Dmod, p);
    } catch (...) {
        return false;
    }
    
    // Adjust x0 to have same parity as D
    if (((D.getDigit(0) & 1) == 1) != ((x0.getDigit(0) & 1) == 1)) {
        x0 = p - x0;
    }
    
    // Step 4: Apply Euclidean algorithm
    BigInteger a = BigInteger(2) * p;
    BigInteger b = x0;
    BigInteger limit = sqrt(BigInteger(4) * p);
    
    while (b > limit) {
        BigInteger temp = a % b;
        a = b;
        b = temp;
    }
    
    // Step 5: Check if solution exists
    BigInteger fourp = BigInteger(4) * p;
    BigInteger absD = D;
    if (absD.isNegative()) absD = BigInteger(0) - absD;
    
    BigInteger numerator = fourp - b * b;
    if (numerator.isNegative() || (numerator % absD) != BigInteger(0)) {
        return false;
    }
    
    BigInteger c = numerator / absD;
    BigInteger cs = sqrt(c);
    
    if (cs * cs != c) {
        return false;
    }
    
    x = b;
    y = cs;
    return true;
}
