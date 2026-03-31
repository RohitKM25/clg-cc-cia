# Cryptography Concepts - CIA

## Gronsfeld Cipher + FNV-1a Integrity Check

This program **encrypts a message** and also **checks if it was modified** during transmission.

---

## How it works

### Sender

1. Take plaintext `P`
2. Compute hash `H = FNV1a(P)`
3. Append hash → `P + "|" + H`
4. Encrypt using Gronsfeld
5. Send ciphertext

So the hash is **encrypted together with the message**.

---

### Receiver

1. Decrypt ciphertext
2. Split into `P` and `H`
3. Recompute hash `H' = FNV1a(P)`
4. Compare:

   * `H == H'` → message valid
   * otherwise → message modified

---

## Flow

```
Sender:
P -> hash -> append -> encrypt -> C

Receiver:
C -> decrypt -> split -> hash -> compare
```

---
