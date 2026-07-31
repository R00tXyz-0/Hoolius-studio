#ifndef HOOLIUS_REPORT_H
#define HOOLIUS_REPORT_H

#include "detector.h"

void print_detection_report(const TechStack *stack);
void print_summary(int lang_count, int missing);

#endif
