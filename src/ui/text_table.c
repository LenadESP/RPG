#include "text_table.h"

#include <string.h>

int text_table_split(char *line, char *cells[], int max_cells){
    int count = 0;
    char *piece = line;

    while (piece != NULL && count < max_cells) {
        char *semicolon = strchr(piece, ';');

        cells[count] = piece;
        count++;

        if (semicolon == NULL) {
            piece = NULL;
        } else {
            *semicolon = '\0';
            piece = semicolon + 1;
        }
    }

    return count;
}

void text_table_unescape(char *text){
    char *read = text;
    char *write = text;

    while (*read != '\0') {
        if (read[0] == '\\' && read[1] == 'n') {
            *write = '\n';
            read += 2;
        } else {
            *write = *read;
            read++;
        }

        write++;
    }

    *write = '\0';
}
