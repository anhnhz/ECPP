// BigInteger.cpp
#include "BigInteger.h"
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <iomanip>

BigInteger::BigInteger() : negative(false) {
    digits.push_back(0);
}

BigInteger::BigInteger(long long n) : negative(n < 0) {
    if (n == 0) {
        digits.push_back(0);
        return;
    }
    
    unsigned long long abs_n = negative ? -n : n;
    while (abs_n > 0) {
        digits.push_back(static_cast<unsigned int>(abs_n & 0xFFFFFFFF));
        abs_n >>= 32;
    }
}

BigInteger::BigInteger(const std::string& s) : negative(false) {
    if (s.empty()) {
        digits.push_back(0);
        return;
    }
    
    size_t start = 0;
    if (s[0] == '-') {
        negative = true;
        start = 1;
    } else if (s[0] == '+') {
        start = 1;
    }
    
    // Convert from decimal string
    BigInteger result;
    BigInteger ten(10);
    
    for (size_t i = start; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            throw std::invalid_argument("Invalid digit in string");
        }
        result = result * ten + BigInteger(s[i] - '0');
    }
    
    *this = result;
    this->negative = negative && !result.isZero();
}

BigInteger::BigInteger(const BigInteger& other) 
    : digits(other.digits), negative(other.negative) {}

void BigInteger::removeLeadingZeros() {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
    if (digits.size() == 1 && digits[0] == 0) {
        negative = false;
    }
}

bool BigInteger::isZero() const {
    return digits.size() == 1 && digits[0] == 0;
}

bool BigInteger::isOne() const {
    return !negative && digits.size() == 1 && digits[0] == 1;
}

bool BigInteger::isNegative() const {
    return negative && !isZero();
}

int BigInteger::sign() const {
    if (isZero()) return 0;
    return negative ? -1 : 1;
}

size_t BigInteger::numBits() const {
    if (isZero()) return 1;
    
    size_t bits = (digits.size() - 1) * 32;
    unsigned int topDigit = digits.back();
    
    while (topDigit > 0) {
        bits++;
        topDigit >>= 1;
    }
    
    return bits;
}

unsigned int BigInteger::getDigit(size_t index) const {
    return index < digits.size() ? digits[index] : 0;
}

size_t BigInteger::numDigits() const {
    return digits.size();
}

// Addition
BigInteger BigInteger::operator+(const BigInteger& other) const {
    if (negative == other.negative) {
        // Same sign: add magnitudes
        BigInteger result;
        result.digits.clear();
        result.negative = negative;
        
        unsigned long long carry = 0;
        size_t maxSize = std::max(digits.size(), other.digits.size());
        
        for (size_t i = 0; i < maxSize || carry; i++) {
            unsigned long long sum = carry;
            if (i < digits.size()) sum += digits[i];
            if (i < other.digits.size()) sum += other.digits[i];
            
            result.digits.push_back(static_cast<unsigned int>(sum & 0xFFFFFFFF));
            carry = sum >> 32;
        }
        
        result.removeLeadingZeros();
        return result;
    } else {
        // Different signs: subtract
        if (negative) {
            return other - (-(*this));
        } else {
            return *this - (-other);
        }
    }
}

// Unary minus
BigInteger BigInteger::operator-() const {
    BigInteger result(*this);
    if (!isZero()) {
        result.negative = !negative;
    }
    return result;
}

// Subtraction
BigInteger BigInteger::operator-(const BigInteger& other) const {
    if (negative != other.negative) {
        // Different signs: add magnitudes
        BigInteger result = *this + (-other);
        return result;
    }
    
    // Same sign: subtract magnitudes
    bool resultNegative = false;
    const BigInteger* larger = this;
    const BigInteger* smaller = &other;
    
    // Compare absolute values
    if (digits.size() < other.digits.size() ||
        (digits.size() == other.digits.size() && 
         std::lexicographical_compare(digits.rbegin(), digits.rend(),
                                     other.digits.rbegin(), other.digits.rend()))) {
        std::swap(larger, smaller);
        resultNegative = !negative;
    } else {
        resultNegative = negative;
    }
    
    BigInteger result;
    result.digits.clear();
    result.negative = resultNegative;
    
    long long borrow = 0;
    for (size_t i = 0; i < larger->digits.size(); i++) {
        long long diff = static_cast<long long>(larger->getDigit(i)) - 
                        static_cast<long long>(smaller->getDigit(i)) - borrow;
        
        if (diff < 0) {
            diff += 0x100000000LL;
            borrow = 1;
        } else {
            borrow = 0;
        }
        
        result.digits.push_back(static_cast<unsigned int>(diff));
    }
    
    result.removeLeadingZeros();
    return result;
}

