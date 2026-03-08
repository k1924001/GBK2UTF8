#include "HashChinese.h"
#include "GBKtoUTF8.h"

#if HASH_CREAT
#else
#include "HashTable.h"
#endif

#define UNKNOWN_CHAR                 '*';

/*****************************************************************************************
 * @return if ret == -1, err happend. normal return sizeof(dst).
 * @brief ASCII char x, 0 <= x <= 127.
 * GBK uint16_t x, 0x81<=x_hi<=0xfe, 0x40<=x_low<=0x7e or 0x80<=x_low<=0xfe
 * UTF-8 uint24_t x, 0xe4<=byte2<=0xe9, 0x80<=byte1<=0xbf, 0x80<=byte0<=0xbf, 
 */
uint32_t GBK_to_UTF8(char *dst,const char *src,uint32_t len)
{
    //index of dst
    uint32_t i = 0;
    //index of src
    uint32_t j = 0;
    while(j < len){
        uint8_t x = (uint8_t)src[j];
        if(x == '\0')
            break;
        //ASCII
        else if(x <= 0x7F){
            dst[i++] = (char)x;
            j++;
        }
        //UTF8
        else if(x>=0xe4 && x<=0xe9){
            uint8_t byte1,byte0;
            uint32_t j1 = j+1;
            if(j1 < len){
                byte1 = (uint8_t)src[j1];
                j1++;
                if(j1 < len){
                    byte0 = (uint8_t)src[j1];
                    if(byte1>=0x80 && byte1<=0xbf && byte0>=0x80 && byte0<=0xbf){
                        dst[i++] = (char)x;
                        dst[i++] = (char)byte1;
                        dst[i++] = (char)byte0;
                        j+=3;
                    //UTF8 is not in chinese word. unknown
                    }else{
                        dst[i++] = UNKNOWN_CHAR;
                        dst[i++] = UNKNOWN_CHAR;
                        dst[i++] = UNKNOWN_CHAR;
                        j+=3;
                    }
                //byte0 is null, add byte2 and byte1 as '*'
                }else{
                    dst[i++] = UNKNOWN_CHAR;
                    dst[i++] = UNKNOWN_CHAR;
                    j+=2;
                }
            //byte1 is null, add byte2 as '*'
            }else{
                dst[i++] = UNKNOWN_CHAR;
                j++;
            }
        }
        //GBK
        else if(x>=0x81 && x<=0xfe){
            uint8_t byte0;
            uint32_t j1 = j+1;
			byte0 = src[j1];
            //byteLow is null, add "*" as byteHigh.
            if(j1 >= len){
                dst[i++] = UNKNOWN_CHAR;
                j++;
            }
            else if((byte0>=0x40 && byte0<=0x7e) || (byte0>=0x80 && byte0<=0xfe)){
                //uint8_t converted_to_utf8[3];
#if HASH_CREAT
                if(hash_find(Hash,src + j,dst + i) == 1){
#else
                if(hash_find(HashTable,src + j,dst + i) == 1){
#endif
                //if(findUTF8(src + j, converted_to_utf8)){
                    //dst[i++] = converted_to_utf8[0];
                    //dst[i++] = converted_to_utf8[1];
                    //dst[i++] = converted_to_utf8[2];
                    i+=3;
                    j+=2;
                //is not found, maybe strange chinese word.
                }else{
                    dst[i++] = UNKNOWN_CHAR;
                    dst[i++] = UNKNOWN_CHAR;
                    j+=2;
                }
            //byte_low is not GBK, add "*" as byte0 and byte1
            }else{
                dst[i++] = UNKNOWN_CHAR;
                dst[i++] = UNKNOWN_CHAR;
                j+=2;
            }
        }
        //unknown
        else{
            dst[i++] = UNKNOWN_CHAR;
            j++;
        }
    }
	return i;
}
