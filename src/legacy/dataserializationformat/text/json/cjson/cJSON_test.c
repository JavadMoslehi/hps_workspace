#include "../include/dataserializationformat/text/json/cjson/cJSON_test.h"


/* Used by some code below as an example datatype. */
struct record
{
    const char *precision;
    double lat;
    double lon;
    const char *address;
    const char *city;
    const char *state;
    const char *zip;
    const char *country;
};


/* Create a bunch of objects as demonstration. */
static int print_preallocated(cJSON *root)
{
    /* declarations */
    char *out = NULL;
    char *buf = NULL;
    char *buf_fail = NULL;
    size_t len = 0;
    size_t len_fail = 0;

    /* formatted print */
    out = cJSON_Print(root);

    /* create buffer to succeed */
    /* the extra 5 bytes are because of inaccuracies when reserving memory */
    len = strlen(out) + 5;
    buf = (char*)malloc(len);
    if (buf == NULL)
    {
        printf("Failed to allocate memory.\n");
        exit(1);
    }

    /* create buffer to fail */
    len_fail = strlen(out);
    buf_fail = (char*)malloc(len_fail);
    if (buf_fail == NULL)
    {
        printf("Failed to allocate memory.\n");
        exit(1);
    }

    /* Print to buffer */
    if (!cJSON_PrintPreallocated(root, buf, (int)len, 1)) {
        printf("cJSON_PrintPreallocated failed!\n");
        if (strcmp(out, buf) != 0) {
            printf("cJSON_PrintPreallocated not the same as cJSON_Print!\n");
            printf("cJSON_Print result:\n%s\n", out);
            printf("cJSON_PrintPreallocated result:\n%s\n", buf);
        }
        free(out);
        free(buf_fail);
        free(buf);
        return -1;
    }

    /* success */
    printf("%s\n", buf);

    /* force it to fail */
    if (cJSON_PrintPreallocated(root, buf_fail, (int)len_fail, 1)) {
        printf("cJSON_PrintPreallocated failed to show error with insufficient memory!\n");
        printf("cJSON_Print result:\n%s\n", out);
        printf("cJSON_PrintPreallocated result:\n%s\n", buf_fail);
        free(out);
        free(buf_fail);
        free(buf);
        return -1;
    }

    free(out);
    free(buf_fail);
    free(buf);
    return 0;
}

