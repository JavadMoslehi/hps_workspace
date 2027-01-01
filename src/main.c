/*
 * main.c
 *
 *  Created on: Dec 31, 2026
 *      Author: Javad-DEV
 */
#include <test_framework.h>

#include <stdio.h>
int main() {
	fprintf(stdout, "----------------------------------\n");
	fprintf(stderr, "----------------------------------\n");
	test_run_all(NULL);
	fprintf(stdout, "----------------------------------\n");
	fprintf(stderr, "----------------------------------\n");


	return 0;
}
