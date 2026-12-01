#include <getopt.h>
#include <stdio.h>

#define HELP_MSG \
    "Frei Shell\n"                                            \
    "Usage: frsh [options] script_path ...\n"                 \
    "       frsh [long_options] [options] script_path ...\n"  \
    "Long params: \n"                                         \
    "   --help\n"                                             \
    "   --version\n"                                          \
    "Home page: <https://github.com/markklimenko120-del/Frei-Shell.git>\n" \
    "Report bugs to: <https://github.com/markklimenko120-del/Frei-Shell/issues>\n"

#define VERSION_MSG \
    "Frei Shell, version 0.1.0-alpha\n"

enum {
    HELP_OPT = 0,
    VERSION_OPT = 1,
};

int 
handle_args(int argc, char *argv[])
{
    int opt;
    static struct option long_options[] = {
        {"help", no_argument, 0, 'h'},
        {"version", no_argument, 0, 'V'}
    };

    while ((opt = getopt_long(argc,argv, "hV", long_options, 0)) != -1)
    {
        switch (opt)
        {
            case 'h':
                printf(HELP_MSG);
                return HELP_OPT;
            
            case 'V':
                printf(VERSION_MSG);
                return VERSION_OPT;
        }
    }
    return -1;
}
