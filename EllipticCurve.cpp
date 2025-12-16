// EllipticCurve.cpp
#include "EllipticCurve.h"
#include <random>
#include <ctime>
#include <stdexcept>

ECPoint::ECPoint() : isInfinity(true) {
    x = BigInteger(0);
    y = BigInteger(0);
    z = BigInteger(1);
}

ECPoint::ECPoint(const BigInteger& x, const BigInteger& y) 
    : x(x), y(y), z(1), isInfinity(false) {}

ECPoint::ECPoint(const BigInteger& x, const BigInteger& y, const BigInteger& z)
    : x(x), y(y), z(z), isInfinity(z.isZero()) {}

void ECPoint::toAffine(BigInteger& outX, BigInteger& outY, 
                       const BigInteger& p) const {
    if (isInfinity) {
        throw std::domain_error("Cannot convert point at infinity to affine");
    }
    
    BigInteger zInv = z.modInverse(p);
    BigInteger zInv2 = (zInv * zInv) % p;
    BigInteger zInv3 = (zInv2 * zInv) % p;
    
    outX = (x * zInv2) % p;
    outY = (y * zInv3) % p;
}

EllipticCurve::EllipticCurve(const BigInteger& a, const BigInteger& b, 
                             const BigInteger& p)
    : a(a), b(b), p(p) {
    BigInteger discriminant = (BigInteger(4) * a * a * a + 
                               BigInteger(27) * b * b) % p;
    if (discriminant.isZero()) {
        throw std::invalid_argument("Invalid curve: discriminant is zero");
    }
}

bool EllipticCurve::isOnCurve(const ECPoint& point) const {
    if (point.isInfinity) return true;
    
    BigInteger px, py;
    point.toAffine(px, py, p);
    
    BigInteger lhs = (py * py) % p;
    BigInteger rhs = (px * px * px + a * px + b) % p;
    
    return lhs == rhs;
}

ECPoint EllipticCurve::add(const ECPoint& P, const ECPoint& Q) const {
    if (P.isInfinity) return Q;
    if (Q.isInfinity) return P;
    
    BigInteger U1 = (P.x * Q.z) % p;
    BigInteger U2 = (Q.x * P.z) % p;
    BigInteger S1 = (P.y * Q.z) % p;
    BigInteger S2 = (Q.y * P.z) % p;
    
    if (U1 == U2) {
        if (S1 == S2) {
            return double_point(P);
        } else {
            return ECPoint();
        }
    }
    
    BigInteger H = (U2 - U1 + p) % p;
    BigInteger R = (S2 - S1 + p) % p;
    BigInteger H2 = (H * H) % p;
    BigInteger H3 = (H2 * H) % p;
    
    BigInteger X3 = (R * R - H3 - BigInteger(2) * U1 * H2) % p;
    BigInteger Y3 = (R * (U1 * H2 - X3) - S1 * H3) % p;
    BigInteger Z3 = (P.z * Q.z * H) % p;
    
    if (X3.isNegative()) X3 = X3 + p;
    if (Y3.isNegative()) Y3 = Y3 + p;
    if (Z3.isNegative()) Z3 = Z3 + p;
    
    return ECPoint(X3, Y3, Z3);
}

ECPoint EllipticCurve::double_point(const ECPoint& P) const {
    if (P.isInfinity) return P;
    
    BigInteger Y2 = (P.y * P.y) % p;
    BigInteger S = (BigInteger(4) * P.x * Y2) % p;
    BigInteger M = (BigInteger(3) * P.x * P.x + a * P.z * P.z * P.z * P.z) % p;
    
    BigInteger X3 = (M * M - BigInteger(2) * S) % p;
    BigInteger Y3 = (M * (S - X3) - BigInteger(8) * Y2 * Y2) % p;
    BigInteger Z3 = (BigInteger(2) * P.y * P.z) % p;
    
    if (X3.isNegative()) X3 = X3 + p;
    if (Y3.isNegative()) Y3 = Y3 + p;
    if (Z3.isNegative()) Z3 = Z3 + p;
    
    return ECPoint(X3, Y3, Z3);
}

