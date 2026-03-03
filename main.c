#include <stdio.h>
#include "UTF8chinese.h"
#include "GBKchinese.h"
#include "HashChinese.h"

int main()
{
#if 1
    //memset(Hash, 0, sizeof(Hash));
    for (int i = 0;i < 3500;i++) {
        uint32_t offset = i * 2;
        uint32_t o1 = i * 3;
        if (hash_insert((uint8_t*)chinese_gbk + offset, (uint8_t*)chinese_utf8 + o1) == 0)
            printf("hash inser err.");
    }
    printf("hash inser success %d.\n", collision_count);
#endif

#if 0
    printf("const struct HashStruct Hash[%d] = {\n", HASH_TABLE_SIZE);
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        printf("{{0x%02X,0x%02X},{0x%02X,0x%02X,0x%02X}}%s",
               Hash[i].gbk[0], Hash[i].gbk[1],
               Hash[i].utf8[0], Hash[i].utf8[1], Hash[i].utf8[2],
               (i == HASH_TABLE_SIZE - 1) ? "" : ",");
        
        if ((i + 1) % 4 == 0 || i == HASH_TABLE_SIZE - 1) {
            printf("\n");
        } else {
            printf(" ");
        }
    }
    printf("};\n");
#endif

#if 0
    for(int i=0;i<30;i++)
        printf("0x%x ", chinese_utf8[i]);
#endif
    
    return 0;
}



