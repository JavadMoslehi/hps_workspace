#include <mustbeorganized/DataType.h>
#include <mustbeorganized/DeviderTest.h>


void deviderTest_printIndex(Devider* inputDevider, long long pageNumber) {
    fprintf(stdout, "[pageNumber: %lld] = [", pageNumber);
    for (long long iterator = devider_firstIndexOfBatches(inputDevider, pageNumber); iterator <= devider_lastIndexOfBatches(inputDevider, pageNumber); iterator++) {
        fprintf(stdout, "%lld ", iterator);
    }
    fprintf(stdout, "]\n");
}
void deviderTest_printObject(long long inputArray[], long long inputArrayLength, Devider* inputDevider, long long pageNumber) {
    fprintf(stdout, "[pageNumber: %lld]=[", pageNumber);
    for (long long iterator = devider_firstIndexOfBatches(inputDevider, pageNumber); iterator <= devider_lastIndexOfBatches(inputDevider, pageNumber); iterator++) {
        fprintf(stdout, "%lld ", inputArray[iterator]);
    }
    fprintf(stdout, "]\n");
}
Devider* deviderTest_updateDevider(Devider* thisDevider) {
    if (!thisDevider)
    return NULL;
     long long totalObject;
    fprintf(stdout, "Enter totalObject: \n");
    fscanf(stdin, "%lld", &totalObject);
    devider_devider(thisDevider, totalObject, 6);
    return thisDevider;
}
void deviderTest_updatePageNumber(long long* pageNumber, Devider* inputDevider) {
    fprintf(stdout, "Enter pageNumber: \n");
    fscanf(stdin, "%lld", pageNumber);
    fprintf(stdout, "devider_getBatchesCount(inputDevider): %lld\n", devider_getBatchesCount(inputDevider));
    // if (*pageNumber > devider_getBatchesCount(inputDevider) - 1) {
    //     *pageNumber = (*pageNumber) % devider_getBatchesCount(inputDevider);        
    //     fprintf(stdout, "*pageNumber: %lld\n", *pageNumber);
    // }
    *pageNumber = devider_getValidBachesIndex(inputDevider, *pageNumber);
    fprintf(stdout, "valid pageNumber: %lld\n", *pageNumber);
}

void deviderTest_demo1() {
    long long myArray[] = {
        // 0,  1,  2,  3,  4,  5,
        // 6,  7,  8,  9,  10, 11,
        // 12, 13, 14, 15, 16, 17,
        // 18, 19, 20, 21, 22, 23,
        // 24, 25, 26, 27, 28, 29,
        // 30, 31, 32, 33, 34, 35,
        // 36, 37, 38, 39, 40, 41,
        // 42, 43, 44, 45, 46, 47,
        // 48, 49, 50, 51, 52, 53,
        98, 11, 52, 73, 44, 75,
        48, 49, 50, 51, 52, 53,
        18, 19, 20, 21, 22, 23,
        6,  7,  8,  9,  10, 11,
        30, 31, 32, 33, 34, 35,
        12, 13, 14, 15, 16, 17,
        24, 25, 26, 27, 28, 29,
        42, 43, 44, 45, 46, 47,        
        36, 37, 38, 39, 40, 41,
    };
    Devider devider;
    //devider_devider(&devider, ARRAY_LENGTH(myArray), 6);
    long long totalObject = 0;
    long long pageNumber = 0;
    // for (long long i = 0; i <= devider_getBatchesCount(&devider); i++) {
    //     deviderTest_printIndex(&devider, pageNumber);
    //     pageNumber++;
    //     if (pageNumber > devider_getBatchesCount(&devider) - 1) {
    //         pageNumber = 0;
    //     }
    // }



    while (1) {
        fprintf(stdout, "-----------------------------------\n");
        deviderTest_updateDevider(&devider);
        deviderTest_updatePageNumber(&pageNumber, &devider);
        deviderTest_printIndex(&devider, pageNumber);
    }
}





void deviderTest_demo2() {
    long long myArray[] = {
        0,  1,  2,  3,  4,  5,
        6,  7,  8,  9,  10, 11,
        12, 13, 14, 15, 16, 17,
        18, 19, 20, 21, 22, 23,
        24, 25, 26, 27, 28, 29,
        30, 31, 32, 33, 34, 35,
        36, 37, 38, 39, 40, 41,
        42, 43, 44, 45, 46, 47,
        48, 49, 50, 51, 52, 53,
    };
    Devider devider;
    devider_devider(&devider, 0/*ARRAY_LENGTH(myArray)*/, 6);
    fprintf(stdout, "BatchesCount: %llu\n", devider_getBatchesCount(&devider));
    long long pageNumber = 0;
    for (long long i = 0; i <= devider_getBatchesCount(&devider); i++) {
        deviderTest_printIndex(&devider, pageNumber);
        pageNumber++;
        if (pageNumber > devider_getBatchesCount(&devider) - 1) {
            pageNumber = 0;
        }
    }
}
