## GBK to UTF8
Only support chinese words and ASCII.
Using a hash table approach, where the 2-byte GBK Chinese encoding serves as the key and the 3-byte UTF-8 Chinese characters serve as the value.
### dirction
GBKchinese.c/.h
    !!!GBK chinese word, encoding by GBK!!!
UTF8chinese.c/.h   
    !!!UFT8 chinese word, encoding by UTF8!!!
HashChinese.c/.h   
    Hash Table Generation and Query
HashTable.c/.h    
    A constant array form of the hash table containing 3500 Chinese characters
GBKtoUTF8.c/.h
    support ASCII, unkonw word set *.
### Hash
Linear probing collision resolution
HASH_TABLE_SIZE == 3894
Load Factor == 3500/3894
collision_count = 172 collision_step = 1811 collision_step_max = 173.
Collision Rate = 172/3500
### how to use
You need put same chinese words in GBKchinese and UTF8chinese.
There is a define name "HASH_CREAT", set 1 creating HashTable.c and HashTable.h.
### Thanks
gitee_hyydaily_font
My frequently used chinese characters are copied and pasted from here.
