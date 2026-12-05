# CryptoLabX — Three Cryptography Assignments

Copy the three folders under `attacks/` into your existing CryptoLabX
project's `attacks/` directory.

## Assignment 10 — MT19937
Run:
```bash
python3 attacks/mt19937_attack/src/mt19937_lab.py
```

## Miller–Rabin 512-bit prime generation
Run:
```bash
python3 attacks/miller_rabin/src/miller_rabin.py
```

## OS random-number analysis
Linux:
```bash
bash attacks/os_random_analysis/src/generate_linux.sh
python3 attacks/os_random_analysis/src/analyze_rng.py
```

Windows:
```powershell
powershell -ExecutionPolicy Bypass -File .\attacks\os_random_analysis\windows\generate_windows.ps1
```
Then run the analysis script where all binary files are available.

## Notes
All examples use self-generated data. The MT19937 exercise is deliberately
insecure and is for demonstrating why MT19937 must not be used for
cryptographic tokens or keys.
