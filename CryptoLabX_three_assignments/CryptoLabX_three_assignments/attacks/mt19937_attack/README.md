# Assignment: MT19937 Stream Cipher and Predictable Token Attack

## Run
From the CryptoLabX project root:

```bash
python3 attacks/mt19937_attack/src/mt19937_lab.py
```

## What it demonstrates
- Uses Python's `random.Random`, which implements MT19937.
- Generates one 8-bit output per input byte.
- Uses XOR for encryption and decryption.
- Brute-forces all 65,536 16-bit seeds using the known 14-character sequence.
- Generates a simulated 16-byte timestamp-seeded token and searches T-300 through T+300.

## Output
Results are saved in `outputs/mt19937_results.txt`.

## Important
This is an intentionally insecure educational demonstration. Python's
MT19937 generator must not be used for real passwords, reset tokens,
session IDs, or cryptographic keys. Use a cryptographically secure
random generator instead.
