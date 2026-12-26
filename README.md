# C++ URL Shortener

A console-based URL shortening service implemented in **C++17**. The project focuses on data-structure design, Base62 encoding, hash-based lookup, duplicate detection, click tracking, and lightweight file persistence.

## What It Does

The application converts a long URL into a compact short code and allows the code to be used to retrieve the original URL.

Example:

```
https://example.com/a/very/long/path
                ↓
            short code
                ↓
https://short.ly/b
```

The program supports:

- Creating a short code for a URL
- Returning the existing short code when the same URL is shortened again
- Retrieving the original URL from a short code
- Tracking the number of times a short code is accessed
- Displaying total URLs, total clicks, and the most accessed URL
- Persisting URL mappings and click counts in `data.txt`

## Core Design

The implementation maintains two hash maps:

### 1. Short code → URL data

```cpp
std::unordered_map<std::string, URLData> shortToData;
```

Stores the original URL and its click count for each generated short code.

### 2. Original URL → short code

```cpp
std::unordered_map<std::string, std::string> originalToShort;
```

Allows duplicate URLs to be detected without generating another code.

This bidirectional lookup design keeps both shortening and retrieval fast.

## Short Code Generation

Each newly shortened URL receives an incrementing numeric ID:

```
1, 2, 3, 4, ...
```

The numeric ID is converted to **Base62** using:

```
abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789
```

For example, the integer ID is repeatedly divided by 62 and the remainders are converted into Base62 characters.

Using an ID instead of hashing the URL gives deterministic unique codes within the application's ID sequence and avoids hash-collision handling for code generation.

## Request Flow

### Shorten URL

```
Input URL
   ↓
Check originalToShort
   ↓
Existing URL? ── Yes ──> Return existing code
   │
   No
   ↓
Generate next numeric ID
   ↓
Encode ID using Base62
   ↓
Store in both hash maps
   ↓
Return short code
```

### Retrieve URL

```
Short code
    ↓
Lookup shortToData
    ↓
Found? ── No ──> Return not found
    │
   Yes
    ↓
Increment click count
    ↓
Return original URL
```

## Persistence

The application loads saved data when the `URLShortener` object is created and writes the current state when the application exits.

The `data.txt` file stores:

```
shortCode|clickCount|originalURL
NEXT_ID|nextNumericId
```

This keeps the generated ID sequence consistent across application restarts.

> This is intentionally lightweight local persistence rather than a production database.

## Statistics

The statistics operation scans the stored URL records and calculates:

- Total number of shortened URLs
- Total number of clicks
- Most accessed URL

Because statistics require scanning all stored URLs, this operation is **O(n)**.

## Project Structure

```
URL-Shortener/
├── main.cpp              # Console menu and application entry point
├── URLShortener.h        # URLShortener class and data structures
├── URLShortener.cpp      # Encoding, shortening, retrieval and persistence logic
├── data.txt              # Local persisted URL data
├── .gitignore
└── README.md
```

## Build and Run

Requires a C++17-compatible compiler.

### Compile

```bash
g++ -std=c++17 main.cpp URLShortener.cpp -o url-shortener
```

### Run

Linux/macOS:

```bash
./url-shortener
```

Windows:

```bash
url-shortener.exe
```

## Example

```
===== URL SHORTENER =====
1. Shorten URL
2. Retrieve URL
3. Statistics
4. Exit

Long URL: https://example.com/products/item/123
Short URL: https://short.ly/b

Short code: b
Original URL: https://example.com/products/item/123
```

## Complexity

| Operation | Complexity | Reason |
|---|---:|---|
| Shorten URL | O(log₆₂(id)) | Base62 encoding plus average O(1) hash lookups |
| Retrieve URL | O(1) average | Hash-map lookup |
| Duplicate detection | O(1) average | Original URL hash lookup |
| Statistics | O(n) | Scans all stored URLs |
| Save to file | O(n) | Writes all stored records |
| Load from file | O(n) | Reads all persisted records |
| Space | O(n) | Stores each URL and its mappings |

## Design Decisions

- **unordered_map:** chosen for average O(1) lookup instead of ordered `map`, since sorted ordering is not required.
- **Base62:** produces compact human-readable codes compared with exposing the numeric ID directly.
- **Incrementing ID:** avoids relying on URL hashing and makes generated codes unique within the stored sequence.
- **Two maps:** provide efficient lookup in both directions and make duplicate detection straightforward.
- **Local file persistence:** keeps the project self-contained without requiring an external database.

## Current Limitations

This is a learning-focused local implementation rather than a production URL-shortening service. It currently does not provide:

- HTTP/REST endpoints
- A database-backed storage layer
- URL expiration
- Authentication or user accounts
- Concurrent request handling
- Distributed ID generation
- Collision-resistant distributed deployment
- URL validation beyond checking for an empty input

These are natural extensions for turning the core data-structure implementation into a production service.
