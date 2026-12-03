#ifndef TEXT_TABLE_H
#define TEXT_TABLE_H

// Gives the next line of a text, cut at its '\n', and moves position past it.
// Returns NULL when there are no more lines.
char *text_table_next_line(char **position);

// Reads one line of a text table (key;es;en;eu). cells[] points at the pieces
// and the function returns how many there are (at most max_cells). It returns
// 0 for lines with nothing to read: empty lines, # comments and the header.
int text_table_read_row(char *line, char *cells[], int max_cells);

// Cuts a line into pieces at each ';'. cells[] points at the pieces and the
// function returns how many there are (at most max_cells).
int text_table_split(char *line, char *cells[], int max_cells);

// Turns every \n written as two characters into a real newline, in place.
void text_table_unescape(char *text);

#endif
