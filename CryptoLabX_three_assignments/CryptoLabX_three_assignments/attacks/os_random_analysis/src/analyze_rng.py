from pathlib import Path
import math
import csv

BASE = Path(__file__).resolve().parent.parent
OUT = BASE / "outputs"
OUT.mkdir(parents=True, exist_ok=True)


def analyze_file(path):
    data = path.read_bytes()
    if not data:
        raise ValueError(f"{path.name} is empty")

    size = len(data)
    frequencies = [0] * 256
    ones = 0
    for value in data:
        frequencies[value] += 1
        ones += value.bit_count()

    expected = size / 256
    chi_square = sum((count - expected) ** 2 / expected for count in frequencies)
    bit_count = size * 8
    one_ratio = ones / bit_count

    # Pearson serial correlation between adjacent byte values.
    mean = sum(data) / size
    variance_sum = sum((x - mean) ** 2 for x in data)
    if size > 1 and variance_sum:
        covariance_sum = sum((data[i] - mean) * (data[i + 1] - mean)
                             for i in range(size - 1))
        serial_corr = covariance_sum / variance_sum
    else:
        serial_corr = 0.0

    # Count duplicate 4-byte blocks (simple repeated-pattern indicator).
    blocks = [data[i:i + 4] for i in range(0, size - 3, 4)]
    repeated_blocks = len(blocks) - len(set(blocks))

    return {
        "file": path.name,
        "bytes": size,
        "chi_square_byte_frequency": chi_square,
        "bit_one_ratio": one_ratio,
        "adjacent_byte_serial_correlation": serial_corr,
        "repeated_4_byte_blocks": repeated_blocks,
        "distinct_byte_values": sum(1 for count in frequencies if count > 0),
        "frequencies": frequencies,
    }


def main():
    candidates = [
        OUT / "linux_urandom.bin",
        OUT / "openssl_rand.bin",
        OUT / "windows_cng.bin",
    ]

    results = []
    for path in candidates:
        if path.exists():
            results.append(analyze_file(path))
        else:
            print(f"Skipping {path.name}: file not found")

    if not results:
        print("No random data files found. Generate files first.")
        return

    report = OUT / "rng_analysis.txt"
    with report.open("w", encoding="utf-8") as f:
        f.write("OPERATING-SYSTEM RANDOM DATA ANALYSIS\n\n")
        f.write("These simple statistics can reveal obvious bias, but cannot prove security.\n\n")
        for item in results:
            f.write(f"File: {item['file']}\n")
            f.write(f"Bytes: {item['bytes']}\n")
            f.write(f"Distinct byte values: {item['distinct_byte_values']} / 256\n")
            f.write(f"Byte-frequency chi-square: {item['chi_square_byte_frequency']:.4f}\n")
            f.write(f"Bit proportion of ones: {item['bit_one_ratio']:.6f}\n")
            f.write(f"Adjacent-byte serial correlation: {item['adjacent_byte_serial_correlation']:.6f}\n")
            f.write(f"Repeated aligned 4-byte blocks: {item['repeated_4_byte_blocks']}\n\n")

    with (OUT / "rng_analysis.csv").open("w", newline="", encoding="utf-8") as f:
        fields = ["file", "bytes", "distinct_byte_values",
                  "chi_square_byte_frequency", "bit_one_ratio",
                  "adjacent_byte_serial_correlation", "repeated_4_byte_blocks"]
        writer = csv.DictWriter(f, fieldnames=fields)
        writer.writeheader()
        for item in results:
            writer.writerow({key: item[key] for key in fields})

    print(report.read_text(encoding="utf-8"))


if __name__ == "__main__":
    main()
