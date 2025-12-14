#include <bits/stdc++.h>
using namespace std;

unsigned long long gcd(unsigned long long a, unsigned long long b) {
    while (b != 0) {
        unsigned long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

long long egcd(long long a, long long b, long long &x, long long &y) {
    long long x0 = 1,  y0 = 0;
    long long x1 = 0,  y1 = 1;

    while (b != 0) {
        long long q = a / b;
        long long r = a % b;

        long long newX = x0 - q * x1;
        long long newY = y0 - q * y1;

        a = b;
        b = r;
        x0 = x1; y0 = y1;
        x1 = newX; y1 = newY;
    }

    x = x0;
    y = y0;
    return a;
}

long long modinv(long long a, long long m) {
    long long x, y;
    long long g = egcd(a, m, x, y);
    if (g != 1) return -1; 

    long long res = x % m;
    if (res < 0) res += m;
    return res;
}

long long modexp(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

long long simpleHash(const string &s, long long mod) {
    long long h = 0;
    for (unsigned char c : s) {
        h = (h * 131 + c) % mod;
    }
    return h;
}


void Verify(long long p, long long q, long long e, const string &certData) {
    long long N      = p * q;
    long long phi_N  = (p - 1) * (q - 1);
    long long d      = modinv(e, phi_N);

    if (d == -1) {
        cout << "Khong tim duoc d (e khong cung nhau voi phi_N)\n";
        return;
    }

    // CA
    long long h  = simpleHash(certData, N);       
    long long sig = modexp(h, d, N);             

  
    long long h_verify   = simpleHash(certData, N);
    long long h_from_sig = modexp(sig, e, N);      

    cout << "h          = " << h << "\n";
    cout << "h_verify   = " << h_verify << "\n";
    cout << "h_from_sig = " << h_from_sig << "\n";

    if (h_verify == h_from_sig) cout << "true\n";
    else                        cout << "false\n";
}

int main() {
    long long p = 17;
    long long q = 11;
    long long e = 7;  

    string certData = "CN=User_A;N=247;e=5";
    Verify(p, q, e, certData);

    return 0;
}
