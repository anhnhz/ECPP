// main.cpp
#include "BigInteger.h"
#include "ECPP.h"
#include "PrimalityTest.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <string>

void printUsage() {
    std::cout << "ECPP - Elliptic Curve Primality Prover" << std::endl;
    std::cout << "Supports primes up to 4096 bits" << std::endl;
    std::cout << "\nUsage:" << std::endl;
    std::cout << "  ecpp <bits>              - Generate and prove random prime of specified bit length" << std::endl;
    std::cout << "  ecpp -n <number>         - Prove specific number is prime" << std::endl;
    std::cout << "  ecpp -f <file>           - Read number from file and prove" << std::endl;
    std::cout << "  ecpp -v <file>           - Verify proof from file" << std::endl;
    std::cout << "\nExamples:" << std::endl;
    std::cout << "  ecpp 512                 - Prove 512-bit prime" << std::endl;
    std::cout << "  ecpp 2048                - Prove 2048-bit prime" << std::endl;
    std::cout << "  ecpp 4096                - Prove 4096-bit prime" << std::endl;
    std::cout << "  ecpp -n 123456789        - Prove 123456789 is prime" << std::endl;
}

void saveCertificates(const std::string& filename, const BigInteger& N,
                     const std::vector<ECPPCertificate>& certs) {
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Error: Cannot write to file " << filename << std::endl;
        return;
    }
    
    file << "ECPP_PROOF_V1" << std::endl;
    file << "N=" << N.toString() << std::endl;
    file << "CERTIFICATES=" << certs.size() << std::endl;
    
    for (size_t i = 0; i < certs.size(); i++) {
        file << "\n[CERT_" << i << "]" << std::endl;
        file << "N=" << certs[i].N.toString() << std::endl;
        file << "q=" << certs[i].q.toString() << std::endl;
        file << "m=" << certs[i].m.toString() << std::endl;
        file << "a=" << certs[i].a.toString() << std::endl;
        file << "b=" << certs[i].b.toString() << std::endl;
        file << "Px=" << certs[i].pointX.toString() << std::endl;
        file << "Py=" << certs[i].pointY.toString() << std::endl;
    }
    
    file.close();
    std::cout << "\nCertificates saved to: " << filename << std::endl;
}

bool loadCertificates(const std::string& filename, BigInteger& N,
                     std::vector<ECPPCertificate>& certs) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error: Cannot read file " << filename << std::endl;
        return false;
    }
    
    std::string line;
    std::getline(file, line);
    if (line != "ECPP_PROOF_V1") {
        std::cerr << "Error: Invalid proof file format" << std::endl;
        return false;
    }
    
    std::getline(file, line);
    if (line.substr(0, 2) != "N=") return false;
    N = BigInteger(line.substr(2));
    
    std::getline(file, line);
    if (line.substr(0, 13) != "CERTIFICATES=") return false;
    int count = std::stoi(line.substr(13));
    
    certs.clear();
    for (int i = 0; i < count; i++) {
        ECPPCertificate cert;
        
        std::getline(file, line);
        
        std::getline(file, line);
        cert.N = BigInteger(line.substr(2));
        
        std::getline(file, line);
        cert.q = BigInteger(line.substr(2));
        
        std::getline(file, line);
        cert.m = BigInteger(line.substr(2));
        
        std::getline(file, line);
        cert.a = BigInteger(line.substr(2));
        
        std::getline(file, line);
        cert.b = BigInteger(line.substr(2));
        
        std::getline(file, line);
        cert.pointX = BigInteger(line.substr(3));
        
        std::getline(file, line);
        cert.pointY = BigInteger(line.substr(3));
        
        certs.push_back(cert);
    }
    
    file.close();
    return true;
}

void proveRandomPrime(int bits) {
    if (bits < 32 || bits > 4096) {
        std::cerr << "Error: Bit length must be between 32 and 4096" << std::endl;
        return;
    }
    
    std::cout << "\n================================" << std::endl;
    std::cout << "Generating " << bits << "-bit random prime..." << std::endl;
    std::cout << "================================\n" << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    BigInteger N = PrimalityTest::randomPrime(bits);
    
    auto genEnd = std::chrono::high_resolution_clock::now();
    auto genTime = std::chrono::duration_cast<std::chrono::milliseconds>(genEnd - start).count();
    
    std::cout << "\nGenerated prime in " << genTime << " ms" << std::endl;
    std::cout << "N = " << N.toString() << std::endl;
    std::cout << "Bit length: " << N.numBits() << " bits" << std::endl;
    
    std::vector<ECPPCertificate> certificates;
    
    std::cout << "\nStarting ECPP proof..." << std::endl;
    bool success = ECPP::prove(N, certificates);
    
    auto proofEnd = std::chrono::high_resolution_clock::now();
    auto proofTime = std::chrono::duration_cast<std::chrono::milliseconds>(proofEnd - genEnd).count();
    auto totalTime = std::chrono::duration_cast<std::chrono::milliseconds>(proofEnd - start).count();
    
    if (success) {
        std::cout << "\n================================" << std::endl;
        std::cout << "SUCCESS! Primality proven." << std::endl;
        std::cout << "================================" << std::endl;
        std::cout << "\nProof statistics:" << std::endl;
        std::cout << "  Generation time: " << genTime << " ms" << std::endl;
        std::cout << "  Proof time: " << proofTime << " ms" << std::endl;
        std::cout << "  Total time: " << totalTime << " ms" << std::endl;
        std::cout << "  Proof chain length: " << certificates.size() << std::endl;
        
        std::cout << "\nProof chain:" << std::endl;
        for (size_t i = 0; i < certificates.size(); i++) {
            std::cout << "  Step " << i << ": " << certificates[i].N.numBits() 
                     << " bits -> " << certificates[i].q.numBits() << " bits" << std::endl;
        }
        
        std::string filename = "proof_" + std::to_string(bits) + "bit.txt";
        saveCertificates(filename, N, certificates);
        
    } else {
        std::cout << "\nFailed to prove primality" << std::endl;
    }
}

