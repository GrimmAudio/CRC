#if 0
#!/bin/bash

gcc -O2 -g -std=c++11 -Wall -Werror -Wno-write-strings -Wno-unused-function "$0" -o crc-generator
exit 0

#endif

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

#include "../src/grimm_glue.h"
#include "../src/grimm_crc.h"

#include "../src/grimm_crc.cpp"

struct Buffer
{
    umm   size;
    void *data;
};

func Buffer read_entire_file(char *filename)
{
    Buffer result = {};
    FILE *file = fopen(filename, "rb");
    if (file)
    {
        umm size = 0;
        fseek(file, 0, SEEK_END);
        size = ftell(file);
        fseek(file, 0, SEEK_SET);

        result.data = malloc(size);
        if (result.data) {
            result.size = fread(result.data, 1, size, file);
        }

        fclose(file);
    }

    return result;
}

func void print_usage(char *progName)
{
    fprintf(stdout, "Usage: %s [options] input\n"
            "    -h/--help                        Print this text\n"
            "    -w/--width number                The CRC width to generate, valid values 8, 16, 32 or 64\n"
            "    -s/--spec flags intial poly xor  Custom specification, see the src for the meaning of the params\n"
            "    input                            The input file to use or '-' to read from stdin\n", progName);
}

func void error(char *format, ...)
{
    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);

    exit(1);
}

int main(int argc, char **argv)
{
    if (argc > 1)
    {
        u32 width = 0;
        u64 init = 0;
        u64 poly = 0;
        u64 xOut = 0;
        u32 flags = 0;
        char *filename = 0;

        int argCount = argc - 1;
        char **args = argv + 1;
        while (argCount > 0)
        {
            char *arg = *args++;
            --argCount;
            u32 argLen = strlen(arg);
            if ((strncmp(arg, "-w", 2) == 0) || (strncmp(arg, "--width", 7) == 0)) {
                if (argCount > 0)
                {
                    --argCount;
                    char *widthArg = *args++;
                    width = atoi(widthArg);
                    if ((width != 8) && (width != 16) && (width != 32) && (width != 64)) {
                        error("Invalid CRC width specified: %s.\n", widthArg);
                    }
                }
                else
                {
                    error("Expected a width specifier to follow -w/--width\n");
                }
            } else if ((strncmp(arg, "-s", 2) == 0) || (strncmp(arg, "--spec", 6) == 0)) {
                if (argCount > 3)
                {
                    argCount -= 4;
                    char *flagArg = *args++;
                    char *initArg = *args++;
                    char *polyArg = *args++;
                    char *xorArg  = *args++;

                    flags = atoi(flagArg);
                    if ((initArg[0] == '0') && ((initArg[1] == 'x') || (initArg[1] == 'X'))) {
                        init = strtoull(initArg + 2, 0, 16);
                    } else {
                        init = strtoull(initArg, 0, 10);
                    }
                    if ((polyArg[0] == '0') && ((polyArg[1] == 'x') || (polyArg[1] == 'X'))) {
                        poly = strtoull(polyArg + 2, 0, 16);
                    } else {
                        poly = strtoull(polyArg, 0, 10);
                    }
                    if ((xorArg[0] == '0') && ((xorArg[1] == 'x') || (xorArg[1] == 'X'))) {
                        xOut  = strtoull(xorArg + 2, 0, 16);
                    } else {
                        xOut  = strtoull(xorArg, 0, 10);
                    }
                }
                else
                {
                    error("Expected 4 spec parameters to follow -s/--spec\n");
                }
            } else if ((strncmp(arg, "-h", 2) == 0) || (strncmp(arg, "--help", 6) == 0)) {
                print_usage(argv[0]);
                return 0;
            } else {
                if (argCount == 0) {
                    if ((argLen == 1) && (arg[0] == '-')) {
                        // NOTE(michiel): Use stdin
                    } else {
                        filename = arg;
                    }
                } else {
                    error("Unknown argument: %s\n", arg);
                }
                break;
            }
        }

        if (width == 0) {
            width = 32;
        }

        Buffer input = {};
        if (filename) {
            input = read_entire_file(filename);
        } else {
            umm blockSize = 4096;
            input.data = malloc(blockSize);
            void *block = input.data;
            umm readSize = fread(block, 1, blockSize, stdin);
            while (readSize == blockSize)
            {
                input.data = realloc(input.data, input.size + blockSize);
                input.size += blockSize;;
                block = (u8 *)input.data + input.size;
                readSize = fread(block, 1, blockSize, stdin);
            }
            input.size += readSize;
        }

        switch (width)
        {
            case 8: {
                Crc8Spec *spec = &gCrc8DvbS2Spec;
                if (poly)
                {
                    spec = (Crc8Spec *)calloc(sizeof(Crc8Spec), 1);
                    spec->flags = flags & (CrcSpecFlag_ReflectData|CrcSpecFlag_ReflectOut);
                    spec->initialValue = init & 0xFF;
                    spec->polynomial = poly & 0xFF;
                    spec->xorOut = xOut & 0xFF;
                }
                u8 crc = crc8(input.size, input.data, spec);
                fprintf(stdout, "CRC8: 0x%02X\n", crc);
            } break;

            case 16: {
                Crc16Spec *spec = &gCrc16RielloSpec;
                if (poly)
                {
                    spec = (Crc16Spec *)calloc(sizeof(Crc16Spec), 1);
                    spec->flags = flags & (CrcSpecFlag_ReflectData|CrcSpecFlag_ReflectOut);
                    spec->initialValue = init & 0xFFFF;
                    spec->polynomial = poly & 0xFFFF;
                    spec->xorOut = xOut & 0xFFFF;
                }
                u16 crc = crc16(input.size, input.data, spec);
                fprintf(stdout, "CRC16: 0x%04X\n", crc);
            } break;

            case 32: {
                Crc32Spec *spec = &gCrc32QSpec;
                if (poly)
                {
                    spec = (Crc32Spec *)calloc(sizeof(Crc32Spec), 1);
                    spec->flags = flags & (CrcSpecFlag_ReflectData|CrcSpecFlag_ReflectOut);
                    spec->initialValue = init & 0xFFFFFFFF;
                    spec->polynomial = poly & 0xFFFFFFFF;
                    spec->xorOut = xOut & 0xFFFFFFFF;
                }
                u32 crc = crc32(input.size, input.data, spec);
                fprintf(stdout, "CRC32: 0x%08X\n", crc);
            } break;

            case 64: {
                Crc64Spec *spec = &gCrc64Ecma182Spec;
                if (poly)
                {
                    spec = (Crc64Spec *)calloc(sizeof(Crc64Spec), 1);
                    spec->flags = flags & (CrcSpecFlag_ReflectData|CrcSpecFlag_ReflectOut);
                    spec->initialValue = init;
                    spec->polynomial = poly;
                    spec->xorOut = xOut;
                }
                u64 crc = crc64(input.size, input.data, spec);
                fprintf(stdout, "CRC64: 0x%016lX\n", crc);
            } break;

            default: { crc_assert(0); } break;
        }
    }
    else
    {
        print_usage(argv[0]);
        return 1;
    }

    return 0;
}

