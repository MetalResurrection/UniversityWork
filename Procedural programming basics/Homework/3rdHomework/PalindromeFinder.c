#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_FILENAME_LEN 256

typedef struct {
    char *buf;
    size_t len;
    size_t cap;
} DynamicBuffer;

typedef void (*ChunkHandler)(const char *chunk, size_t chunk_len, void *ctx);
typedef void (*StreamEndHandler)(void *ctx);

typedef struct {
    DynamicBuffer word;
    FILE *out;
} PalindromeCtx;

// Pointer avoids copying the whole string and blocks edits
int is_palindrome(const char *str, size_t start, size_t end) {
    while (start < end) {
        if (str[start] != str[end]) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}

// Pointer lets us modify the original string in place
void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// Reusable dynamic buffer helper
int dynbuf_append_char(DynamicBuffer *db, char ch) {
    if (db->len + 1 >= db->cap) {
        size_t new_cap = (db->cap == 0) ? 64 : db->cap * 2;
        char *grown = realloc(db->buf, new_cap);
        if (grown == NULL) {
            return 0;
        }
        db->buf = grown;
        db->cap = new_cap;
    }
    db->buf[db->len++] = ch;
    db->buf[db->len] = '\0';
    return 1;
}

void dynbuf_clear(DynamicBuffer *db) {
    db->len = 0;
    if (db->buf != NULL) {
        db->buf[0] = '\0';
    }
}

void dynbuf_free(DynamicBuffer *db) {
    free(db->buf);
    db->buf = NULL;
    db->len = 0;
    db->cap = 0;
}

// Reusable chunked file reader: reads at most BUFFER_SIZE bytes per step
int read_file_in_chunks(FILE *in_file, size_t chunk_size,
                        ChunkHandler on_chunk, StreamEndHandler on_end,
                        void *ctx) {
    if (in_file == NULL || chunk_size == 0 || on_chunk == NULL) {
        return 0;
    }

    char *buffer = malloc(chunk_size);
    if (buffer == NULL) {
        return 0;
    }

    size_t bytes_read = 0;
    while ((bytes_read = fread(buffer, 1, chunk_size, in_file)) > 0) {
        on_chunk(buffer, bytes_read, ctx);
    }

    int read_error = ferror(in_file);
    free(buffer);

    if (read_error) {
        return 0;
    }

    if (on_end != NULL) {
        on_end(ctx);
    }
    return 1;
}

static void flush_word_if_palindrome(PalindromeCtx *pctx) {
    if (pctx->word.len > 0 && is_palindrome(pctx->word.buf, 0, pctx->word.len - 1)) {
        fwrite(pctx->word.buf, 1, pctx->word.len, pctx->out);
        fwrite("\n", 1, 1, pctx->out);
    }
    dynbuf_clear(&pctx->word);
}

static void process_palindrome_chunk(const char *chunk, size_t chunk_len, void *ctx) {
    PalindromeCtx *pctx = (PalindromeCtx *)ctx;
    for (size_t i = 0; i < chunk_len; i++) {
        char ch = chunk[i];
        // Matches original space-delimited word behavior while handling line breaks
        if (ch == ' ' || ch == '\n' || ch == '\r') {
            flush_word_if_palindrome(pctx);
        } else {
            if (!dynbuf_append_char(&pctx->word, ch)) {
                return;
            }
        }
    }
}

static void finish_palindrome_stream(void *ctx) {
    PalindromeCtx *pctx = (PalindromeCtx *)ctx;
    flush_word_if_palindrome(pctx);
}

// Prompts repeatedly until a valid input file can be opened
static FILE *prompt_until_input_opens(char *filename_out, size_t filename_cap) {
    while (1) {
        printf("Please enter the file to be the input: \n");
        if (fgets(filename_out, (int)filename_cap, stdin) == NULL) {
            return NULL;
        }
        trim_newline(filename_out);

        FILE *in_file = fopen(filename_out, "r");
        if (in_file != NULL) {
            return in_file;
        }
        printf("Error. The file provided %s, doesn't exist/can't be opened.\n", filename_out);
    }
}

// Resolves input and output streams according to CLI arguments
static int open_streams(int argc, char *argv[],
                        FILE **in_file, FILE **out_file,
                        const char **output_label) {
    char input_filename[MAX_FILENAME_LEN];
    *in_file = NULL;
    *out_file = stdout;
    *output_label = NULL;

    if (argc <= 1) {
        // c) No input file provided -> ask manually until opened; no output file -> stdout
        *in_file = prompt_until_input_opens(input_filename, sizeof(input_filename));
        return (*in_file != NULL) ? 0 : 1;
    }

    // a) & d) Input file provided on CLI -> do not prompt user if it fails to open
    *in_file = fopen(argv[1], "r");
    if (*in_file == NULL) {
        printf("Error. The file provided %s, doesn't exist/can't be opened.\n", argv[1]);
        return 1;
    }

    if (argc >= 3) {
        // a) Both files provided -> write to output file and finish without extra prompts
        *out_file = fopen(argv[2], "w");
        if (*out_file == NULL) {
            printf("Error. File by the name %s is not possible to create.\n", argv[2]);
            fclose(*in_file);
            *in_file = NULL;
            return 1;
        }
        *output_label = argv[2];
    }
    // b) Input provided without output file -> *out_file remains stdout

    return 0;
}

int main(int argc, char *argv[]) {


    FILE *in_file = NULL;
    FILE *out_file = stdout;
    const char *output_label = NULL;

    if (open_streams(argc, argv, &in_file, &out_file, &output_label) != 0) {
        return 1;
    }

    PalindromeCtx ctx = {{NULL, 0, 0}, out_file};
    int ok = read_file_in_chunks(in_file, BUFFER_SIZE,
                                 process_palindrome_chunk,
                                 finish_palindrome_stream,
                                 &ctx);

    dynbuf_free(&ctx.word);
    fclose(in_file);
    if (out_file != stdout) {
        fclose(out_file);
    }

    if (!ok) {
        printf("Error while reading or processing the input file.\n");
        return 1;
    }

    if (output_label != NULL) {
        printf("Code executed normally, the results are in the file name '%s'.\n", output_label);
    }

    return 0;
}
