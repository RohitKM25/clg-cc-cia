#include <cstdint>
#include <iostream>
#include <string>
using namespace std;

/*
  FNV-1a Hash
  Prefered over Polynomial, DJB2
    - Least chance of collisions
    - Best Mixing
  Prefered over FNV-1 => Early Mixing, Better Avalanche.

  For hash value H, prime (in 32 bits) const C and source text P
    H <- H XOR P[i]
    H <- H  *  C
    For all indices i in P
*/
unsigned int fnv1a(const string& s) {
    unsigned int h = 2166136261u;
    for (char c : s) {
        h ^= c;
        h *= 16777619u;
    }
    return h;
}
/*
  Gronsfeld:
    Cipher[i] <- (Text[i] + Key[i]) % 26
  Key repeats until the end of Text
*/
string encrypt(string text, string key) {
    for (int i = 0; i < text.size(); i++) {
        if (isalpha(text[i])) {
            int shift = key[i % key.size()] - '0';
            char base = isupper(text[i]) ? 'A' : 'a';
            text[i] = (text[i] - base + shift) % 26 + base;
        }
    }
    return text;
}

string decrypt(string text, string key) {
    for (int i = 0; i < text.size(); i++) {
        if (isalpha(text[i])) {
            int shift = key[i % key.size()] - '0';
            char base = isupper(text[i]) ? 'A' : 'a';
            text[i] = (text[i] - base - shift + 26) % 26 + base;
        }
    }
    return text;
}

int main() {

    string key = "31415";
    string p_text = "HELLO";

    /*
      Sender, plain text P
      H <- Hash(P)
      M <- Encrypt(P + "|" + H)
    */
    uint64_t H = fnv1a(p_text);
    string merged = p_text + "|" + to_string(H);
    string c_text = encrypt(merged, key);

    cout << "Message: " << c_text << endl;

    /*
      Recevier, cipher message C
      D <- Decrypt(C)
      P, H <- Split(D)
      H` <- Hash(P)
      H == H` => Message Valid
    */
    string dec = decrypt(c_text, key);

    int pos = dec.find('|');
    string P2 = dec.substr(0, pos);
    uint64_t H2 = stoi(dec.substr(pos + 1));

    if (fnv1a(P2) == H2)
        cout << "Hash matches" << endl;
    else
        cout << "Hashes no match" << endl;
}
