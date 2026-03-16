# Search Engine

A C++17 document search engine that indexes text files and ranks results with a TF-IDF style scoring model.

## Why this is a strong resume project
- inverted-index style search concepts
- ranking and relevance scoring
- filesystem crawling and text processing
- strong foundation for search, NLP, or backend roles

## Features
- indexes every text file in a folder
- tokenizes and normalizes terms
- tracks term frequency and document frequency
- answers interactive search queries with ranked results

## Build on Windows
```powershell
g++ -std=c++17 -O2 main.cpp -o search_engine.exe
.\search_engine.exe
```

## Build on Linux
```bash
g++ -std=c++17 -O2 main.cpp -o search_engine
./search_engine
```

## Suggested resume bullets
- Built a C++ search engine that indexes local text corpora and ranks results using TF-IDF style relevance scoring.
- Implemented document parsing, token normalization, term-frequency tracking, and interactive ranked retrieval in a command-line interface.
