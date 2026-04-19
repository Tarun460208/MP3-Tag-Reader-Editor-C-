/******************************************************************************
 * Project Name : MP3 Tag Editor
 * Description  : This file contains the main function which controls
 *                view and edit operations of ID3v2 tags in an MP3 file.
 *
 * Features     :
 *   - View MP3 metadata (Title, Artist, Album, Year, Genre, Comment)
 *   - Edit specific ID3v2 frames using command-line options
 *
 * Usage        :
 *   View Mode :
 *     ./mp3tag -v <file.mp3>
 *
 *   Edit Mode :
 *     ./mp3tag -e -t/-a/-A/-y/-m/-c <file.mp3> <new_data>
 *
 * Name         : Tarun Gaurav
 * Date         : 07/02/2026
 * 
 ******************************************************************************/

#include <stdio.h>      // Standard input/output functions
#include <string.h>     // String handling functions
#include "view.h"       // Declarations for viewing MP3 tags
#include "edit.h"       // Declarations for editing MP3 tags

int main(int argc, char *argv[])
{
    // Check for minimum required arguments
    if (argc < 3)
    {
        // Print correct usage instructions
        printf("Usage:\n");
        printf("  %s -v <mp3file>\n", argv[0]);            // View tags
        printf("  %s -t <mp3file> <title>\n", argv[0]);   // Edit title
        printf("  %s -a <mp3file> <artist>\n", argv[0]);  // Edit artist
        printf("  %s -A <mp3file> <album>\n", argv[0]);   // Edit album
        printf("  %s -y <mp3file> <year>\n", argv[0]);    // Edit year
        printf("  %s -g <mp3file> <genre>\n", argv[0]);   // Edit genre
        printf("  %s -c <mp3file> <comment>\n", argv[0]); // Edit comment
        return 1;                                         // Exit on error
    }

    // Handle view option
    if (strcmp(argv[1], "-v") == 0 && argc == 3)
    {
        view_tags(argv[2]);   // Display all ID3v2 tags
        return 0;             // Exit after viewing
    }

    // Editing requires exactly 4 arguments
    if (argc != 4)
    {
        printf("Invalid arguments\n"); // Inform user about incorrect usage
        return 1;
    }

    // Match command-line flag and update corresponding tag
    if      (strcmp(argv[1], "-t") == 0) edit_tag(argv[2], "TIT2", argv[3]); // Update Title
    else if (strcmp(argv[1], "-a") == 0) edit_tag(argv[2], "TPE1", argv[3]); // Update Artist
    else if (strcmp(argv[1], "-A") == 0) edit_tag(argv[2], "TALB", argv[3]); // Update Album
    else if (strcmp(argv[1], "-y") == 0) edit_tag(argv[2], "TYER", argv[3]); // Update Year
    else if (strcmp(argv[1], "-g") == 0) edit_tag(argv[2], "TCON", argv[3]); // Update Genre
    else if (strcmp(argv[1], "-c") == 0) edit_tag(argv[2], "COMM", argv[3]); // Update Comment
    else
        printf("Unknown option\n"); // Handle invalid flag

    return 0; // Normal program termination
}
