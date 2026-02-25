#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

char debug_mode = 0;
char display_mode = 0;
char file_name[128];
int unit_size = 1;
unsigned char mem_buf[10000];
size_t mem_count = 0;

struct fun_desc {
    char *name;
    void (*fun)();
};

void toggle_debug_mode();
void set_file_name();
void set_unit_size();
void load_into_memory();
void toggle_display_mode();
void memory_display();
void save_into_file();
void memory_modify();
void quit_program();
void stub_func();

struct fun_desc menu[] = { 
    { "Toggle Debug Mode", toggle_debug_mode }, 
    { "Set File Name", set_file_name }, 
    { "Set Unit Size", set_unit_size },
    { "Load Into Memory", load_into_memory },
    { "Toggle Display Mode", toggle_display_mode },
    { "Memory Display", memory_display },
    { "Save Into File", save_into_file },
    { "Memory Modify", memory_modify },
    { "Quit", quit_program }, 
    { NULL, NULL } 
};

void toggle_debug_mode() {
    if (debug_mode) {
        debug_mode = 0;
        fprintf(stderr, "Debug flag now off\n");
    } else {
        debug_mode = 1;
        fprintf(stderr, "Debug flag now on\n");
    }
}

void set_file_name() {
    printf("Enter file name: ");
    fgets(file_name, sizeof(file_name), stdin);
    
    size_t len = strlen(file_name);
    if (len > 0 && file_name[len - 1] == '\n') {
        file_name[len - 1] = '\0';
    }
    
    if (debug_mode) {
        fprintf(stderr, "Debug: file name set to '%s'\n", file_name);
    }
}

void set_unit_size() {
    int new_size;
    printf("Enter unit size (1, 2, or 4): ");
    scanf("%d", &new_size);
    
    if (new_size == 1 || new_size == 2 || new_size == 4) {
        unit_size = new_size;
        if (debug_mode) {
            fprintf(stderr, "Debug: set size to %d\n", unit_size);
        }
    } else {
        printf("Invalid unit size. Must be 1, 2, or 4.\n");
    }
}

void load_into_memory() {
    char input[256];
    int location, length;
    FILE *file;
    size_t bytes_to_read;
    
    /* Check if file_name is empty */
    if (file_name[0] == '\0') {
        fprintf(stderr, "Error: file name is empty\n");
        return;
    }
    
    /* Open file for reading */
    file = fopen(file_name, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: cannot open file '%s'\n", file_name);
        return;
    }
    
    /* Prompt user for location and length */
    printf("Please enter <location> <length>\n");
    fgets(input, sizeof(input), stdin);
    
    /* Parse location (hex) and length (decimal) */
    if (sscanf(input, "%x %d", &location, &length) != 2) {
        fprintf(stderr, "Error: invalid input format\n");
        fclose(file);
        return;
    }
    
    /* Debug output */
    if (debug_mode) {
        fprintf(stderr, "Debug: file_name='%s', location=%d, length=%d\n",
                file_name, location, length);
    }
    
    /* Calculate bytes to read */
    bytes_to_read = length * unit_size;
    
    /* Seek to location */
    if (fseek(file, location, SEEK_SET) != 0) {
        fprintf(stderr, "Error: cannot seek to location\n");
        fclose(file);
        return;
    }
    
    /* Read data into mem_buf */
    mem_count = fread(mem_buf, 1, bytes_to_read, file);
    
    /* Close file */
    fclose(file);
    
    /* Print success message */
    printf("Loaded %d units into memory\n", length);
}

void toggle_display_mode() {
    if (display_mode) {
        display_mode = 0;
        printf("Decimal display flag now off, hexadecimal representation\n");
    } else {
        display_mode = 1;
        printf("Decimal display flag now on, decimal representation\n");
    }
}

void memory_display() {
    char input[256];
    unsigned int addr, length;
    
    printf("Enter address and length\n");
    fgets(input, sizeof(input), stdin);
    
    if (sscanf(input, "%x %u", &addr, &length) != 2) {
        fprintf(stderr, "Error: invalid input format\n");
        return;
    }
    
    if (debug_mode) {
        fprintf(stderr, "Debug: addr=%u, length=%u, display_mode=%d\n", addr, length, display_mode);
    }
    
    /* Print header and separator */
    if (display_mode) {
        printf("Decimal\n");
        printf("=======\n");
    } else {
        printf("Hexadecimal\n");
        printf("===========\n");
    }
    
    /* Display units */
    for (unsigned int i = 0; i < length; i++) {
        unsigned int offset = addr + (i * unit_size);
        
        if (offset + unit_size > mem_count) {
            fprintf(stderr, "Error: address out of bounds\n");
            return;
        }
        
        unsigned int value = 0;
        
        /* Read value based on unit_size (little-endian) */
        if (unit_size == 1) {
            value = (unsigned char)mem_buf[offset];
        } else if (unit_size == 2) {
            value = (unsigned char)mem_buf[offset] |
                    ((unsigned char)mem_buf[offset + 1] << 8);
        } else if (unit_size == 4) {
            value = (unsigned char)mem_buf[offset] |
                   ((unsigned char)mem_buf[offset + 1] << 8) |
                   ((unsigned char)mem_buf[offset + 2] << 16) |
                   ((unsigned char)mem_buf[offset + 3] << 24);
        }
        
        /* Print value */
        if (display_mode) {
            printf("%u\n", value);
        } else {
            printf("%x\n", value);
        }
    }
}

