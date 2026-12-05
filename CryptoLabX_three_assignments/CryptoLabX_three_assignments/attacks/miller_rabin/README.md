# Assignment: Cryptographic Prime Generation Using Miller–Rabin

## Run
From the CryptoLabX project root:

```bash
python3 attacks/miller_rabin/src/miller_rabin.py
```

## Features
- Generates random odd candidates of exactly 512 bits.
- Applies 40 Miller–Rabin rounds.
- Repeats until a candidate passes.
- Checks the actual bit length.
- Attempts independent verification with OpenSSL, then SymPy.

## Output
- `outputs/miller_rabin_results.txt`
- `outputs/miller_rabin_results.csv`

If independent verification is unavailable, install OpenSSL or run
`python3 -m pip install sympy` in your environment.
