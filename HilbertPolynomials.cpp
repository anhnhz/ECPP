// HilbertPolynomials.cpp
#include "HilbertPolynomials.h"
#include "ModularArithmetic.h"
#include <random>
#include <ctime>
#include <stdexcept>

std::map<int, Polynomial> HilbertPolynomials::polynomials;

Polynomial::Polynomial() {}

Polynomial::Polynomial(const std::vector<BigInteger>& coeffs) 
    : coefficients(coeffs) {}

BigInteger Polynomial::evaluate(const BigInteger& x, const BigInteger& mod) const {
    if (coefficients.empty()) return BigInteger(0);
    
    BigInteger result = coefficients.back();
    for (int i = coefficients.size() - 2; i >= 0; i--) {
        result = (result * x + coefficients[i]) % mod;
    }
    
    return result;
}

int Polynomial::degree() const {
    for (int i = coefficients.size() - 1; i >= 0; i--) {
        if (!coefficients[i].isZero()) return i;
    }
    return -1;
}

Polynomial Polynomial::operator+(const Polynomial& other) const {
    size_t maxSize = std::max(coefficients.size(), other.coefficients.size());
    std::vector<BigInteger> result(maxSize);
    
    for (size_t i = 0; i < maxSize; i++) {
        BigInteger a = i < coefficients.size() ? coefficients[i] : BigInteger(0);
        BigInteger b = i < other.coefficients.size() ? other.coefficients[i] : BigInteger(0);
        result[i] = a + b;
    }
    
    return Polynomial(result);
}

Polynomial Polynomial::operator*(const Polynomial& other) const {
    if (coefficients.empty() || other.coefficients.empty()) {
        return Polynomial();
    }
    
    std::vector<BigInteger> result(coefficients.size() + other.coefficients.size() - 1, BigInteger(0));
    
    for (size_t i = 0; i < coefficients.size(); i++) {
        for (size_t j = 0; j < other.coefficients.size(); j++) {
            result[i + j] = result[i + j] + coefficients[i] * other.coefficients[j];
        }
    }
    
    return Polynomial(result);
}

Polynomial Polynomial::mod(const BigInteger& m) const {
    std::vector<BigInteger> result;
    for (const auto& coeff : coefficients) {
        result.push_back(coeff % m);
    }
    return Polynomial(result);
}

void HilbertPolynomials::initPolynomials() {
    if (!polynomials.empty()) return;
    
    polynomials[-3] = Polynomial({BigInteger(0), BigInteger(1)});
    polynomials[-4] = Polynomial({BigInteger(1728), BigInteger(1)});
    polynomials[-7] = Polynomial({BigInteger(3375), BigInteger(1)});
    polynomials[-8] = Polynomial({BigInteger(8000), BigInteger(1)});
    polynomials[-11] = Polynomial({BigInteger(32768), BigInteger(1)});
    
    polynomials[-15] = Polynomial({
        BigInteger(-121287375),
        BigInteger(191025),
        BigInteger(1)
    });
    
    polynomials[-19] = Polynomial({BigInteger(96256), BigInteger(1)});
    
    polynomials[-20] = Polynomial({
        BigInteger(-681472000),
        BigInteger(1264000),
        BigInteger(1)
    });
    
    polynomials[-23] = Polynomial({
        BigInteger("12771880859375"),
        BigInteger("-5151296875"),
        BigInteger(3491750),
        BigInteger(1)
    });
    
    polynomials[-24] = Polynomial({
        BigInteger(14348907),
        BigInteger(287496),
        BigInteger(1)
    });
    
    polynomials[-27] = Polynomial({
        BigInteger("8375526400"),
        BigInteger(5373952),
        BigInteger(1)
    });
    
    polynomials[-31] = Polynomial({
        BigInteger("1566028350940383"),
        BigInteger("58682638134"),
        BigInteger(39491307),
        BigInteger(1)
    });
    
    polynomials[-35] = Polynomial({
        BigInteger("-134217728000"),
        BigInteger(117964800),
        BigInteger(1)
    });
    
    polynomials[-43] = Polynomial({BigInteger(884736), BigInteger(1)});
    polynomials[-67] = Polynomial({BigInteger(5280), BigInteger(1)});
    
    polynomials[-163] = Polynomial({
        BigInteger("262537412640768000"),
        BigInteger(1)
    });
}

Polynomial HilbertPolynomials::get(int D) {
    initPolynomials();
    
    auto it = polynomials.find(D);
    if (it != polynomials.end()) {
        return it->second;
    }
    
    return Polynomial({BigInteger(0), BigInteger(1)});
}

BigInteger HilbertPolynomials::findRoot(const Polynomial& poly, const BigInteger& p) {
    if (poly.degree() == 1) {
        BigInteger a = poly.coefficients[1];
        BigInteger b = poly.coefficients[0];
        return ((p - b) * a.modInverse(p)) % p;
    }
    
    static std::mt19937_64 rng(static_cast<unsigned int>(std::time(nullptr)));
    
    for (int attempts = 0; attempts < 10000; attempts++) {
        BigInteger x(0);
        for (size_t i = 0; i < (p.numBits() + 31) / 32; i++) {
            x = (x << 32) | BigInteger(static_cast<long long>(rng()));
        }
        x = x % p;
        
        if (poly.evaluate(x, p).isZero()) {
            return x;
        }
    }
    
    throw std::runtime_error("Could not find root of polynomial");
}
