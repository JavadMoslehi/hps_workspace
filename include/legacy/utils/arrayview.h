#pragma once

#include <mustbeorganized/Debug.h>


#define  _____arrayview_type_____(type)
#define  _____arrayview_____type_____(type) type


#define _____arrayview_____define_____(type, name)							\
											 struct _____arrayview_type_____(type){			\
												_____arrayview_____type_____(type)*data;	\
												size_t length;			\
											} name



#define arrayview_t(type, data, length, name) \
	_____arrayview_____define_____(type, name) = {data, length}



#define ARRAYVIEW_PRINT_HEX(title, type, arrayview)\
		debug_array(true, title, type, arrayview.data, arrayview.length)

#define ARRAYVIEW_PRINT_DEC(title, type, arrayview)\
		debug_array(false, title, type, arrayview.data, arrayview.length)






