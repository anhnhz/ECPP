// ECPP.h
#ifndef ECPP_H
#define ECPP_H

#include "BigInteger.h"
#include "EllipticCurve.h"
#include <vector>

struct ECPPCertificate {
    BigInteger N;
    BigInteger q;
    BigInteger m;
    BigInteger a, b;
    BigInteger pointX, pointY;
};

class ECPP {
private:
    static std::vector<int> discriminants;
    static void initDiscriminants();
    
    static bool tryDiscriminant(int D, const BigInteger& N, 
                               const BigInteger& threshold, 
                               ECPPCertificate& cert);
    
    static bool tryDiscriminantHard(int D, const BigInteger& N,
                                   const BigInteger& threshold,
                                   ECPPCertificate& cert,
                                   int maxAttempts);
    
    static bool findCurve(ECPPCertificate& cert, const BigInteger& N);
    
    static bool hasLargePrimeFactor(BigInteger& q, const BigInteger& m, 
                                   const BigInteger& threshold);
    
    static BigInteger findFactor(const BigInteger& n, int effort = 1000);
    
public:
    static bool prove(const BigInteger& N, std::vector<ECPPCertificate>& certificates);
    
    static bool verifyCertificate(const ECPPCertificate& cert);
    
    static bool verifyProof(const BigInteger& N, 
                           const std::vector<ECPPCertificate>& certificates);
};

#endif
