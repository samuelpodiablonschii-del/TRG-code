# secrets_visualization library

The `secrets_visualization` library provides local, non-networked inspection helpers for secret-like text. It never writes supplied values to disk or includes the original value in its reports.

## Enable

```trg
add (secrets_visualization)
```

## Commands

All commands use the form `secrets_visualization OPERATION VALUE RESULT`, except `compare`.

| Operation | Syntax | Result |
|---|---|---|
| `analyze` | `secrets_visualization analyze VALUE RESULT` | Compact grade, score, entropy estimate and type |
| `strength` | `secrets_visualization strength VALUE RESULT` | Heuristic score from 0–100 |
| `entropy` | `secrets_visualization entropy VALUE RESULT` | Estimated Shannon entropy in bits |
| `mask` | `secrets_visualization mask VALUE RESULT` | Keeps at most the first and last two characters |
| `classify` | `secrets_visualization classify VALUE RESULT` | Heuristic type label |
| `validate` | `secrets_visualization validate VALUE RESULT` | Checks a 12-character baseline and four character classes |
| `report` | `secrets_visualization report VALUE RESULT` | Sanitized analysis summary |
| `audit` | `secrets_visualization audit VALUE RESULT` | Sanitized audit summary |
| `statistics` | `secrets_visualization statistics VALUE RESULT` | Length, unique-character count and class count |
| `compare` | `secrets_visualization compare FIRST SECOND RESULT` | Says which input has the higher heuristic score |

## Example

```trg
add (secrets_visualization)
word api_key = "Example-Key-123!"
secrets_visualization analyze api_key security_report
secrets_visualization mask api_key safe_preview
say safe_preview
say security_report
```

## Important limitations

- Scores and entropy are educational heuristics, not a cryptographic password-strength guarantee.
- Classification is pattern-based and can be wrong.
- Validation checks only a simple baseline; it does not prove a secret is safe.
- Do not pass real production credentials into logs, screenshots, telemetry, or shared output.
- This library does not retrieve, decrypt, crack, or transmit secrets.