void save_into_file() {
    char input[256];
    unsigned int source_addr, target_loc, length;
    size_t bytes_to_write;
    FILE *file;
    long file_size;

    if (file_name[0] == '\0') {
        fprintf(stderr, "Error: file name is empty\n");
        return;
    }

    file = fopen(file_name, "r+");
    if (file == NULL) {
        fprintf(stderr, "Error: cannot open file '%s'\n", file_name);
        return;
    }

    printf("Please enter <source-address> <target-location> <length>\n");
    fgets(input, sizeof(input), stdin);

    if (sscanf(input, "%x %x %u", &source_addr, &target_loc, &length) != 3) {
        fprintf(stderr, "Error: invalid input format\n");
        fclose(file);
        return;
    }

    bytes_to_write = length * (size_t)unit_size;

    if (debug_mode) {
        fprintf(stderr, "Debug: source_address=0x%x, target_location=0x%x, length=%u, unit_size=%d\n",
                source_addr, target_loc, length, unit_size);
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fprintf(stderr, "Error: cannot seek file\n");
        fclose(file);
        return;
    }

    file_size = ftell(file);
    if (file_size < 0) {
        fprintf(stderr, "Error: cannot determine file size\n");
        fclose(file);
        return;
    }

    if ((long)target_loc > file_size) {
        fprintf(stderr, "Error: target location beyond file size\n");
        fclose(file);
        return;
    }

    if (fseek(file, (long)target_loc, SEEK_SET) != 0) {
        fprintf(stderr, "Error: cannot seek to target location\n");
        fclose(file);
        return;
    }

    unsigned char *src_ptr = (source_addr == 0) ? mem_buf : (unsigned char *)(uintptr_t)source_addr;

    if (source_addr == 0 && bytes_to_write > mem_count) {
        fprintf(stderr, "Error: not enough bytes in memory buffer\n");
        fclose(file);
        return;
    }

    size_t written = fwrite(src_ptr, 1, bytes_to_write, file);
    if (written != bytes_to_write) {
        fprintf(stderr, "Error: failed to write all bytes\n");
        fclose(file);
        return;
    }

    fclose(file);
    printf("Wrote %u units to file\n", length);
}

void memory_modify() {
    char input[256];
    unsigned int location;
    unsigned int val;

    printf("Please enter <location> <val>\n");
    fgets(input, sizeof(input), stdin);

    if (sscanf(input, "%x %x", &location, &val) != 2) {
        fprintf(stderr, "Error: invalid input format\n");
        return;
    }

    if (debug_mode) {
        fprintf(stderr, "Debug: location=0x%x, val=0x%x\n", location, val);
    }

    if (location + unit_size > mem_count) {
        fprintf(stderr, "Error: location out of bounds\n");
        return;
    }

    /* Write value into mem_buf using little-endian byte order */
    for (int i = 0; i < unit_size; i++) {
        mem_buf[location + i] = (val >> (8 * i)) & 0xFF;
    }
}

void stub_func() {
    printf("Not implemented yet\n");
}

void quit_program() {
    if (debug_mode) {
        fprintf(stderr, "quitting\n");
    }
    exit(0);
}

int main(int argc, char **argv) {
    int choice;
    
    while (1) {
        if (debug_mode) {
            fprintf(stderr, "Debug: unit_size=%d, file_name='%s', mem_count=%zu\n",
                    unit_size, file_name, mem_count);
        }
        
        printf("Choose action:\n");
        for (int i = 0; menu[i].name != NULL; i++) {
            printf("%d-%s\n", i, menu[i].name);
        }
        scanf("%d", &choice);
        
        /* Clear input buffer */
        while (getchar() != '\n');
        
        if (choice >= 0 && choice < 9 && menu[choice].name != NULL) {
            menu[choice].fun();
        } else {
            printf("Invalid choice\n");
        }
    }
    
    return 0;
}