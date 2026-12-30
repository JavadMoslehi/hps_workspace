//#pragma once
////==========================================================================================================================
//#ifdef __cplusplus
//extern "C" {
//#endif
////==========================================================================================================================
//#include <stddef.h>
//#include <stdint.h>
////==========================================================================================================================
//
////==========================================================================================================================
//
//
//
//
//#define byte_buffer_impl(type_name, prefix) \
//\
//type_name* prefix##_init(type_name* self,const uint8_t* data,size_t len){\
//if(!self)return NULL;self->length=0;\
//if(!data||len==0)return self;\
//if(len>sizeof(self->value))len=sizeof(self->value);\
//memcpy(self->value,data,len);self->length=len;return self;}\
//\
//type_name* prefix##_copy(type_name* self,const type_name* other){\
//if(!self||!other)return NULL;\
//return prefix##_init(self,other->value,other->length);}\
//\
//type_name* prefix##_clear(type_name* self){\
//if(!self)return NULL;self->length=0;return self;}\
//\
//type_name prefix##_from(const uint8_t* data,size_t len){\
//type_name t;prefix##_init(&t,data,len);return t;}\
//\
//size_t prefix##_to_uint8array(const type_name* self,uint8_t* out,size_t cap){\
//if(!self||!out)return 0;\
//if(self->length>cap)return 0;\
//memcpy(out,self->value,self->length);return self->length;}\
//\
//int prefix##_push(type_name* self,uint8_t v){\
//if(!self)return 0;\
//if(self->length>=sizeof(self->value))return 0;\
//self->value[self->length++]=v;return 1;}\
//\
//size_t prefix##_append(type_name* self,const uint8_t* data,size_t len){\
//if(!self||!data)return 0;\
//size_t free=sizeof(self->value)-self->length;\
//if(len>free)len=free;\
//memcpy(self->value+self->length,data,len);\
//self->length+=len;return len;}\
//\
//int prefix##_pop(type_name* self,uint8_t* out){\
//if(!self||self->length==0)return 0;\
//self->length--;if(out)*out=self->value[self->length];return 1;}\
//\
//size_t prefix##_size(const type_name* self){return self?self->length:0;}\
//size_t prefix##_capacity(const type_name* self){return self?sizeof(self->value):0;}\
//int prefix##_is_empty(const type_name* self){return(!self||self->length==0);}\
//int prefix##_is_full(const type_name* self){return(self&&self->length==sizeof(self->value));}\
//\
//byte_buffer_iterator_t prefix##_iter(const type_name* self){\
//byte_buffer_iterator_t it;\
//it.ptr=self?self->value:NULL;\
//it.index=0;\
//it.length=self?self->length:0;\
//return it;}\
//\
//int prefix##_iter_next(byte_buffer_iterator_t* it,uint8_t* out){\
//if(!it||it->index>=it->length)return 0;\
//if(out)*out=it->ptr[it->index];\
//it->index++;return 1;}\
//\
//byte_buffer_slice_t prefix##_slice(const type_name* self,size_t start,size_t len){\
//byte_buffer_slice_t s;\
//if(!self||start>=self->length){s.ptr=NULL;s.length=0;return s;}\
//if(start+len>self->length)len=self->length-start;\
//s.ptr=&self->value[start];s.length=len;return s;}\
//\
//int prefix##_compare(const type_name* a,const type_name* b){\
//if(!a||!b)return(a==b)?0:(a?1:-1);\
//size_t m=a->length<b->length?a->length:b->length;\
//int r=memcmp(a->value,b->value,m);\
//if(r!=0)return r;\
//if(a->length==b->length)return 0;\
//return(a->length<b->length)?-1:1;}\
//\
//int prefix##_equal(const type_name* a,const type_name* b){\
//if(!a||!b)return 0;\
//if(a->length!=b->length)return 0;\
//return memcmp(a->value,b->value,a->length)==0;}\
//\
//uint64_t prefix##_hash(const type_name* self){\
//if(!self)return 0;\
//uint64_t h=1469598103934665603ULL;\
//size_t i;for(i=0;i<self->length;i++){\
//h^=(uint64_t)self->value[i];\
//h*=1099511628211ULL;}\
//return h;}\
//\
//int prefix##_starts_with(const type_name* self,const uint8_t* data,size_t len){\
//if(!self||len>self->length)return 0;\
//return memcmp(self->value,data,len)==0;}\
//\
//int prefix##_ends_with(const type_name* self,const uint8_t* data,size_t len){\
//if(!self||len>self->length)return 0;\
//return memcmp(self->value+self->length-len,data,len)==0;}\
//\
//long prefix##_find(const type_name* self,const uint8_t* n,size_t nl){\
//if(!self||!n||nl==0||nl>self->length)return -1;\
//size_t i;for(i=0;i<=self->length-nl;i++){\
//if(memcmp(self->value+i,n,nl)==0)return(long)i;}\
//return -1;}\
//\
//long prefix##_rfind(const type_name* self,const uint8_t* n,size_t nl){\
//if(!self||!n||nl==0||nl>self->length)return -1;\
//size_t i=self->length-nl+1;\
//while(i-->0){if(memcmp(self->value+i,n,nl)==0)return(long)i;}\
//return -1;}
//
////==========================================================================================================================
//
//    //==========================================================================================================================
//
//
//	//==========================================================================================================================
//#ifdef __cplusplus
//}
//#endif
////==========================================================================================================================
//
