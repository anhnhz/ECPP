// HilbertPolynomials.h
#ifndef HILBERT_POLYNOMIALS_H
#define HILBERT_POLYNOMIALS_H

#include "BigInteger.h"
#include <vector>
#include <map>

class Polynomial {
public:
    std::vector<BigInteger> coefficients;
    
    Polynomial();
    Polynomial(const std::vector<BigInteger>& coeffs);
    
    BigInteger evaluate(const BigInteger& x, const BigInteger& mod) const;
    int degree() const;
    
    Polynomial operator+(const Polynomial& other) const;
    Polynomial operator*(const Polynomial& other) const;
    Polynomial mod(const BigInteger& m) const;
};

class HilbertPolynomials {
private:
    static std::map<int, Polynomial> polynomials;
    static void initPolynomials();
    
public:
    static Polynomial get(int D);
    static BigInteger findRoot(const Polynomial& poly, const BigInteger& p);
};

#endif
