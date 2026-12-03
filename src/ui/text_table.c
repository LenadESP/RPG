#include "text_table.h"

#include <string.h>

//Removes the \r at the end of the line and the byte order mark Excel adds at the start of the file
static char *clean_line(char *line){
    size_t length = strlen(line);

    if(length > 0 && line[length - 1] == '\r'){
        line[length - 1] = '\0';
    }

    if(strncmp(line, "\xEF\xBB\xBF", 3) == 0){
        line += 3;
    }

    return line;
}

char *text_table_next_line(char **position){
    char *line = *position;

    if(line == NULL){
        return NULL;
    }

    char *line_end = strchr(line, '\n');

    if(line_end != NULL){
        *line_end = '\0';
        *position = line_end + 1;
    } else {
        *position = NULL;
    }

    return line;
}

int text_table_read_row(char *line, char *cells[], int max_cells){
    line = clean_line(line);

    if(line[0] == '#' || line[0] == '\0'){
        return 0;
    }

    int count = text_table_split(line, cells, max_cells);

    if(strcmp(cells[0], "key") == 0){
        return 0;
    }

    return count;
}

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
