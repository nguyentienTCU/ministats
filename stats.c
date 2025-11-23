#include <stdio.h>
#include <math.h>
#include "stats.h"

void analyze_file(const char *filename)
{
	FILE *fp;
	double value;
	int count = 0;
	double sum = 0.0;
	double min = 0.0;
	double max = 0.0;
	double mean;
	double sq_diff_sum = 0.0;
	double stddev;

	fp = fopen(filename, "r");
	if(fp == NULL) {
		printf("File: %s\n", filename);
		printf("Error: could not open file.\n\n");
		return;
	}

	/* count, sum, min, max  */
	if(fscanf(fp, "%lf", &value) == 1) {
		/* Initialize with the first valid value  */
		count = 1;
		sum = value;
		min = value;
		max = value;
	} else {
		/* No valid numbers at all  */
		printf("File: %s\n", filename);
		printf("No valid numeric data found.\n\n");
		fclose(fp);
		return;
	}

	while(fscanf(fp, "%lf", &value) == 1) {
		count++;
		sum += value;
		if (value < min) {
			min = value;
		}
		if(value > max) {
			max = value;
		}
	}

	mean = sum / count;

	/* standard deviation  */
	rewind(fp);		/* go back to start of file  */
	sq_diff_sum = 0.0;

	while(fscanf(fp, "%lf", &value) == 1) {
		double diff = value - mean;
		sq_diff_sum += diff * diff;
	}

	stddev = sqrt(sq_diff_sum / count);

	fclose(fp);

	/* Print results for this file  */
	printf("File: %s\n", filename);
	printf("Count: %d\n", count);
	printf("Sum: %.3f\n", sum);
	printf("Mean: %.3f\n", mean);
	printf("Min: %.3f\n", min);
	printf("Max: %.3f\n", max);
	printf("Std Dev: %.3f\n\n", stddev);
}
