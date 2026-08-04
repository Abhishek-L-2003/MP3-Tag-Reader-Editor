# 🎵 MP3 Tag Reader & Editor (C)

A command-line application written in **C** that reads and edits **ID3v2.3 metadata tags** of MP3 files.

The application allows users to display and modify common MP3 information such as **Title, Album, Artist, Year, Genre, and Composer** without affecting the audio content.

---

## ✨ Features

### 📖 View MP3 Tags
Displays the following metadata from an MP3 file:

- Title
- Album
- Artist
- Year
- Genre
- Composer

### ✏️ Edit MP3 Tags

Modify the following fields:

- Title
- Album
- Artist
- Year
- Genre
- Composer

The program updates only the selected metadata frame while preserving the remaining MP3 data.

---

## 🛠 Technologies Used

- C Programming
- File Handling
- Binary File Processing
- Structures
- Command Line Arguments
- ID3v2.3 Tag Parsing

---

## 📁 Project Structure

```
MP3 Tag Reader/
│
├── main.c          # Main program and command-line handling
├── view.c          # Reads and displays MP3 tags
├── view.h          # Header for viewing functions
├── edit.c          # Updates MP3 metadata
├── edit.h          # Header for editing functions
├── yoyo.mp3        # Sample MP3 file
└── a.out           # Compiled executable (Linux)
```

---

## ⚙️ Compilation

Using GCC:

```bash
gcc *.c -o mp3_tag_reader
```

---

## ▶️ Usage

### View MP3 Metadata

```bash
./mp3_tag_reader -v song.mp3
```

### Edit MP3 Metadata

```bash
./mp3_tag_reader -e <option> <new_value> song.mp3
```

Example:

```bash
./mp3_tag_reader -e -t "Believer" song.mp3
```

---

## 📝 Available Edit Options

| Option | Description | ID3 Frame |
|---------|-------------|-----------|
| -t | Title | TIT2 |
| -A | Album | TALB |
| -a | Artist | TPE2 |
| -y | Year | TYER |
| -g | Genre | TCON |
| -c | Composer | TCOM |

---

## 📌 Example Output

```
Mp3 Tag Reader & Editor :
-------------------------

TITLE         : Sunny Sunny
ALBUM         : Yaariyan
YEAR          : 2026
CONTENT TYPE  : Bollywood
ARTIST NAME   : Yo Yo Honey Singh
COMPOSER      : English Loaded
```

---

## 🔍 How It Works

1. Opens the MP3 file in binary mode.
2. Verifies the presence of an **ID3v2.3** tag.
3. Reads the tag header.
4. Parses each metadata frame.
5. Displays the extracted information.
6. For editing:
   - Creates a temporary MP3 file.
   - Replaces only the selected frame.
   - Copies the remaining metadata and audio.
   - Renames the updated file.

---

## 📚 Concepts Used

- Binary File Handling
- ID3v2.3 Metadata Format
- Big-Endian Byte Conversion
- Structures
- Dynamic Memory Allocation
- Command-Line Argument Parsing
- File Copying
- String Manipulation

---

## 🚀 Future Improvements

- Support ID3v2.4
- Display album artwork
- Edit comments
- Edit track number
- Batch processing of multiple MP3 files
- Unicode (UTF-16/UTF-8) tag support
- Interactive menu interface

---

## 👨‍💻 Author

**Abhishek L**

---

## 📄 License

This project is developed for educational purposes and learning binary file handling in C.
