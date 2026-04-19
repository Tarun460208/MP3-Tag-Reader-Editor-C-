#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include "view.h"       

// Function to check whether the file contains a valid ID3v2 header
static int is_valid_id3(FILE *fp)
{
    char id[3];                         // Buffer to store ID3 identifier
    fread(id, 1, 3, fp);                // Read first 3 bytes of the file
    return (id[0]=='I' &&               // Check for 'I'
            id[1]=='D' &&               // Check for 'D'
            id[2]=='3');                // Check for '3'
}

// Function to display ID3v2 tags from the MP3 file
void view_tags(const char *filename)
{
    FILE *fp = fopen(filename, "rb");   // Open MP3 file in read-binary mode
    if (!fp)
    {
        perror("File");                 // Print file open error
        return;
    }

    // Validate whether the file has ID3v2 header
    if (!is_valid_id3(fp))
    {
        printf("Invalid ID3v2 MP3 file\n"); // Inform user about invalid file
        fclose(fp);                          // Close the file
        return;
    }

    fseek(fp, 10, SEEK_SET);             // Skip 10-byte ID3v2 header
    printf("ID3v2 Tags:\n");              // Display heading

    // Loop to read first 6 ID3v2 frames
    for (int i = 0; i < 6; i++)
    {
        char id[5] = {0};                // Buffer to store frame ID
        char size[4], flags[2];          // Buffers for frame size and flags

        fread(id, 1, 4, fp);             // Read frame ID (4 bytes)
        fread(size, 1, 4, fp);           // Read frame size (4 bytes)
        fread(flags, 1, 2, fp);          // Read frame flags (2 bytes)

        // Convert frame size from bytes to integer
        int frame_size =
            (size[0]<<24) |
            (size[1]<<16) |
            (size[2]<<8)  |
             size[3];

        char *data = malloc(frame_size + 1); // Allocate memory for frame data
        fread(data, 1, frame_size, fp);      // Read frame data
        data[frame_size] = '\0';              // Null-terminate string

        printf("%s : %s\n", id, data + 1);   // Print tag value (skip encoding byte)
        free(data);                            // Free allocated memory
    }

    fclose(fp);                               // Close MP3 file
}
