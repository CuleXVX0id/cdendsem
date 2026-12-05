# Assignment: Operating-System Random Number Generation Analysis

## Linux generation
From the CryptoLabX project root:

```bash
bash attacks/os_random_analysis/src/generate_linux.sh
```

This creates 1 MiB files using `/dev/urandom` and `openssl rand`.

## Windows generation
Run PowerShell from the project root:

```powershell
powershell -ExecutionPolicy Bypass -File .\attacks\os_random_analysis\windows\generate_windows.ps1
```

This creates `windows_cng.bin` using .NET's cryptographic `RandomNumberGenerator` API.
Copy that file into the assignment's `outputs` folder on the machine where you run analysis.

## Analyze available files
From the CryptoLabX project root:

```bash
python3 attacks/os_random_analysis/src/analyze_rng.py
```

The script reports byte-frequency chi-square, bit-one ratio, adjacent-byte
serial correlation, distinct byte values, and repeated aligned 4-byte blocks.

## Notebook
Open `notebook/os_rng_analysis.ipynb` in Jupyter. Install the optional
analysis packages with:

```bash
python3 -m pip install numpy pandas matplotlib jupyter
```

## Important
Statistical tests can detect some patterns, but passing them does not prove
that a generator is cryptographically secure. Security depends on design,
seeding, state protection, and resistance to prediction.
