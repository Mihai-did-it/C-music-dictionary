# prog3 - Music Database

A C-based music dictionary system that lets you manage a collection of songs with artist information. Built with a hash table for efficient lookups.

## what it does

- **Add songs** to your database with artist info
- **Remove songs** you don't want anymore
- **Update artist** info for existing songs
- **Search** for a song and see who made it
- **List all songs** in the database
- **Find** which artist has the most songs
- **Analyze** the most common words in song titles

## how to use

### Compile it
```bash
make
```

### Run it
```bash
./prog3
```

Then enter a filename when prompted. The file should be formatted like:
```
Song Title, Artist Name
Another Song, Different Artist
```

### Commands
Once running, use these numbers:
- `1` - Add a new song
- `2` - Remove a song
- `3` - Update the artist for a song
- `4` - Find and display a song
- `5` - Print all songs
- `6` - Show which artist has the most songs
- `7` - Show the most common words in titles
- `8` - Exit

## what's inside

- `prog3.c` - Main program logic and menu system
- `Dictionary.c/h` - Dictionary ADT (stores song/artist pairs)
- `HashTable.c/h` - Hash table implementation for efficient lookups
- `List.c/h` - Underlying list data structure
- `Makefile` - Build script

## how it works

The dictionary uses a hash table to store key-value pairs (song title → artist name). When you add a song, it gets hashed and stored in the table. Lookups are fast because of the hashing. The hash table handles collisions and manages everything behind the scenes.

## clean up
```bash
make clean
```

Removes the compiled binary and object files.
