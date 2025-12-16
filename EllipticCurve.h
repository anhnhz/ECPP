// EllipticCurve.h
#ifndef ELLIPTIC_CURVE_H
#define ELLIPTIC_CURVE_H

#include "BigInteger.h"
#include "ModularArithmetic.h"

// Point on elliptic curve
class ECPoint {
public:
    BigInteger x, y, z;
    bool isInfinity;
    
    ECPoint();
    ECPoint(const BigInteger& x, const BigInteger& y);
    ECPoint(const BigInteger& x, const BigInteger& y, const BigInteger& z);
    
    void toAffine(BigInteger& outX, BigInteger& outY, const BigInteger& p) const;
    bool isZero() const { return isInfinity; }
};

// Elliptic curve y^2 = x^3 + ax + b (mod p)
class EllipticCurve {
private:
    BigInteger a, b, p;
    
public:
    EllipticCurve(const BigInteger& a, const BigInteger& b, const BigInteger& p);
    
    bool isOnCurve(const ECPoint& point) const;
    
    ECPoint add(const ECPoint& P, const ECPoint& Q) const;
    ECPoint double_point(const ECPoint& P) const;
    ECPoint multiply(const ECPoint& P, const BigInteger& k) const;
    ECPoint negate(const ECPoint& P) const;
    
    ECPoint randomPoint() const;
    
    BigInteger getA() const { return a; }
    BigInteger getB() const { return b; }
    BigInteger getP() const { return p; }
};

#endif
