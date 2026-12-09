#include <sys/time.h>
#include <stdio.h>
#ifndef TEST_H
#define TEST_H
void startTest(const char* name);
void testElapsed(const char* name, const char * task);
#endif