# PassEye - Password Security Analysis Platform

A high-performance, production-ready password analysis tool built with C++17, Crow REST Framework, OpenSSL, and a modern Vanilla JS Glassmorphism frontend with Chart.js visualizations.

## Architecture

*   **Backend Core (C++)**: Handles entropy calculations, regex pattern detection, and brute-force crack time estimates without UI blocking.
*   **API Framework**: Crow microframework serving stateless REST endpoints.
*   **Web Interface**: Deep dark-mode aesthetic with realtime Chart.js radars and progress indicators, all contained in `public/`.
*   **Dockerized**: Built utilizing a multi-stage Ubuntu build.

## Core Features

- **Entropy Matrix**: Logs charset size based on combination sets and dynamically builds the strength (Bits).
- **Crack Time Estimator**: Returns values assuming 10^10 guesses/sec (GPU arrays).
- **Pattern Risks**: Detects emails, sequences, repetitors, keywords.
- **Dictionary Attacker**: Mock implementation loading common passwords securely.
- **Generator**: Uses `std::mt19937` with full customization arguments.

## Setup & Running

The easiest and safest way to test the project locally is via Docker.

### 1. Build Docker Image
```bash
docker build -t passeye .
```

### 2. Run Container
```bash
docker run -p 8080:8080 passeye
```

Navigate to `http://localhost:8080` to see the glassmorphic frontend interface!

## API Specification

**1. `POST /api/analyze`**
```json
// Request
{ "password": "SuperSecret123!" }

// Response
{
  "crack_time": { "display": "1 billion years", "seconds": 38192301... },
  "entropy": { "bits": 118.3, "charset_size": 94, "strength": "Very Strong" },
  "dictionary": { "has_common_substring": false, "is_common_exact": false },
  "patterns": [],
  "total_risk_score": 0
}
```

**2. `POST /api/generate`**
```json
// Request
{ "length": 16, "use_upper": true, "use_lower": true, "use_digits": true, "use_symbols": true }

// Response
{ "password": "j[a@rZ8vL3#kX9!p" }
```