ECPoint EllipticCurve::multiply(const ECPoint& P, const BigInteger& k) const {
    if (k.isZero() || P.isInfinity) {
        return ECPoint();
    }
    
    if (k.isOne()) return P;
    
    ECPoint result;
    ECPoint temp = P;
    BigInteger n = k;
    
    while (!n.isZero()) {
        if ((n.getDigit(0) & 1) == 1) {
            result = add(result, temp);
        }
        temp = double_point(temp);
        n = n >> 1;
    }
    
    return result;
}

ECPoint EllipticCurve::negate(const ECPoint& P) const {
    if (P.isInfinity) return P;
    
    BigInteger negY = (p - P.y) % p;
    return ECPoint(P.x, negY, P.z);
}

ECPoint EllipticCurve::randomPoint() const {
    static std::mt19937_64 rng(static_cast<unsigned int>(std::time(nullptr) + clock()));
    
    // Strategy 1: Try small x values first (VERY effective)
    for (int x_val = 0; x_val < 1000; x_val++) {
        BigInteger x(x_val);
        BigInteger x2 = (x * x) % p;
        BigInteger x3 = (x2 * x) % p;
        BigInteger ax = (a * x) % p;
        BigInteger y2 = (x3 + ax + b) % p;
        if (y2.isNegative()) y2 = y2 + p;
        
        try {
            if (ModularArithmetic::jacobiSymbol(y2, p) == 1) {
                BigInteger y = ModularArithmetic::sqrtModPrime(y2, p);
                return ECPoint(x, y);
            }
        } catch (...) {}
    }
    
    // Strategy 2: Special curve optimizations
    if (a.isZero()) {
        for (int x_val = 1000; x_val < 5000; x_val++) {
            BigInteger x(x_val);
            BigInteger x2 = (x * x) % p;
            BigInteger x3 = (x2 * x) % p;
            BigInteger y2 = (x3 + b) % p;
            
            try {
                if (ModularArithmetic::jacobiSymbol(y2, p) == 1) {
                    BigInteger y = ModularArithmetic::sqrtModPrime(y2, p);
                    return ECPoint(x, y);
                }
            } catch (...) {}
        }
    }
    
    if (a == p - BigInteger(1)) {
        for (int x_val = 1000; x_val < 5000; x_val++) {
            BigInteger x(x_val);
            BigInteger x2 = (x * x) % p;
            BigInteger x3 = (x2 * x) % p;
            BigInteger y2 = (x3 - x + b + p) % p;
            
            try {
                if (ModularArithmetic::jacobiSymbol(y2, p) == 1) {
                    BigInteger y = ModularArithmetic::sqrtModPrime(y2, p);
                    return ECPoint(x, y);
                }
            } catch (...) {}
        }
    }
    
    // Strategy 3: MASSIVE batch search
    size_t nbits = p.numBits();
    int BATCH_SIZE = 200;  // HUGE batches
    int NUM_BATCHES = (nbits <= 256) ? 500 : (nbits <= 512) ? 200 : 100;  // MANY batches
    
    std::vector<BigInteger> x_candidates;
    x_candidates.reserve(BATCH_SIZE);
    
    for (int batch = 0; batch < NUM_BATCHES; batch++) {
        x_candidates.clear();
        
        for (int i = 0; i < BATCH_SIZE; i++) {
            BigInteger x(0);
            
            if (p.numBits() <= 256) {
                x = BigInteger(static_cast<long long>(rng())) % p;
            } else {
                size_t digits = std::min(size_t(6), (p.numBits() + 31) / 32);
                for (size_t j = 0; j < digits; j++) {
                    x = (x << 32) | BigInteger(static_cast<long long>(rng()));
                }
                x = x % p;
            }
            x_candidates.push_back(x);
        }
        
        for (const BigInteger& x : x_candidates) {
            BigInteger x2 = (x * x) % p;
            BigInteger x3 = (x2 * x) % p;
            BigInteger ax = (a * x) % p;
            BigInteger y2 = (x3 + ax + b) % p;
            
            if (y2.isNegative()) y2 = y2 + p;
            
            try {
                if (ModularArithmetic::jacobiSymbol(y2, p) == 1) {
                    BigInteger y = ModularArithmetic::sqrtModPrime(y2, p);
                    return ECPoint(x, y);
                }
            } catch (...) {
                continue;
            }
        }
    }
    
    throw std::runtime_error("Failed to find point after extreme effort");
}
