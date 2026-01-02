#pragma once

#define ADISH_PROMPT "adish$ "
#define ADISH_TOKEN_BUFFER_SIZE 64
#define ADISH_TOKEN_DELIM " "

void adish_loop();
char* adish_read_line();
char** adish_split_line(char* line);
int adish_launch(char** args);
int adish_execute(char** args);