// Multiplication (simple schoolbook algorithm)
BigInteger BigInteger::operator*(const BigInteger& other) const {
    BigInteger result;
    result.digits.assign(digits.size() + other.digits.size(), 0);
    result.negative = (negative != other.negative);
    
    for (size_t i = 0; i < digits.size(); i++) {
        unsigned long long carry = 0;
        for (size_t j = 0; j < other.digits.size() || carry; j++) {
            unsigned long long product = result.digits[i + j] + carry;
            if (j < other.digits.size()) {
                product += static_cast<unsigned long long>(digits[i]) * 
                          static_cast<unsigned long long>(other.digits[j]);
            }
            result.digits[i + j] = static_cast<unsigned int>(product & 0xFFFFFFFF);
            carry = product >> 32;
        }
    }
    
    result.removeLeadingZeros();
    return result;
}

// Comparison operators
bool BigInteger::operator==(const BigInteger& other) const {
    return negative == other.negative && digits == other.digits;
}

bool BigInteger::operator!=(const BigInteger& other) const {
    return !(*this == other);
}

bool BigInteger::operator<(const BigInteger& other) const {
    if (negative != other.negative) {
        return negative;
    }
    
    if (digits.size() != other.digits.size()) {
        return negative ? (digits.size() > other.digits.size()) 
                       : (digits.size() < other.digits.size());
    }
    
    for (int i = digits.size() - 1; i >= 0; i--) {
        if (digits[i] != other.digits[i]) {
            return negative ? (digits[i] > other.digits[i]) 
                           : (digits[i] < other.digits[i]);
        }
    }
    
    return false;
}

bool BigInteger::operator<=(const BigInteger& other) const {
    return *this < other || *this == other;
}

bool BigInteger::operator>(const BigInteger& other) const {
    return !(*this <= other);
}

bool BigInteger::operator>=(const BigInteger& other) const {
    return !(*this < other);
}

// Division
BigInteger BigInteger::operator/(const BigInteger& other) const {
    if (other.isZero()) {
        throw std::domain_error("Division by zero");
    }
    
    if (isZero()) return BigInteger(0);
    
    BigInteger dividend(*this);
    BigInteger divisor(other);
    dividend.negative = false;
    divisor.negative = false;
    
    if (dividend < divisor) {
        return BigInteger(0);
    }
    
    BigInteger quotient;
    BigInteger remainder;
    
    for (int i = dividend.numBits() - 1; i >= 0; i--) {
        remainder = remainder << 1;
        if ((dividend.digits[i / 32] >> (i % 32)) & 1) {
            remainder.digits[0] |= 1;
        }
        remainder.removeLeadingZeros();
        
        if (remainder >= divisor) {
            remainder = remainder - divisor;
            quotient = quotient | (BigInteger(1) << i);
        }
    }
    
    quotient.negative = (negative != other.negative);
    quotient.removeLeadingZeros();
    return quotient;
}

BigInteger BigInteger::operator%(const BigInteger& other) const {
    if (other.isZero()) {
        throw std::domain_error("Modulo by zero");
    }
    
    BigInteger quotient = *this / other;
    BigInteger result = *this - (quotient * other);
    
    if (result.negative) {
        result = result + (other.negative ? -other : other);
    }
    
    return result;
}

// Compound assignment
BigInteger& BigInteger::operator+=(const BigInteger& other) {
    *this = *this + other;
    return *this;
}

BigInteger& BigInteger::operator-=(const BigInteger& other) {
    *this = *this - other;
    return *this;
}

BigInteger& BigInteger::operator*=(const BigInteger& other) {
    *this = *this * other;
    return *this;
}

BigInteger& BigInteger::operator/=(const BigInteger& other) {
    *this = *this / other;
    return *this;
}

BigInteger& BigInteger::operator%=(const BigInteger& other) {
    *this = *this % other;
    return *this;
}

BigInteger& BigInteger::operator=(const BigInteger& other) {
    if (this != &other) {
        digits = other.digits;
        negative = other.negative;
    }
    return *this;
}

// Bitwise operations
BigInteger BigInteger::operator<<(int shift) const {
    if (shift < 0) return *this >> (-shift);
    if (shift == 0 || isZero()) return *this;
    
    BigInteger result(*this);
    int digitShift = shift / 32;
    int bitShift = shift % 32;
    
    if (digitShift > 0) {
        result.digits.insert(result.digits.begin(), digitShift, 0);
    }
    
    if (bitShift > 0) {
        unsigned int carry = 0;
        for (size_t i = digitShift; i < result.digits.size(); i++) {
            unsigned long long temp = (static_cast<unsigned long long>(result.digits[i]) << bitShift) | carry;
            result.digits[i] = static_cast<unsigned int>(temp & 0xFFFFFFFF);
            carry = static_cast<unsigned int>(temp >> 32);
        }
        if (carry > 0) {
            result.digits.push_back(carry);
        }
    }
    
    result.removeLeadingZeros();
    return result;
}

