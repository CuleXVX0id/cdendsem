import json
import random
import secrets
import string
from pathlib import Path
from datetime import datetime, timezone

BASE = Path(__file__).resolve().parent.parent
OUT = BASE / "outputs"
OUT.mkdir(parents=True, exist_ok=True)


def make_keystream(seed, length):
    """Return one 8-bit MT19937 output for every input byte."""
    generator = random.Random(seed)
    return bytes(generator.getrandbits(8) for _ in range(length))


def xor_data(data, key_stream):
    """XOR is used for both encryption and decryption."""
    return bytes(a ^ b for a, b in zip(data, key_stream))


def encrypt_decrypt(data, seed):
    stream = make_keystream(seed, len(data))
    return xor_data(data, stream)


def recover_16_bit_seed(ciphertext, known_text=b"A" * 14):
    """Try all 65,536 possible seeds; the known text location is unknown."""
    tested = 0
    for candidate_seed in range(65536):
        tested += 1
        plaintext = encrypt_decrypt(ciphertext, candidate_seed)
        if known_text in plaintext:
            # Verify the complete ciphertext by re-encrypting.
            if encrypt_decrypt(plaintext, candidate_seed) == ciphertext:
                return candidate_seed, plaintext, tested
    return None, None, tested


def generate_reset_token(timestamp):
    """Generate 16 bytes using MT19937 seeded with Unix timestamp seconds."""
    generator = random.Random(timestamp)
    return bytes(generator.getrandbits(8) for _ in range(16))


def predict_timestamp(observed_token, recorded_timestamp, window=300):
    """Search all timestamps from T-window through T+window, inclusive."""
    tested = 0
    for candidate_time in range(recorded_timestamp - window,
                                recorded_timestamp + window + 1):
        tested += 1
        if generate_reset_token(candidate_time) == observed_token:
            return candidate_time, tested
    return None, tested


def main():
    # Part A: make a random printable prefix and append 14 known A characters.
    prefix_length = secrets.randbelow(16) + 5
    printable = string.ascii_letters + string.digits + string.punctuation + " "
    prefix = "".join(secrets.choice(printable) for _ in range(prefix_length))
    original_plaintext = (prefix + "A" * 14).encode("utf-8")

    selected_seed = secrets.randbelow(65536)
    ciphertext = encrypt_decrypt(original_plaintext, selected_seed)

    recovered_seed, recovered_plaintext, seed_tests = recover_16_bit_seed(ciphertext)

    with (OUT / "mt19937_results.txt").open("w", encoding="utf-8") as f:
        f.write("PART A - MT19937 STREAM CIPHER\n")
        f.write(f"Original plaintext: {original_plaintext.decode('utf-8')}\n")
        f.write(f"Selected 16-bit seed: {selected_seed}\n")
        f.write(f"Ciphertext (hex): {ciphertext.hex()}\n")
        f.write(f"Recovered seed: {recovered_seed}\n")
        f.write(f"Recovered plaintext: {recovered_plaintext!r}\n")
        f.write(f"Seeds tested: {seed_tests}\n")
        f.write(f"Full plaintext verified: {recovered_plaintext == original_plaintext}\n")
        f.write(f"Known 14 A characters found: {b'A' * 14 in recovered_plaintext}\n\n")

        # Part B: simulated timestamp-based reset token.
        timestamp = int(datetime.now(timezone.utc).timestamp())
        token = generate_reset_token(timestamp)
        recovered_time, time_tests = predict_timestamp(token, timestamp, 300)

        f.write("PART B - PREDICTABLE RESET TOKEN\n")
        f.write(f"Generation timestamp T: {timestamp}\n")
        f.write(f"Observed token (hex): {token.hex()}\n")
        f.write(f"Search interval: [{timestamp - 300}, {timestamp + 300}]\n")
        f.write(f"Timestamp candidates tested: {time_tests}\n")
        f.write(f"Recovered timestamp: {recovered_time}\n")
        f.write(f"Token verified: {generate_reset_token(recovered_time) == token if recovered_time is not None else False}\n")

    print((OUT / "mt19937_results.txt").read_text(encoding="utf-8"))


if __name__ == "__main__":
    main()
