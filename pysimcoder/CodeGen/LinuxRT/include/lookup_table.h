
#ifndef __LOOKUP_TABLE_H__
#define __LOOKUP_TABLE_H__

/* Lookup table with 16 bit interpolation (256+1 values) */
#ifdef __XC16__
 #define LOOKUP16(Table, Index, RetVal)                                                              \
                                        do{                                                                                                                                     \
                                                int16_t tbl;                                                                                                              \
                                                int32_t tmp;                                                                                                              \
                                                (RetVal)  = (Table)[(uint8_t)((uint16_t)(Index) >> 8)];                             \
                                                tbl       = (Table)[(uint8_t)((uint16_t)(Index) >> 8) + 1];                 \
                                                tmp       = _builtin_mulss((tbl-(RetVal)),((Index) & 0x00FF)); \
                                                (RetVal) += ((int16_t)(tmp >> 8));                                                                \
                                        }while(0)
#else
#define LOOKUP16(Table, Index, RetVal)                                                                                                  \
                                        do{                                                                                                                                     \
                                                int16_t tbl;                                                                                                              \
                                                int32_t tmp;                                                                                                              \
                                                (RetVal)  = (Table)[(uint8_t)((uint16_t)(Index) >> 8)];                             \
                                                tbl       = (Table)[(uint8_t)((uint16_t)(Index) >> 8) + 1];                 \
                                                tmp       = (int32_t)(tbl-(RetVal)) * (int32_t)((Index) & 0x00FF);  \
                                                (RetVal) += ((int16_t)(tmp >> 8));                                                                \
                                        }while(0)
#endif



#endif
