# OS RNG comparison notes

## Linux
Linux collects environmental events and other entropy sources into its
kernel random-number subsystem. `/dev/urandom` provides bytes from the
kernel cryptographic random-number generator and is suitable for normal
cryptographic use on modern Linux systems.

## OpenSSL
`openssl rand` uses OpenSSL's cryptographic random-byte generation facility.
It is intended to provide cryptographically strong random bytes, subject
to correct library configuration and platform support.

## Windows
.NET `RandomNumberGenerator` uses the operating system's cryptographic
random-number facilities. On Windows this is backed by the Windows
Cryptography API: Next Generation (CNG) infrastructure.

## Why statistical tests are not enough
A predictable generator can produce output with an apparently uniform
distribution. Statistical tests inspect samples; they do not prove that an
attacker cannot predict future output or recover internal state.
