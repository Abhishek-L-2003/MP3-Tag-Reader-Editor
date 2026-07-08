#ifndef EDIT_H
#define EDIT_H

typedef struct EditInfo
{
    char tag_name[5];     // Frame ID (TIT2, TALB, TPE2...)
    char new_value[200];  // New string
    char filename[200];   // Original file
} EditInfo;

int edit_mp3_tags(EditInfo *info);

#endif
