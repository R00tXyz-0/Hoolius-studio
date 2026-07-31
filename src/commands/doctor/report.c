#include <stdio.h>
#include "report.h"

void print_detection_report(const TechStack *stack)
{
    printf("----------------------------------------\n");
    printf("Detected Technologies\n");
    printf("----------------------------------------\n\n");

    if (stack->count == 0)
    {
        printf("[X] No supported technologies detected.\n");
        return;
    }

    for (int i = 0; i < stack->count; i++)
    {
        if (stack->items[i].detected)
            printf("[OK] %s\n", stack->items[i].name);
    }
}

void print_summary(int lang_count, int missing)
{
    printf("\n----------------------------------------\n");
    printf("Summary\n");
    printf("----------------------------------------\n\n");

    printf("Technologies : %d\n", lang_count);
    printf("Status       : %s\n", missing == 0 ? "Ready" : "Not Ready");

    if (missing > 0)
    {
        printf("\nMissing components: %d\n", missing);
    }
}