BigInteger BigInteger::operator>>(int shift) const {
    if (shift < 0) return *this << (-shift);
    if (shift == 0 || isZero()) return *this;
    
    BigInteger result(*this);
    int digitShift = shift / 32;
    int bitShift = shift % 32;
    
    if (digitShift >= static_cast<int>(result.digits.size())) {
        return BigInteger(0);
    }
    
    result.digits.erase(result.digits.begin(), result.digits.begin() + digitShift);
    
    if (bitShift > 0 && !result.digits.empty()) {
        for (size_t i = 0; i < result.digits.size() - 1; i++) {
            result.digits[i] = (result.digits[i] >> bitShift) | 
                              (result.digits[i + 1] << (32 - bitShift));
        }
        result.digits.back() >>= bitShift;
    }
    
    result.removeLeadingZeros();
    return result;
}

BigInteger BigInteger::operator&(const BigInteger& other) const {
    BigInteger result;
    result.digits.clear();
    size_t minSize = std::min(digits.size(), other.digits.size());
    
    for (size_t i = 0; i < minSize; i++) {
        result.digits.push_back(digits[i] & other.digits[i]);
    }
    
    result.removeLeadingZeros();
    return result;
}

BigInteger BigInteger::operator|(const BigInteger& other) const {
    BigInteger result;
    result.digits.clear();
    size_t maxSize = std::max(digits.size(), other.digits.size());
    
    for (size_t i = 0; i < maxSize; i++) {
        result.digits.push_back(getDigit(i) | other.getDigit(i));
    }
    
    result.removeLeadingZeros();
    return result;
}

BigInteger BigInteger::operator^(const BigInteger& other) const {
    BigInteger result;
    result.digits.clear();
    size_t maxSize = std::max(digits.size(), other.digits.size());
    
    for (size_t i = 0; i < maxSize; i++) {
        result.digits.push_back(getDigit(i) ^ other.getDigit(i));
    }
    
    result.removeLeadingZeros();
    return result;
}

// GCD
BigInteger BigInteger::gcd(const BigInteger& a, const BigInteger& b) {
    BigInteger x = a;
    BigInteger y = b;
    x.negative = false;
    y.negative = false;
    
    while (!y.isZero()) {
        BigInteger temp = y;
        y = x % y;
        x = temp;
    }
    
    return x;
}

BigInteger BigInteger::lcm(const BigInteger& a, const BigInteger& b) {
    return (a * b) / gcd(a, b);
}

// Modular exponentiation
BigInteger BigInteger::modPow(const BigInteger& exp, const BigInteger& mod) const {
    if (mod.isOne()) return BigInteger(0);
    
    BigInteger result(1);
    BigInteger base = *this % mod;
    BigInteger e = exp;
    
    while (!e.isZero()) {
        if ((e.digits[0] & 1) == 1) {
            result = (result * base) % mod;
        }
        e = e >> 1;
        base = (base * base) % mod;
    }
    
    return result;
}

// Modular inverse
BigInteger BigInteger::modInverse(const BigInteger& mod) const {
    BigInteger a = *this % mod;
    BigInteger m = mod;
    BigInteger x0(0), x1(1);
    
    if (m.isOne()) return BigInteger(0);
    
    while (a > BigInteger(1)) {
        BigInteger q = a / m;
        BigInteger t = m;
        
        m = a % m;
        a = t;
        t = x0;
        
        x0 = x1 - q * x0;
        x1 = t;
    }
    
    if (x1.isNegative()) {
        x1 = x1 + mod;
    }
    
    return x1;
}

std::string BigInteger::toString() const {
    if (isZero()) return "0";
    
    std::string result;
    BigInteger temp(*this);
    temp.negative = false;
    
    BigInteger ten(10);
    
    while (!temp.isZero()) {
        BigInteger remainder = temp % ten;
        result = static_cast<char>('0' + remainder.digits[0]) + result;
        temp = temp / ten;
    }
    
    if (negative) result = "-" + result;
    return result;
}

std::string BigInteger::toHex() const {
    if (isZero()) return "0x0";
    
    std::stringstream ss;
    ss << (negative ? "-0x" : "0x");
    
    for (int i = digits.size() - 1; i >= 0; i--) {
        if (i == static_cast<int>(digits.size()) - 1) {
            ss << std::hex << digits[i];
        } else {
            ss << std::setfill('0') << std::setw(8) << std::hex << digits[i];
        }
    }
    
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const BigInteger& bi) {
    os << bi.toString();
    return os;
}
