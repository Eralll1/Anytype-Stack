#include "mylib.h"
#include <math.h>
#include <sys/stat.h>
#include <time.h>

int myrand(int min, int max){
    return rand() % (max - min + 1) + min;
}

// NOTE: strtod
unsigned char is_double(const char* text, size_t symbs){
    size_t index = 0;

    while (text[index] != '\0' && index < symbs){
        if (text[index] != '-' && text[index] != '+' && text[index] != '.' && (text[index] > '9' || text[index] < '0')){
            return 0;
        }
        index++;
    }

    return 1;
}

int double_cmp(double a, double b){
    double diff = a-b;
    
    if(fabs(diff) <= 1e-12 * fmax(1, fmax(fabs(a), fabs(b))))
        return 0;
    
    return (diff < 0) ? -1 : 1;
}

unsigned char is_all_lower(const char* text, size_t symbs){
    size_t index = 0;

    while (text[index] != '\0' && index < symbs){
        if (text[index] < 'a' || text[index] > 'z'){
            return 0;
        }
        index++;
    }

    return 1;
}

size_t ceil_to_power_of_two(size_t size){
    size_t res = 1;
    while (res <= size){
        res <<= 1;
    }
    return res;
}

void* safe_calloc(size_t nmemb, size_t size){
    void* res = calloc(nmemb, size);
    if (res == NULL){
        fprintf(stderr, "Calloc failed, aborting\n");
        abort();
    }
    return res;
}

void print_bin(FILE* output, unsigned int x) {
    for (int i = (int)(sizeof x * CHAR_BIT) - 1; i >= 0; i--)
        fprintf(output, "%c", (x >> i) & 1u ? '1' : '0');
}

int atoi_int(char* start){
    int res = 0;
    while (start[0] >= '0' && start[0] <= '9'){
        res = res*10 + start[0] - '0';
        start++;
    }
    return res;
}


char* read_file(const char* filename){ // TODO move to onegin

    struct stat st = {}; 
    stat(filename, &st);
    size_t text_length = (size_t)st.st_size;
    if(st.st_size < 0) return NULL;

    char* text_full = calloc(text_length + 1, sizeof(char));
    if(text_full == NULL) return NULL;

    FILE* opened_file = fopen(filename, "r");
    if(opened_file == NULL) return NULL;

    size_t real_size = fread(
        text_full,
        sizeof(char),
        text_length,
        opened_file
    );
    if(real_size == 0) return NULL;
    fclose(opened_file);

    if (real_size != text_length){
        printf("Fucking Windows user. Go fuck yourself\n");
        text_full = realloc(text_full, real_size+1);
    }

    text_full[real_size] = '\0';

    return text_full;
}

ssize_t lfind (char* str, char symb) {
    ssize_t ind = 0;
    while (str[ind] != symb && str[ind] != '\0'){
        ind++;
    }
    if (str[ind] != symb) {
        return -1;
    } else {
        return ind;
    }
}

int is_letter (char symb) {
    if (('A' <= symb && symb <= 'Z') || ('a' <= symb && symb <= 'z'))
        return 1;
    return 0;
}

int is_number (char symb) {
    if ('0' <= symb && symb <= '9')
        return 1;
    return 0;
}

int is_all_numbers (char* str, char stop) {
    size_t ind = 0;
    while (str[ind] != '\0' && str[ind] != stop) {
        if (str[ind] < '0' || str[ind] > '9'){
            return 0;
        }
        ind++;
    }
    return 1;
}

int is_good(char letter){
    return (letter == '\0') || ('z' >= letter && letter >= 'a') || ('Z' >= letter && letter >= 'A');
}

size_t count_symb(char* str, char symb) {
    size_t amount = 0;
    for (size_t ind = 0; str[ind] != '\0'; ind++)
        if (str[ind] == symb)
            amount++;
    return amount;
}

void repl_symb(char* str, size_t length, char old, char new_) {
    for (size_t ind = 0; ind < length; ind++)
        if(str[ind] == old)
            str[ind] = new_;
}

int is_all(char* str, char symb){
    size_t ind = 0;
    while (str[ind] != '\0') {
        if (str[ind] != symb){
            return 0;
        }
        ind++;
    }
    return 1;
}

void fill_timestamp(char buffer[TIMESTAMPSIZE]){
    time_t rawtime;
    time(&rawtime);
    struct tm* timeinfo = localtime(&rawtime); 
    strftime(buffer, TIMESTAMPSIZE, TIMESTAMPFORMAT, timeinfo);
}