#ifndef TEXT_TABLE_H
#define TEXT_TABLE_H

// Cuts a line into pieces at each ';'. cells[] points at the pieces and the
// function returns how many there are (at most max_cells).
int text_table_split(char *line, char *cells[], int max_cells);

// Turns every \n written as two characters into a real newline, in place.
void text_table_unescape(char *text);

#endif
