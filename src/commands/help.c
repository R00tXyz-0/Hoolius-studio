#include <stdio.h>

void help_show(){

    printf("──────────────────────────────────");
    printf("     Hoolius Studio v0.1.0");
    printf("──────────────────────────────────");

    
    printf("\n<Usage>\n hoolius command --option");

    printf("\nAvailable Command : ");
    printf("\nhelp............Show available commands");
    printf("\nversion..............Show Hoolius version");
    printf("\ndoctor.............Check development environment");
    printf("\ninit..........Initialize a Hoolius project");

    printf("\nExamples: ");
    printf("\nhoolius version: ");
    printf("\nhoolius help: ");
}