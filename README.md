# C++ URL Shortener

A simple console URL shortener built with C++17.

## Features
- Unique numeric ID generation
- Base62 short codes
- unordered_map for average O(1) lookup
- Duplicate URL detection
- Click counting
- Local file persistence

## Design
Two maps are used:
- short code -> URL data
- original URL -> short code

A unique incrementing ID is converted to Base62 using a-z, A-Z and 0-9. This produces compact codes without needing direct URL hashing.

## Complexity
- Shorten: O(log_62(id)) average
- Retrieve: O(1) average
- Statistics: O(n)
- Space: O(n)

## Build
g++ -std=c++17 main.cpp URLShortener.cpp -o url-shortener

## Interview explanation
I built a C++ URL shortener that generates a unique numeric ID and converts it to a compact Base62 code. I use two unordered_maps: one maps the short code to the original URL and another detects duplicate long URLs. Retrieval is average O(1), and I also added click tracking and simple file persistence.

## Common questions
1. Why unordered_map? Average O(1) lookup.
2. Why not map? map is O(log n) and ordering is unnecessary.
3. What is Base62? A 62-character number representation.
4. Why Base62? It produces compact short codes.
5. How are collisions avoided? Each new URL gets a unique ID.
6. Why two maps? Fast lookup in both directions.
7. What is the space complexity? O(n).
8. How would you productionize it? Database, HTTP API, expiration, distributed ID generation and concurrency handling.
