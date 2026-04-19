
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "edit.h"

void edit_tag(const char *filename, const char *tag, const char *value)
{
    FILE *fp = fopen(filename, "r+b");          // Open MP3 file
    if (!fp)
    {
        perror("File");
        return;
    }

    char id3[3];
    fread(id3, 1, 3, fp);                        // Read ID3 identifier

    if (!(id3[0]=='I' && id3[1]=='D' && id3[2]=='3'))
    {
        printf("Invalid ID3v2 MP3 file\n");
        fclose(fp);
        return;
    }

    fseek(fp, 10, SEEK_SET);                     // Skip ID3 header

    for (int i = 0; i < 6; i++)
    {
        char id[5] = {0};
        char size[4], flags[2];
        long pos = ftell(fp);                    // Save frame start

        fread(id, 1, 4, fp);                     // Read frame ID
        fread(size, 1, 4, fp);                   // Read frame size
        fread(flags, 1, 2, fp);                  // Read frame flags

        int frame_size =
            (size[0]<<24)|(size[1]<<16)|(size[2]<<8)|size[3];

        if (strcmp(id, tag) == 0)                // If tag matches
        {
            if ((int)strlen(value) >= frame_size)
            {
                printf("New value too large for frame\n");
                fclose(fp);
                return;
            }

            fseek(fp, pos + 10, SEEK_SET);       // Move to frame data
            fputc(0x00, fp);                     // Write encoding byte

            fwrite(value, 1, strlen(value), fp); // Write new tag value

            int remaining = frame_size - (strlen(value) + 1);

            for (int j = 0; j < remaining; j++)  // Clear leftover bytes
            {
                fputc(0x00, fp);
            }

            printf("Updated %s successfully\n", tag);
            fclose(fp);
            return;
        }

        fseek(fp, frame_size, SEEK_CUR);         // Skip frame data
    }

    printf("Tag not found\n");
    fclose(fp);
}
