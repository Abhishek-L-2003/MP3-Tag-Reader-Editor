The MP3 Tag Reader & Editor is a command-line application developed in C that reads and edits metadata stored in MP3 files using the ID3v2.3 standard. The application provides an easy way to view and modify information such as the song title, album, artist, year, genre, and composer without affecting the audio content of the file.
The project demonstrates concepts of file handling, binary file manipulation, command-line argument processing, memory management, and string handling in C.

Features: 
1. Read MP3 metadata from ID3v2.3 tags.
2. Display song information in a user-friendly format.
3. Edit individual metadata fields.
4. Preserve the original audio data while modifying only tag information.
5. Validate MP3 file format before processing.
6. Support command-line options for viewing and editing.
7. Temporary file creation for safe file updates.
8. Binary file processing using standard C file I/O.

The application supports the following ID3 frames:

  Frame	          Description
  TIT2	          Song Title
  TALB	          Album Name
  TPE1 / TPE2	    Artist
  TYER / TDRC	    Year
  TCON	          Genre
  TCOM	          Composer