void proveSpecificNumber(const std::string& numStr) {
    std::cout << "\n================================" << std::endl;
    std::cout << "Testing Specific Number" << std::endl;
    std::cout << "================================\n" << std::endl;
    
    BigInteger N;
    try {
        N = BigInteger(numStr);
    } catch (...) {
        std::cerr << "Error: Invalid number format" << std::endl;
        return;
    }
    
    if (N.numBits() > 4096) {
        std::cerr << "Error: Number too large (max 4096 bits)" << std::endl;
        return;
    }
    
    std::cout << "N = " << N.toString() << std::endl;
    std::cout << "Bit length: " << N.numBits() << " bits\n" << std::endl;
    
    // PRE-CHECK 1: Trial division
    std::cout << "[Pre-check 1/2] Trial division..." << std::endl;
    if (!PrimalityTest::trialDivision(N, 100000)) {
        std::cout << "COMPOSITE: Has small prime factor" << std::endl;
        
        for (int p = 2; p < 100000; p++) {
            if ((N % BigInteger(p)).isZero()) {
                std::cout << "Factor found: " << p << std::endl;
                return;
            }
        }
        return;
    }
    std::cout << "PASSED\n" << std::endl;
    
    // PRE-CHECK 2: Miller-Rabin
    std::cout << "[Pre-check 2/2] Miller-Rabin test (20 rounds)..." << std::endl;
    if (!PrimalityTest::millerRabin(N, 20)) {
        std::cout << "COMPOSITE: Failed Miller-Rabin test" << std::endl;
        return;
    }
    std::cout << "PROBABLY PRIME\n" << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    std::vector<ECPPCertificate> certificates;
    bool success = ECPP::prove(N, certificates);
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(end - start).count();
    
    if (success) {
        std::cout << "\n================================" << std::endl;
        std::cout << "  PRIMALITY PROVEN!" << std::endl;
        std::cout << "================================" << std::endl;
        std::cout << "Proof time: " << duration << "s (" << (duration/60) << "m)" << std::endl;
        std::cout << "Proof depth: " << certificates.size() << " levels" << std::endl;
        
        std::string filename = "proof_custom.txt";
        saveCertificates(filename, N, certificates);
        
    } else {
        std::cout << "\n================================" << std::endl;
        std::cout << "  PROOF FAILED" << std::endl;
        std::cout << "================================" << std::endl;
        std::cout << "This could mean:" << std::endl;
        std::cout << "  - Number is composite" << std::endl;
        std::cout << "  - Unlucky with curve selection" << std::endl;
        std::cout << "  - Try running again" << std::endl;
    }
}

void verifyProof(const std::string& filename) {
    std::cout << "\n================================" << std::endl;
    std::cout << "Verifying proof from file..." << std::endl;
    std::cout << "================================\n" << std::endl;
    
    BigInteger N;
    std::vector<ECPPCertificate> certificates;
    
    if (!loadCertificates(filename, N, certificates)) {
        std::cerr << "Failed to load proof" << std::endl;
        return;
    }
    
    std::cout << "Loaded proof for N = " << N.toString() << std::endl;
    std::cout << "Bit length: " << N.numBits() << " bits" << std::endl;
    std::cout << "Certificate chain length: " << certificates.size() << "\n" << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    bool valid = ECPP::verifyProof(N, certificates);
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    if (valid) {
        std::cout << "\n================================" << std::endl;
        std::cout << "VERIFICATION SUCCESSFUL!" << std::endl;
        std::cout << "================================" << std::endl;
        std::cout << "N is proven prime." << std::endl;
    } else {
        std::cout << "\n================================" << std::endl;
        std::cout << "VERIFICATION FAILED!" << std::endl;
        std::cout << "================================" << std::endl;
        std::cout << "Proof is invalid." << std::endl;
    }
    
    std::cout << "\nVerification time: " << duration << " ms" << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << "  ECPP - Elliptic Curve Primality Prover" << std::endl;
    std::cout << "  Supporting primes up to 4096 bits" << std::endl;
    std::cout << "========================================" << std::endl;
    
    if (argc < 2) {
        printUsage();
        return 1;
    }
    
    std::string arg1 = argv[1];
    
    if (arg1 == "-h" || arg1 == "--help") {
        printUsage();
        return 0;
    }
    else if (arg1 == "-n") {
        if (argc < 3) {
            std::cerr << "Error: Missing number argument" << std::endl;
            return 1;
        }
        proveSpecificNumber(argv[2]);
    }
    else if (arg1 == "-f") {
        if (argc < 3) {
            std::cerr << "Error: Missing filename argument" << std::endl;
            return 1;
        }
        std::ifstream file(argv[2]);
        if (!file) {
            std::cerr << "Error: Cannot read file" << std::endl;
            return 1;
        }
        std::string numStr;
        std::getline(file, numStr);
        file.close();
        proveSpecificNumber(numStr);
    }
    else if (arg1 == "-v") {
        if (argc < 3) {
            std::cerr << "Error: Missing filename argument" << std::endl;
            return 1;
        }
        verifyProof(argv[2]);
    }
    else {
        try {
            int bits = std::stoi(arg1);
            proveRandomPrime(bits);
        } catch (...) {
            std::cerr << "Error: Invalid argument" << std::endl;
            printUsage();
            return 1;
        }
    }
    
    return 0;
}
