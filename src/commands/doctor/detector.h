#ifndef HOOLIUS_DETECTOR_H
#define HOOLIUS_DETECTOR_H

typedef struct
{
    int c;
    int cpp;
    int python;
    int java;
    int go;
    int rust;
    int csharp;
    int dart;
    int swift;
    int ruby;
    int php;
} ProjectLanguages;

ProjectLanguages detect_project(void);

#endif
