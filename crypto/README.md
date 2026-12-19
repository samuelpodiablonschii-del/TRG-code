# Monocypher dependency

TRG vendors Monocypher 4.0.3 from the official LoupVaillant/Monocypher project for XChaCha20-Poly1305 authenticated encryption.

The upstream source and header retain their dual-license notices (CC0-1.0 or 2-clause BSD). The C implementation is included once by `TRG.cpp` so desktop and Android builds use the same portable implementation.

Upstream: https://github.com/LoupVaillant/Monocypher/tree/4.0.3
