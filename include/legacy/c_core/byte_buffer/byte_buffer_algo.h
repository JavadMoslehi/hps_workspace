//#pragma once
////==========================================================================================================================
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
//    //==========================================================================================================================
//
//
//#ifndef BYTE_BUFFER_FOREACH
//#define BYTE_BUFFER_FOREACH(prefix, buffer_ptr, var)           \
//for(size_t _i=0;                                               \
//    (buffer_ptr) && _i < (buffer_ptr)->length &&               \
//    ((var) = (buffer_ptr)->value[_i],1);                       \
//    _i++)
//#endif
//
//
//#ifndef BYTE_BUFFER_FOREACH_PTR
//#define BYTE_BUFFER_FOREACH_PTR(prefix, buffer_ptr, var)       \
//for(size_t _i=0;                                               \
//    (buffer_ptr) && _i < (buffer_ptr)->length &&               \
//    ((var) = &(buffer_ptr)->value[_i],1);                      \
//    _i++)
//#endif
//
//
//#define byte_buffer_algo(type_name,prefix) \
//\
//void prefix##_map(type_name* self,uint8_t (*fn)(uint8_t)){\
//if(!self||!fn)return; \
//for(size_t i=0;i<self->length;i++)\
//self->value[i]=fn(self->value[i]);}\
//\
//void prefix##_filter(type_name* self,int (*pred)(uint8_t)){\
//if(!self||!pred)return; \
//size_t w=0; \
//for(size_t r=0;r<self->length;r++){\
//uint8_t v=self->value[r];\
//if(pred(v)){self->value[w++]=v;}}\
//self->length=w;}\
//\
//static int prefix##_cmp_adapter(const void* a,const void* b){\
//uint8_t aa=*(const uint8_t*)a;\
//uint8_t bb=*(const uint8_t*)b;\
//return (aa>bb)-(aa<bb);}\
//\
//void prefix##_sort(type_name* self){\
//if(!self||self->length<2)return;\
//qsort(self->value,self->length,sizeof(uint8_t),prefix##_cmp_adapter);}\
//\
//long prefix##_binary_search(const type_name* self,uint8_t key){\
//if(!self)return -1; \
//long lo=0; \
//long hi=(long)self->length-1; \
//while(lo<=hi){\
//long mid=(lo+hi)/2; \
//uint8_t v=self->value[mid];\
//if(v==key)return mid; \
//if(v<key)lo=mid+1; \
//else hi=mid-1;}\
//return -1;}\
//\
//void prefix##_print_hex(const type_name* self){\
//if(!self)return; \
//for(size_t i=0;i<self->length;i++)\
//printf("%02X ",self->value[i]);\
//printf("\n");\
//}
//
//    //==========================================================================================================================
//
//#ifdef __cplusplus
//}
//#endif
//
////==========================================================================================================================
