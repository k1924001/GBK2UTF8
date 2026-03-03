#include "HashChinese.h"
#include <stdint.h>

#include <stdint.h>
#include <string.h>

struct HashStruct Hash[HASH_TABLE_SIZE];

uint32_t collision_count;

static uint32_t hash_gbk(uint8_t* gbk)
{
#if 1
    uint32_t x1 = gbk[0];
    x1 -= 0x81;
    x1 *= 190;
    uint32_t x2 = gbk[1];
    x2 -= 0x40;
    uint32_t x3 = gbk[1];
    x3 >>= 7;
    return (x1 + x2 - x3) % HASH_TABLE_SIZE;
#endif
}

int hash_insert(uint8_t* gbk, uint8_t* uf8)
{
    uint32_t index = hash_gbk(gbk);
    uint32_t original_index = index;
    //uint32_t offset = secondary_hash(gbk);

    // 线性探测解决冲突
    while(1) {
        // 如果当前位置为空，或者键相同（更新操作），则插入
        if (Hash[index].utf8[0] == 0) {
            memcpy(Hash[index].gbk, gbk, 2);
            memcpy(Hash[index].utf8, uf8, 3);
            //Hash[index].value = 1;

            if (index != original_index)
                collision_count++;

            return 1; // 成功插入或更新
        }

        //index = (index + offset) % HASH_TABLE_SIZE;
        index = (index + 1) % HASH_TABLE_SIZE;

        // 如果回到原点，说明表已满
        if (index == original_index) 
            return 0; // 哈希表已满，插入失败
    }
}

