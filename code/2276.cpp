#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cctype>

// mov code for Hello World
const char* mov_code =
"O<72\n"
"O<101\n"
"O<108\n"
"O<108\n"
"O<111\n"
"O<32\n"
"O<87\n"
"O<111\n"
"O<114\n"
"O<108\n"
"O<100\n"
"O<33\n"
"Z<1\n";

// mov interpreter
int main() {
    unsigned char reg[26] = {0};
    unsigned char mem[512] = {0};

    // Parse and execute mov code line by line in a loop
    while (true) {
        const char* p = mov_code;
        while (*p) {
            // Skip empty lines and comments
            if (*p == '\n' || *p == '\r' || *p == ' ' || *p == '\t') {
                p++;
                continue;
            }
            if (*p == '#') {
                while (*p && *p != '\n') p++;
                if (*p == '\n') p++;
                continue;
            }

            // Parse instruction: dst<src
            unsigned char dst_reg = 255;
            unsigned char src_val = 0;
            unsigned char src_imm = 0;
            int is_src_imm = 0;

            // Parse destination
            if (*p >= 'A' && *p <= 'Z') {
                dst_reg = *p - 'A';
                p++;
            } else {
                p++;
                continue;
            }

            // Skip '<'
            if (*p != '<') {
                p++;
                continue;
            }
            p++;

            // Parse source
            if (*p >= '0' && *p <= '9') {
                is_src_imm = 1;
                src_imm = 0;
                while (*p >= '0' && *p <= '9') {
                    src_imm = src_imm * 10 + (*p - '0');
                    p++;
                }
            } else if (*p >= 'A' && *p <= 'Z') {
                src_val = *p - 'A';
                p++;
            }

            // Get source value
            unsigned char val;
            if (is_src_imm) {
                val = src_imm;
            } else {
                val = reg[src_val];
            }

            // Execute instruction
            if (dst_reg == 'O' - 'A') {
                putchar(val);
            } else if (dst_reg == 'Z' - 'A') {
                if (val != 0) {
                    return 0;
                }
            } else {
                reg[dst_reg] = val;
            }

            // Skip to next line
            while (*p && *p != '\n') p++;
            if (*p == '\n') p++;
        }
    }

    return 0;
}
