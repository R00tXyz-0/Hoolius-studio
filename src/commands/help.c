#include <stdio.h>
#include "functions.h"

void help_show(){

    printf("\n--------------------------------");
    printf("\n    Hoolius Studio v0.1.0");
    printf("\n--------------------------------");

    printf("\n");
    
    printf("\n<Usage>\n hoolius command --option");

    printf("\n");


    printf("\nAvailable Command : ");
    printf("\nhelp............Show available commands");
    printf("\nversion..............Show Hoolius version");
    printf("\ndoctor.............Check development environment");
    printf("\ninit..........Initialize a Hoolius project");

    printf("\n");

    printf("\nExamples: ");
    printf("\nhoolius version");
    printf("\nhoolius help");
    printf("\n\n");
}