#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "edit.h"

#define HEADER_SIZE 10  // ID3 header size is always 10 bytes
#define FRAME_HEADER 10  // Each frame header is 10 bytes


// Convert 4-byte big-endian array to integer
unsigned int be_to_int(unsigned char b[4])
{
    return (b[0] << 24) | (b[1] << 16) | (b[2] << 8 ) | b[3];
}


// Convert integer to 4-byte big-endian format
void int_to_be(unsigned int value, unsigned char b[4])
{
    b[0] = (value >> 24) & 0xFF; 
    b[1] = (value >> 16) & 0xFF;
    b[2] = (value >> 8)  & 0xFF;
    b[3] = (value)       & 0xFF;
}


// Main function to edit MP3 tags
int edit_mp3_tags(EditInfo *info)
{

    // Open original MP3 file in binary read mode
    FILE *f_org = fopen(info->filename, "rb");
    if (!f_org)
    {
        printf("Cannot open original file\n");
        return 1;
    }

    // Create temporary file to store updated data
    FILE *f_temp = fopen("temp.mp3", "wb");
    if (!f_temp)
    {
        printf("Cannot create temp file\n");
        fclose(f_org);
        return 1;
    }

    unsigned char header[HEADER_SIZE];

    // Read first 10 bytes (ID3 header)
    fread(header, 1, HEADER_SIZE, f_org);

    // Check if file contains ID3 tag
    if (header[0] != 'I' || header[1] != 'D' || header[2] != '3')
    {
        printf("No ID3 tag found.\n");
        fclose(f_org);
        fclose(f_temp);
        return 1;
    }

    // Check version 2.3
    if (header[3] != 3)
    {
        printf("Not ID3v2.3 format.\n");
        fclose(f_org);
        fclose(f_temp);
        return 1;
    }

    // Write header as into temp file
    fwrite(header, 1, HEADER_SIZE, f_temp);

    
    unsigned int tag_size =
        ((header[6] & 0x7F) << 21) | ((header[7] & 0x7F) << 14) | ((header[8] & 0x7F) << 7 ) | (header[9] & 0x7F);


    // Allocate memory to store full tag
    unsigned char *tag = malloc(tag_size);

    // Read entire tag into memory
    fread(tag, 1, tag_size, f_org);

    unsigned int pos = 0;

    // Loop through all frames in tag
    while (pos + FRAME_HEADER <= tag_size)
    {
        unsigned char *frame = tag + pos;

        // Frame ID
        char id[5];
        id[0] = frame[0];
        id[1] = frame[1];
        id[2] = frame[2];
        id[3] = frame[3];
        id[4] = '\0';

        if (id[0] == 0)
            break;

        // Frame size
        unsigned char size_bytes[4] = {
            frame[4], frame[5], frame[6], frame[7]
        };

        unsigned int size = be_to_int(size_bytes);
        unsigned char *data = frame + FRAME_HEADER;

        if (strcmp(id, info->tag_name) == 0)
        {
            // 1. Write ID
            fwrite(id, 1, 4, f_temp);

            // 2. New size = strlen + 1 (for encoding byte)
            unsigned int new_size = strlen(info->new_value) + 1;

            unsigned char new_be[4];
            int_to_be(new_size, new_be);

            fwrite(new_be, 1, 4, f_temp);

            // 3. Copy original flags
            fwrite(frame + 8, 1, 2, f_temp);

            // 4. Encoding byte = 0
            unsigned char enc = 0;
            fwrite(&enc, 1, 1, f_temp);

            // 5. Write new value
            fwrite(info->new_value, 1, strlen(info->new_value), f_temp);
        }
        else
        {
            // Frame not target → copy as-is
            fwrite(frame, 1, FRAME_HEADER + size, f_temp);
        }

        pos += FRAME_HEADER + size;
    }

    // Copy remaining MP3 audio (after ID3 tag)
    int ch;
    while ((ch = fgetc(f_org)) != EOF)
        fputc(ch, f_temp);

    fclose(f_org);
    fclose(f_temp);

    remove(info->filename);
    rename("temp.mp3", info->filename);

    printf("Tag updated successfully!\n");

    return 0;
}
