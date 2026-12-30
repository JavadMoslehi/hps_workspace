
#include <mustbeorganized/Devider.h>



long long devider_getBatchesCount(Devider* thisDevider) {
	if (!thisDevider)
		return -1;
	return thisDevider->batchesCount;
}
long long devider_getObjectsCountInEachBatches(Devider* thisDevider) {
	if (!thisDevider)
		return -1;
	return thisDevider->objectsCountInEachBatches;
}
long long devider_getTotalObjects(Devider* thisDevider) {
	if (!thisDevider)
		return -1;
	return thisDevider->totalObjects;
}
void devider_setBatchesCount(Devider* thisDevider, long long batchesCount) {
	if (!thisDevider)
		return;
	thisDevider->batchesCount = batchesCount;
}




void devider_setObjectsCountInEachBatches(Devider* thisDevider, long long objectsCountInEachBatches) {
	if (!thisDevider)
		return;
	thisDevider->objectsCountInEachBatches = objectsCountInEachBatches;
}
void devider_setTotalObjects(Devider* thisDevider, long long totalObjects) {
	if (!thisDevider)
		return;
	thisDevider->totalObjects = totalObjects;
}
static long long devider_calculateBatchesCount(long long objectsCount, long long objectsCountInEachBatches) {
	long long batchesCount = ((objectsCount % (objectsCountInEachBatches) == 0)
		?
		(objectsCount / (objectsCountInEachBatches))
		:
		((objectsCount / (objectsCountInEachBatches)) + 1));
	return batchesCount;
}
Devider* devider_devider(Devider* thisDevider, long long totalObjects, long long objectsCountInEachBatches) {
	if (!thisDevider)
		return NULL;
	devider_setTotalObjects(thisDevider, totalObjects);
	devider_setObjectsCountInEachBatches(thisDevider, objectsCountInEachBatches);
	devider_setBatchesCount(thisDevider, devider_calculateBatchesCount(totalObjects, objectsCountInEachBatches));
	return thisDevider;
}





long long devider_getObjectIndexOfBacthes(Devider* thisDevider, long long totalIndexOfObject) {
	if (!thisDevider) {
		return -1;
	}
	long long elementIndexAtBatchesIndex = -1;
	elementIndexAtBatchesIndex = (totalIndexOfObject % devider_getObjectsCountInEachBatches(thisDevider));
	return elementIndexAtBatchesIndex;
}
long long devider_getBatchesIndexOfTotalIndexOfObject(Devider* thisDevider, long long totalIndexOfObject) {
	if (!thisDevider)
		return -1;
	return totalIndexOfObject / devider_getObjectsCountInEachBatches(thisDevider);
}
long long devider_firstIndexOfBatches(Devider* thisDevider, long long batchesIndex) {
	if (!thisDevider) {
		return -1;
	}
	if (batchesIndex < 0) {
		return -2;
	}
	if (batchesIndex > devider_getBatchesCount(thisDevider)) {
		return -3;
	}
	return (batchesIndex * devider_getObjectsCountInEachBatches(thisDevider));
}
long long devider_lastIndexOfBatches(Devider* thisDevider, long long batchesIndex) {
	if (!thisDevider) {
		return -1;
	}
	if (batchesIndex < 0) {
		return -2;
	}
	if (batchesIndex > devider_getBatchesCount(thisDevider)) {
		return -3;
	}
	return ((batchesIndex * devider_getObjectsCountInEachBatches(thisDevider)) + (devider_getObjectsCountInEachBatches(thisDevider) - 1));
}
long long devider_getValidBachesIndex(Devider* thisDevider, long long batchesIndex) {
	if (!thisDevider) {
		return -1;
	}
	if (!devider_getTotalObjects(thisDevider)) {
		batchesIndex = 0;
		return batchesIndex;
	}
	if (batchesIndex < 0) {
		batchesIndex *= -1;
	}
	if (batchesIndex > devider_getBatchesCount(thisDevider) - 1) {
        batchesIndex %= devider_getBatchesCount(thisDevider);
    }
	return batchesIndex;
}






long long devider_firstBachesIndex(Devider* thisDevider) {
	if (!thisDevider) {
		return -1;
	}
	return 0;
}
long long devider_lastBachesIndex(Devider* thisDevider) {
	if (!thisDevider) {
		return -1;
	}
	if (devider_getTotalObjects(thisDevider) % devider_getObjectsCountInEachBatches(thisDevider) == 0) {//go to previous batches index
		return (devider_getTotalObjects(thisDevider) / devider_getObjectsCountInEachBatches(thisDevider)) - 1;
	}
	return (devider_getTotalObjects(thisDevider) / devider_getObjectsCountInEachBatches(thisDevider));//remain in current batches index
}
