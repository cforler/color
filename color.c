#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>


// Colors
#define BLACK "\e[30m"
#define RED "\e[31m"
#define GREEN "\e[32m"
#define YELLOW "\e[33m"
#define BLUE "\e[34m"
#define PINK "\e[35m"
#define CYAN "\e[36m"
#define WHITE "\e[37m"
#define NORMAL "\e[0;39m"

// Bold
#define BBLACK "\e[1;30m"
#define BRED "\e[1;31m"
#define BGREEN "\e[1;32m"
#define BYELLOW "\e[1;33m"
#define BBLUE "\e[1;34m"
#define BPINK "\e[1;35m"
#define BCYAN "\e[1;16m"
#define BWHITE "\e[1;76m"


// High Intensity
#define HIBLACK "\e[0;90m"
#define HIRED "\e[0;91m"
#define HIGREEN "\e[0;92m"
#define HIYELLOW "\e[0;93m"
#define HIBLUE "\e[0;94m"
#define HIPINK "\e[0;95m"
#define HICYAN "\e[0;96m"
#define HIWHITE "\e[0;97m"

// Bold High Intensity
#define BHIBLACK "\e[1;90m"
#define BHIRED "\e[1;91m"
#define BHIGREEN "\e[1;92m"
#define BHIYELLOW "\e[1;93m"
#define BHIBLUE "\e[1;94m"
#define BHIPINK "\e[1;95m"
#define BHICYAN "\e[1;96m"
#define BHIWHITE "\e[1;97m"

// Reset
#define RESET "\e[0m"
#define RESET_COLOR "\e[0m"

#define NBLACK  0
#define NRED    1
#define NGREEN  2
#define NYELLOW 3
#define NBLUE   4
#define NPINK   5
#define NCYAN   6
#define NWHITE  7


#define DEFAULT     0
#define BOLD        1
#define INTENSE     2
#define BOLDINTENSE 3

#define BUF_LEN 4000

static const char *COLOR[8] = { BLACK, RED, GREEN, YELLOW, BLUE, PINK, CYAN, WHITE };
static const char *BOLD_COLOR[8] = { BBLACK, BRED, BGREEN, BYELLOW, BBLUE, BPINK, BCYAN, BWHITE};
static const char *INTENSE_COLOR[8] = { HIBLACK, HIRED, HIGREEN, HIYELLOW, HIBLUE, HIPINK, HICYAN, HIWHITE};
static const char *BOLDINTENSE_COLOR[8] = { BHIBLACK, BHIRED, BHIGREEN, BHIYELLOW, BHIBLUE, BHIPINK, BHICYAN, BHIWHITE};

void usage() {
    fputs("usage:color [-b] [-i] <color>\n", stderr);
    fputs("color :=   black|red|green|yellow|blue|pink|cyan|white|reset\n", stderr);
    exit(1);
}


const char *__get_colorcode(int i, int flags) {
    switch(flags) {
    case DEFAULT:
        return COLOR[i];
    case BOLD:
        return BOLD_COLOR[i];
    case INTENSE:
        return INTENSE_COLOR[i];
    default:
        return BOLDINTENSE_COLOR[i];
    }
}

const char *get_colorcode(const char *col, int flags) {
    if(!strcmp(col, "reset"))  return RESET;
    if(!strcmp(col, "black"))  return __get_colorcode(NBLACK, flags);
    if(!strcmp(col, "red"))    return __get_colorcode(NRED, flags);
    if(!strcmp(col, "green"))  return __get_colorcode(NGREEN, flags);
    if(!strcmp(col, "yellow")) return __get_colorcode(NYELLOW, flags);
    if(!strcmp(col, "blue"))   return __get_colorcode(NBLUE, flags);
    if(!strcmp(col, "pink"))   return __get_colorcode(NPINK, flags);
    if(!strcmp(col, "cyan"))   return __get_colorcode(NCYAN, flags);
    if(!strcmp(col, "white"))  return __get_colorcode(NWHITE, flags);
    return NULL;
}

char *parse_args(int args, char **argv, int *flags) {
    char *color = NULL;

    for(int i=1; i<args; i++) {
        if(argv[i][0]=='-') {
            register size_t n = strlen(argv[i]);
            for(size_t j=1; j<n; j++) {
                switch(argv[i][j]) {
                case 'b' :
                    *flags |= BOLD;
                    break;
                case 'i' :
                    *flags |= INTENSE;
                    break;
                default:
                    usage();
                }
            }
        } else {
            if(!color) color = argv[i];
            else usage();
        }
    }
    return color;
}

void colormode(const char *colorcode) {
    char buf[BUF_LEN];
    bool tty = isatty(STDOUT_FILENO);
    if(tty) {
        register size_t s = strlen(colorcode);
        register ssize_t w =  write(STDOUT_FILENO, colorcode, s);
        if(w != (ssize_t) s)
            fputs("error: failed to write color code to stdout\n", stderr);
    }

    while(true) {
        register ssize_t r = read(STDIN_FILENO, buf, BUF_LEN);
        if(r<1) break;
        register ssize_t w =  write(STDOUT_FILENO, buf, r);
        if(w!=r) fputs("error: failed to write input to stdout\n", stderr);

        if(tty) {
            register size_t s = strlen(NORMAL);
            register ssize_t w =  write(STDOUT_FILENO, NORMAL, s);
            if(w != (ssize_t) s) fputs("error: failed to write reset color code to stdout\n", stderr);
        }
    }
}

int main (int args, char *argv[]) {
    if(args < 2  || args > 4) usage();
    int flags = 0;
    char *color = parse_args(args, argv, &flags);
    const char *colorcode = get_colorcode(color, flags);
    if(!colorcode) usage();
    colormode(colorcode);
}
