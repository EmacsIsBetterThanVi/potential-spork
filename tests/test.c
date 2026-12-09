#include "test.h"
struct timeval t1, t2;
double elapsedTime;
void startTest(const char* name){
    printf("\n[Testing %s]\n", name);
    gettimeofday(&t1, NULL);
}
void testElapsed(const char* name, const char * task){
    gettimeofday(&t2, NULL);
    elapsedTime = (t2.tv_sec - t1.tv_sec) * 1000.0;
    elapsedTime += (t2.tv_usec - t1.tv_usec) / 1000.0;
    printf("\n[%s test took %f ms for %s]\n", name, elapsedTime, task);
}