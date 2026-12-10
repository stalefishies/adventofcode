#ifndef INPUTS_HGUARD
#define INPUTS_HGUARD

#include "common.h"

typedef struct Input {
    String file;

    s64 line_count;
    s64 line_width;

    s64 block_count;
    s64 block_length;
} Input;

EXPORT String readInputFile(int day);
EXPORT Input setInput(String input);

#endif /* INPUTS_HGUARD */

#ifdef  AOC_IMPLEMENTATION
#ifndef INPUTS_IMPLEMENTED
#define INPUTS_IMPLEMENTED

#include <stdio.h>
#include "memory.h"

String readInputFile(int day) {
    char filename[22] = "../input/XX.txt";
    filename[ 9] = '0' + (day / 10) % 10;
    filename[10] = '0' + (day     ) % 10;

    String file = { 0, NULL };
    FILE *handle = fopen(filename, "rb");

    if (handle) {
        fseek(handle, 0, SEEK_END);
        file.size = ftell(handle);
        fseek(handle, 0, SEEK_SET);
        if (!file.size) { error("Could not get file length"); }

        file.data = alloc(u8, file.size);
        size_t read = fread(file.data, file.size, 1, handle);
        if (read != 1) { error("Could not read file data"); }
    }

    return file;
}

Input setInput(String file) {
    Input input = {};
    input.file = file;

    for (s64 i = 0, cur_length = 0; i < file.size;) {
        s64 cur_width = 0;
        while (i < file.size && file.data[i] != '\n') {
            if (file.data[i] == '\r' && i + 1 < file.size && file.data[i + 1] == '\n') { break; }

            ++cur_width;
            if (cur_width > input.line_width) { input.line_width = cur_width; }

            ++i;
        }

        ++input.line_count;
        ++cur_length;

        s64 newline_count = 0;
        while (i < file.size && (file.data[i] == '\r' || file.data[i] == '\n')) {
            if (file.data[i] == '\n') { ++newline_count; }

            ++i;
        }

        if (cur_length > input.block_length) { input.block_length = cur_length; }

        if (newline_count > 1) {
            cur_length = 0;
            ++input.block_count;
        }
    }

    return input;
}

#endif /* INPUTS_IMPLEMENTED */
#endif /* AOC_IMPLEMENTATION */