/* Create a bunch of objects as demonstration. */
static void create_objects(void) {
    /* declare a few. */
    cJSON *root = NULL;
    cJSON *fmt = NULL;
    cJSON *img = NULL;
    cJSON *thm = NULL;
    cJSON *fld = NULL;
    int i = 0;


    fprintf(stdout, "------------------------------------------------------------------------\n");
    /* Our "days of the week" array: */
    const char *strings[7] =
    {
        "Sunday",
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday"
    };
    /* Our matrix: */
    int numbers[3][3] =
    {
        {0, -1, 0},
        {1, 0, 0},
        {0 ,0, 1}
    };
    /* Our "gallery" item: */
    int ids[4] = { 116, 943, 234, 38793 };
    /* Our array of "records": */
    struct record fields[2] =
    {
        {
            "zip",
            37.7668,
            -1.223959e+2,
            "",
            "SAN FRANCISCO",
            "CA",
            "94107",
            "US"
        },
        {
            "zip",
            37.371991,
            -1.22026e+2,
            "",
            "SUNNYVALE",
            "CA",
            "94085",
            "US"
        }
    };
    volatile double zero = 0.0;

    /* Here we construct some JSON standards, from the JSON site. */

    /* Our "Video" datatype: */
    root = cJSON_CreateObject();
    cJSON_AddItemToObject(root, "name", cJSON_CreateString("Jack (\"Bee\") Nimble"));
    cJSON_AddItemToObject(root, "format", fmt = cJSON_CreateObject());
    cJSON_AddStringToObject(fmt, "type", "rect");
    cJSON_AddNumberToObject(fmt, "width", 1920);
    cJSON_AddNumberToObject(fmt, "height", 1080);
    cJSON_AddFalseToObject (fmt, "interlace");
    cJSON_AddNumberToObject(fmt, "frame rate", 24);

    /* Print to text */
    if (print_preallocated(root) != 0) {
        cJSON_Delete(root);
        exit(EXIT_FAILURE);
    }
    cJSON_Delete(root);
    fprintf(stdout, "------------------------------------------------------------------------\n");
    /* Our "days of the week" array: */
    root = cJSON_CreateStringArray(strings, 7);

    if (print_preallocated(root) != 0) {
        cJSON_Delete(root);
        exit(EXIT_FAILURE);
    }
    cJSON_Delete(root);
    fprintf(stdout, "------------------------------------------------------------------------\n");
    /* Our matrix: */
    root = cJSON_CreateArray();
    for (i = 0; i < 3; i++)
    {
        cJSON_AddItemToArray(root, cJSON_CreateIntArray(numbers[i], 3));
    }

    /* cJSON_ReplaceItemInArray(root, 1, cJSON_CreateString("Replacement")); */
    if (print_preallocated(root) != 0) {
        cJSON_Delete(root);
        exit(EXIT_FAILURE);
    }
    cJSON_Delete(root);
    fprintf(stdout, "------------------------------------------------------------------------\n");
    /* Our "gallery" item: */
    root = cJSON_CreateObject();
    cJSON_AddItemToObject(root, "Image", img = cJSON_CreateObject());
    cJSON_AddNumberToObject(img, "Width", 800);
    cJSON_AddNumberToObject(img, "Height", 600);
    cJSON_AddStringToObject(img, "Title", "View from 15th Floor");
    cJSON_AddItemToObject(img, "Thumbnail", thm = cJSON_CreateObject());
    cJSON_AddStringToObject(thm, "Url", "http:/*www.example.com/image/481989943");
    cJSON_AddNumberToObject(thm, "Height", 125);
    cJSON_AddStringToObject(thm, "Width", "100");
    cJSON_AddItemToObject(img, "IDs", cJSON_CreateIntArray(ids, 4));

    if (print_preallocated(root) != 0) {
        cJSON_Delete(root);
        exit(EXIT_FAILURE);
    }
    cJSON_Delete(root);

    fprintf(stdout, "------------------------------------------------------------------------\n");
    /* Our array of "records": */
    root = cJSON_CreateArray();
    for (i = 0; i < 2; i++)
    {
        cJSON_AddItemToArray(root, fld = cJSON_CreateObject());
        cJSON_AddStringToObject(fld, "precision", fields[i].precision);
        cJSON_AddNumberToObject(fld, "Latitude", fields[i].lat);
        cJSON_AddNumberToObject(fld, "Longitude", fields[i].lon);
        cJSON_AddStringToObject(fld, "Address", fields[i].address);
        cJSON_AddStringToObject(fld, "City", fields[i].city);
        cJSON_AddStringToObject(fld, "State", fields[i].state);
        cJSON_AddStringToObject(fld, "Zip", fields[i].zip);
        cJSON_AddStringToObject(fld, "Country", fields[i].country);
    }

    /* cJSON_ReplaceItemInObject(cJSON_GetArrayItem(root, 1), "City", cJSON_CreateIntArray(ids, 4)); */

    if (print_preallocated(root) != 0) {
        cJSON_Delete(root);
        exit(EXIT_FAILURE);
    }
    cJSON_Delete(root);
    fprintf(stdout, "------------------------------------------------------------------------\n");
    root = cJSON_CreateObject();
    cJSON_AddNumberToObject(root, "number", 1.0 / zero);

    if (print_preallocated(root) != 0) {
        cJSON_Delete(root);
        exit(EXIT_FAILURE);
    }
    cJSON_Delete(root);
    fprintf(stdout, "------------------------------------------------------------------------\n");
    root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "name", "SwitchA");
    cJSON_AddNumberToObject(root, "version", 1);
    cJSON_AddBoolToObject(root, "mac_enabled", 1);

    char *json_str = cJSON_Print(root);
    printf("json_str: %s\n", json_str);

    free(json_str);
    cJSON_Delete(root);
    fprintf(stdout, "------------------------------------------------------------------------\n");
    root    = cJSON_CreateObject();
    cJSON *network = cJSON_CreateObject();

    cJSON_AddStringToObject(network, "protocol", "tcp");
    cJSON_AddStringToObject(network, "host", "10.0.0.10");
    cJSON_AddNumberToObject(network, "port", 5000);

    cJSON_AddItemToObject(root, "network", network);

    json_str = cJSON_Print(root);
    printf("%s\n", json_str);
    free(json_str);

    network = cJSON_GetObjectItem(root, "network");
    printf("network = %s\n", network->child->valuestring);



    cJSON_Delete(root);
    fprintf(stdout, "------------------------------------------------------------------------\n");
    {
        cJSON *root = cJSON_CreateObject();
        cJSON *arr  = cJSON_CreateArray();

        cJSON_AddItemToArray(arr, cJSON_CreateString("field2"));
        cJSON_AddItemToArray(arr, cJSON_CreateString("field3"));
        cJSON_AddItemToArray(arr, cJSON_CreateString("field4"));

        cJSON_AddItemToObject(root, "active_fields", arr);

        char *str = cJSON_Print(root);
        printf("%s\n", str);

        free(str);



        cJSON_Delete(root);
    }
    fprintf(stdout, "------------------------------------------------------------------------\n");
    {
    	const char *text =
    	        "{"
    	        "  \"name\": \"SwitchA\","
    	        "  \"network\": { \"protocol\": \"tcp\", \"port\": 5000 },"
    	        "  \"fields\": [\"2\", \"3\", \"4\"]"
    	        "}";

    	    cJSON *root = cJSON_Parse(text);
    	    if (!root) {
    	        printf("Parse error!\n");
    	        return ;
    	    }

    	    // name
    	    cJSON *name = cJSON_GetObjectItem(root, "name");
    	    printf("name = %s\n", name->valuestring);

    	    // network.protocol
    	    cJSON *network  = cJSON_GetObjectItem(root, "network");
    	    cJSON *protocol = cJSON_GetObjectItem(network, "protocol");
    	    printf("protocol = %s\n", protocol->valuestring);

    	    // fields array
    	    cJSON *fields = cJSON_GetObjectItem(root, "fields");
    	    int arr_size = cJSON_GetArraySize(fields);

    	    for (int i = 0; i < arr_size; i++) {
    	        cJSON *item = cJSON_GetArrayItem(fields, i);
    	        printf("field[%d] = %s\n", i, item->valuestring);
    	    }

    	    cJSON_Delete(root);
    }
    fprintf(stdout, "------------------------------------------------------------------------\n");
    {
        cJSON *root = cJSON_CreateObject();
        cJSON_AddStringToObject(root, "name", "SwitchA");

        // تغییر مقدار فیلد
        cJSON_ReplaceItemInObject(root, "name", cJSON_CreateString("NewSwitch"));

        // اضافه کردن فیلد جدید
        cJSON_AddNumberToObject(root, "port", 5000);

        // حذف فیلد
        cJSON_DeleteItemFromObject(root, "port");

        char *str = cJSON_Print(root);
        printf("%s\n", str);
        free(str);
        cJSON_Delete(root);
    }
    {


        cJSON *header  = cJSON_CreateObject();
        {
			// header
			cJSON_AddStringToObject(header, "type", "length-prefix");
			cJSON_AddNumberToObject(header, "length_bytes", 2);
			cJSON_AddStringToObject(header, "length_encoding", "big-endian");
	        {
				char *str = cJSON_Print(network);
				printf("%s\n", str);
				free(str);
	        }
        }

        cJSON *network = cJSON_CreateObject();
        {
			// network
			cJSON_AddStringToObject(network, "protocol", "tcp");
			cJSON_AddStringToObject(network, "host", "10.1.1.1");
			cJSON_AddNumberToObject(network, "port", 5000);
			cJSON_AddItemToObject(network, "header", header);
			cJSON_AddStringToObject(network, "tpdu", "6000010000");
			cJSON_AddStringToObject(network, "message_header", "ISO001000050");
	        {
				char *str = cJSON_Print(network);
				printf("%s\n", str);
				free(str);
	        }
        }


        cJSON *fields  = cJSON_CreateObject();
        {
			// field 2
			cJSON *f2 = cJSON_CreateObject();
			cJSON_AddStringToObject(f2, "description", "Primary Account Number");
			cJSON_AddStringToObject(f2, "codec", "NUM_LLVAR_BCD");
			cJSON_AddNumberToObject(f2, "max_len", 19);
			cJSON_AddItemToObject(fields, "2", f2);

			// field 3
			cJSON *f3 = cJSON_CreateObject();
			cJSON_AddStringToObject(f3, "description", "Processing Code");
			cJSON_AddStringToObject(f3, "codec", "NUM_FIXED_BCD");
			cJSON_AddNumberToObject(f3, "length", 6);
			cJSON_AddItemToObject(fields, "3", f3);

	        {
				char *str = cJSON_Print(fields);
				printf("%s\n", str);
				free(str);
	        }
        }



        cJSON *root    = cJSON_CreateObject();
        // finalize root
        cJSON_AddItemToObject(root, "network", network);
        cJSON_AddItemToObject(root, "fields", fields);
        {
			char *str = cJSON_Print(root);
			printf("%s\n", str);
			free(str);
        }
        cJSON_Delete(root);
    }
    fprintf(stdout, "------------------------------------------------------------------------\n");
    {
    	printf("=== Building JSON from scratch ===\n");
    	// 1) ساختن root object
    	cJSON *root = cJSON_CreateObject();

		// 2) افزودن انواع داده‌ها
		cJSON_AddStringToObject(root, "name", "SwitchA");
		cJSON_AddNumberToObject(root, "version", 1);
		cJSON_AddBoolToObject(root, "active", 1);

		// 3) ساختن یک آبجکت تو در تو
		cJSON *network = cJSON_CreateObject();
		cJSON_AddStringToObject(network, "protocol", "tcp");
		cJSON_AddStringToObject(network, "host", "192.168.1.10");
		cJSON_AddNumberToObject(network, "port", 5000);

		// افزودن آبجکت network به root
		cJSON_AddItemToObject(root, "network", network);

		// 4) ساختن یک آرایه
		cJSON *field_array = cJSON_CreateArray();
		cJSON_AddItemToArray(field_array, cJSON_CreateString("2"));
		cJSON_AddItemToArray(field_array, cJSON_CreateString("3"));
		cJSON_AddItemToArray(field_array, cJSON_CreateString("4"));

		// افزودن آرایه به root
		cJSON_AddItemToObject(root, "fields", field_array);

		// 5) ساخت یک Object داخل آرایه
		cJSON *field_obj = cJSON_CreateObject();
		cJSON_AddStringToObject(field_obj, "id", "7");
		cJSON_AddNumberToObject(field_obj, "max_len", 10);
		cJSON_AddItemToArray(field_array, field_obj);

		// 6) چاپ JSON به صورت readable
		char *pretty = cJSON_Print(root);
		printf("\nPretty JSON:\n%s\n\n", pretty);

		// 7) چاپ JSON به صورت فشرده
		char *compact = cJSON_PrintUnformatted(root);
		printf("Compact JSON:\n%s\n\n", compact);

		// 8) گرفتن یک مقدار
		cJSON *name = cJSON_GetObjectItem(root, "name");
		printf("name = %s\n", name->valuestring);

		// گرفتن پروتکل از network
		cJSON *net = cJSON_GetObjectItem(root, "network");
		cJSON *protocol = cJSON_GetObjectItem(net, "protocol");
		printf("network.protocol = %s\n", protocol->valuestring);

		// 9) گرفتن و پیمایش آرایه fields
		cJSON *fields = cJSON_GetObjectItem(root, "fields");
		int arr_size = cJSON_GetArraySize(fields);

		printf("\nIterating array fields:\n");
		for (int i = 0; i < arr_size; i++) {
			cJSON *item = cJSON_GetArrayItem(fields, i);

			if (cJSON_IsString(item)) {
				printf("  field[%d] = %s\n", i, item->valuestring);
			} else if (cJSON_IsObject(item)) {
				cJSON *id = cJSON_GetObjectItem(item, "id");
				if (id) printf("  field[%d].id = %s\n", i, id->valuestring);
			}
		}

		// 10) حذف عضو
		printf("\nDeleting 'active'\n");
		cJSON_DeleteItemFromObject(root, "active");

		char *after_delete = cJSON_Print(root);
		printf("%s\n\n", after_delete);
		free(after_delete);

		// 11) جایگزین کردن عضو
		printf("Replacing 'name'\n");
		cJSON_ReplaceItemInObject(root, "name", cJSON_CreateString("NewSwitch"));

		char *after_replace = cJSON_Print(root);
		printf("%s\n\n", after_replace);
		free(after_replace);

		// 12) تبدیل JSON به رشته و Parse کردن دوباره
		printf("=== Parse demo ===\n");

		const char *json_text =	"{ \"msg\": \"Hello\", \"value\": 123, \"arr\": [10,20,30] }";

		cJSON *parsed = cJSON_Parse(json_text);

		cJSON *msg  = cJSON_GetObjectItem(parsed, "msg");
		cJSON *val  = cJSON_GetObjectItem(parsed, "value");
		cJSON *arr2 = cJSON_GetObjectItem(parsed, "arr");

		printf("msg  = %s\n", msg->valuestring);
		printf("value = %d\n", val->valueint);

		printf("arr2 elements:\n");
		for (int i = 0; i < cJSON_GetArraySize(arr2); i++) {
			printf("  %d\n", cJSON_GetArrayItem(arr2, i)->valueint);
		}

		// پاکسازی
		free(pretty);
		free(compact);
		cJSON_Delete(root);
		cJSON_Delete(parsed);
    }

}

void cjosn_test(void){
    /* print the version */
    printf("Version: %s\n", cJSON_Version());

    /* Now some samplecode for building objects concisely: */
    create_objects();
}
