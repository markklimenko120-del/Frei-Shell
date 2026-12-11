#include <stdio.h>
#include <getopt.h>
#include <unistd.h>
#include <stdlib.h>
#include "handle_args.h"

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
    "Frei Shell, version 0.1.1\n"



args_res *
handle_args(int argc, char *argv[])
{
    int opt;
    args_res *ret = malloc(sizeof(args_res));
    static struct option long_options[] = {
        {"help", no_argument, 0, 'h'},
        {"version", no_argument, 0, 'V'}
    }; 

    while ((opt = getopt_long(argc, argv, "hVc:", long_options, 0)) != -1)
    {
        switch (opt) 
        {
            case 'h':
                write(STDIN_FILENO, HELP_MSG, sizeof(HELP_MSG));
                ret->mask |= HELP_OPT;
                return ret;
            case 'V':
                write(STDIN_FILENO, VERSION_MSG, sizeof(VERSION_MSG));
                ret->mask |= VERSION_OPT;
                return ret;
            case 'c':
                ret->mask |= SCRIPT_OPT;
                ret->script = (string)optarg;
                break;
            default:
                ret->mask |= UNKNOW_OPT;
                break;
        }
    }
    if (ret->script == NULL) ret->script = (string)argv[optind];
    return ret;
}