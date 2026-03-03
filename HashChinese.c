#include "HashChinese.h"
#include <stdint.h>

#include <stdint.h>
#include <string.h>

static uint32_t hash_gbk(const uint8_t* gbk)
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

int hash_find(const struct HashStruct* pHASH,const uint8_t* gbk,uint8_t *utf8)
{
    uint32_t index = hash_gbk(gbk);
    uint32_t original_index = index;
    //uint32_t offset = secondary_hash(gbk);
    while(1) {
        if (pHASH[index].gbk[0] == gbk[0] && pHASH[index].gbk[1] == gbk[1]) {
            utf8[0] = pHASH[index].utf8[0];
            utf8[1] = pHASH[index].utf8[1];
            utf8[2] = pHASH[index].utf8[2];
            //Hash[index].value = 1;
            return 1;
        }
        index = (index + 1) % HASH_TABLE_SIZE;
        if (index == original_index) 
            return 0;
    }
}

#if HASH_CREAT

struct HashStruct Hash[HASH_TABLE_SIZE];

uint32_t collision_count;
uint32_t collision_step;
uint32_t collision_step_max;

int hash_insert(uint8_t* gbk, uint8_t* uf8)
{
    uint32_t index = hash_gbk(gbk);
    uint32_t original_index = index;
    //uint32_t offset = secondary_hash(gbk);
    uint32_t step = 0;
    while(1) {
        if (Hash[index].utf8[0] == 0) {
            memcpy(Hash[index].gbk, gbk, 2);
            memcpy(Hash[index].utf8, uf8, 3);
            //Hash[index].value = 1;

            if (index != original_index){
                collision_count++;
                if(step > collision_step_max)
                    collision_step_max = step;
                collision_step += step;
            }

            return 1;
        }

        step++;
        index = (index + 1) % HASH_TABLE_SIZE;

        if (index == original_index) 
            return 0;
    }
}

int hash_find_n(const struct HashStruct* pHASH,const uint8_t* gbk,uint8_t *utf8,const uint32_t n)
{
    for(int i=0;i<n;i++){
        if(hash_find(pHASH,gbk + 2*i, utf8 + 3*i) == 0)
            return 0;
    }
    return 1;
}

#endif
