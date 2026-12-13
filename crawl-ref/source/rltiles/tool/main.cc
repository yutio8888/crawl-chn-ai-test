#include <stdio.h>
#include "tile_list_processor.h"

static void _usage(const char *fname)
{
    fprintf(stderr, "Usage: %s [-i] [-c] [-m directory] (tile_list.txt)\n", fname);
}

int main(int argc, char **argv)
{
    const char *manifest = nullptr;
    int arg = 1;
    bool image = false;
    bool code  = false;
    for (; arg < argc; arg++)
    {
        if (argv[arg][0] != '-')
        {
            if (arg == argc - 1)
                break;
            _usage(argv[0]);
            return -1;
        }
        switch (argv[arg][1])
        {
        case 'm':
            if (++arg >= argc || !argv[arg][0])
            {
                _usage(argv[0]);
                return -1;
            }
            manifest = argv[arg];
            break;
        case 'i':
            image = true;
            break;
        case 'c':
            code = true;
            break;
        default:
            _usage(argv[0]);
            return -1;
            break;
        }
    }

    if (arg >= argc)
    {
        _usage(argv[0]);
        return -1;
    }

    if (!image && !code && !manifest)
        image = code = true; // Backwards compatibility.

    tile_list_processor proc;

    if (!proc.process_list(argv[arg]))
    {
        fprintf(stderr, "Error: failed to process '%s' (option: %s)\n", argv[arg],
            (image && code) ? "-i -c" : image ? "-i" : "-c");
        return -2;
    }

    if (!proc.write_data(image, code, manifest))
    {
        fprintf(stderr, "Error: failed to write data for '%s'\n", argv[arg]);
        return -3;
    }

    return 0;
}
