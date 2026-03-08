#include <stdio.h>
#include <windows.h>
#include "GBKtoUTF8.h"
#include "UTF8chinese.h"
#include "GBKchinese.h"
#include "HashChinese.h"

void write_hash_table_to_file(const struct HashStruct *hash_table, int size, const char *c_filename, const char *h_filename) {
    FILE *c_file = fopen(c_filename, "w");
    if (c_file == NULL) {
        printf("Error: Cannot open file %s for writing\n", c_filename);
        return;
    }
    
    fprintf(c_file, "#include \"HashTable.h\"\n\n");
    fprintf(c_file, "const struct HashStruct HashTable[%d] = {\n", size);
    
    for (int i = 0; i < size; i++) {
        fprintf(c_file, "{{0x%02X,0x%02X},{0x%02X,0x%02X,0x%02X}}%s",
               hash_table[i].gbk[0], hash_table[i].gbk[1],
               hash_table[i].utf8[0], hash_table[i].utf8[1], hash_table[i].utf8[2],
               (i == size - 1) ? "" : ",");
        
        if ((i + 1) % 4 == 0 || i == size - 1) {
            fprintf(c_file, "\n");
        } else {
            fprintf(c_file, " ");
        }
    }
    
    fprintf(c_file, "};\n");
    
    fclose(c_file);
    
    FILE *h_file = fopen(h_filename, "w");
    if (h_file == NULL) {
        printf("Error: Cannot open file %s for writing\n", h_filename);
        return;
    }
    
    fprintf(h_file, "#ifndef HASHTABLE_H\n");
    fprintf(h_file, "#define HASHTABLE_H\n\n");
    
    fprintf(c_file, "#include \"HashChinese.h\"\n\n");
    
    fprintf(h_file, "extern const struct HashStruct HashTable[];\n\n");
    
    fprintf(h_file, "#endif // HASHTABLE_H\n");
    
    fclose(h_file);
    
    printf("Hash table files created: %s and %s\n", c_filename, h_filename);
}


int main()
{
//creat
#if HASH_CREAT
    //memset(Hash, 0, sizeof(Hash));
    for (int i = 0;i < 3500;i++) {
        uint32_t offset = i * 2;
        uint32_t o1 = i * 3;
        if (hash_insert((uint8_t*)chinese_gbk + offset, (uint8_t*)chinese_utf8 + o1) == 0)
            printf("hash inser err.");
    }
    printf("Hash inser success. collision_count = %d collision_step = %d collision_step_max = %d.\n", collision_count,collision_step,collision_step_max);
    write_hash_table_to_file(Hash, HASH_TABLE_SIZE, "HashTable.c", "HashTable.h");
#endif

//test
#if 0
    SetConsoleOutputCP(CP_UTF8);
    uint8_t utf8[50];
    uint8_t gbk[50];
    strcpy(gbk,"ï®µç³Ø");
    uint8_t size = strlen(gbk);
    size = GBK_to_UTF8(utf8,gbk,size);
    utf8[size] = '\0';
    for(int i=0;i<3;i++)
        printf("0x%x ", chinese_utf8[i]);
    for(int i=0;i<2;i++)
        printf("0x%x ", chinese_gbk[i]);
    for(int i=0;i<2;i++)
        printf("0x%x ", gbk[i]);
    printf("\n%s\n",utf8);
#endif
    
    return 0;
}



