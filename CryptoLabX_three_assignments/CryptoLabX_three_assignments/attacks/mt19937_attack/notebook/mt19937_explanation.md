# MT19937 Notebook Notes

## MT19937
MT19937 is a Mersenne Twister pseudo-random number generator. It maintains
an internal state of 624 32-bit words and uses a recurrence called
twisting followed by tempering operations to produce outputs.

It has a very long period (2^19937 - 1) and good statistical properties,
but it is not designed to resist an attacker who observes outputs.

## Why the toy stream cipher is weak
A stream cipher combines plaintext and keystream with XOR:
ciphertext = plaintext XOR keystream.
XORing the ciphertext with the same keystream restores the plaintext.

When 14 consecutive plaintext bytes are known to be ASCII 'A' (0x41),
the corresponding keystream bytes are ciphertext_byte XOR 0x41.
The assignment's brute-force method tests every 16-bit seed:
2^16 = 65,536 candidates.

## Timestamp reset tokens
If a token generator is seeded with Unix time in seconds, and the
generation time is known within +/- 300 seconds, only 601 timestamps
need to be tested. This is a small search space.

## Pseudocode: 16-bit seed recovery
for seed from 0 to 65535:
    generate keystream using MT19937(seed)
    plaintext = ciphertext XOR keystream
    if plaintext contains 14 consecutive A characters:
        verify by encrypting the complete plaintext again
        report seed and plaintext

## Pseudocode: timestamp token prediction
for candidate_time from T-300 to T+300:
    generate 16-byte token using MT19937(candidate_time)
    if candidate_token equals observed_token:
        report candidate_time
