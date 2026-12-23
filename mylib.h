#pragma once


#include <assert.h>
#include  <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <limits.h>


#define max(a,b) (((a) > (b)) ? (a) : (b))
#define min(a,b) (((a) < (b)) ? (a) : (b))

#define STATE_CASE(x) case x: return #x;

#define TIMESTAMPFORMAT "%Y-%m-%d_%H:%M:%S"
//                       2026-11-17_09:46:28 \0
//                      4+1+2+1+2+1+2+1+2+1+2+1
#define TIMESTAMPSIZE 20



size_t      count_symb            (char* str, char symb);
void        repl_symb             (char* str, size_t length, char old, char new_);
int         is_all                (char* str, char symb);
ssize_t     lfind                 (char* str, char symb);


int         is_letter             (char symb);
int         is_number             (char symb);
int         is_good               (char symb);


unsigned char is_double(const char* text, size_t symbs);
unsigned char is_all_lower(const char* text, size_t symbs);
int         is_all_numbers        (char* str, char stop);



int         double_cmp            (double a, double b);

int         myrand                (int min, int max);
size_t      ceil_to_power_of_two  (size_t size);
int         atoi_int              (char* start);


void        print_bin             (FILE* output, unsigned int x);
char*       read_file             (const char* filename);


void*       safe_calloc           (size_t nmemb, size_t size);
void        fill_timestamp        (char buffer[TIMESTAMPSIZE]);
