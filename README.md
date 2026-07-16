# CineMania 🎬

A command-line movie catalog manager written in C. Built as a university systems programming project, it implements a full CRUD system over an in-memory dataset with CSV import/export, multi-field search, and input validation — no external libraries beyond the C standard library.

## Features

- **List** the full catalog sorted by ID, rating, or title (A–Z)
- **Search** by title, genre, director, or cast member
- **View** full details for a single title, including its description
- **Add** new titles with validated input (duration > 0, favorites ≥ 0, revenue ≥ 0, rating in [0, 10])
- **Edit** title, genres, year, duration, rating, favorites, and revenue
- **Delete** a title by ID
- **Reset** the in-memory catalog (with confirmation)
- **Import** from CSV, skipping duplicates by ID and reporting how many new records were added
- **Export** to CSV, refusing to overwrite an existing file

## Tech stack

C11, compiled with GCC. Data is held in a fixed-size in-memory array (`ColecaoFilmes`) and persisted via a custom CSV parser/writer.

## Getting started

### Requirements
- GCC with C11 support (or any C11-compatible compiler)
- `make` (optional — you can also compile directly)

### Build

```bash
make
```

This runs:

```bash
gcc -std=c11 -Wall -Wextra -O2 main.c movies.c -o prog
```

### Run

```bash
./prog
```

On Windows, run `chcp 65001` first so the box-drawing characters and accented text render correctly.

## CSV format

```
code;title;genres;description;director;actors;year;duration;rating;favorite;revenue
```

The parser accepts decimal commas (`,`) in `rating` and `revenue` (common in Portuguese locale data) alongside standard dots.

`movies_all.csv` / `movies_small.csv` are sample datasets you can import from the app's menu to try it out immediately.

## Project structure

```
cinemania/
├── main.c              # Menu loop and user interaction
├── movies.c            # Core CRUD, search, sort, CSV import/export
├── movies.h            # Data structures and function declarations
├── Makefile
├── movies_all.csv       # Full sample dataset
├── movies_small.csv     # Small sample dataset
└── docs/
    └── RELATORIO_CineMania.pdf   # Original project report (Portuguese)
```

## Known limitations

- Catalog size is capped at `MAX_MOVIES` (2000) since storage is a fixed-size array rather than a dynamic structure.
- Screen clearing (`system("cls")`) targets Windows; it's a no-op on Linux/macOS but the app still runs correctly.

## Authors

Built for a university coursework assignment by:
- Nicolas Mariano
- Guilherme Herdy
- Diego Teran

## License

MIT — see [LICENSE](LICENSE).
