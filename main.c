/*
Name        : Abhishek L
Date        : 23/03/2026
Description : MP3 Tag Reader is a software application that reads and displays ID3 tag information from MP3 files.

              validate() -> Validates all command line arguments provided by the user.

              view() -> Displays MP3 tag details such as song name, artist, album, year, composer, genre, and comments.

              edit() -> Modifies MP3 tag details including song name, artist, album, year, composer, genre, and comments.

              frame_mode() -> Returns the appropriate frame header based on the given command line argument.
              
Sample input : ./a.out -v song.mp3
               ./a.out -e -t Newname song.mp3
Sample output: Mp3 Tag Reader & Editor :
               -------------------------

               TITLE         : Sunny Sunny - Yo Yo Honey Singh - [SongsPk.CC]
               ALBUM         : Yaariyan
               YEAR          : 2026
               CONTENT TYPE  : Bollywood Music - [SongsPk.CC]
               ARTIST NAME   : Yo Yo Honey Singh - [SongsPk.CC]
               COMPOSER      : English Loaded [SongsPk.CC]
              */

#include <stdio.h>
#include <string.h>
#include "view.h"
#include "edit.h"

// Function to check whether given file is .mp3 or not
int is_mp3_file(const char *filename)
{
    int len = strlen(filename);
    
    // File name must be at least "a.mp3" (5 characters)
    if (len < 5) 
    return 0;

    // Check last 4 characters are ".mp3"
    return (
        filename[len-4] == '.' &&
        filename[len-3] == 'm' &&
        filename[len-2] == 'p' &&
        filename[len-1] == '3'
    );
}


// Function to print usage instructions
void print_usage()
{
    printf("Usage:\n");
    printf("View Tags : ./a.out -v file.mp3\n"); // Command to view tags
    printf("Edit Tags : ./a.out -e <tag option> <new value> <file.mp3>\n"); // Command to edit tags
    printf("\nTag Options:\n");

    // Different tag options and corresponding frame IDs
    printf(" -t  Title (TIT2)\n");
    printf(" -A  Album (TALB)\n");
    printf(" -a  Artist (TPE2)\n");
    printf(" -y  Year (TYER)\n");
    printf(" -g  Genre (TCON)\n");
    printf(" -c  Composer (TCOM)\n");
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        print_usage();
        return 1;
    }

    // View mode
    if (strcmp(argv[1], "-v") == 0)
    {
        view_tags(argv[2]);
        return 0;
    }

    // Edit mode
    if (strcmp(argv[1], "-e") == 0)
    {
        if (argc != 5)
        {
            print_usage();
            return 1;
        }

        EditInfo info; // Structure to store edit details

        if (strcmp(argv[2], "-t") == 0) strcpy(info.tag_name, "TIT2");
        else if (strcmp(argv[2], "-A") == 0) strcpy(info.tag_name, "TALB");
        else if (strcmp(argv[2], "-a") == 0) strcpy(info.tag_name, "TPE2");
        else if (strcmp(argv[2], "-y") == 0) strcpy(info.tag_name, "TYER");
        else if (strcmp(argv[2], "-g") == 0) strcpy(info.tag_name, "TCON");
        else if (strcmp(argv[2], "-c") == 0) strcpy(info.tag_name, "TCOM");
        else
        {
            printf("Invalid tag option.\n");
            return 1;
        }

        strcpy(info.new_value, argv[3]);
        strcpy(info.filename, argv[4]);

        edit_mp3_tags(&info);

        return 0;
    }

    print_usage();
    return 1;
}
