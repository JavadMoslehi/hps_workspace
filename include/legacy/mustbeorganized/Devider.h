
#ifndef DEVIDER_H_
#define DEVIDER_H_

#include <stdio.h>




typedef struct {
	long long objectsCountInEachBatches;
	long long batchesCount;
	long long totalObjects;
} Devider;

long long devider_getBatchesCount(Devider* thisDevider);
long long devider_getObjectsCountInEachBatches(Devider* thisDevider);
long long devider_getTotalObjects(Devider* thisDevider);
void devider_setBatchesCount(Devider* thisDevider, long long batchesCount);
void devider_setObjectsCountInEachBatches(Devider* thisDevider, long long elementsCountInEachBatches);
void devider_setTotalObjects(Devider* thisDevider, long long totalObjects);
Devider* devider_devider(Devider* thisDevider, long long totalObjects, long long elementsCountInEachBatches);



long long devider_getObjectIndexOfBacthes(Devider* thisDevider, long long totalIndexOfObject);
long long devider_getBatchesIndexOfTotalIndexOfObject(Devider* thisDevider, long long totalIndexOfObject);
long long devider_firstIndexOfBatches(Devider* thisDevider, long long batchesIndex);
long long devider_lastIndexOfBatches(Devider* thisDevider, long long batchesIndex);
long long devider_getValidBachesIndex(Devider* thisDevider, long long batchesIndex);

long long devider_firstBachesIndex(Devider* thisDevider);
long long devider_lastBachesIndex(Devider* thisDevider);


#endif /* DEVIDER_H_ */
