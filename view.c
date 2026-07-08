#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "view.h"

#define HEADER_SIZE 10
#define FRAME_HEADER 10

// globals to store tags
char g_title[200] = "";
char g_album[200] = "";
char g_year[20]  = "";
char g_genre[100] = "";
char g_artist[200] = "";
char g_composer[200] = "";

// Big endian to little endian 
unsigned int be_to_le(unsigned char b[4])
{
    return (b[0] << 24) |
           (b[1] << 16) |
           (b[2] << 8)  |
            b[3];
}

// Save text (encoding = 0 only)
void save_text(char *dest, unsigned char *data, unsigned int size)
{
    if (size < 1)
    {
        dest[0] = '\0';
        return;
    }

    if (data[0] != 0) 
    {
        dest[0] = '\0';
        return;
    }

    int i;
    for (i = 1; i < size; i++)
        dest[i-1] = data[i];

    dest[size-1] = '\0';
}

void view_tags(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        printf("Cannot open file.\n");
        return;
    }

    unsigned char header[HEADER_SIZE];

    fread(header, 1, HEADER_SIZE, fp);

    // 1st 3 bytes must be ID3
    if (header[0] != 'I' || header[1] != 'D' || header[2] != '3')
    {
        printf("No ID3 tag found.\n");
        fclose(fp);
        return;
    }

    // version 2.3 
    if (header[3] != 3)
    {
        printf("Error: Not ID3v2.3 format.\n");
        fclose(fp);
        return;
    }

    // tag size 
    unsigned int tag_size =
        ((header[6] & 0x7F) << 21) |
        ((header[7] & 0x7F) << 14) |
        ((header[8] & 0x7F) << 7 ) |
         (header[9] & 0x7F);

    unsigned char *tag = malloc(tag_size);
    fread(tag, 1, tag_size, fp);

    unsigned int pos = 0;

    while (pos + FRAME_HEADER < tag_size)
    {
        unsigned char *frame = tag + pos;

        char id[5];
        id[0] = frame[0];
        id[1] = frame[1];
        id[2] = frame[2];
        id[3] = frame[3];
        id[4] = '\0';

        if (id[0] == 0)
            break;

        unsigned char size_bytes[4] = {
            frame[4], frame[5], frame[6], frame[7]
        };

        // frame size in ID3v2.3 = NORMAL big endian
        unsigned int size = be_to_le(size_bytes);

        unsigned char *data = frame + FRAME_HEADER;

        if (strcmp(id, "TIT2") == 0) save_text(g_title, data, size);
        if (strcmp(id, "TALB") == 0) save_text(g_album, data, size);

        
        if (strcmp(id, "TYER") == 0) save_text(g_year, data, size);
        if (strcmp(id, "TDRC") == 0) save_text(g_year, data, size);

        if (strcmp(id, "TCON") == 0) save_text(g_genre, data, size);

        if (strcmp(id, "TPE2") == 0) save_text(g_artist, data, size);
        if (strcmp(id, "TPE1") == 0) save_text(g_artist, data, size);

        if (strcmp(id, "TCOM") == 0) save_text(g_composer, data, size);

        pos += FRAME_HEADER + size;
    }

    printf("\nMp3 Tag Reader & Editor :\n");
    printf("-------------------------\n\n");
    printf("TITLE         : %s\n", g_title);
    printf("ALBUM         : %s\n", g_album);
    printf("YEAR          : %s\n", g_year);
    printf("CONTENT TYPE  : %s\n", g_genre);
    printf("ARTIST NAME   : %s\n", g_artist);
    printf("COMPOSER      : %s\n", g_composer);

    free(tag);
    fclose(fp);
}
