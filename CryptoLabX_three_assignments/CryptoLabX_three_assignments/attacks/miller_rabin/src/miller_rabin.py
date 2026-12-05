import csv
import secrets
import shutil
import subprocess
import time
from pathlib import Path

BASE = Path(__file__).resolve().parent.parent
OUT = BASE / "outputs"
OUT.mkdir(parents=True, exist_ok=True)

BIT_LENGTH = 512
ROUNDS = 40


def miller_rabin(n, rounds=40):
    """Return True when n passes the Miller-Rabin probable-prime test."""
    if n < 2:
        return False

    small_primes = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37]
    for p in small_primes:
        if n == p:
            return True
        if n % p == 0:
            return False

    # Write n-1 as d * 2^s, where d is odd.
    d = n - 1
    s = 0
    while d % 2 == 0:
        d //= 2
        s += 1

    for _ in range(rounds):
        a = 2 + secrets.randbelow(n - 3)
        x = pow(a, d, n)

        if x == 1 or x == n - 1:
            continue

        passed_round = False
        for _ in range(s - 1):
            x = pow(x, 2, n)
            if x == n - 1:
                passed_round = True
                break

        if not passed_round:
            return False

    return True


def independent_check(number):
    """Try OpenSSL first, then SymPy. Return (result, method)."""
    openssl = shutil.which("openssl")
    if openssl:
        try:
            result = subprocess.run(
                [openssl, "prime", "-checks", "64", str(number)],
                capture_output=True, text=True, timeout=30
            )
            output = (result.stdout + result.stderr).lower()
            if result.returncode == 0 and "is prime" in output:
                return True, "OpenSSL prime -checks 64"
            if result.returncode == 0 and "is not prime" in output:
                return False, "OpenSSL prime -checks 64"
        except (subprocess.SubprocessError, OSError):
            pass

    try:
        from sympy import isprime
        return bool(isprime(number)), "SymPy isprime"
    except ImportError:
        return None, "Not available (install OpenSSL or sympy)"


def main():
    start = time.perf_counter()
    candidates_tested = 0

    while True:
        candidates_tested += 1
        candidate = secrets.randbits(BIT_LENGTH)
        # Ensure exactly 512 bits and an odd candidate.
        candidate |= (1 << (BIT_LENGTH - 1)) | 1

        if miller_rabin(candidate, ROUNDS):
            break

    elapsed = time.perf_counter() - start
    actual_bits = candidate.bit_length()
    independent_result, independent_method = independent_check(candidate)

    report = OUT / "miller_rabin_results.txt"
    with report.open("w", encoding="utf-8") as f:
        f.write("MILLER-RABIN PRIME GENERATION RESULTS\n")
        f.write(f"Assigned bit length: {BIT_LENGTH}\n")
        f.write(f"Generated probable prime (decimal): {candidate}\n")
        f.write(f"Generated probable prime (hex): {hex(candidate)}\n")
        f.write(f"Actual bit length: {actual_bits}\n")
        f.write(f"Candidates tested: {candidates_tested}\n")
        f.write(f"Miller-Rabin rounds: {ROUNDS}\n")
        f.write(f"Execution time (seconds): {elapsed:.6f}\n")
        f.write(f"Independent check: {independent_result}\n")
        f.write(f"Independent method: {independent_method}\n")

    with (OUT / "miller_rabin_results.csv").open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(["Parameter", "Value"])
        writer.writerow(["Assigned bit length", BIT_LENGTH])
        writer.writerow(["Generated prime candidate (decimal)", candidate])
        writer.writerow(["Actual bit length", actual_bits])
        writer.writerow(["Number of candidates tested", candidates_tested])
        writer.writerow(["Number of Miller-Rabin rounds", ROUNDS])
        writer.writerow(["Total execution time (seconds)", f"{elapsed:.6f}"])
        writer.writerow(["Independent verification", independent_result])
        writer.writerow(["Independent method", independent_method])

    print(report.read_text(encoding="utf-8"))


if __name__ == "__main__":
    main()
