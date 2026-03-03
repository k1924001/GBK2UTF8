#ifndef HASH_CHINESE_H
#define HASH_CHINESE_H

#define HASH_CREAT                              1

#include <stdint.h>

struct HashStruct {
    uint8_t gbk[2];
    uint8_t utf8[3];
};

// 4.9%
#define HASH_TABLE_SIZE			  3894

#if HASH_CREAT

extern struct HashStruct Hash[HASH_TABLE_SIZE];

extern uint32_t collision_count;
extern uint32_t collision_step;
extern uint32_t collision_step_max;

int hash_insert(uint8_t* gbk, uint8_t* uf8);
int hash_find_n(const struct HashStruct* pHASH,const uint8_t* gbk,uint8_t *utf8,const uint32_t n);

#endif

int hash_find(const struct HashStruct* pHASH,const uint8_t* gbk,uint8_t *utf8);

#endif // ! HASH_CHINESE_H



