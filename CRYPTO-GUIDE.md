# TRG cryptography library

Enable the library with:

```trg
add (crypto)
```

## Hashing

```trg
crypto sha256 "message" digest
```

The `digest` variable receives the lowercase hexadecimal SHA-256 digest.

## Message authentication

```trg
crypto hmac_sha256 "secret key" "message" signature
```

This calculates HMAC-SHA-256 (RFC 2104) and returns a lowercase hexadecimal signature. HMAC is a keyed message-authentication code: it can verify that a message was produced by someone who knows the shared secret and was not changed. It is not encryption and does not hide the message.

Use a high-entropy secret key, keep it out of source files, and compare signatures using a constant-time comparison in security-sensitive host code. TRG currently returns the signature; it does not provide key storage or a constant-time verification primitive.
