#include <stdio.h>
#include "detector.h"
#include "checkers.h"
#include "report.h"
#include "../functions.h"

void doctor_show(void)
{
    register_lang_detectors();
    register_web_detectors();
    register_lang_checkers();
    register_web_checkers();
    register_extra_checkers();

    TechStack stack = detect_all();

    print_detection_report(&stack);

    if (stack.count > 0)
    {
        checker_reset_count();
        run_checkers(&stack);
        print_summary(stack.count, missing_count);
    }
}
