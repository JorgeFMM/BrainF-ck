#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <stdint.h>

#define PAGE_SIZE 8

int main() {
    uint8_t *mem = mmap(NULL, PAGE_SIZE, PROT_READ | PROT_WRITE,
                     MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    

    if (mem == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }

    FILE *fptr = fopen("tests/test1.bf", "r");
    int ch;
    fpos_t bookmark;

    if (fptr == NULL) {
        printf("fopen failed");
        return 1;
    }

    while ((ch = fgetc(fptr)) != EOF) {
        switch (ch) {
        case '+':
            (*mem)++;
            break;
        
        case '-':
            (*mem)--;
            break;

        case '>':
            *mem++;
            break;

        case '<':
            *mem--;
            break;

        case ',':
            *mem = getchar();
            getchar();  // consume new line character
            break;

        case '.':
            printf("%d\n", *mem);
            break;

        case '[':
            if ((*mem) != 0) {
                fgetpos(fptr, &bookmark);
            }
            else {
                int c;
                while ((c = fgetc(fptr)) != ']') {}
            }
            break;

        case ']':
            if ((*mem) != 0) {
                fsetpos(fptr, &bookmark);
            }
            break;
        
        default:
            break;
        }
    }

    for (int i = 0; i < PAGE_SIZE; i++) {
        printf("%d ", mem[i]);
    }

    printf("\n");

    fclose(fptr);

    // Cleanup
    munmap(mem, sizeof(PAGE_SIZE));

    return 0;
}